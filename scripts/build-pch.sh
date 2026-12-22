#!/bin/bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CXX="${CXX:-g++}"

# GCCの標準ヘッダーを探す
HEADER=""

while IFS= read -r dir; do
    if [[ -f "$dir/bits/stdc++.h" ]]; then
        HEADER="$dir/bits/stdc++.h"
        break
    fi
done < <(
    LC_ALL=C "$CXX" -E -x c++ -v /dev/null 2>&1 |
        sed -n '/^#include <...> search starts here:/,/^End of search list\./p' |
        sed '1d;$d;s/^ *//'
)

if [[ -z "$HEADER" ]]; then
    echo "Error: bits/stdc++.h not found." >&2
    exit 1
fi

PCH_DIR="$ROOT/.cache/pch"

# 通常用・デバッグ用のディレクトリ
mkdir -p "$PCH_DIR/release/bits"
mkdir -p "$PCH_DIR/debug/bits"

# 通常用PCH
echo "[PCH BUILD] release"

"$CXX" \
    -std=gnu++23 \
    -O2 \
    -pipe \
    -x c++-header \
    "$HEADER" \
    -o "$PCH_DIR/release/bits/stdc++.h.gch"

# デバッグ用PCH
echo "[PCH BUILD] debug"

"$CXX" \
    -std=gnu++23 \
    -O0 \
    -g3 \
    -fno-omit-frame-pointer \
    -fsanitize=address,undefined \
    -x c++-header \
    "$HEADER" \
    -o "$PCH_DIR/debug/bits/stdc++.h.gch"

echo "[PCH SUCCESS]"

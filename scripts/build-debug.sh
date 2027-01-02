#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PROBLEM_DIR="$(pwd -P)"

case "$PROBLEM_DIR/" in
    "$ROOT/problems/"*) ;;
    *)
        echo "Error: problems/ 以下のディレクトリから実行してください。" >&2
        exit 1
        ;;
esac

SOURCE="${1:-main.cpp}"

if [[ "$SOURCE" != /* ]]; then
    SOURCE="$PROBLEM_DIR/$SOURCE"
fi

if [[ ! -f "$SOURCE" ]]; then
    echo "Error: ソースファイルがありません: $SOURCE" >&2
    exit 1
fi

SOURCE="$(realpath -e "$SOURCE")"

case "$SOURCE" in
    "$PROBLEM_DIR"/*) ;;
    *)
        echo "Error: ソースファイルは問題ディレクトリ内に置いてください。" >&2
        exit 1
        ;;
esac

if [[ "$SOURCE" != *.cpp ]]; then
    echo "Error: C++ソースファイルを指定してください。" >&2
    exit 1
fi

SOURCE_REL="${SOURCE#"$PROBLEM_DIR"/}"
OUTPUT_DIR="$PROBLEM_DIR/.build/debug"
EXECUTABLE="$OUTPUT_DIR/${SOURCE_REL%.cpp}"

# 実行ファイルが最新ならビルドを省略
if [[ -x "$EXECUTABLE" && ! "$SOURCE" -nt "$EXECUTABLE" ]]; then
    echo "[DEBUG BUILD SKIPPED] Up to date"
    exit 0
fi

mkdir -p "$(dirname "$EXECUTABLE")"

CXX="${CXX:-g++}"

echo "[DEBUG BUILD] $SOURCE"

"$CXX" \
    -std=gnu++23 \
    -O0 \
    -g3 \
    -fno-omit-frame-pointer \
    -fsanitize=address,undefined \
    -H \
    -I "$ROOT/.cache/pch/debug" \
    -Winvalid-pch \
    -I "$ROOT/third_party/ac-library" \
    "$SOURCE" \
    -o "$EXECUTABLE"

echo "[SUCCESS] $EXECUTABLE"

#!/bin/bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PROBLEM_DIR="$(pwd -P)"
SOURCE="${1:-main.cpp}"

# デバッグビルド
"$ROOT/scripts/build-debug.sh" "$SOURCE"

# 実行ファイルのパスを取得
SOURCE="$(realpath -e "$SOURCE")"
SOURCE_REL="${SOURCE#"$PROBLEM_DIR"/}"
EXECUTABLE="$PROBLEM_DIR/.build/debug/${SOURCE_REL%.cpp}"

# 入力ファイルの確認
if [[ ! -f "$ROOT/io/in.txt" ]]; then
    echo "Error: io/in.txt がありません。" >&2
    exit 1
fi

# GDBの起動
export ASAN_OPTIONS=detect_leaks=0

exec gdb -q \
    -ex "set debuginfod enabled off" \
    -ex "set exec-wrapper $ROOT/scripts/debug-io.sh" \
    "$EXECUTABLE"
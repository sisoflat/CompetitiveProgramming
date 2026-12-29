#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PROBLEM_DIR="$(pwd -P)"

# 問題ディレクトリ内から実行することを確認
case "$PROBLEM_DIR/" in
    "$ROOT/problems/"*) ;;
    *)
        echo "Error: problems/ 以下のディレクトリから実行してください。" >&2
        exit 1
        ;;
esac

# ソースファイル（デフォルトはmain.cpp）
SOURCE="${1:-main.cpp}"

if [[ "$SOURCE" != /* ]]; then
    SOURCE="$PROBLEM_DIR/$SOURCE"
fi

SOURCE="$(realpath -e "$SOURCE")"

# 問題ディレクトリ外のソースは許可しない
case "$SOURCE" in
    "$PROBLEM_DIR"/*) ;;
    *)
        echo "Error: ソースファイルは問題ディレクトリ内に置いてください。" >&2
        exit 1
        ;;
esac

if [[ ! -f "$SOURCE" ]]; then
    echo "Error: ソースファイルがありません: $SOURCE" >&2
    exit 1
fi

if [[ "$SOURCE" != *.cpp ]]; then
    echo "Error: C++ソースファイルを指定してください。" >&2
    exit 1
fi

# ビルド先
SOURCE_REL="${SOURCE#"$PROBLEM_DIR"/}"
OUTPUT_DIR="$PROBLEM_DIR/.build"
OUTPUT="$OUTPUT_DIR/${SOURCE_REL%.cpp}"

mkdir -p "$(dirname "$OUTPUT")"

# コンパイル
CXX="${CXX:-g++}"

echo "[BUILD] $SOURCE"

"$CXX" \
    -std=gnu++23 \
    -O2 \
    -pipe \
    -I "$ROOT/.cache/pch/release" \
    -Winvalid-pch \
    -I "$ROOT/third_party/ac-library" \
    "$SOURCE" \
    -I "/usr/include/eigen3" \
    -o "$OUTPUT"

echo "[SUCCESS] $OUTPUT"

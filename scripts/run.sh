#!/bin/bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PROBLEM_DIR="$(pwd -P)"
SOURCE="${1:-main.cpp}"

case "$PROBLEM_DIR/" in
    "$ROOT/problems/"*) ;;
    *)
        echo "Error: problems/ 以下で実行してください。" >&2
        exit 1
        ;;
esac

SOURCE="$(realpath -e "$SOURCE")"

case "$SOURCE" in
    "$PROBLEM_DIR"/*.cpp) ;;
    *)
        echo "Error: 不正なソースファイルです。" >&2
        exit 1
        ;;
esac

SOURCE_REL="${SOURCE#"$PROBLEM_DIR"/}"
EXECUTABLE="$PROBLEM_DIR/.build/${SOURCE_REL%.cpp}"

# 必要な場合のみビルド
if [[ ! -x "$EXECUTABLE" || "$SOURCE" -nt "$EXECUTABLE" ]]; then
    "$ROOT/scripts/build.sh" "$SOURCE"
else
    echo "[BUILD SKIPPED] Up to date"
fi

if [[ ! -f "$ROOT/io/in.txt" ]]; then
    echo "Error: io/in.txt がありません。" >&2
    exit 1
fi

echo "[RUN] $EXECUTABLE"

"$EXECUTABLE" < "$ROOT/io/in.txt" > "$ROOT/io/out.txt"

echo "[SUCCESS]"
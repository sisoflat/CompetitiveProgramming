#!/bin/bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PROBLEM_DIR="$(pwd -P)"

case "$PROBLEM_DIR/" in
    "$ROOT/problems/"*) ;;
    *)
        echo "Error: problems/ 以下で実行してください。" >&2
        exit 1
        ;;
esac

if [[ $# -ne 1 ]]; then
    echo "Usage: download-samples.sh <URL>" >&2
    exit 1
fi

mkdir -p "$PROBLEM_DIR/test/sample"
mkdir -p "$PROBLEM_DIR/test/custom"

oj download \
    --directory "$PROBLEM_DIR/test/sample" \
    --format '%i.%e' \
    "$1"

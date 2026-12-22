#!/bin/bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PROBLEM_DIR="$(pwd -P)"

MODE="${1:-sample}"
CASE_NUMBER=""
SOURCE="main.cpp"

# 引数の解析
if [[ $# -gt 0 ]]; then
    shift
fi

if [[ $# -gt 0 && "$1" =~ ^[1-9][0-9]*$ ]]; then
    CASE_NUMBER="$1"
    shift
fi

if [[ $# -gt 0 ]]; then
    SOURCE="$1"
    shift
fi

if [[ $# -gt 0 ]]; then
    echo "Error: 引数が多すぎます。" >&2
    exit 1
fi

# テスト対象の確認
case "$MODE" in
    sample|custom)
        DIRECTORIES=("$PROBLEM_DIR/test/$MODE")
        ;;
    all)
        if [[ -n "$CASE_NUMBER" ]]; then
            echo "Error: all ではケース番号を指定できません。" >&2
            exit 1
        fi
        DIRECTORIES=(
            "$PROBLEM_DIR/test/sample"
            "$PROBLEM_DIR/test/custom"
        )
        ;;
    *)
        echo "Usage: test.sh [sample|custom|all] [number] [source.cpp]" >&2
        exit 1
        ;;
esac

# ソースファイルの確認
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

# テストケースの収集
TEST_CASES=()

shopt -s nullglob

for DIR in "${DIRECTORIES[@]}"; do
    if [[ -n "$CASE_NUMBER" ]]; then
        INPUT="$DIR/$CASE_NUMBER.in"
        OUTPUT="$DIR/$CASE_NUMBER.out"

        if [[ ! -f "$INPUT" || ! -f "$OUTPUT" ]]; then
            echo "Error: テストケース $MODE/$CASE_NUMBER が不完全、または存在しません。" >&2
            exit 1
        fi

        TEST_CASES+=("$INPUT" "$OUTPUT")
    else
        for INPUT in "$DIR"/*.in; do
            OUTPUT="${INPUT%.in}.out"

            if [[ ! -f "$OUTPUT" ]]; then
                echo "[SKIPPED] $INPUT (期待出力なし)"
                continue
            fi

            TEST_CASES+=("$INPUT" "$OUTPUT")
        done
    fi
done

if [[ ${#TEST_CASES[@]} -eq 0 ]]; then
    echo "Error: テストケースがありません。" >&2
    exit 1
fi

# 必要な場合のみビルド
if [[ ! -x "$EXECUTABLE" || "$SOURCE" -nt "$EXECUTABLE" ]]; then
    "$ROOT/scripts/build.sh" "$SOURCE"
else
    echo "[BUILD SKIPPED] Up to date"
fi

# テスト実行
oj test \
    --command "$(printf '%q' "$EXECUTABLE")" \
    --compare-mode ignore-spaces-and-newlines \
    --display-mode diff \
    --tle 5 \
    "${TEST_CASES[@]}"


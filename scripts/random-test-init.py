#!/usr/bin/env python3
import json
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PROBLEMS = ROOT / "problems"
TEMPLATE = ROOT / "templates" / "random-test"

def copy_if_missing(source: Path, destination: Path, label: str):
    if destination.exists():
        print(f"[KEEP] {destination.relative_to(PROBLEMS)}")
        return
    destination.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(source, destination)
    print(f"[CREATE] {destination.relative_to(PROBLEMS)} ({label})")

def main():
    if len(sys.argv) != 1:
        raise ValueError("Usage: rte init [contest problem]")

    problem = Path.cwd().resolve()
    if not problem.is_relative_to(PROBLEMS) or not (problem / "metadata/metadata.json").is_file():
        raise ValueError("Run from a problem directory, or use: rte init <contest> <problem>")

    main_cpp = problem / "main.cpp"
    if not main_cpp.is_file():
        raise FileNotFoundError(f"main.cpp not found: {main_cpp}")

    metadata = json.loads((problem / "metadata/metadata.json").read_text())
    folder = problem / "random-test"
    folder.mkdir(exist_ok=True)

    copy_if_missing(TEMPLATE / "generator.py", folder / "generator.py", "template")
    copy_if_missing(TEMPLATE / "config.json", folder / "config.json", "template")
    copy_if_missing(main_cpp, folder / "brute.cpp", "copy of problem main.cpp")

    failures = folder / "failures"
    if failures.exists():
        print(f"[KEEP] {failures.relative_to(PROBLEMS)}")
    else:
        failures.mkdir(parents=True)
        print(f"[CREATE] {failures.relative_to(PROBLEMS)}")

    print(f"[READY] Random-test environment: {folder}")

if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, json.JSONDecodeError) as error:
        print(f"Error: {error}", file=sys.stderr)
        sys.exit(1)

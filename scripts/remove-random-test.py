#!/usr/bin/env python3
import argparse
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PROBLEMS = ROOT / "problems"

def targets():
    found = []
    for metadata in PROBLEMS.rglob("metadata/metadata.json"):
        problem = metadata.parent.parent
        folder = problem / "random-test"
        if folder.is_dir():
            found.append(folder)
    return sorted(found)

def main():
    parser = argparse.ArgumentParser(
        description="Remove existing per-problem random-test directories."
    )
    parser.add_argument("--apply", action="store_true", help="Actually remove the listed directories")
    args = parser.parse_args()

    found = targets()
    mode = "REMOVE" if args.apply else "WOULD REMOVE"
    for folder in found:
        print(f"[{mode}] {folder.relative_to(ROOT)}")
    print(f"[{'REMOVED' if args.apply else 'DRY RUN'}] {len(found)} random-test directories")

    if args.apply:
        for folder in found:
            shutil.rmtree(folder)

if __name__ == "__main__":
    main()

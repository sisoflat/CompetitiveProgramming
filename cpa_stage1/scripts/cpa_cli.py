#!/usr/bin/env python3
import argparse
import sys
from pathlib import Path
from cpa.database import build_database


def main():
    parser = argparse.ArgumentParser(description="Competitive Programming Archive tools")
    sub = parser.add_subparsers(dest="command", required=True)
    check = sub.add_parser("check", help="Build and validate search data")
    check.add_argument("--mode", choices=("all", "local"), default="all")
    check.add_argument("--show", type=int, default=5)
    args = parser.parse_args()
    root = Path(__file__).resolve().parent.parent
    if args.command == "check":
        db = build_database(root, args.mode)
        records = db["records"]
        print(f"[MODE] {args.mode}")
        print(f"[PROBLEMS] {len(records)}")
        print(f"[LOCAL] {sum(bool(x['local']) for x in records)}")
        print(f"[TAGGED] {sum(bool(x['tags']) for x in records)}")
        print(f"[WITH DIFFICULTY] {sum(x['difficulty'] is not None for x in records)}")
        print(f"[TAG DEFINITIONS] {len(db['tag_definitions'])}")
        for warning in db["warnings"]:
            print(f"[WARNING] {warning}", file=sys.stderr)
        print("\n===== Samples =====")
        for row in records[:max(0, args.show)]:
            print(f"{row.get('id') or row['key']} | {row.get('contest_id') or '-'} "
                  f"{row.get('problem_index') or '-'} | {row.get('title') or '(no title)'} | "
                  f"difficulty={row.get('difficulty')} | local={row.get('local')}")
        return 0
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except Exception as error:
        print(f"Error: {error}", file=sys.stderr)
        raise SystemExit(1)

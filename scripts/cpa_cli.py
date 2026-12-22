#!/usr/bin/env python3

import argparse
import sys
from pathlib import Path

from cpa.database import build_database
from cpa.update import update_workspace


def main():
    parser = argparse.ArgumentParser(
        description="Competitive Programming Archive tools"
    )

    sub = parser.add_subparsers(
        dest="command",
        required=True,
    )

    check = sub.add_parser(
        "check",
        help="Build and validate search data",
    )
    check.add_argument(
        "--mode",
        choices=("all", "local"),
        default="all",
    )
    check.add_argument(
        "--show",
        type=int,
        default=5,
    )

    search = sub.add_parser(
        "search",
        help="Search local programming problems",
    )
    search.add_argument(
        "--tag",
        action="append",
        default=[],
        metavar="EXPR",
        help="Tag expression (repeatable)",
    )
    search.add_argument(
        "--contest",
        action="append",
        default=[],
        metavar="EXPR",
        help="Contest expression (repeatable)",
    )
    search.add_argument(
        "--sort",
        default=None,
        metavar="KEY:DIRECTION",
        help="Sort key and direction",
    )
    search.add_argument(
        "--top",
        type=int,
        metavar="N",
        help="Show only the first N results",
    )
    search.add_argument(
        "--mode",
        choices=("local", "all"),
        default="local",
        help="Search scope (default: local)",
    )

    sub.add_parser(
        "update",
        help="Validate tags and regenerate VS Code snippets",
    )

    args = parser.parse_args()
    root = Path(__file__).resolve().parent.parent

    if args.command == "update":
        return update_workspace(root)

    if args.command == "search":
        from datetime import datetime
        from cpa.search import search_records, sort_value

        if args.top is not None and args.top < 0:
            parser.error("--top must be zero or greater")

        try:
            if args.sort is None:
                sort_key = "contest_date"
                direction = "desc"
                show_sort_value = False
            else:
                sort_parts = args.sort.rsplit(":", 1)

                if len(sort_parts) != 2:
                    raise ValueError(
                        "--sort must use KEY:asc or KEY:desc"
                    )

                sort_key, direction = sort_parts

                if direction not in ("asc", "desc"):
                    raise ValueError(
                        "Sort direction must be asc or desc"
                    )

                show_sort_value = True

            filters = {
                "tag_expressions": args.tag,
                "contest_expressions": args.contest,
                "sort": sort_key,
                "descending": direction == "desc",
            }

            db = build_database(root, args.mode)
            records = search_records(db, filters)

            total = len(records)

            if args.top is not None:
                records = records[:args.top]

            print(f"[MODE] {args.mode}")
            print(f"[HISTORY COMPLETE] {db['history_complete']}")
            print(f"[MATCHED] {total}")

            if args.top is not None:
                print(f"[DISPLAYED] {len(records)}")

            def format_sort_value(record):
                value = sort_value(record, sort_key)

                if value is None:
                    return "-"

                if sort_key in ("contest_date", "main_mtime"):
                    dt = datetime.fromtimestamp(value)
                    return dt.strftime("%Y-%m-%d %H:%M:%S")

                if sort_key in ("ac_date", "last_submission"):
                    try:
                        dt = datetime.fromisoformat(value)
                        return dt.strftime("%Y-%m-%d %H:%M:%S")
                    except (ValueError, TypeError):
                        return str(value)

                if isinstance(value, float):
                    return f"{value:g}"

                return str(value)

            columns = [
                ("CONTEST", lambda r: r.get("contest_id") or "-", 12),
                ("ID", lambda r: r.get("id") or r.get("key") or "-", 20),
                ("TITLE", lambda r: r.get("title") or "(no title)", 42),
                (
                    "DIFF",
                    lambda r: (
                        f"{r['difficulty']:g}"
                        if isinstance(r.get("difficulty"), (int, float))
                        else "-"
                    ),
                    8,
                ),
            ]

            # 既存列に含まれないソート値だけ追加する
            existing_keys = {"id", "title", "difficulty"}

            if show_sort_value and sort_key not in existing_keys:
                columns.append((
                    sort_key.upper(),
                    format_sort_value,
                    22,
                ))

            print()
            print("  ".join(
                f"{name:<{width}}"
                for name, _, width in columns
            ))
            print("-" * sum(width + 2 for _, _, width in columns))

            for record in records:
                print("  ".join(
                    f"{str(getter(record))[:width]:<{width}}"
                    for _, getter, width in columns
                ))

            return 0

        except ValueError as error:
            parser.error(str(error))

    if args.command == "check":
        db = build_database(root, args.mode)
        records = db["records"]

        print(f"[MODE] {args.mode}")
        print(f"[PROBLEMS] {len(records)}")
        print(f"[LOCAL] {sum(bool(x['local']) for x in records)}")
        print(f"[TAGGED] {sum(bool(x['tags']) for x in records)}")
        print(
            "[WITH DIFFICULTY] "
            f"{sum(x['difficulty'] is not None for x in records)}"
        )
        print(f"[TAG DEFINITIONS] {len(db['tag_definitions'])}")

        for warning in db["warnings"]:
            print(f"[WARNING] {warning}", file=sys.stderr)

        print("\n===== Samples =====")

        for row in records[:max(0, args.show)]:
            print(
                f"{row.get('id') or row['key']} | "
                f"{row.get('contest_id') or '-'} "
                f"{row.get('problem_index') or '-'} | "
                f"{row.get('title') or '(no title)'} | "
                f"difficulty={row.get('difficulty')} | "
                f"local={row.get('local')}"
            )

        return 0

    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except Exception as error:
        print(f"Error: {error}", file=sys.stderr)
        raise SystemExit(1)

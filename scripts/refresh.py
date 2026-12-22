#!/usr/bin/env python3
import argparse
import json
import sys
from datetime import datetime, timezone
from pathlib import Path

from lib.cache import (
    lock, contests, models, history, problems, contest_problems
)
from lib.problem import save, create
from lib.sync import merge
from lib.atcoder import acc


def main():
    p = argparse.ArgumentParser()
    p.add_argument("scope", nargs="?", default="atcoder")
    p.add_argument("problem", nargs="?")
    p.add_argument("--full", action="store_true",
                   help="Fetch the complete submission history")
    p.add_argument("--startup", action="store_true",
                   help="Reuse existing caches; fetch only missing caches")
    p.add_argument("--force-cache", action="store_true",
                   help="Unconditionally download all static datasets")
    a = p.parse_args()

    if a.startup and a.force_cache:
        p.error("--startup and --force-cache cannot be used together")

    root = Path(__file__).resolve().parent.parent
    with lock(root):
        errors = []
        data = {}
        update = not a.startup
        force = a.force_cache

        loaders = [
            ("contests", lambda: contests(root, update=update,
                                          startup=a.startup, force=force)),
            ("models", lambda: models(root, update=update,
                                      startup=a.startup, force=force)),
            ("history", lambda: history(root, update=update, full=a.full)),
            ("problems", lambda: problems(root, update=update,
                                          startup=a.startup, force=force)),
            ("contest_problems", lambda: contest_problems(
                root, update=update, startup=a.startup, force=force
            )),
        ]
        for key, fn in loaders:
            try:
                data[key] = fn()
            except Exception as e:
                errors.append(f"{key}: {e}")

        names = {c["id"]: c["title"] for c in data.get("contests", [])}
        tasks = {}
        count = 0

        for path in sorted(
            (root / "problems/atcoder").glob("**/metadata/metadata.json")
        ):
            try:
                obj = json.loads(path.read_text(encoding="utf-8"))
                c = obj["contest"]
                pr = obj["problem"]
                cid = c["id"]
                pid = obj.get("id")

                if a.scope.lower() not in ("all", "atcoder", cid, c.get("series")):
                    continue
                if a.problem and pr["index"].lower() != a.problem.lower():
                    continue

                if not a.startup or obj.get("provisional"):
                    if cid not in tasks:
                        try:
                            tasks[cid] = acc("tasks", cid) or []
                        except Exception as e:
                            errors.append(f"{cid}: {e}")
                            tasks[cid] = []
                    for index, title, url in tasks[cid]:
                        if index.lower() == pr["index"].lower():
                            pid = url.rsplit("/", 1)[-1]
                            obj.update(id=pid, provisional=False)
                            pr.update(title=title, url=url)
                            break

                if cid in names:
                    c["name"] = names[cid]

                if pid and not obj.get("provisional"):
                    d = data.get("models", {}).get(pid, {}).get("difficulty")
                    if d is not None:
                        obj.setdefault("difficulty", {}).update(
                            value=d, source="atcoder-problems"
                        )
                    if "history" in data:
                        target = path.parent / "submissions.jsonl"
                        create(target, b"")
                        merge(target, data["history"].get(pid, {}))

                save(path, obj)
                count += 1
            except Exception as e:
                errors.append(f"{path}: {e}")

        print(f"[REFRESH] {count} existing problems")
        for error in errors:
            print("[WARNING] " + error, file=sys.stderr)

        if not errors:
            save(root / ".cache/atcoder/sync-state.json", {
                "last_success_at": datetime.now(timezone.utc).astimezone().isoformat(),
                "scope": a.scope,
                "problem": a.problem,
                "startup": a.startup,
                "full": a.full,
                "problem_count": count,
            })
        return bool(errors)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as e:
        print(f"Error: {e}", file=sys.stderr)
        sys.exit(1)

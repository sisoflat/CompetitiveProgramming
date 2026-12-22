import json
import time
import fcntl
from contextlib import contextmanager
from .atcoder import fetch
from .problem import save
from .sync import difficulties, submissions

BASE = "https://kenkoooo.com/atcoder/resources/"

@contextmanager
def lock(root):
    d = root / ".cache/atcoder"
    d.mkdir(parents=True, exist_ok=True)
    with (d / "lock").open("a") as f:
        fcntl.flock(f, fcntl.LOCK_EX)
        yield

def cached(root, name, loader, update=False):
    p = root / ".cache/atcoder" / name
    old = json.loads(p.read_text()) if p.exists() else None
    if old is not None and not update:
        return old
    data = loader()
    save(p, data)
    return data

def _resource(root, filename, update=False, validator=None):
    def load():
        # AtCoder Problems requests a delay of more than one second between accesses.
        time.sleep(1.1)
        data = fetch(BASE + filename)
        if validator is not None and not validator(data):
            raise ValueError(f"Invalid response format: {filename}")
        return data
    return cached(root, filename, load, update)

def contests(root, update=False):
    return cached(root, "contests.json", lambda: fetch(BASE + "contests.json"), update)

def models(root, update=False):
    return cached(root, "difficulty.json", difficulties, update)

def problems(root, update=False):
    def valid(data):
        return isinstance(data, list) and all(
            isinstance(x, dict) and all(isinstance(x.get(k), str) for k in ("id", "contest_id", "title"))
            for x in data
        )
    return _resource(root, "problems.json", update, valid)

def contest_problems(root, update=False):
    def valid(data):
        return isinstance(data, list) and all(
            isinstance(x, dict) and all(isinstance(x.get(k), str) for k in ("contest_id", "problem_id", "problem_index"))
            for x in data
        )
    return _resource(root, "contest-problem.json", update, valid)

def history(root, update=False, full=False):
    user = json.loads((root / "config/settings.json").read_text())["atcoder"]["username"]
    p = root / ".cache/atcoder/submissions.json"
    old = json.loads(p.read_text()) if p.exists() else {}
    if old.get("username") != user:
        old = {}
    grouped = old.get("records", {})
    if old and not update and not full:
        return grouped
    cursor = 0 if full else max(0, old.get("cursor", 0) - 86400)
    new = submissions(user, cursor)
    for pid, rows in new.items():
        grouped.setdefault(pid, {}).update(rows)
    save(p, {
        "username": user,
        "cursor": max(
            [old.get("cursor", 0)] + [
                int(__import__("datetime").datetime.fromisoformat(r["submitted_at"]).timestamp())
                for rows in new.values() for r in rows.values()
            ]
        ),
        "records": grouped,
    })
    return grouped

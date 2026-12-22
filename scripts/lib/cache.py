import json
import time
import fcntl
from contextlib import contextmanager
from datetime import datetime, timezone
from urllib.error import HTTPError
from urllib.request import Request, urlopen

from .problem import save
from .sync import submissions

BASE = "https://kenkoooo.com/atcoder/resources/"
CACHE_META = "http-cache.json"
FALLBACK_TTL_SECONDS = 12 * 60 * 60
REQUEST_INTERVAL_SECONDS = 1.1
_last_resource_request = 0.0


@contextmanager
def lock(root):
    d = root / ".cache/atcoder"
    d.mkdir(parents=True, exist_ok=True)
    with (d / "lock").open("a") as f:
        fcntl.flock(f, fcntl.LOCK_EX)
        yield


def _resource_meta_path(root):
    return root / ".cache/atcoder" / CACHE_META


def _read_resource_meta(root):
    path = _resource_meta_path(root)
    if not path.exists():
        return {}
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
        return data if isinstance(data, dict) else {}
    except (OSError, ValueError):
        return {}


def _request_resource(url, headers):
    global _last_resource_request
    now = time.monotonic()
    wait = REQUEST_INTERVAL_SECONDS - (now - _last_resource_request)
    if _last_resource_request and wait > 0:
        time.sleep(wait)

    request = Request(url, headers=headers)
    _last_resource_request = time.monotonic()
    try:
        with urlopen(request, timeout=120) as response:
            return response.read(), response.headers, False
    except HTTPError as error:
        if error.code == 304:
            return None, error.headers, True
        raise


def _resource(root, cache_filename, url_filename=None,
              update=False, startup=False, force=False):
    if url_filename is None:
        url_filename = cache_filename

    cache_dir = root / ".cache/atcoder"
    cache_dir.mkdir(parents=True, exist_ok=True)
    path = cache_dir / cache_filename
    meta = _read_resource_meta(root)
    entry = meta.get(cache_filename, {})

    if path.exists() and startup and not force:
        print(f"[CACHE] {cache_filename}: reused (startup)", flush=True)
        return json.loads(path.read_text(encoding="utf-8"))

    if path.exists() and not update and not force:
        print(f"[CACHE] {cache_filename}: reused", flush=True)
        return json.loads(path.read_text(encoding="utf-8"))

    headers = {"User-Agent": "CompetitiveProgrammingArchive/1.0"}
    if path.exists() and not force:
        etag = entry.get("etag")
        last_modified = entry.get("last_modified")
        if etag:
            headers["If-None-Match"] = etag
        if last_modified:
            headers["If-Modified-Since"] = last_modified

        # Fallback for servers that do not provide ETag or Last-Modified.
        if not etag and not last_modified:
            checked_at = entry.get("checked_at")
            try:
                age = time.time() - datetime.fromisoformat(checked_at).timestamp()
            except (TypeError, ValueError):
                age = FALLBACK_TTL_SECONDS + 1
            if age < FALLBACK_TTL_SECONDS:
                print(f"[CACHE] {cache_filename}: fresh (TTL fallback)", flush=True)
                return json.loads(path.read_text(encoding="utf-8"))

    body, response_headers, not_modified = _request_resource(
        BASE + url_filename, headers
    )
    checked_at = datetime.now(timezone.utc).astimezone().isoformat()

    if not_modified:
        entry["checked_at"] = checked_at
        meta[cache_filename] = entry
        save(_resource_meta_path(root), meta)
        print(f"[CACHE] {cache_filename}: unchanged (HTTP 304)", flush=True)
        return json.loads(path.read_text(encoding="utf-8"))

    # Parse before replacing the existing cache, preserving the last good copy
    # if the server response is malformed.
    data = json.loads(body.decode("utf-8"))
    save(path, data)
    meta[cache_filename] = {
        "etag": response_headers.get("ETag"),
        "last_modified": response_headers.get("Last-Modified"),
        "checked_at": checked_at,
    }
    save(_resource_meta_path(root), meta)
    print(f"[CACHE] {cache_filename}: downloaded", flush=True)
    return data


def contests(root, update=False, startup=False, force=False):
    data = _resource(root, "contests.json", update=update,
                     startup=startup, force=force)
    if not isinstance(data, list):
        raise ValueError("Invalid contests.json: expected an array")
    return data


def models(root, update=False, startup=False, force=False):
    data = _resource(root, "difficulty.json",
                     url_filename="problem-models.json",
                     update=update, startup=startup, force=force)
    if not isinstance(data, dict):
        raise ValueError("Invalid problem-models.json: expected an object")
    return data


def problems(root, update=False, startup=False, force=False):
    data = _resource(root, "problems.json", update=update,
                     startup=startup, force=force)
    if not isinstance(data, list):
        raise ValueError("Invalid problems.json: expected an array")
    for row in data:
        if not isinstance(row, dict) or not all(
            isinstance(row.get(k), str) for k in ("id", "contest_id", "title")
        ):
            raise ValueError("Invalid problems.json record")
    return data


def contest_problems(root, update=False, startup=False, force=False):
    data = _resource(root, "contest-problem.json", update=update,
                     startup=startup, force=force)
    if not isinstance(data, list):
        raise ValueError("Invalid contest-problem.json: expected an array")
    for row in data:
        if not isinstance(row, dict) or not all(
            isinstance(row.get(k), str)
            for k in ("contest_id", "problem_id", "problem_index")
        ):
            raise ValueError("Invalid contest-problem.json record")
    return data


def history(root, update=False, full=False):
    user = json.loads(
        (root / "config/settings.json").read_text(encoding="utf-8")
    )["atcoder"]["username"]
    p = root / ".cache/atcoder/submissions.json"
    old = json.loads(p.read_text(encoding="utf-8")) if p.exists() else {}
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
                int(__import__("datetime").datetime.fromisoformat(
                    r["submitted_at"]
                ).timestamp())
                for rows in new.values()
                for r in rows.values()
            ]
        ),
        "full_sync_at": (
            datetime.now(timezone.utc).isoformat()
            if full else old.get("full_sync_at")
        ),
        "records": grouped,
    })
    return grouped

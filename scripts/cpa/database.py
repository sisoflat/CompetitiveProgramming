import json
import re
import hashlib


def read_json(path, default=None):
    if not path.is_file():
        return default
    with path.open(encoding="utf-8") as f:
        return json.load(f)


def flatten_tags(tree):
    result, errors = {}, []

    def walk(nodes, parents=()):
        if not isinstance(nodes, dict):
            errors.append("Tag children must be objects")
            return
        for tag_id, node in nodes.items():
            if not isinstance(tag_id, str) or not isinstance(node, dict):
                errors.append(f"Invalid tag entry: {tag_id!r}")
                continue
            if tag_id in result:
                errors.append(f"Duplicate tag ID: {tag_id}")
                continue
            name = node.get("name")
            if not isinstance(name, str) or not name:
                errors.append(f"Tag {tag_id!r} has no valid name")
                continue
            result[tag_id] = {
                "id": tag_id, "name": name,
                "path": parents + (tag_id,), "parent_ids": parents,
            }
            walk(node.get("children", {}), parents + (tag_id,))

    walk(tree)
    return result, errors


def parse_front_matter_tags(path):
    if not path.is_file():
        return [], "NOTES.md not found"
    lines = path.read_text(encoding="utf-8").splitlines()
    if not lines or lines[0].strip() != "---":
        return [], "Front Matter opening delimiter missing"
    try:
        end = next(i for i in range(1, len(lines)) if lines[i].strip() == "---")
    except StopIteration:
        return [], "Front Matter closing delimiter missing"
    front = lines[1:end]
    tag_line = next((i for i, line in enumerate(front) if re.match(r"^\s*tags\s*:", line)), None)
    if tag_line is None:
        return [], "tags field missing"
    value = re.sub(r"^\s*tags\s*:", "", front[tag_line]).strip()
    if value == "[]":
        return [], None
    if value.startswith("[") and value.endswith("]"):
        inner = value[1:-1].strip()
        if not inner:
            return [], None
        tags = [part.strip().strip("'\"") for part in inner.split(",")]
        if any(not tag for tag in tags):
            return [], "Invalid inline tags list"
        return tags, None
    if value:
        return [], "Unsupported tags field format"
    tags = []
    for line in front[tag_line + 1:]:
        if not line.strip():
            continue
        item = re.match(r"^\s+-\s+(.+?)\s*$", line)
        if not item:
            break
        tag = item.group(1).strip().strip("'\"")
        if not tag:
            return [], "Empty tag ID"
        tags.append(tag)
    return tags, None



def build_auto_tags(problem_id, noted, summary, history_complete):
    """提出履歴とローカルファイルの状態から自動タグを生成する。"""
    tags = []

    if noted:
        tags.append("noted")

    count = summary.get("submission_count", 0)
    has_ac = summary.get("has_ac", False)

    if count > 0:
        tags.append("attempted")

    if has_ac:
        tags.append("accepted")

    if history_complete and problem_id and count == 0:
        tags.append("unattempted")

    return tags


def load_local(root, tag_definitions, contest_map=None):
    records, warnings = [], []
    contest_map = contest_map or {}

    template_path = root / "templates/NOTES.md"
    template_hash = (
        hashlib.sha256(template_path.read_bytes()).hexdigest()
        if template_path.is_file()
        else None
    )

    metadata_files = sorted((root / "problems/atcoder").glob("**/metadata/metadata.json"))
    for metadata_path in metadata_files:
        problem_dir = metadata_path.parent.parent
        try:
            metadata = read_json(metadata_path, {})
            problem, contest = metadata.get("problem", {}), metadata.get("contest", {})
            problem_id = metadata.get("id")

            contest_id = contest.get("id")
            contest_info = contest_map.get(contest_id, {})

            contest_entries = []
            if contest_id:
                contest_entries.append({
                    "contest_id": contest_id,
                    "contest_name": contest_info.get("title"),
                    "start_epoch_second": contest_info.get(
                        "start_epoch_second"
                    ),
                    "problem_index": problem.get("index"),
                })

            notes_path = problem_dir / "NOTES.md"

            baseline_hash = (
                metadata.get("notes_template_hash") or template_hash
            )

            current_hash = (
                hashlib.sha256(notes_path.read_bytes()).hexdigest()
                if notes_path.is_file()
                else None
            )

            is_noted = (
                current_hash is not None
                and baseline_hash is not None
                and current_hash != baseline_hash
            )

            tags, tag_error = parse_front_matter_tags(notes_path)
            if tag_error:
                warnings.append(f"{problem_dir}: {tag_error}")
            unknown = [tag for tag in tags if tag not in tag_definitions]
            if unknown:
                warnings.append(f"{problem_dir}: unknown tag IDs: {', '.join(unknown)}")

            main_path = problem_dir / "main.cpp"
            main_mtime = main_path.stat().st_mtime if main_path.is_file() else None
            note_body = ""
            if notes_path.is_file():
                raw = notes_path.read_text(encoding="utf-8")
                raw_lines = raw.splitlines()
                if raw_lines and raw_lines[0].strip() == "---":
                    try:
                        end = next(i for i in range(1, len(raw_lines)) if raw_lines[i].strip() == "---")
                        note_body = "\n".join(raw_lines[end + 1:]).strip()
                    except StopIteration:
                        note_body = raw
                else:
                    note_body = raw

            records.append({
                "key": problem_id or f"local:{problem_dir.relative_to(root).as_posix()}",
                "id": problem_id,
                "title": problem.get("name", problem.get("title")),
                "contest_id": contest.get("id"),
                "contest_series": contest.get("series"),
                "contest_name": contest.get("name"),
                "problem_index": problem.get("index"),
                "url": problem.get("url"),
                "difficulty": metadata.get("difficulty", {}).get("value"),
                "tags": tags,
                "auto_tags": (
                    ["noted"] if is_noted else []
                ),
                "notes": note_body,
                "local": True,
                "matched": None,
                "path": problem_dir.relative_to(root).as_posix(),
                "main_mtime": main_mtime,
                "provisional": bool(metadata.get("provisional", False)),
                "contests": contest_entries,
                "submission_count": 0,
                "has_ac": False,
                "ac_at": None,
                "last_submission_at": None,
                "last_verdict": None,
            })
        except Exception as e:
            warnings.append(f"{metadata_path}: {e}")
    return records, warnings


def load_submission_summary(history):
    result = {}
    for problem_id, rows in history.items():
        if not isinstance(rows, dict):
            continue
        submissions = list(rows.values())
        if not submissions:
            continue
        submissions.sort(key=lambda row: row.get("submitted_at", ""))
        accepted = [row for row in submissions if row.get("verdict") == "AC"]
        result[problem_id] = {
            "submission_count": len(submissions),
            "has_ac": bool(accepted),
            "ac_at": accepted[0].get("submitted_at") if accepted else None,
            "last_submission_at": submissions[-1].get("submitted_at"),
            "last_verdict": submissions[-1].get("verdict"),
        }
    return result


def build_database(root, mode="all"):
    if mode not in ("all", "local"):
        raise ValueError("mode must be 'all' or 'local'")
    cache = root / ".cache/atcoder"

    contests = read_json(cache / "contests.json", [])
    contest_map = {
        row["id"]: row
        for row in contests
        if isinstance(row, dict)
        and isinstance(row.get("id"), str)
    }

    tags_data = read_json(root / "config/tags.json", {"tags": {}})
    tag_definitions, tag_errors = flatten_tags(tags_data.get("tags", {}))
    local_records, warnings = load_local(
        root, tag_definitions, contest_map
    )
    warnings.extend(tag_errors)

    history_data = read_json(cache / "submissions.json", {})
    history = history_data.get("records", {}) if isinstance(history_data, dict) else {}
    submission_summary = load_submission_summary(history)

    settings = read_json(root / "config/settings.json", {})
    configured_user = settings.get("atcoder", {}).get("username")
    full_sync_at = (
        history_data.get("full_sync_at")
        if isinstance(history_data, dict)
        else None
    )

    history_complete = (
        isinstance(configured_user, str)
        and history_data.get("username") == configured_user
        and isinstance(full_sync_at, str)
        and bool(full_sync_at.strip())
    )

    for record in local_records:
        summary = submission_summary.get(record.get("id"), {})
        record.update({
            "submission_count": summary.get("submission_count", 0),
            "has_ac": summary.get("has_ac", False),
            "ac_at": summary.get("ac_at"),
            "last_submission_at": summary.get("last_submission_at"),
            "last_verdict": summary.get("last_verdict"),
        })
        record["auto_tags"] = build_auto_tags(
            record.get("id"),
            "noted" in record.get("auto_tags", []),
            summary,
            history_complete,
        )

    if mode == "local":
        return {
            "mode": mode,
            "records": local_records,
            "tag_definitions": tag_definitions,
            "warnings": warnings,
            "history_complete": history_complete,
        }

    problems = read_json(cache / "problems.json")
    contest_problems = read_json(cache / "contest-problem.json")
    models = read_json(cache / "difficulty.json", {})
    if not isinstance(problems, list) or not isinstance(contest_problems, list):
        raise RuntimeError("All-problem cache is missing or invalid. Run: python3 scripts/refresh.py")

    contest_map = {row["id"]: row for row in contests
                   if isinstance(row, dict) and isinstance(row.get("id"), str)}
    associations = {}
    for row in contest_problems:
        if isinstance(row, dict) and isinstance(row.get("problem_id"), str):
            associations.setdefault(row["problem_id"], []).append({
                "contest_id": row.get("contest_id"),
                "problem_index": row.get("problem_index"),
            })

    local_by_id = {row["id"]: row for row in local_records if row.get("id")}
    records, seen = [], set()
    for problem in problems:
        if not isinstance(problem, dict):
            continue
        pid = problem.get("id")
        if not isinstance(pid, str) or pid in seen:
            continue
        seen.add(pid)
        linked_contests = []
        for association in associations.get(pid, []):
            cid = association["contest_id"]
            contest = contest_map.get(cid, {})
            linked_contests.append({
                "contest_id": cid,
                "contest_name": contest.get("title"),
                "start_epoch_second": contest.get("start_epoch_second"),
                "problem_index": association["problem_index"],
            })
        linked_contests.sort(key=lambda row: (
            row.get("start_epoch_second") is None,
            row.get("start_epoch_second") or 0,
            row.get("contest_id") or "",
        ))
        local = local_by_id.get(pid)
        summary = submission_summary.get(pid, {})
        model = models.get(pid, {})
        record = {
            "key": pid, "id": pid, "title": problem.get("name", problem.get("title")),
            "contest_id": problem.get("contest_id"),
            "contest_series": None, "contest_name": None, "problem_index": None,
            "url": None,
            "difficulty": model.get("difficulty") if isinstance(model, dict) else None,
            "tags": local.get("tags", []) if local else [],
            "auto_tags": build_auto_tags(
                pid,
                bool(local and "noted" in local.get("auto_tags", [])),
                summary,
                history_complete,
            ),
            "notes": local.get("notes", "") if local else "",
            "local": local is not None,
            "matched": local is not None,
            "path": local.get("path") if local else None,
            "main_mtime": local.get("main_mtime") if local else None,
            "provisional": False, "contests": linked_contests,
            "submission_count": summary.get("submission_count", 0),
            "has_ac": summary.get("has_ac", False),
            "ac_at": summary.get("ac_at"),
            "last_submission_at": summary.get("last_submission_at"),
            "last_verdict": summary.get("last_verdict"),
        }
        if local:
            for key in ("contest_id", "contest_series", "contest_name", "problem_index", "url", "provisional"):
                if local.get(key) is not None:
                    record[key] = local[key]
        elif linked_contests:
            primary = linked_contests[-1]
            record["contest_id"] = primary["contest_id"]
            record["contest_name"] = primary["contest_name"]
            record["problem_index"] = primary["problem_index"]
            record["url"] = f"https://atcoder.jp/contests/{primary['contest_id']}/tasks/{pid}"
        if record["contest_id"]:
            match = re.match(r"^(abc|arc|agc)(\d+)$", record["contest_id"])
            if match:
                record["contest_series"] = match.group(1)
        records.append(record)

    global_ids = {row["id"] for row in records}
    for local in local_records:
        if not local.get("id") or local["id"] not in global_ids:
            local["matched"] = False
            records.append(local)
    return {
        "mode": mode,
        "records": records,
        "tag_definitions": tag_definitions,
        "warnings": warnings,
        "history_complete": history_complete,
    }

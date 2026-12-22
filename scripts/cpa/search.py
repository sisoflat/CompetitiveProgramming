import re
from functools import cmp_to_key

from .query import parse_expression, evaluate_expression


def expand_tags(selected, definitions):
    """指定タグ自身と全子孫のIDを取得する。"""
    groups = []

    for tag_id in selected:
        definition = definitions.get(tag_id)

        if definition is None:
            groups.append({tag_id})
            continue

        path = tuple(definition["path"])
        group = {
            child_id
            for child_id, child in definitions.items()
            if tuple(child["path"])[:len(path)] == path
        }
        groups.append(group or {tag_id})

    return groups


def contest_entries(record):
    entries = list(record.get("contests") or [])
    contest_id = record.get("contest_id")

    if contest_id and not any(
        x.get("contest_id") == contest_id for x in entries
    ):
        entries.append({
            "contest_id": contest_id,
            "problem_index": record.get("problem_index"),
        })

    return entries


def parse_contest_id(contest_id):
    if not isinstance(contest_id, str):
        return None

    match = re.fullmatch(
        r"(abc|arc|agc)(\d+)",
        contest_id.lower()
    )

    if not match:
        return None

    return match.group(1), int(match.group(2))


def matches_keyword(record, query, definitions):
    if not query:
        return True

    tag_names = [
        definitions[tag]["name"]
        for tag in record.get("tags", [])
        if tag in definitions
    ]

    values = [
        record.get("id"),
        record.get("title"),
        record.get("contest_id"),
        record.get("contest_name"),
        record.get("problem_index"),
        record.get("path"),
        record.get("notes"),
        *record.get("tags", []),
        *tag_names,
    ]

    searchable = " ".join(
        str(value)
        for value in values
        if value is not None
    ).casefold()

    return all(
        word.casefold() in searchable
        for word in query.split()
    )


def matches_tags(record, selected, definitions, mode="and"):
    if not selected:
        return True

    groups = expand_tags(selected, definitions)
    record_tags = set(record.get("tags", []))

    if mode == "or":
        return any(group & record_tags for group in groups)

    if mode == "and":
        return all(group & record_tags for group in groups)

    raise ValueError(f"Invalid tag mode: {mode}")


def matches_tag_expression(record, expression, definitions):
    """通常タグ・自動タグを共通の検索式で評価する。"""
    tree = parse_expression(expression)

    record_tags = set(record.get("tags", []))
    auto_tags = set(record.get("auto_tags", []))

    def predicate(tag_id):
        if tag_id in auto_tags:
            return True

        groups = expand_tags([tag_id], definitions)
        return any(group & record_tags for group in groups)

    return evaluate_expression(tree, predicate)


def matches_contest_expression(record, expression):
    """コンテストID・系列を検索式で評価する。"""
    tree = parse_expression(expression)

    entries = contest_entries(record)

    def predicate(query):
        query = query.casefold()

        for entry in entries:
            contest_id = entry.get("contest_id")

            if not isinstance(contest_id, str):
                continue

            contest_id = contest_id.casefold()

            if contest_id == query:
                return True

            parsed = parse_contest_id(contest_id)

            if parsed and parsed[0] == query:
                return True

        return False

    return evaluate_expression(tree, predicate)


def matches_contest(record, series=None,
                    number_from=None, number_to=None):
    if isinstance(series, str):
        series = {series.lower()}
    elif series:
        series = {str(x).lower() for x in series}

    if not series and number_from is None and number_to is None:
        return True

    for entry in contest_entries(record):
        parsed = parse_contest_id(entry.get("contest_id"))

        if parsed is None:
            continue

        current_series, number = parsed

        if series and current_series not in series:
            continue

        if number_from is not None and number < number_from:
            continue

        if number_to is not None and number > number_to:
            continue

        return True

    return False


def matches_submission(record, statuses):
    if not statuses:
        return True

    count = record.get("submission_count", 0)
    has_ac = record.get("has_ac", False)
    last_verdict = (record.get("last_verdict") or "").upper()

    for status in statuses:
        status = status.upper()

        if status == "AC" and has_ac:
            return True

        if status == "UNACCEPTED" and count > 0 and not has_ac:
            return True

        if status == "UNSUBMITTED" and count == 0:
            return True

        if status == last_verdict and count > 0:
            return True

    return False


def get_problem_state(record):
    if record.get("provisional"):
        return "provisional"

    if record.get("local") and record.get("matched") is False:
        return "unmatched"

    if record.get("local"):
        return "local"

    return "remote"


def matches_record(record, filters, definitions):
    if not matches_keyword(
        record, filters.get("query", ""), definitions
    ):
        return False

    if not matches_tags(
        record,
        filters.get("tags", []),
        definitions,
        filters.get("tag_mode", "and"),
    ):
        return False

    for expression in filters.get("tag_expressions", []):
        if not matches_tag_expression(
            record, expression, definitions
        ):
            return False

    for expression in filters.get("contest_expressions", []):
        if not matches_contest_expression(record, expression):
            return False

    difficulty = record.get("difficulty")
    minimum = filters.get("difficulty_min")
    maximum = filters.get("difficulty_max")

    if minimum is not None or maximum is not None:
        if difficulty is None:
            return False
        if minimum is not None and difficulty < minimum:
            return False
        if maximum is not None and difficulty > maximum:
            return False

    if not matches_contest(
        record,
        filters.get("series"),
        filters.get("contest_from"),
        filters.get("contest_to"),
    ):
        return False

    if not matches_submission(
        record, filters.get("submission", [])
    ):
        return False

    states = filters.get("states", [])
    if states and get_problem_state(record) not in states:
        return False

    if filters.get("local_only") and not record.get("local"):
        return False

    return True


def contest_timestamp(record):
    entries = contest_entries(record)
    contest_id = record.get("contest_id")

    for entry in reversed(entries):
        if entry.get("contest_id") == contest_id:
            return entry.get("start_epoch_second")

    for entry in reversed(entries):
        value = entry.get("start_epoch_second")
        if value is not None:
            return value

    return None


def sort_value(record, key):
    if key == "contest_date":
        return contest_timestamp(record)
    if key == "difficulty":
        return record.get("difficulty")
    if key == "last_submission":
        return record.get("last_submission_at")
    if key == "ac_date":
        return record.get("ac_at")
    if key == "title":
        return (record.get("title") or "").casefold()
    if key == "id":
        return (record.get("id") or record.get("key") or "").casefold()
    if key == "main_mtime":
        return record.get("main_mtime")

    raise ValueError(f"Unknown sort key: {key}")


def compare_records(a, b, key, descending):
    va = sort_value(a, key)
    vb = sort_value(b, key)

    # 欠損値は昇順・降順に関係なく常に最後
    if va is None and vb is not None:
        return 1
    if va is not None and vb is None:
        return -1

    if va is not None and vb is not None:
        result = (va > vb) - (va < vb)

        if descending:
            result = -result

        if result:
            return result

    aid = str(a.get("id") or a.get("key") or "")
    bid = str(b.get("id") or b.get("key") or "")

    return (aid > bid) - (aid < bid)


def search_records(database, filters=None):
    """データベースから条件に一致する問題を検索する。"""
    if filters is None:
        filters = {}

    definitions = database["tag_definitions"]

    result = [
        record
        for record in database["records"]
        if matches_record(record, filters, definitions)
    ]

    sort_key = filters.get("sort", "contest_date")
    descending = filters.get("descending", True)

    result.sort(
        key=cmp_to_key(
            lambda a, b: compare_records(
                a, b, sort_key, descending
            )
        )
    )

    return result

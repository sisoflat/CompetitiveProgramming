import json
import re
from pathlib import Path

from cpa.database import flatten_tags, parse_front_matter_tags


TAG_ID_PATTERN = re.compile(r"^[a-z0-9]+(?:-[a-z0-9]+)*$")


def update_workspace(root: Path) -> int:
    """Validate tag definitions and NOTES, then regenerate VS Code snippets."""

    tag_file = root / "config/tags.json"
    snippet_file = root / ".vscode/tags.code-snippets"

    errors = []

    # --------------------------------------------------------
    # Load tag definitions
    # --------------------------------------------------------

    try:
        with tag_file.open(encoding="utf-8") as f:
            tag_data = json.load(f)
    except (OSError, ValueError) as error:
        print(f"[ERROR] Cannot read tags.json: {error}")
        return 1

    if not isinstance(tag_data, dict):
        print("[ERROR] tags.json must contain an object.")
        return 1

    if not isinstance(tag_data.get("tags"), dict):
        print("[ERROR] tags must be an object.")
        return 1

    definitions, definition_errors = flatten_tags(
        tag_data["tags"]
    )

    errors.extend(
        f"Tag definition: {error}"
        for error in definition_errors
    )

    for tag_id in definitions:
        if not TAG_ID_PATTERN.fullmatch(tag_id):
            errors.append(
                f"Invalid tag ID: {tag_id!r} "
                "(use lowercase letters, numbers and hyphens)"
            )

    print(f"[TAGS] {len(definitions)} definitions")

    # --------------------------------------------------------
    # Validate NOTES.md
    # --------------------------------------------------------

    notes_files = sorted(
        (root / "problems/atcoder").rglob("NOTES.md")
    )

    checked = 0
    used_tags = set()

    for notes_file in notes_files:
        checked += 1

        tags, parse_error = parse_front_matter_tags(notes_file)

        relative = notes_file.relative_to(root).as_posix()

        if parse_error:
            errors.append(f"{relative}: {parse_error}")
            continue

        seen = set()

        for tag_id in tags:
            if tag_id in seen:
                errors.append(
                    f"{relative}: duplicate tag ID: {tag_id}"
                )
                continue

            seen.add(tag_id)

            if tag_id not in definitions:
                errors.append(
                    f"{relative}: unknown tag ID: {tag_id}"
                )
                continue

            used_tags.add(tag_id)

    print(f"[NOTES] {checked} files checked")
    print(f"[USED TAGS] {len(used_tags)}")

    # --------------------------------------------------------
    # Abort on validation errors
    # --------------------------------------------------------

    if errors:
        print()
        print(f"[FAILED] {len(errors)} error(s) found.")

        for error in errors:
            print(f"  - {error}")

        print()
        print("[INFO] Snippets were not updated.")
        return 1

    # --------------------------------------------------------
    # Generate VS Code workspace snippets
    # --------------------------------------------------------

    snippets = {}

    for tag_id, definition in definitions.items():
        path = definition["path"]

        names = [
            definitions[parent]["name"]
            for parent in path
        ]

        hierarchy = " / ".join(names)

        snippets[f"CPA Tag: {tag_id}"] = {
            "scope": "yaml",
            "prefix": tag_id,
            "body": [tag_id],
            "description": f"Tag: {hierarchy} ({tag_id})",
        }

    snippet_file.parent.mkdir(
        parents=True,
        exist_ok=True,
    )

    temporary_file = snippet_file.with_suffix(
        ".code-snippets.tmp"
    )

    temporary_file.write_text(
        json.dumps(
            snippets,
            ensure_ascii=False,
            indent=4,
        ) + "\n",
        encoding="utf-8",
    )

    temporary_file.replace(snippet_file)

    print()
    print(f"[GENERATED] {snippet_file.relative_to(root)}")
    print(f"[SNIPPETS] {len(snippets)}")
    print("[SUCCESS] Workspace update completed.")

    return 0

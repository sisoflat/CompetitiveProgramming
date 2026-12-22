import json
import os
import tempfile
import subprocess
import hashlib
from pathlib import Path


def create(path, data):
    try:
        with path.open("xb") as file:
            file.write(data)
    except FileExistsError:
        pass


def save(path, obj):
    data = (json.dumps(obj, ensure_ascii=False, indent=4) + "\n").encode()
    if path.exists() and path.read_bytes() == data:
        return
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as file:
        tmp = Path(file.name)
        file.write(data)
    try:
        os.replace(tmp, path)
    finally:
        tmp.unlink(missing_ok=True)


def prepare(root, directory, contest, series, name, index, title, url, difficulty=None):
    # Random-test files are intentionally opt-in and are created only by `rte init`.
    for sub in ("metadata", "test/sample", "test/custom"):
        (directory / sub).mkdir(parents=True, exist_ok=True)
    notes_template = (root / "templates/NOTES.md").read_bytes()

    for dst, src in (("main.cpp", "main.cpp"), ("NOTES.md", "NOTES.md")):
        if not (directory / dst).exists():
            data = notes_template if dst == "NOTES.md" else (
                root / "templates" / src
            ).read_bytes()
            create(directory / dst, data)

    create(directory / "metadata/submissions.jsonl", b"")
    path = directory / "metadata/metadata.json"
    obj = json.loads(path.read_text()) if path.exists() else {}

    obj.setdefault(
        "notes_template_hash",
        hashlib.sha256(notes_template).hexdigest(),
    )

    obj.setdefault("version", 1)
    obj.setdefault("source", "atcoder")
    obj.setdefault("id", None)
    obj.setdefault("provisional", True)
    contest_obj = obj.setdefault("contest", {})
    contest_obj.update(id=contest, series=series)
    if name is not None:
        contest_obj["name"] = name
    else:
        contest_obj.setdefault("name", None)
    problem_obj = obj.setdefault("problem", {})
    problem_obj["index"] = index
    problem_obj.setdefault("title", None)
    problem_obj.setdefault("url", None)
    difficulty_obj = obj.setdefault("difficulty", {"value": None, "source": "atcoder-problems"})
    tags = obj.setdefault("tags", {})
    for key in ("official", "external"):
        tags.setdefault(key, [])
    if url:
        obj["id"] = url.rsplit("/", 1)[-1]
        obj["provisional"] = False
        problem_obj.update(title=title, url=url)
        if difficulty is not None:
            difficulty_obj.update(value=difficulty, source="atcoder-problems")
    save(path, obj)


def samples(directory, url):
    folder = directory / "test/sample"
    marker = directory / "metadata/sample-state.json"
    if marker.exists():
        try:
            state = json.loads(marker.read_text())
            files = state["files"]
            if state["url"] == url and files and all(
                isinstance(name, str) and Path(name).name == name and (folder / name).is_file()
                for name in files
            ):
                print("[SAMPLES SKIPPED] Already downloaded", flush=True)
                return
        except (ValueError, KeyError, TypeError):
            pass
    with tempfile.TemporaryDirectory() as tmp:
        subprocess.run(
            ["oj", "download", "--directory", tmp, "--format", "%i.%e", url],
            check=True,
            timeout=120
        )
        files = sorted(
            path for path in Path(tmp).iterdir()
            if path.is_file() and path.suffix in (".in", ".out") and path.stem.isdecimal()
        )
        names = {path.name for path in files}
        if not names or any(
            path.stem + (".out" if path.suffix == ".in" else ".in") not in names
            for path in files
        ):
            raise RuntimeError("No complete sample set downloaded")
        for path in files:
            create(folder / path.name, path.read_bytes())
        save(marker, {"url": url, "files": sorted(names)})

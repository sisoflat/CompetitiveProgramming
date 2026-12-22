#!/usr/bin/env python3
import os
import re
import sys
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE = ROOT / "problems"
COMMANDS = {
    "build": "build.sh",
    "run": "run.sh",
    "debug": "debug.sh",
    "te": "test.sh",
    "rte": "random-test.sh",
    "download-samples": "download-samples.sh",
}

def locate(path):
    path = path.resolve()
    if not path.is_relative_to(BASE):
        raise ValueError("Outside problems directory")
    for directory in (path, *path.parents):
        if directory == BASE:
            break
        if (directory / "metadata/metadata.json").is_file():
            return directory
    raise ValueError("Problem directory not found")

def explicit_problem(args):
    if len(args) < 2:
        raise ValueError("Usage: rte init <contest> <problem> (or run inside a problem directory)")
    contest, label = args[:2]
    contest, label = contest.lower(), label.lower()
    if not all(re.fullmatch(r"[a-z0-9][a-z0-9_-]*", value) for value in (contest, label)):
        raise ValueError("Invalid contest or problem")
    match = re.fullmatch(r"(abc|arc|agc)(\d+)", contest)
    if match:
        path = BASE / "atcoder" / match[1] / match[2].zfill(3) / label
    else:
        path = BASE / "atcoder" / contest / label
    problem = locate(path)
    if problem != path:
        raise ValueError("Problem not found")
    return problem, args[2:]

def main():
    if not sys.argv[1:]:
        raise ValueError("Usage: target.py <command> [arguments]")

    cmd, *args = sys.argv[1:]
    if cmd not in COMMANDS:
        raise ValueError("Unknown command")

    initializing_rte = cmd == "rte" and bool(args) and args[0] == "init"
    if initializing_rte:
        args = args[1:]
        script = "random-test-init.sh"
    else:
        script = COMMANDS[cmd]

    if args and args[0] == "--file":
        if len(args) < 2:
            raise ValueError("--file requires a file path")
        source_file = Path(args[1]).resolve()
        problem = locate(source_file)
        source = source_file if source_file.suffix == ".cpp" and source_file.parent == problem else problem / "main.cpp"
        args = args[2:]
        if cmd in ("te", "rte", "build", "run", "debug") and not initializing_rte:
            args.append(str(source))
    elif initializing_rte and args:
        problem, args = explicit_problem(args)
    elif Path.cwd().resolve().is_relative_to(BASE):
        problem = locate(Path.cwd())
    else:
        problem, args = explicit_problem(args)

    if initializing_rte and args:
        raise ValueError("Usage: rte init <contest> <problem>")

    if cmd == "download-samples" and not args:
        url = json.loads((problem / "metadata/metadata.json").read_text())["problem"]["url"]
        if not url:
            raise ValueError("Problem URL unavailable")
        args = [url]

    if cmd == "te" and args and args[0].endswith(".cpp"):
        args.insert(0, "sample")

    os.chdir(problem)
    executable = str(ROOT / "scripts" / script)
    os.execv(executable, [executable, *args])

if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError, IndexError, KeyError) as error:
        sys.exit(f"Error: {error}")

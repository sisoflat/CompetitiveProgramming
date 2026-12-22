#!/usr/bin/env python3
import argparse
import json
import subprocess
import sys
import tempfile
import time
from pathlib import Path
from datetime import datetime

ROOT = Path(__file__).resolve().parent.parent

def main():
    parser = argparse.ArgumentParser(
        description="Run randomized differential tests. Initialize separately with `rte init`."
    )
    parser.add_argument("args", nargs="*")
    args = parser.parse_args().args
    problem = Path.cwd().resolve()
    if not problem.is_relative_to(ROOT / "problems") or not (problem / "metadata/metadata.json").is_file():
        raise ValueError("Run from a problem directory")

    folder = problem / "random-test"
    if not folder.is_dir():
        raise ValueError("random-test/ does not exist. Initialize it first with: rte init")

    config_path = folder / "config.json"
    if not config_path.is_file():
        raise ValueError("random-test/config.json is missing. Run `rte init` only if you want to create missing files.")

    config = json.loads(config_path.read_text())
    count = int(args.pop(0)) if args and args[0].isdecimal() else config.get("count", 100)
    source = (problem / (args.pop(0) if args else "main.cpp")).resolve()
    timeout = config.get("timeout", 5)
    if args or type(count) is not int or count <= 0 or type(timeout) not in (int, float) or not 0 < timeout < float("inf"):
        raise ValueError("Usage: rte [count] [source.cpp]; count and timeout must be positive")

    generator = folder / "generator.py"
    brute = folder / "brute.cpp"
    if not generator.is_file():
        raise ValueError("random-test/generator.py not found")
    if not brute.is_file():
        raise ValueError("random-test/brute.cpp not found")

    def build(src):
        if not src.is_relative_to(problem) or src.suffix != ".cpp" or not src.is_file():
            raise ValueError(f"Invalid source: {src}")
        exe = problem / ".build" / src.relative_to(problem).with_suffix("")
        if not exe.is_file() or src.stat().st_mtime_ns > exe.stat().st_mtime_ns:
            subprocess.run([str(ROOT / "scripts/build.sh"), str(src)], check=True)
        else:
            print(f"[BUILD SKIPPED] {src.name}", flush=True)
        return exe

    target, reference = build(source), build(brute)

    def run(command, data=None):
        try:
            p = subprocess.run(command, input=data if data is not None else b"", capture_output=True, timeout=timeout)
            return ("OK" if p.returncode == 0 else f"RE ({p.returncode})", p.stdout, p.stderr)
        except subprocess.TimeoutExpired as error:
            return ("TLE", error.stdout or b"", error.stderr or b"")

    start = time.monotonic()
    for i in range(1, count + 1):
        g, data, ge = run([sys.executable, str(generator)])
        b, expected, be = ("NOT RUN", b"", b"")
        a, actual, ae = ("NOT RUN", b"", b"")
        if g == "OK":
            b, expected, be = run([str(reference)], data)
            if b == "OK":
                a, actual, ae = run([str(target)], data)
        reason = next((f"{name}: {status}" for name, status in [("generator", g), ("brute", b), ("target", a)] if status != "OK"), None)
        if reason is None and expected.split() != actual.split():
            reason = "WA"
        if reason:
            parent = folder / "failures"
            parent.mkdir(exist_ok=True)
            dest = Path(tempfile.mkdtemp(prefix=datetime.now().strftime("%Y%m%d-%H%M%S-"), dir=parent))
            for name, content in [("input.txt", data), ("expected.txt", expected), ("actual.txt", actual),
                                  ("generator.stderr", ge), ("brute.stderr", be), ("actual.stderr", ae)]:
                (dest / name).write_bytes(content)
            (dest / "result.json").write_text(json.dumps(
                dict(case=i, reason=reason, generator=g, brute=b, target=a, source=str(source.relative_to(problem))),
                indent=4
            ) + "\n")
            print(f"\n[FAIL] {i}/{count}: {reason}\nSaved: {dest}", flush=True)
            return 1
        print(f"\\r[OK] {i}/{count}", end="", flush=True)

    print(f"\n[PASS] {count} cases ({time.monotonic() - start:.3f}s)")
    return 0

if __name__ == "__main__":
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        print("\n[INTERRUPTED]", file=sys.stderr)
        sys.exit(130)
    except (OSError, ValueError, subprocess.CalledProcessError, json.JSONDecodeError) as error:
        print(f"Error: {error}", file=sys.stderr)
        sys.exit(1)

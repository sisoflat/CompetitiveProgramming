import re
import subprocess
import json
from urllib.request import urlopen


def acc(command, contest):
    p = subprocess.run(['acc', command, contest], capture_output=True, text=True, timeout=60)
    out = p.stdout.strip()
    if p.returncode == 0 and re.fullmatch(r'contest "'+re.escape(contest)+r'" not found\.', (out or p.stderr.strip())):
        return None
    if p.returncode or not out or p.stderr.strip():
        raise RuntimeError(f'acc {command} {contest}: {p.stderr or out}')
    rows = []
    for line in out.splitlines():
        m = re.fullmatch(r'(\S+)\s+(.+?)\s+(https://atcoder\.jp/\S+)', line.strip())
        if not m:
            raise RuntimeError(f'Unexpected acc output: {line}')
        rows.append(m.groups())
    return rows


def fetch(url):
    with urlopen(url, timeout=30) as r:
        return json.load(r)

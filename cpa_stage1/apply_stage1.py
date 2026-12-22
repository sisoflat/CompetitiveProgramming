#!/usr/bin/env python3
from pathlib import Path
from datetime import datetime
import shutil
import sys

root = Path.cwd()
if not (root / "scripts/refresh.py").is_file() or not (root / "scripts/lib/cache.py").is_file():
    sys.exit("Run this script from the CompetitiveProgramming repository root.")
source = Path(__file__).resolve().parent
targets = [
    "scripts/lib/cache.py", "scripts/refresh.py", "scripts/cpa/__init__.py",
    "scripts/cpa/database.py", "scripts/cpa_cli.py",
]
backup_root = root / f".backup/cpa-stage1-{datetime.now().strftime('%Y%m%d-%H%M%S')}"
for rel in targets:
    src, dst = source / rel, root / rel
    if not src.is_file():
        sys.exit(f"Package is incomplete: {src}")
    if dst.exists():
        backup = backup_root / rel
        backup.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(dst, backup)
    dst.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(src, dst)
    print(f"[INSTALLED] {rel}")
print(f"[BACKUP] {backup_root}")
print("Installation complete.")

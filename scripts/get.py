#!/usr/bin/env python3
import argparse
import re
import sys
import time
import json
from pathlib import Path
from lib.atcoder import acc, fetch
from lib.problem import prepare, samples
from lib.sync import merge
from lib.cache import lock, contests as cached_contests, models as cached_models, history as cached_history


def previous(root, series, number, contests):
    candidates = []
    for c in contests:
        m = re.fullmatch(series + r'(\d+)', c['id'])
        if m and int(m[1]) < number and c['start_epoch_second'] + c['duration_second'] <= time.time():
            candidates.append((int(m[1]), c['id']))
    if candidates:
        for _, cid in sorted(candidates, reverse=True):
            rows = acc('tasks', cid)
            if rows:
                print(f'[INFO] Reference contest: {cid}', flush=True)
                return [(i, None, None) for i, _, _ in rows]
    base = root/'problems/atcoder'/series
    for folder in sorted((p for p in base.glob('*') if p.is_dir() and p.name.isdecimal() and int(p.name)<number), key=lambda p:int(p.name), reverse=True):
        rows = []
        for path in sorted(folder.glob('*/metadata/metadata.json')):
            obj = json.loads(path.read_text())
            if obj.get('provisional') is False and obj.get('id'):
                rows.append((obj['problem']['index'], None, None))
        if rows:
            return rows
    raise RuntimeError('No previous published contest structure found')


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('contest')
    parser.add_argument('problem', nargs='?')
    parser.add_argument('--force', action='store_true')
    args = parser.parse_args()
    root = Path(__file__).resolve().parent.parent
    contest = args.contest.lower()
    if not re.fullmatch(r'[a-z0-9][a-z0-9_-]*', contest):
        parser.error('Invalid contest ID')
    m = re.fullmatch(r'(abc|arc|agc)(\d+)',contest)
    series = m[1] if m else contest
    base = root/'problems/atcoder'/series
    if m: base /= m[2].zfill(3)
    info = acc('contest',contest)
    if info and (len(info)!=1 or info[0][0]!=contest):
        raise RuntimeError('Unexpected contest information')
    tasks = acc('tasks',contest) if info else None
    provisional = not tasks
    name = info[0][1] if info else None
    if provisional:
        if not m:
            raise RuntimeError('Provisional generation supports numbered ABC/ARC/AGC only')
        if not info and not args.force:
            raise RuntimeError('Contest not found; use --force to create an unregistered contest')
        contests = cached_contests(root, True)
        if info:
            entry = next((c for c in contests if c['id']==contest), None)
            if entry is not None and entry['start_epoch_second'] <= time.time():
                raise RuntimeError('Contest has already started but tasks are unavailable; no files changed')
            if entry is None:
                print('[WARNING] Contest missing from AtCoder Problems; using acc contest/tasks result for provisional generation', file=sys.stderr)
        if args.problem:
            tasks = [(args.problem.upper(), None, None)]
        else:
            tasks = previous(root, series, int(m[2]), contests)
    for index,title,url in tasks:
        if not re.fullmatch(r'[A-Za-z0-9_-]+',index): raise RuntimeError('Invalid problem label')
        if url and not re.fullmatch(r'https://atcoder\.jp/contests/'+re.escape(contest)+r'/tasks/[A-Za-z0-9_-]+',url): raise RuntimeError('Unexpected task URL')
    if not provisional and base.exists():
        labels = {t[0].lower() for t in tasks}
        for folder in sorted(base.iterdir()):
            if folder.is_dir() and folder.name not in labels:
                print(f'[WARNING] Not in official task list; kept: {folder}', file=sys.stderr)
    selected = [t for t in tasks if args.problem is None or t[0].lower()==args.problem.lower()]
    if not selected: raise RuntimeError('Problem not found')
    models, history = {}, None
    if not provisional:
        try:
            models = cached_models(root)
        except Exception as e:
            print(f'[WARNING] Difficulty sync failed: {e}', file=sys.stderr)
        try:
            username = json.loads((root/'config/settings.json').read_text())['atcoder']['username']
            history = cached_history(root, True)
        except Exception as e:
            print(f'[WARNING] Submission sync failed: {e}', file=sys.stderr)
    for index,title,url in selected:
        directory = base/index.lower()
        pid = url.rsplit('/',1)[-1] if url else None
        model = models.get(pid, {})
        difficulty = model.get('difficulty') if isinstance(model, dict) else None
        prepare(root,directory,contest,series,name,index,title,url,difficulty)
        if pid and history is not None:
            try:
                merge(directory/'metadata/submissions.jsonl', history.get(pid, {}))
                print(f'[SYNC] {pid}: {len(history.get(pid, {}))} submissions', flush=True)
            except Exception as e:
                print(f'[WARNING] Submission merge failed: {e}', file=sys.stderr)
        print(f'[{"PROVISIONAL" if provisional else "READY"}] {directory}',flush=True)
        if url: samples(directory,url)

if __name__=='__main__':
    try:
        with lock(Path(__file__).resolve().parent.parent): main()
    except Exception as e:
        print(f'Error: {e}',file=sys.stderr)
        sys.exit(1)

import json
import os
import tempfile
import time
from datetime import datetime, timezone, timedelta
from urllib.parse import urlencode
from .atcoder import fetch

BASE = 'https://kenkoooo.com/atcoder/'

def difficulties():
    data = fetch(BASE+'resources/problem-models.json')
    if not isinstance(data, dict): raise ValueError('Invalid difficulty response')
    return data

def submissions(username, cursor=0):
    grouped = {}
    while True:
        rows = fetch(BASE+'atcoder-api/v3/user/submissions?'+urlencode({'user':username,'from_second':cursor}))
        if not isinstance(rows,list): raise ValueError('Invalid submissions response')
        if not rows: break
        for row in rows:
            if row['epoch_second'] < cursor: raise ValueError('Invalid submission timestamp')
            record = {'id':str(row['id']), 'submitted_at':datetime.fromtimestamp(row['epoch_second'],timezone(timedelta(hours=9))).isoformat(), 'verdict':row['result'], 'language':row['language'], 'time_ms':row.get('execution_time'), 'memory_bytes':None}
            grouped.setdefault(row['problem_id'],{})[record['id']] = record
        if len(rows)<500: break
        nxt = max(r['epoch_second'] for r in rows)
        if nxt <= cursor: raise ValueError('Submission pagination stalled')
        cursor = nxt
        time.sleep(1.1)
    return grouped

def merge(path, records):
    old = {}
    for line in path.read_text().splitlines():
        if line.strip():
            row=json.loads(line); old[str(row['id'])]=row
    for key, row in records.items():
        prior=old.get(key,{})
        old[key]={**prior, **{k:v for k,v in row.items() if v is not None or k not in prior}}
    data=''.join(json.dumps(r,ensure_ascii=False)+'\n' for r in sorted(old.values(),key=lambda r:(r['submitted_at'],int(r['id']))))
    if path.read_text()==data: return
    with tempfile.NamedTemporaryFile(mode='w',encoding='utf-8',dir=path.parent,delete=False) as f:
        tmp=f.name; f.write(data)
    try: os.replace(tmp,path)
    finally:
        if os.path.exists(tmp): os.unlink(tmp)

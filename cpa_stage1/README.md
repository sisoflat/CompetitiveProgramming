# CPA Stage 1

Adds cached AtCoder Problems datasets and an in-memory local/all-problems database check. No fzf UI is included yet.

## Install

Copy `apply_stage1.py` and the `scripts/` directory into the root of `~/CompetitiveProgramming`, then run from that repository root:

```bash
python3 apply_stage1.py
```

Replaced files are backed up under `.backup/cpa-stage1-TIMESTAMP/`.

## Refresh and validate

```bash
python3 scripts/refresh.py
python3 scripts/cpa_cli.py check --mode all
python3 scripts/cpa_cli.py check --mode local
```

The NOTES parser supports the agreed `tags: []`, inline lists such as `tags: [bfs, dp]`, and YAML dash lists. It is deliberately limited to the tag field, not a general YAML parser.

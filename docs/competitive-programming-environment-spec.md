# CompetitiveProgramming — 環境仕様書

更新：2026-11-29 JST / 現行ソース監査・rte init・CPA整理結果を反映

## 1. 目的と現状

AtCoder C++ の問題取得、解答、実行、デバッグ、テスト、学習記録を Ubuntu Server 上で一元管理する。Windows から SSH / VS Code Remote SSH で利用する。Docker は競プロ環境には使用しない。将来の Neovim、AOJ、Codeforces、Library Checker 対応を妨げないよう、処理とデータをエディタから独立させる。

本書は旧設計仕様書（2026-11-25）を更新したもの。会話中の実機ログ、2026-11-29に提供された監査ファイルと実行ログ、および確認済みのスクリプト構成を参照した。サーバーの現物を独立して直接監査したものではない。確認済み・未確認・今後の課題を区別する。

## 2. 実行環境

| 項目 | 値 |
|---|---|
| ホスト | devbox / Ubuntu Server 26.04.1 LTS |
| ユーザー | sisoflat |
| ワークスペース | `/home/sisoflat/CompetitiveProgramming` |
| 接続 | Windows 11 / WezTerm SSH / VS Code Remote SSH |
| CPU・RAM | Core i5-6400 / OS認識約22 GiB |
| C++ | g++ 15.2.0 / GNU C++23 |
| デバッガ | GDB 17.1 |
| ACL | `third_party/ac-library` |
| Python | システム Python 3（3.14 系） |
| oj | online-judge-tools 12.0.0、pipx 経由 |
| acc | atcoder-cli、nvm 管理 Node.js 26.13.1 / npm 11.20 |
| AtCoder ID | sisoflat03（config/settings.json） |

Windows から `ssh devbox`。リモート側 `code .` は既設の Windows VS Code ブリッジ経由で利用可能。ブリッジの詳細はサーバー管理記録の範囲とする。認証情報・Cookie・秘密鍵は本書に含めない。

## 3. ディレクトリ構成

```text
CompetitiveProgramming/
├── problems/atcoder/
│   ├── abc/086/a/
│   │   ├── main.cpp
│   │   ├── alternative.cpp        # 任意
│   │   ├── NOTES.md
│   │   ├── .build/                # 生成物
│   │   │   ├── main
│   │   │   ├── debug/main
│   │   │   └── random-test/           # rte init で任意生成brute
│   │   ├── metadata/
│   │   │   ├── metadata.json
│   │   │   ├── submissions.jsonl
│   │   │   └── sample-state.json  # 取得成功後
│   │   ├── test/
│   │   │   ├── sample/            # 1.in, 1.out, ...
│   │   │   └── custom/
│   │   └── random-test/
│   │       ├── generator.py
│   │       ├── brute.cpp
│   │       ├── config.json
│   │       └── failures/
│   ├── arc/
│   ├── agc/
│   └── typical90/001/
├── io/{in.txt,out.txt}
├── templates/
│   ├── main.cpp
│   ├── NOTES.md
│   └── random-test/{generator.py,brute.cpp,config.json}
├── scripts/
├── config/
│   ├── settings.json
│   └── tags.json                 # 設計上の共通タグ定義
├── third_party/ac-library/
├── .cache/
│   ├── pch/{release,debug}/bits/stdc++.h.gch
│   └── atcoder/
│       ├── contests.json
│       ├── difficulty.json
│       ├── problems.json
│       ├── contest-problem.json
│       ├── http-cache.json
│       ├── submissions.json
│       ├── sync-state.json
│       └── lock
├── .venv-cpa/
├── docs/
└── .vscode/{tasks.json,launch.json,settings.json,tags.code-snippets}
```

番号付き ABC/ARC/AGC はシリーズ / 数字（最低3桁）/ 小文字問題ラベル。`abc086` というディレクトリは作らない。番号なしはコンテストID / 問題ラベル。公式問題IDはURL末尾から取得するため、ABC086 C の `arc089_a` のような再利用にも対応する。ローカル解答はコンテストごとに独立する。

## 4. スクリプトと対象解決

| スクリプト | 役割 |
|---|---|
| get.py | 問題生成・正式化・サンプル取得・提出同期 |
| refresh.py | 既存問題のメタデータ同期 |
| target.py | CLI引数・ファイルパスから問題ルートを解決 |
| build.sh / run.sh | 通常ビルド / 共通IO実行 |
| build-debug.sh / debug.sh | デバッグビルド / GDB起動 |
| debug-io.sh | GDB実行時の標準入出力リダイレクト |
| build-pch.sh | PCHの手動生成 |
| test.sh | ojによる固定テスト |
| download-samples.sh | URL指定の直接サンプル取得 |
| random-test.sh / random-test.py | ランダム差分テスト |
| random-test-init.sh / random-test-init.py | `rte init` による任意初期化 |
| remove-random-test.py | 全問題のランダムテスト環境の削除（既定はドライラン） |
| cpa_cli.py / cpa/ | CPA DB・検索・タグ検証・スニペット生成 |
| lib/atcoder.py | acc呼び出し・HTTP JSON取得 |
| lib/problem.py | ファイル生成・メタデータ保存・サンプル取得 |
| lib/sync.py | 難易度・提出取得と履歴マージ |
| lib/cache.py | キャッシュ・排他制御 |

`get` と `refresh` は直接 Python を起動する alias。他の6コマンドは target.py 経由。ルートから `te abc086 a` のように指定するか、問題配下で `te` と実行する。target.py は metadata/metadata.json を目印に問題ルートを特定し、子プロセス側だけ chdir して exec する。呼び出し元の cwd は不変。`use` や active-problem 状態ファイルは採用しない。

`--file` は VS Code の `${file}` を受け取る。問題直下の .cpp はそのファイル、それ以外（NOTES、generator、brute、サンプル等）は main.cpp をテストする。従来の build/run/debug VS Code タスクは変更せず、アクティブなソースと fileDirname を直接渡す。

## 5. ビルド・実行・デバッグ

通常：`-std=gnu++23 -O2 -pipe -I <root>/.cache/pch/release -Winvalid-pch -I <root>/third_party/ac-library`。出力は問題内 `.build/<source-relative-path-without-extension>`。

デバッグ：`-std=gnu++23 -O0 -g3 -fno-omit-frame-pointer -fsanitize=address,undefined`、debug PCH と ACL の include path、出力 `.build/debug/<source>`。通常の明示 build は毎回ビルド、run・debug・テストは実行ファイルがないかソースが新しい場合のみビルドする。ヘッダーやフラグの変更は自動検知しないため必要時に再ビルドする。

通常実行・デバッグは共通 `io/in.txt` → `io/out.txt`。GDB は `set exec-wrapper <root>/scripts/debug-io.sh` を利用し、wrapper は `#!/bin/bash` と `exec "$@" < "$ROOT/io/in.txt" > "$ROOT/io/out.txt"`。`#!/usr/bin/env bash` ではブレークポイント挿入失敗が発生したため使用しない。ソースへの freopen 強制挿入は行わない。`ASAN_OPTIONS=detect_leaks=0`、debuginfod 無効、VS Code は pretty printing 有効。

PCH は標準 `bits/stdc++.h` のみ、release/debug 別に元ヘッダーから手動生成。ACL PCH は採用しない。ビルド毎の PCH 生成・チェックは行わない。GCC・標準ライブラリ・関連フラグ変更時は手動再生成。測定例（ACL込みの小規模コード）：通常平均4.156秒→2.598秒。環境依存の参考値。最終形式の debug PCH 利用そのものは独立確認していない。

## 6. 問題生成とサンプル

`get <contest> [problem] [--force]`。acc contest/tasks から正式情報を取得。既存の main.cpp、別解、NOTES、個人タグ、テスト、ランダムテスト設定を保持し、不足ファイルのみ生成する。テンプレートは templates 以下を利用する。random-test/ は生成せず、`rte init` による任意生成とする。

開催前は provisional=true、id/title/url/difficulty は未取得なら null。番号付き ABC/ARC/AGC のみ仮生成可能。全問題の仮生成は直近の終了済み同シリーズの問題ラベルを参照し、取得できない場合はローカル正式問題を参照する。未登録コンテストは --force が必要。既知の開催済みコンテストで問題一覧取得不能の場合は中止。通信失敗を未登録扱いにしない。正式公開後に get を再実行すれば正式情報・不足問題・サンプルを取得する。公式一覧から外れた仮問題も削除しない。

サンプルは oj download を一時ディレクトリで実行し、番号付き in/out のペアを検証後、不足ファイルのみコピーする。sample-state.json は URL と取得済みファイル名一覧を保持する。全ファイル存在かつ URL 一致なら再取得を省略する。内容変更やハッシュは検査しない。直接 download-samples.sh は旧来の別経路であり、このマーカーによる省略・保護と同一とは限らない。

## 7. メタデータ

実際の ABC086 A の例：

```json
{
    "version": 1,
    "source": "atcoder",
    "id": "abc086_a",
    "provisional": false,
    "contest": {"id": "abc086", "series": "abc", "name": "AtCoder Beginner Contest 086"},
    "problem": {"index": "A", "title": "Product", "url": "https://atcoder.jp/contests/abc086/tasks/abc086_a"},
    "difficulty": {"value": -864, "source": "atcoder-problems"},
    "tags": {"official": [], "external": [], "personal": []}
}
```

難易度は AtCoder Problems の生値。負値も正常。表示時の補正方針は d<400 なら 400×exp((d−400)/400)、それ以外は d。未取得は null。同期で値が取得できない場合は既存値を保持する。タイトルは acc の問題タイトル（例 Product）を保存する。

提出履歴は1行1提出の JSONL。例：

```json
{"id":"81032482","submitted_at":"2026-11-22T21:09:34+09:00","verdict":"AC","language":"C++23 (GCC 15.2.0)","time_ms":15,"memory_bytes":null}
```

提出IDで重複排除・更新、日時順に保存。APIで取得不能なメモリは null（既存の非null値は保持）。現在の実装は公式問題ID単位で履歴を共有するため、同一問題が複数コンテストに登場すると同じ履歴が反映される。コンテスト別提出履歴の分離は未実装。解答済みはAC経験の有無から導出する設計で、最終判定と区別する。status を重複保存しない。提出ソースやURLは保存しない。

## 8. タグ管理（階層仕様確定・管理コマンド未実装）

共通定義 `config/tags.json` に安定したIDと変更可能な表示名を持つ入れ子の木を保存する。各タグの親は最大1つ、IDは全階層で一意。問題ごとの個人タグは各問題の `NOTES.md` YAML Front Matter の `tags` にIDを保存する。`metadata.json` の `official` / `external` は将来用の領域。

```json
{"version":1,"tags":{"algorithm":{"name":"アルゴリズム","children":{"graph":{"name":"グラフ","children":{"dfs":{"name":"DFS","children":{}}}}}}}}
```

親タグ検索は自身と全子孫を含む。削除は葉かつ参照なしのみ。存在しないID・循環を禁止する設計。階層定義の読み込み・検索時の子孫展開は実装済み。タグの作成・改名・移動・削除を行う管理コマンドは未実装。YAMLスコープのVS Codeスニペット生成は実装済み。現状は定義JSONとNOTES Front Matterを手編集し、`cpa update` で検証する。

## 9. キャッシュと同期

AtCoder Problems の contests.json、problem-models.json、v3/user/submissions を利用。config/settings.json は `{"atcoder":{"username":"sisoflat03"}}`。コンテストキャッシュは開催時刻・名称・期間等、difficulty は全問題モデル、submissions は username/cursor/records（問題ID→提出ID→レコード）を保存。

get は通常難易度キャッシュを利用し、提出履歴を差分更新する。仮生成時はコンテスト一覧を更新する。refresh は通常、静的データ（コンテスト・難易度・全問題・コンテスト問題対応）と提出履歴を更新し、指定範囲の既存メタデータに反映する。静的データは HTTP ETag / Last-Modified による条件付き取得、両方ない場合は12時間のTTLを利用する。HTTP取得間隔は1.1秒。`--force-cache` は静的データの無条件再取得。`--startup` は既存静的キャッシュと提出キャッシュを再利用し、不足分のみ取得する（`--full` 指定時は提出履歴を全取得）。`--startup` と `--force-cache` は排他。初回または --full は全期間、通常は最新提出時刻の24時間前から取得しマージする。500件単位のページング、追加ページ前に1.1秒待機。古い再ジャッジは --full が必要。--full も既存レコードを消さない。

refresh の scope は問題、コンテスト、シリーズ、atcoder、all（現状AtCoderのみ）。新規問題やサンプルは生成しない。手動はコンテストごとに acc tasks を確認、--startup は通常問題では省略し仮問題のみ確認する。仮問題が正式化してもサンプル取得は get の役割。外部取得失敗時は既存データを保持し警告、他の取得成功分は反映する。全体のトランザクションではない。

fcntl.flock で get/refresh を排他制御。JSONは一時ファイルから置換し、内容一致なら書き込まない。sync-state.json はエラーのない refresh の終了時に last_success_at、scope、problem、startup、full、problem_count を保存。個別同期でも更新されるため全体同期時刻とは区別する。キャッシュの mtime は同期成功の証拠にならない。未登録 scope の検証や acc が空結果を返す場合の成功判定には改善余地がある。

実測：キャッシュ約3.1MB、refresh abc485 約1.585秒。起動時同期・サンプル省略・成功時刻の記録は実機確認済み。新規提出の差分反映、古い再ジャッジ、開催後正式化の実地確認は残る。

## 10. 固定テスト

`te [sample|custom|all] [number] [source.cpp]`（問題内の場合）。ルートでは先頭にコンテストと問題を追加。既定 sample、main.cpp。all では番号指定不可。期待出力のない自作ケースは一括時にスキップ、個別指定時はエラー。必要時のみ通常ビルドし oj test で実行。比較 ignore-spaces-and-newlines、表示 diff、制限5秒/ケース。共通IOには触れない。各ケースの実行時間を確認可能。sample/custom の同名番号を all で同時に渡す場合の oj の挙動は未確認。

## 11. ランダムテスト

### 11.1 初期化

`rte init <contest> <problem>` または問題配下で `rte init`。target.py は先頭の `init` を認識し、問題ルートを解決して random-test-init.sh → random-test-init.py を起動する。`rte init --file <path>` も対象解決に利用可能。初期化には metadata/metadata.json と main.cpp が必要。余分な引数は拒否する。

`random-test/` に generator.py と config.json を templates/random-test/ からコピーし、brute.cpp は **対象問題の main.cpp のコピー** として生成する（templates/random-test/brute.cpp は現行初期化処理では使用しない）。failures/ も作成する。既存ファイル・ディレクトリは保持し、不足分のみ生成する。通常の get と rte 実行は初期化を行わない。

### 11.2 実行

`rte [count] [source.cpp]`。generator.py が標準出力へ入力を生成、brute.cpp と対象解答を同じ入力で順に実行。Python subprocess を利用（oj は使わない）。両C++は既存 build.sh を再利用し必要時のみビルド。config.json の既定値は count=100、timeout=5（各プログラム・各ケース、秒）。CLI count が優先。空白分割した出力を比較し、最初のWA/RE/TLE（生成器・愚直解含む）で停止する。Ctrl+C 中断可能。

失敗時は random-test/failures/<日時>-<ランダム接尾辞>/ に input.txt、expected.txt、actual.txt、generator.stderr、brute.stderr、actual.stderr、result.json を保存。未実行プログラムの出力は空の場合がある。result.json は case/reason/generator/brute/target/source を持つ。乱数シード指定、失敗ケース縮小、keep-going、浮動小数誤差・特殊ジャッジは未実装。共通IOは変更しない。v0.7.0導入時のみユーザーの許可により既存 generator.cpp を削除してPython化した。

### 11.3 削除用保守スクリプト

`python3 scripts/remove-random-test.py` は problems 以下の metadata を基準に全 random-test/ を列挙する。既定はドライラン、`--apply` は列挙対象を shutil.rmtree で削除する。個別問題指定はなく、反例・設定・愚直解も削除される。ビルド生成物は対象外。通常運用では使用しない。

## 12. VS Code 統合

| 操作 | 対象 |
|---|---|
| Ctrl+Shift+B | build タスク、現在の .cpp |
| Ctrl+Shift+R | run タスク、現在の .cpp |
| F5 | cppdbg/GDB、現在の .cpp |
| Ctrl+Alt+T | test タスク、target.py te --file ${file} |
| Ctrl+Alt+R | random-test タスク、target.py rte --file ${file} |

最後の2つは案内済み設定（個別のショートカット動作ログなし）。build/run/debug は fileDirname を cwd に使用。launch.json は program=${fileDirname}/.build/debug/${fileBasenameNoExtension}、preLaunchTask=build-debug、GDB=/usr/bin/gdb。問題直下の解答ファイルを開いて使う。ネストした brute 等の直接ビルド・F5 はこの設定の対象外。

起動タスクは `refresh.py atcoder --startup`、runOptions.runOn=folderOpen、presentation.reveal=silent、close=true、focus=false、panel=dedicated。重複登録しない。settings.json の task.allowAutomaticTasks=on を案内済み。起動時同期はログ表示で実機確認済み。CLIから現在のエディタを自動取得する機能や引数入力UIは未実装。

## 13. データ保護・保守

正本：解答・NOTES・metadata・提出履歴・タグ・自作テスト・ランダムテスト・テンプレート・設定・スクリプト。キャッシュや .build は再生成可能だが、削除前にパスを確認する。旧WSLのアーカイブは移行検証完了まで削除しない。通常実行の共通IOは複数同時実行に向かない。API同期のロックは手動編集や直接サンプル取得を保護するものではない。

## 14. 残作業

- 旧WSLアーカイブ移行：ドライラン、コード・コメント・タグ・テストの保護、移行後照合。照合完了前に旧WSL側の原本を削除しない。
- アーカイブブラウザの新形式対応、新形式のタグ検索・補完・編集との連携、同期時刻表示。
- Neovimおよび他ジャッジ対応。
- 特殊ジャッジ、複数正解、浮動小数誤差、インタラクティブ対応。
- CLIのアクティブファイル連携（現時点では明示指定）、VS Codeテスト引数入力。
- 実地未検証項目：--force、開催後の正式化、差分提出・再ジャッジ、all の同名ケース、最終debug PCH、サニタイザ異常検出。
- 旧環境の警告フラグ・GMP条件リンクは現行ビルドに未移植。

主要機能は実機で基本動作を確認済み。上記は未実装・未確認の事項であり、完成済みとは扱わない。

## 15. CPA（Competitive Programming Archive）

### 15.1 位置付け

CPAは、AtCoder問題データとローカルの解答・メモ・提出履歴を統合し、条件検索、タグ付け、VS Codeスニペット更新を行うローカルCLIシステム。検索UIはfzf / Textualを採用せず、今後も対話型TUIを前提にしない。通常の競プロ操作（get / refresh / build / run / debug / te / rte）とは独立した補助システムとして `scripts/cpa/` と `scripts/cpa_cli.py` に配置する。

- 実運用ルート：`/home/sisoflat/CompetitiveProgramming`
- CPA Python環境：`.venv-cpa/`
- CLI入口：`scripts/cpa_cli.py`
- パッケージ：`scripts/cpa/`
- AtCoder ID：`sisoflat03`（`config/settings.json`）
- サーバー：devbox / Ubuntu Server 26.04.1 LTS

### 15.2 データの正本

| データ | 保存先 | 用途 |
|---|---|---|
| 問題・コンテスト情報 | `problems/atcoder/**/metadata/metadata.json` | 問題ID、コンテスト、問題番号、URL、難易度等 |
| 個人タグ | 各問題の `NOTES.md` YAML Front Matter | `tags: [...]` にタグIDを保存 |
| タグ階層・表示名 | `config/tags.json` | 安定ID、表示名、親子関係 |
| 提出履歴キャッシュ | `.cache/atcoder/submissions.json` | 全履歴キャッシュ。問題ID→提出ID→提出レコード |
| 問題別提出履歴 | `metadata/submissions.jsonl` | 1行1提出の問題単位データ |
| NOTES編集基準 | `metadata/metadata.json` の `notes_template_hash` | 生成時テンプレートと現在のNOTESとの差を判定 |
| 難易度・コンテスト一覧 | `.cache/atcoder/` | AtCoder Problems由来の再取得可能データ |

個人タグの正本は `NOTES.md` Front Matter。`config/tags.json` はタグ階層と表示名の定義であり、問題ごとの個人タグを `metadata.json` に二重保存しない。`metadata.json` の `official` / `external` は将来用。

### 15.3 現在のCLI

現行CLIで確認できるサブコマンド：

| コマンド | 役割 | 状態 |
|---|---|---|
| `check` | DB構築・件数・警告の確認。`--mode local/all`、`--show N` | 実装・実行確認済み |
| `search` | 条件式検索・ソート・上位N件表示 | 実装・実行確認済み |
| `update` | タグ定義・NOTES参照の検証、VS Codeスニペット再生成 | 実装・実行確認済み |
| `sync submissions` | CPA CLIから提出履歴同期 | 未実装。同期処理自体は `refresh.py` 側に存在 |

検索例：

```bash
.venv-cpa/bin/python scripts/cpa_cli.py search --mode local --tag 'bfs || dfs'
.venv-cpa/bin/python scripts/cpa_cli.py search --mode all --tag 'accepted' --contest 'abc' --top 10
.venv-cpa/bin/python scripts/cpa_cli.py search --tag 'noted' --sort ac_date:desc --top 10
```

現行検索オプション（search の既定は local / contest_date:desc、check の既定は all）：

- `--mode local|all`：ローカル問題のみ、またはAtCoder全問題。
- `--tag EXPR`：タグ式。複数指定時は各式をAND結合。
- `--contest EXPR`：コンテストIDまたはシリーズの式。複数指定時は各式をAND結合。
- `--sort KEY:asc|desc`：ソートキーと方向。
- `--top N`：先頭N件のみ表示。

式演算子は `!`、`&&`、`||`、括弧。優先順位はNOT、AND、OR。式パーサーの単体テストで演算子優先順位と不正式を確認済み。検索結果の基本列は `CONTEST / ID / TITLE / DIFF`。明示ソート時は基本列に含まれないソート値だけ追加表示する。列幅は固定で長い文字列は切り詰める。欠損値は昇順・降順とも最後、同値時はID昇順。

確認済みソートキー：`contest_date`、`difficulty`、`last_submission`、`ac_date`、`title`、`id`、`main_mtime`。

### 15.4 自動タグ

自動タグは個人タグとは別にDB構築時に導出する。

| 自動タグ | 判定 |
|---|---|
| `noted` | NOTES.mdのSHA-256がmetadataに保存した生成時テンプレートハッシュと異なる |
| `attempted` | 提出履歴が1件以上ある |
| `accepted` | AC判定の提出履歴が1件以上ある |
| `unattempted` | 提出履歴の全期間同期が完了しており、対象問題の提出が0件 |

`noted` はNOTES.mdが存在するだけでは付与しない。2026-11-27に301問題の既存metadataへ `notes_template_hash` を移行し、テンプレートと一致する203件、一致しない98件を確認。`practice_1` はテンプレート未変更時に `noted` なし、編集後に `noted` ありとなることを確認済み。

2026-11-27の全期間同期結果：

| 項目 | 件数 |
|---|---:|
| AtCoder全問題 | 10,011 |
| ローカル問題 | 301 |
| `noted` | 98 |
| `attempted` | 246 |
| `accepted` | 243 |
| `unattempted` | 9,765 |
| 提出履歴総数 | 393 |

`full_sync_at` と `history_complete=True` を確認済み。ただし、これはアプリ側の全期間同期完了マーカーであり、外部APIの提供範囲・障害不存在を独立に保証するものではない。通常の差分同期はカーソルの24時間前から再取得し、古い再ジャッジを再取得する場合は `--full` を使う。

### 15.5 NOTESテンプレートハッシュ移行

`metadata.json` の `notes_template_hash` に新規問題生成時の `templates/NOTES.md` のSHA-256を保存する。CPAのDB構築時に現在の `NOTES.md` のハッシュと比較し、異なれば `noted` を付与する。これにより、ファイルが存在するだけの未編集問題を `noted` と誤判定しない。

既存301問題への移行では203件がテンプレート一致、98件が不一致。移行は実施済み。テンプレートそのものを変更した場合は、既存問題の基準ハッシュをどう扱うかを別途判断する必要がある。

### 15.6 実装・確認状況

**実装・動作確認できた部分**

- `local` / `all` のDB構築（確認件数301 / 10,011）。
- 階層タグ定義の読み込みと親タグの子孫展開。
- NOTES.md Front Matterからの個人タグ取得。
- `noted` / `attempted` / `accepted` / `unattempted` の自動タグ生成。
- `noted` のテンプレートハッシュ比較と既存301問題の移行。
- 提出履歴の全期間同期、完了マーカー、提出件数・AC件数の集計。
- タグ式のAND / OR / NOT / 括弧と演算子優先順位。
- コンテストID・シリーズ式による検索。
- 7種類のソート、欠損値の末尾配置、IDによる同値タイブレーク。
- 検索結果の列順とソート値列の条件付き追加。
- `check` / `search` / `update` のCLI実行。
- `update` はタグIDの形式・定義・NOTESの未定義/重複タグを検証し、エラー時は生成しない。成功時は一時ファイルから `.vscode/tags.code-snippets` を置換する。スコープは yaml、prefix/body はタグID、description は階層表示名。直近確認は34定義・301 NOTES・29使用タグ。

**仕様を詰めたが未実装・未確認の部分**

- `cpa sync submissions` のCLIサブコマンド。
- タグの作成・名前変更・移動・削除などの管理コマンド。現状は `config/tags.json` とNOTES Front Matterを手編集し、`update` で検証する。
- 一般キーワード `--query`、難易度範囲、提出状態、ローカル状態等の追加検索フィルター。検索モジュール内に一部処理があっても、現行CLI引数として公開されていない。
- 複数ソートキー、検索結果から問題ファイルを開く操作、検索条件の保存。
- タグ定義・Front Matterの検証は独自の簡易パーサーで、完全なYAMLパーサーではない。
- 自動テストスイートは未整備。これまでの確認は対話的なPythonテストと実機コマンドが中心。
- `update` の生成成功は確認済み。差分・再実行時の冪等性は未確認。
- 日時表示のタイムゾーン明記・JST統一方針は改善候補。

### 15.7 fzf / Textualの撤回

2026-11-27、fzfおよびTextualを使った対話型検索UIは完全に撤回。今後のCPA検索はCLI方式とし、fzf / Textualを再導入しない。

旧 `scripts/cpa/ui.py`、`preview.py`、`scripts/cpa_tui/`、`config/cpa-ui.json` は `.backup/cpa-old-ui/` に退避済み。Textual、RapidFuzz、Rich、Tree-sitter関連および残存依存パッケージを削除済み。監査時の `.venv-cpa` は Python 3.14.4、pip 25.1.1 のみ。CPAの構文チェック、check/search/update、pip check は整理後に成功した。システムの fzf は `/usr/bin/fzf` に残っており、CPAでは使用しない。バックアップは当面保持する。

### 15.8 競プロ環境の保護対象

fzf / Textual撤回によって削除・変更してはならないもの：

- `scripts/get.py`、`refresh.py`、`target.py` および `scripts/lib/`。
- `scripts/cpa/database.py`、`search.py`、`query.py`、`update.py`、`cpa_cli.py`。
- `problems/` 内の解答・NOTES・metadata・提出履歴・サンプル・自作テスト・ランダムテスト。
- `templates/`、`config/tags.json`、`config/settings.json`、`.cache/atcoder/`。
- `third_party/ac-library/`、`.vscode/`、`io/`、既存のbuild/run/debug/test/random-test用スクリプトとシェル設定。
- `.backup/`、Restic関連ファイル、サーバー管理スクリプト。

特に `scripts/cpa/search.py` はCLI検索の中核であり、旧UIの `scripts/cpa/ui.py` と混同して削除してはならない。

### 15.9 今後の課題（現時点では保留）

以下は仕様・要望として整理済みだが、現時点で直ちに実装するものではない。既存環境の安定運用と不要UIの整理を優先し、必要になった時点で着手する。

- [ ] `cpa sync submissions` のCLI統合要否・仕様を確定して実装。
- [ ] タグ管理コマンド（作成・改名・移動・削除）の要否を判断。
- [ ] 一般キーワード、難易度範囲、提出状態、ローカル状態などの検索フィルターを追加するか判断。
- [ ] 複数ソートキー、検索条件保存、検索結果からの問題オープン機能の要否を判断。
- [ ] CPAの自動テストを整備し、検索式・自動タグ・NOTESハッシュ・履歴同期・ソートを回帰テスト化。
- [ ] `update` のスニペット生成内容の詳細と冪等性を実機確認。
- [ ] 日時表示のタイムゾーン方針を明確化。


## 16. 2026-11-29 監査補足

- システム Python / CPA Python は3.14.4、acc 2.2.0、oj 12.0.0、npm 11.20.0。CPAに外部Pythonライブラリは不要。通常スクリプトはシステムPythonを使用する。
- Bash alias は get、refresh、build、run、debug、te、rte、download-samples。cpa と remove-random-test の alias は未設定。
- 監査時の問題ディレクトリは308件（以前の301件は当時の実測）。CPAの308件時点の集計は未実行。
- `cpa_stage1/`、各種 `.bak`、旧 `gdb-io-wrapper.sh`、templates/generator.py 等が残る。今回削除・変更しない。cpa_stage1 の内容は監査対象外。
- VS Code tasks/launch/settings は監査で確認済み。ユーザー側 keybindings、外部ブリッジの実装、キャッシュ実体、ACL内部、全問題の内容は今回の監査対象外。式パーサーの一部は監査時の機密情報フィルターで伏せられている。既存の実行確認とソースから分かる範囲を区別する。
- 既知の改善候補：target.py の通常コマンドの引数不足時にも rte init 用のUsageが出る。静的キャッシュはJSON構文検証後に保存するが、データ構造検証は保存後なので不正な構造の応答を保存する可能性がある。初回提出取得だけでは full_sync_at は設定されず、明示 --full が必要。今回は実装を変更しない。

# CompetitiveProgramming — 操作マニュアル

2026-11-29 更新（監査ファイルと実行ログに基づく）。普段使うコマンドの早見表。CPAの検索・確認コマンドも収録。詳細設計は別冊の環境仕様書を参照。

## 1. 最初に見る早見表

基本は `~/CompetitiveProgramming` に居続けてよい。以下は Ubuntu 側 Bash で実行する。

| やりたいこと | コマンド |
|---|---|
| ABC486 全問題を準備 | `get abc486` |
| A問題だけ準備 | `get abc486 a` |
| ビルド | `build abc486 a` |
| 共通入力で実行 | `run abc486 a` |
| GDB | `debug abc486 a` |
| 全サンプルをテスト | `te abc486 a` |
| サンプル2だけ | `te abc486 a sample 2` |
| 自作テスト全部 | `te abc486 a custom` |
| 固定テスト全部 | `te abc486 a all` |
| ランダムテストの準備 | `rte init abc486 a` |
| ランダムテスト | `rte abc486 a` |
| ランダム1000回 | `rte abc486 a 1000` |
| サンプル取得 | `get abc486 a`（推奨） |
| 個別メタデータ同期 | `refresh abc486 a` |
| ABC全体の同期 | `refresh abc` |
| AtCoder全体の同期 | `refresh atcoder` |
| 提出全期間再取得 | `refresh atcoder --full` |

コマンドの対象問題は明示指定する。VS Codeで開いているファイルはBashから自動取得されない。`use` は不要・未導入。問題内にいる場合はコンテストと問題の指定を省略できる。

## 2. 接続と普段の操作

Windows PowerShell または WezTerm：

```powershell
ssh devbox
```

Ubuntu：

```bash
cd ~/CompetitiveProgramming
```

```bash
code .
```

既設のブリッジ経由で VS Code Remote SSH を開く。VS Codeから直接 Remote-SSH: Connect to Host... → devbox でもよい。フォルダを開くとメタデータの自動同期が走る。

問題を準備して Ctrl+P で `problems/atcoder/abc/486/a/main.cpp` を開く。解答を書いて保存してから以下のショートカットを利用する。

| キー | 動作 |
|---|---|
| Ctrl+P | ファイル検索 |
| Ctrl+Shift+B | 開いているC++をビルド |
| Ctrl+Shift+R | 開いているC++を実行 |
| F5 | 開いているC++をデバッグ |
| Ctrl+Alt+T | サンプルテスト |
| Ctrl+Alt+R | ランダムテスト |

後ろ2つは設定案内済みの割当。動かなければ Tasks: Run Task → test / random-test を選ぶ。テストは generator.py、brute.cpp、NOTES.md、サンプルファイルを開いていても所属問題の main.cpp が対象。問題直下の alternative.cpp を開いていればそれが対象。ビルド・実行・F5は問題直下の解答を開いて使う。

## 3. 問題の取得

```bash
get abc486
```

```bash
get abc486 a
```

```bash
get typical90 001
```

開催前は仮生成される。公開後に同じ get を実行すると正式情報とサンプルが入る。既存の解答・メモは保持される。未登録の番号付きコンテストを意図的に準備する場合のみ `get abc9999 --force`（実地未検証）。

ABC086 A の場所は `problems/atcoder/abc/086/a/`。abc086 というフォルダ名ではない。

`[PROVISIONAL]` は仮生成、`[READY]` は問題準備、`[SAMPLES SKIPPED] Already downloaded` は取得済み。サンプルの欠損は get で補完できる。既存サンプルの内容変更は検知しない。

## 4. 通常実行とデバッグ

共通の `io/in.txt` に入力を書き、run またはショートカットで実行する。結果は `io/out.txt` に出る。

```bash
run abc086 a
```

```bash
cat io/out.txt
```

別解を指定：

```bash
build abc086 a alternative.cpp
```

```bash
run abc086 a alternative.cpp
```

```bash
debug abc086 a alternative.cpp
```

明示 build は毎回ビルド。run/debug はソースが新しい場合などにビルドする。`[BUILD SKIPPED]` は再ビルド不要という意味。

GDBをCLIで利用する場合：

| GDBコマンド | 意味 |
|---|---|
| `break main` | mainにブレークポイント |
| `run` | 実行開始 |
| `next` | 次の行 |
| `step` | 関数内へ |
| `continue` | 続行 |
| `print A` | 変数Aの表示 |
| `backtrace` | 呼び出し履歴 |
| `quit` | 終了 |

VS CodeのF5ではブレークポイントと変数ビューを使う。ASan/UBSan付き。共通IOを利用するため複数の通常実行を同時に行わない。

## 5. 固定テスト（te）

```bash
te abc086 a
```

```bash
te abc086 a sample 1
```

```bash
te abc086 a custom 1
```

```bash
te abc086 a all
```

```bash
te abc086 a sample 1 alternative.cpp
```

問題ディレクトリにいるなら `te`、`te sample 1`、`te custom`、`te all` でよい。all にはケース番号を指定しない。サンプルは test/sample/、自作は test/custom/ に `1.in` と `1.out` のペアを作る。期待出力のないケースは一括時にスキップされる。実行時間・判定・不一致の差分が表示される。共通IOは変更されない。

制限時間は現在5秒。空白・改行を無視する比較であり、特殊ジャッジ・複数正解・浮動小数誤差・インタラクティブには未対応。`all` で sample/custom の同名番号が衝突する場合は別々に実行する（未検証の注意点）。

## 6. ランダムテスト（rte）

### 6.1 初期化（必要な問題だけ）

```bash
rte init abc086 a
```

問題ディレクトリ内なら `rte init` だけでよい。`get` ではランダムテスト用ファイルは生成されない。

初期化で `random-test/` に以下が作られる。

| ファイル | 初期内容 |
|---|---|
| generator.py | 共通テンプレート（Nと整数列を生成する例） |
| brute.cpp | 初期化時点の main.cpp のコピー |
| config.json | count=100、timeout=5 |
| failures/ | 反例保存先 |

既存ファイルは上書きされない。再実行すると不足分だけ補う。`brute.cpp` は自動的に正しい愚直解になるわけではないため、必ず検証対象とは独立した正しい解法に編集する。generator.py も問題の入力形式・制約に合わせる。

### 6.2 生成器と愚直解の編集・実行

例はABC086 A。

```python
import random

a = random.randint(1, 10000)
b = random.randint(1, 10000)
print(a, b)
```

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    cout << (a * b % 2 == 0 ? "Even" : "Odd") << '\n';
}
```

```bash
rte abc086 a
```

```bash
rte abc086 a 1000
```

```bash
rte abc086 a 1000 alternative.cpp
```

```bash
rte abc086 a alternative.cpp
```

問題内なら `rte 1000` 等でよい。既定は random-test/config.json：

```json
{"count": 100, "timeout": 5}
```

count は試行回数、timeout は各プログラムの1ケースあたりの秒数。コマンドの回数指定が優先。generator は1回の起動で1ケースを標準出力に書く。brute は正しい期待出力を返すようにする。

最初の不一致・RE・TLEで停止。`[PASS]` は全ケース一致（正解の証明ではない）。`[FAIL]` の Saved パスに反例がある。

| ファイル | 内容 |
|---|---|
| input.txt | 反例入力 |
| expected.txt | 愚直解の出力 |
| actual.txt | 検証対象の出力 |
| *.stderr | 各プログラムのエラー出力 |
| result.json | ケース番号・失敗理由・対象ソース |

反例を test/custom/ の未使用番号の .in/.out にコピーすれば回帰テストにできる。愚直解が失敗した場合は expected が正しいとは限らない。Ctrl+C で中断可能。乱数シード指定や失敗後の継続は未対応。

### 6.3 ランダムテスト環境の削除（保守用）

個別の問題では必要なファイルを退避してから、その問題の `random-test/` を手動で削除する。全問題を対象にする保守スクリプトもある。

```bash
python3 scripts/remove-random-test.py
```

上記は削除候補の表示のみ。`--apply` を追加すると全対象の generator、brute、設定、反例を含むディレクトリを削除するため、通常は実行しない。`.build/` の生成物は対象外。

## 7. メタデータ同期

```bash
refresh abc486 a
```

```bash
refresh abc486
```

```bash
refresh abc
```

```bash
refresh arc
```

```bash
refresh atcoder
```

```bash
refresh atcoder --full
```

`refresh` 単体もAtCoder全体。`refresh all` は現時点ではAtCoderのみ。既存問題の metadata.json と submissions.jsonl を更新する。コード・NOTES・個人タグ・テストは変更しない。新規問題やサンプル取得には get を使う。通常は差分提出、--full は古い再ジャッジも再取得するための指定。

起動時とキャッシュの扱い：

- `refresh atcoder --startup`：既存キャッシュを再利用し、不足分を取得する。提出履歴も既存のものを再利用する。
- `refresh atcoder --force-cache`：静的データを強制再取得する。`--startup` と併用不可。
- `refresh atcoder --startup --full`：静的キャッシュを再利用し、提出履歴は全期間取得する。

同期時刻を確認：

```bash
cat .cache/atcoder/sync-state.json
```

last_success_at が最後に成功した refresh の日時。scope と startup も確認する。キャッシュの更新日時は内容が同じなら変わらない。get の成功時刻ではない。

## 8. 日常のファイル参照

| 場所 | 用途 |
|---|---|
| main.cpp | メイン解答 |
| alternative.cpp | 任意の別解 |
| NOTES.md | 考察・反省・解法メモ |
| metadata/metadata.json | 問題情報・難易度・タグ |
| metadata/submissions.jsonl | 提出履歴 |
| test/sample/ | 公式サンプル |
| test/custom/ | 自作テスト |
| random-test/ | ランダムテスト |
| templates/main.cpp | 新規解答のテンプレート |
| io/in.txt, io/out.txt | 通常実行・デバッグ用共通IO |

問題情報の確認例：

```bash
cat problems/atcoder/abc/086/a/metadata/metadata.json
```

難易度が負でも正常（APIの生値）。個人タグは各問題の `NOTES.md` の YAML Front Matter にタグIDを記録する。タグの追加・改名・移動・削除を行う専用コマンドは未実装。

## 9. 保守・困ったとき

| 状況 | 対処 |
|---|---|
| サンプルがない | `get abc086 a` |
| 取得済みサンプルを再確認したい | sample-state.json を確認。内容更新は自動検出されない |
| 提出が反映されない | `refresh abc086 a`、古い再ジャッジなら --full |
| 自動同期が不明 | sync-state.json の日時・startup を確認 |
| ヘッダー変更が反映されない | `build abc086 a` で強制通常ビルド |
| デバッグを強制再ビルド | 下記の対象バイナリ削除後F5 |
| コンパイラ更新 | PCHを手動再生成 |
| コマンドが見つからない | `source ~/.bashrc`、`type te` 等で確認 |

```bash
rm -f problems/atcoder/abc/086/a/.build/debug/main
```

```bash
./scripts/build-pch.sh
```

```bash
source ~/.bashrc
```

直接サンプル取得 `download-samples abc086 a` も利用できるが、get の取得済みマーカー管理・上書き保護とは別経路なので通常は get を推奨する。

## 10. エイリアスの控え

現在の ~/.bashrc の競プロ関連部分：

```bash
alias get="$HOME/CompetitiveProgramming/scripts/get.py"
alias refresh="$HOME/CompetitiveProgramming/scripts/refresh.py"
alias build="$HOME/CompetitiveProgramming/scripts/target.py build"
alias run="$HOME/CompetitiveProgramming/scripts/target.py run"
alias debug="$HOME/CompetitiveProgramming/scripts/target.py debug"
alias te="$HOME/CompetitiveProgramming/scripts/target.py te"
alias rte="$HOME/CompetitiveProgramming/scripts/target.py rte"
alias download-samples="$HOME/CompetitiveProgramming/scripts/target.py download-samples"
```

## 11. コンテスト当日の流れ

1. 開催前に `get abc486` で準備。
2. 開催後に `get abc486` で正式情報・サンプル取得。
3. Ctrl+P で解答を開き、保存して Ctrl+Alt+T または `te abc486 a`。
4. 必要に応じて共通IO実行、F5、ランダムテスト。
5. AtCoderのWeb画面から提出（専用提出コマンドは未整備）。
6. `refresh abc486` で提出結果を反映し、NOTES.md に記録。

旧WSLアーカイブ移行、他ジャッジ、Neovim統合は今後の作業。対話型CPA UIは撤回済み。現行環境の操作だけを本書にまとめた。サーバー現物の全設定を再取得したわけではなく、ショートカットの一部は案内済み設定として記載した。

## 12. CPA（問題アーカイブ）の利用

CPAは問題情報・ローカル解答・NOTES・提出履歴をまとめて検索するCLIツール。fzf / Textualによる対話型画面は採用しない。検索はコマンドの引数で条件を指定する。

### 12.1 DBの確認

```bash
.venv-cpa/bin/python scripts/cpa_cli.py check
.venv-cpa/bin/python scripts/cpa_cli.py check --mode local
.venv-cpa/bin/python scripts/cpa_cli.py check --mode all --show 10
```

- `local`：ローカルに問題ディレクトリがある問題。
- `all`：AtCoder全問題。
- `--show N`：確認用に先頭N件を表示。

### 12.2 問題検索

```bash
# ローカル問題からBFSまたはDFSタグを検索
.venv-cpa/bin/python scripts/cpa_cli.py search --mode local --tag 'bfs || dfs'

# 全問題からacceptedかつABCシリーズの問題を最大10件
.venv-cpa/bin/python scripts/cpa_cli.py search --mode all --tag 'accepted' --contest 'abc' --top 10

# notedタグをAC日時の降順で表示
.venv-cpa/bin/python scripts/cpa_cli.py search --tag 'noted' --sort ac_date:desc --top 10
```

検索の既定は `local`、開催日時の降順（`contest_date:desc`）。`check` の既定は `all`。現在 `cpa` エイリアスはないため、以下のようにPythonから実行する。

利用できる主なオプション：

| オプション | 意味 |
|---|---|
| `--mode local` または `--mode all` | ローカル問題のみ／AtCoder全問題 |
| `--tag EXPR` | タグ式。複数指定時はAND結合 |
| `--contest EXPR` | コンテストID・シリーズの式。複数指定時はAND結合 |
| `--sort KEY:asc` または `--sort KEY:desc` | ソートキーと昇順・降順 |
| `--top N` | 上位N件のみ表示 |

タグ・コンテスト式では `!`（NOT）、`&&`（AND）、`||`（OR）、括弧を使える。優先順位はNOT、AND、OR。シェルに解釈されないよう、式全体をシングルクォートで囲む。

確認済みソートキー：

- `contest_date`
- `difficulty`
- `last_submission`
- `ac_date`
- `title`
- `id`
- `main_mtime`

検索結果の基本列は `CONTEST / ID / TITLE / DIFF`。ソートに使った値が基本列にない場合は追加列として表示される。欠損値は昇順・降順とも末尾に置かれ、同値の場合はID昇順。

### 12.3 自動タグの意味

CPAは次のタグを提出履歴・NOTESの状態から自動生成する。これらは `NOTES.md` に手入力する個人タグとは別物。

| タグ | 意味 |
|---|---|
| `noted` | NOTES.mdをテンプレートから編集した |
| `attempted` | 提出履歴が1件以上ある |
| `accepted` | ACになった提出履歴がある |
| `unattempted` | 全期間同期済みで、提出履歴がない |

`noted` はNOTES.mdが存在するだけでは付かない。テンプレートのSHA-256と現在のNOTES.mdを比較して判定する。

`unattempted` は提出履歴の全期間同期が完了していることを前提とする。全期間同期が完了していない状態では、未提出と断定できない。

### 12.4 タグ・NOTESの更新確認

```bash
.venv-cpa/bin/python scripts/cpa_cli.py update
```

タグ定義と各問題のNOTES Front Matterを検証し、VS Codeスニペットを再生成する。エラーや警告が出た場合は内容を確認してから修正する。タグ管理専用の追加・改名・移動・削除コマンドはまだ用意されていないため、現状は `config/tags.json` と各 `NOTES.md` を編集する。

NOTESの先頭は次の形式（インライン配列も可）。

```yaml
---
tags:
  - bfs
  - dfs
---
```

`update` は未定義・重複タグや不正な定義を検出し、エラーがあればスニペットを更新しない。成功時は `.vscode/tags.code-snippets` を再生成する。補完のスコープは `yaml`（Front MatterがYAMLとして認識される環境で利用）。自動タグは手入力しない。

### 12.5 提出履歴の同期

CPA CLIには `sync submissions` サブコマンドはまだない。現在の同期入口は既存の `refresh` コマンド。

```bash
refresh atcoder
refresh atcoder --full
```

通常同期は差分を取得する。`--full` は全期間を再取得し、古い提出の再ジャッジを反映したい場合に使う。同期処理をCPA CLIから直接呼び出す機能は今後の課題。

### 12.6 現在未対応のこと

- 一般キーワード検索 `--query`。
- 難易度範囲、提出状態、ローカル状態による専用フィルター。
- 複数ソートキー。
- 検索条件の保存、検索結果から問題ファイルを開く操作。
- CPA内でのタグ作成・改名・移動・削除。
- CPA CLIからの提出履歴同期サブコマンド。

これらは今後の課題であり、現時点で利用できる機能として扱わない。

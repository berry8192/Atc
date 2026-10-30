# AHC 参加プロセス（人間 + Claude Code）

コンテストをまたいで再利用する手順書。コンテスト中に気づいた改善はここへ直接反映し、
変更理由は各コンテストの `LOG.md` に「プロセス改善」として残す。

- **ファイルはすべて `ahcXXX/` 配下に作る**（リポジトリ直下には置かない）。
  次のコンテストでは前回の `ahcXXX/` から `AHC_PROCESS.md` / `test.sh` / `analyze.py` /
  `report_template.html` / `atcoder_submit.py` をコピーして始める

- 初版: AHC074 (2026-10-31)
- 改訂履歴は末尾

---

## 0. 役割分担

| 担当 | 内容 |
|---|---|
| 人間 | 方針決定、考察の最終判断、レビュー、**提出**（最終提出の選定） |
| Claude | 実装、テスト実行、分析、外部資料調査、ログ記録、コミット（push はしない） |

- 提出は外部に出る操作なので、Claude が `oj submit` する場合も毎回人間の確認を取る
- 最後の非CE提出のみがシステムテスト対象 → 終盤は「最終提出候補」を明示してから出す

## 1. 開始直後（〜1時間）

1. **ルール確認**: 部門（With AI / Human Only）を AI 使用前に選択。長期AHCのAIルール:
   https://info.atcoder.jp/entry/long-ahc-llm-rules-ja
2. `ahcXXX/` に問題文 (`problem_statement.txt`)、`RULES.md`（ルール要点・制約・TL・言語）
3. git: `ahcXXX` ブランチを切る（push 厳禁）
4. 公式ツール: zip を人間が DL（auto mode では外部コードDLが拒否される）→ `external_tools/` に展開
   → `cargo build -r`（gen / tester / vis）
5. `test.sh` / `analyze.py` / `report_template.html` / `atcoder_submit.py` を前回の `ahcXXX/` からコピーして問題に合わせる
   - reactive 問題: tester 経由で実行、スコアは tester の stderr `Score = N`
   - 非 reactive: `vis in out` の stdout からスコア
6. 提出環境: `oj`（`pip install online-judge-tools aclogin` → ブラウザの `REVEL_SESSION` を `aclogin --tools oj` で登録）
   - Cookie は人間が入力（チャットに貼らない）
   - `oj submit` は問題ページのパースで落ちることがある（AHC074: メモリ制限表記の変更で AssertionError）
     → `python3 atcoder_submit.py submit ahcXXX ahcXXX_a X.cc --lang 6017`（oj の Cookie を流用して直接 POST）
   - `python3 atcoder_submit.py status ahcXXX` で提出結果、`langs ahcXXX` で言語 ID（6017 = C++23 GCC 15.2）
   - 長期AHCは**提出間隔30分以上**
7. 部門・GP 条件を確認: With AI 部門は終了後1週間以内に解説タブへ AI 利用方法の解説投稿が GP30 の条件
   （https://atcoder.jp/posts/long-ahc-divisions-2026）→ `LOG.md` を解説の素材として残す

## 2. 初日: ベースライン → 考察

1. **自明解を最速で作り E=0（制約違反なし）を確保**し、テスト環境の動作確認
2. スコア式の構造を分解する（何が支配項か、ペナルティと操作コストの換算比など）
3. 入力生成方法を読む（分布・定数固定か・偏り）
4. 上界/下界・情報量的な限界を見積もり、目標水準を決める
5. 方針候補を `DESIGN.md` に列挙（試す/保留/ボツ と理由）

## 3. 中盤: 改善ループ

1 サイクル = 仮説 → 実装 → テスト → 分析 → ログ

- **ファイル命名**: `NN_<戦略名>.cc`（例 `01_single_cell.cc`）。方針が変われば番号を進めて新ファイル、
  同方針のパラメータ調整は上書き（ログに記録）
- **テスト**: `bash test.sh NN_x.cc [seeds=100] [par=10]`（CPU は 10 並列まで）
  - 大きな判断時は `gen` で seed を増やす（1000 程度）
- **分析**: `python3 analyze.py`（最新 run 一覧: avg / 疑似順位スコア / ベスト比 / E / 最大時間）
  - `--diff A B`: seed ごとの勝敗、平均 log 比 ±2SE、大負け seed の列挙 → 振り返り対象
  - `--feat`: 入力特徴量との相関（`features()` を問題ごとに書く）
  - `--html`: `test_results/report.html`（一覧・rel 推移・A/B 比較バー・分布・特徴量散布図・seed 表）
    → `explorer.exe "$(wslpath -w test_results/report.html)"` で開く。テンプレートは `report_template.html`
- **順位スコア制**: 平均だけで判断しない。疑似順位スコアと勝敗数、大負け seed を必ず見る
- **コミット**: 意味のある区切り（新戦略・改善確定・ツール追加）ごとにコミット

## 4. 行動ログ（`ahcXXX/LOG.md`）

コーディングに限らず、考察・外部資料調査・テストケース振り返り・プロセス改善も記録する。

```
## YYYY-MM-DD HH:MM  [種別: 考察 / 実装 / 調査 / 振り返り / プロセス改善]
- 仮説・目的:
- やったこと:
- 結果: (ローカル avg, rank, 提出スコア など)
- 考察・次の一手:
```

- ボツ案・未着手案も残す（振り返りで一番役立つ）
- `DESIGN.md` = 考察の現在地（整理版）、`LOG.md` = 時系列の生ログ、`score_table.md` = スコア一覧

## 5. 提出

- 長期AHCでは提出を終盤に集中してもよい（AHC074 は終了直前のみ提出）
- 提出前チェック: flush / `-1` 受信で終了 / 実行時間の余裕（システムテストは数%遅くなる） /
  AtCoder の言語バージョンでコンパイル可能か（ローカル g++ 9.4 なら `-std=c++17` で書く）

## 6. 終了後

- 振り返り: `LOG.md` から「効いたこと / 効かなかったこと / 時間の使い方 / プロセス改善」をまとめる
- この `AHC_PROCESS.md` を更新

---

## 改訂履歴

- 2026-10-31 (AHC074): 初版。test.sh 並列化・best.txt・analyze.py（疑似順位スコア）を導入
- 2026-10-31 (AHC074): HTML レポート、atcoder_submit.py（oj のパース失敗回避）、提出間隔・With AI 解説義務を追記
- 2026-10-31 (AHC074): 作成物はすべて `ahcXXX/` 配下に置く方針に変更（ユーザー指示）

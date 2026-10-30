# AHC074 行動ログ

書式は `AHC_PROCESS.md` の「4. 行動ログ」を参照。

## 2026-10-31 12:00頃  [プロセス] 開始・進め方決定
- With AI 部門で参加。ルールリンクは `RULES.md`
- 役割: 方針・提出は人間、実装・テスト・分析・調査は Claude。ahc074 ブランチで適宜コミット、push 厳禁
- 言語: C++（ローカル g++ 9.4 のため `-std=c++17`。Rust も検討したが、速度同等・既存資産と可読性から C++）
- 提出は 11/9 19:00 の終了が近づいてから

## 2026-10-31  [調査] ターミナル提出ツール
- `oj submit` が定番。2025/3 の Cloudflare Turnstile 導入で `oj login` 不可 → aclogin で REVEL_SESSION を登録して回避
- ユーザーが oj + aclogin 導入済み

## 2026-10-31  [実装] 環境構築・ベースライン
- 公式ツール(gen/tester/vis)ビルド。`test.sh`（tester 経由・10並列・best.txt・ベスト比）、`analyze.py`（疑似順位スコア・diff・特徴量相関）
- `00_base.py`（ユーザー作成）/ `01_single_cell.cc`: 窓ごとに白1点・黒1点の紙、不一致窓は見えている方を相方の直下へ
  - 結果: E=0, avg 32770（1注文 32.00 操作 = ハミング距離の期待値 32 そのもの）
- 所感: 「見えている紙しか動かせない」が本質的制約。1操作で複数窓を正しくする設計が必要

## 2026-10-31  [調査] AHC 参加記・ツール・AI 活用・手法の知見収集（実行中）
- 4 テーマ（上位者のプロセス / テスト・分析ツール / AI 活用 / 手法ツールボックス）で調査
- 結果は `reports/`、`AHC_PROCESS.md` に反映予定

## 2026-10-31 04:10  [実装/提出] C++ 移植・初提出・HTML 分析
- `00_base.py` を `00_base.cc` に移植（ローカル 100 seed で .py と完全一致）→ 提出 AC 1,637,876（50ケース、.py 版と同点）
  - https://atcoder.jp/contests/ahc074/submissions/80484715
- `oj submit` が問題ページのメモリ制限パースで AssertionError → `atcoder_submit.py`（oj Cookie で直接 POST）を作成して提出
- 分析を HTML 化: `python3 analyze.py --html` → `test_results/report.html`（ヘッドレス Chromium でライト/ダーク表示確認済み）
- [プロセス改善] 公式告知を確認: 提出間隔30分以上、With AI 部門は終了後1週間以内の解説投稿が GP30 条件 → RULES.md / AHC_PROCESS.md に反映

## 2026-10-31 04:20  [調査→プロセス改善] 調査レポート完成・P0 反映
- レポート: `reports/AHC 参加記 やってよかったこと.md`（調査メモ: `research_notes/`）
  - 要旨: 上位者の「効いた」は評価インフラと観察。With AI では人間が方向と採否、AI が実装と量。
    AI は同じ指標を何百回も最適化するので指標の歪みが増幅される → 評価の信頼性が律速
- 反映（P0）:
  - test.sh: **失敗 seed が 0 点として平均に入り、最小化問題で良く見えるバグ**を修正。timeout(TL×5)・TLE/90%TL 警告・
    meta.txt/ソースコピー/index.tsv・flock・FREEZE_BEST・START/IN を追加（止まらない解でタイムアウト動作を確認済み）
  - analyze.py: `--diff` に符号検定 p と判定（採用/保留/棄却・必要 seed 数）、一覧に p95/>90%TL/コメント
  - validation 入力 seed 1000–1999 を生成（`external_tools/in/1000.txt…`）
  - AHC_PROCESS.md: 時間配分（ピボット最終判断 11/6 19:00、AtCoder 環境確認 11/7）、評価プロトコル、TLE 安全策、`[指示]` ログ
- 未反映（要相談）: 役割分担の With AI 向け改訂、P1/P2（NOW.md、--worst/--groups/--pool、パラメータ規約 等）

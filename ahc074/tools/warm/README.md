# 計算 100 倍の設計と今の設計の形の比べ（2026-11-06、REVIEW_1106 の S1 の確かめ）

- 設計を作る: `run.sh <AHC_DEND> <x1|x100> <seed4>`（AHC_LOCAL=1、計画の時間の上限なし、AHC_DCACHE に設計を保存）。1 倍は 1.30、100 倍は 130。9 並列で回した（1 倍は判定機並みの反復）
- 比べる: `python3 cmp.py`（run.sh と同じ所にある dc_x1_* / dc_x100_* を読む。読み込みは tools/beyond/dcstat.py）
- 結果は LOG.md の 11/6「S1 の確かめ」

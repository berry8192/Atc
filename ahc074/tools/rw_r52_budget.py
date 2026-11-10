#!/usr/bin/env python3
"""第52回: 紙の予算 K の値段（席の模型、第45・50回と同じ費用）。
形ごとに (使う目標の数 e, 切り詰めの値段 d) の紙の一覧を作り、掘り出し×κ + 0.5·d·(自分より深い待機窓の数) を最小化（ハンガリー法）。
手数の見積もり = 0.8 × (階段の税 + 0.5 × パターンの穴/目標) + 2 × 1 注文の利用回数（出す + 戻す）。"""
import numpy as np
from scipy.optimize import linear_sum_assignment
GS, N, KAP = 14, 64, 1.25
def posc(i): return 0.5 if i < 2 else float(i)
def tax(papers, maxpos=24):
    last = N - 1
    slots = [(r, i) for r in range(GS, last + 1) for i in range(maxpos)]
    C = np.zeros((len(papers), len(slots)))
    for a, (e, d) in enumerate(papers):
        for b, (r, i) in enumerate(slots):
            C[a, b] = KAP * e * posc(i) + 0.5 * d * (last - r) - (1e6 if i < 2 else 0)
    ri, ci = linear_sum_assignment(C)
    ex = sum(papers[a][0] * posc(slots[b][1]) for a, b in zip(ri, ci)) / 256
    dm = sum(papers[a][1] * (last - slots[b][0]) for a, b in zip(ri, ci)) / 256
    return KAP * ex + 0.5 * dm, ex, dm
rows = []
# 今の 08（8 目標 6 枚 ×32）。d は第45回の実物の値、パターンの穴 6.0/目標、利用 1.5
p08 = [(e, d) for (e, d) in zip([3, 2, 2, 2, 2, 1], [0.71, 0.95, 0.95, 0.76, 0.76, 1.0]) for _ in range(32)]
rows.append(("08 (K=192)", p08, 6.0, 1.5))
# 07（4 目標 3 枚 ×64）: 重さ 2、d は B/C 並み（0.9 と仮定）、穴 6.2、利用 1.5
rows.append(("07 (K=192)", [(2, 0.9)] * 192, 6.2, 1.5))
# 専用の紙だけ（K=256 と仮定、実在しない予算）: 重さ 1、d 1、穴 0、利用 1
rows.append(("専用 K=256", [(1, 1.0)] * 256, 0.0, 1.0))
# 専用 192 枚 + 64 目標は単セル反転だけ（主なし、32 窓を反転: 1 注文 64/256×16 = 4 手）
rows.append(("専用192+主なし64", [(1, 1.0)] * 192, 0.0, 0.75))
for name, pp, holes, uses in rows:
    t, ex, dm = tax(pp)
    extra = 4.0 if "主なし" in name else 0.0
    mv = 0.8 * (t + 0.5 * holes) + 2 * uses + extra
    print(f"{name:16s} 掘り出し={ex:.2f} 切り詰めの損={dm:.2f} 税={t:.2f} 穴={holes:.1f} 利用={uses} → 見積もり {mv:.2f} 手")

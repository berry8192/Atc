#!/usr/bin/env python3
"""第50回: 「上に置いた専用の反転紙で深い窓を覆う」（D 窓）の席の模型。
深い k 窓を待機窓から外し、各 D 窓に白・黒の単セル紙を重ね順の一番上に置く。主の紙は D 窓に色を持っても
待機中は上の単セル紙に隠れるので、D 窓は切り詰めにならない（浅い窓 GS と同じ扱い、ただしパターンの穴は単セル紙で直す）。
席の模型（第45回 rw_r45_slot.two_weight と同じ費用）: Σ κ·e·位置の費用 + 0.5·d·(待機窓のうち自分より深い数)、/256。
紙の数: 主の紙 192（紙の損は別に足す: 1 枚 ≥ 0.09 手/注文、第27回）。D 窓の費用: 穴の率 h × 0.5（机上）/ 窓 / 注文。
使い方: python3 tools/rw_r50_dwin.py [kmax]"""
import sys
import numpy as np
from scipy.optimize import linear_sum_assignment

GS, N = 14, 64
dA = [0.71, 0.95, 0.95, 0.76, 0.76, 1.0]   # 第45回の切り詰めの値段（A..F）
E = [3, 2, 2, 2, 2, 1]
KAP = 1.25
def posc(i): return 0.5 if i < 2 else float(i)

def solve(k, npap=192):
    last = N - 1 - k                      # 一番深い待機窓の rank
    per = npap // 6
    papers = [x for x in range(6) for _ in range(per)]
    papers = papers[:npap]
    slots = [(r, i) for r in range(GS, last + 1) for i in range(16)]
    M = 1e6
    C = np.zeros((len(papers), len(slots)))
    for a, x in enumerate(papers):
        for b, (r, i) in enumerate(slots):
            C[a, b] = KAP * E[x] * posc(i) + 0.5 * dA[x] * (last - r) - (M if i < 2 else 0)
    ri, ci = linear_sum_assignment(C)
    ex = sum(E[papers[a]] * posc(slots[b][1]) for a, b in zip(ri, ci)) / 256
    dm = sum(dA[papers[a]] * (last - slots[b][0]) for a, b in zip(ri, ci)) / 256
    tr = sum(E[papers[a]] * (last - slots[b][0]) for a, b in zip(ri, ci)) / 256 / 1.5
    return ex, dm, tr

kmax = int(sys.argv[1]) if len(sys.argv) > 1 else 12
h = 6.0 / 50          # パターンの穴の率（1 目標・1 窓）
base = None
print("k  掘り出し 切り詰めの損(d) 机上の税  D窓の穴  合計  差(机上)  差(手, ×0.8)  紙の損(2k×0.09)  正味")
for k in range(0, kmax + 1):
    ex, dm, tr = solve(k)
    tax = KAP * ex + 0.5 * dm
    dw = k * h * 0.5 * 1.0       # D 窓の穴（机上、1 注文）
    tot = tax + dw
    if base is None: base = tot
    dd = tot - base
    loss = 2 * k * 0.09
    print(f"{k:2d}  {ex:.3f}    {dm:.3f}        {tax:.3f}    {dw:.3f}   {tot:.3f}  {dd:+.3f}   {dd*0.8:+.3f}        {loss:+.3f}         {dd*0.8+loss:+.3f}")

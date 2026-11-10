#!/usr/bin/env python3
"""第45回: 階段の「切り詰め × 掘り出し」の綱引きを、紙を独立とした席の模型で解く（下界の目安）。
席 (rank r, 区間の中の位置 i) の費用 = 位置の費用 (上 2 枚 0.5, 3 枚目から 2,3,4,..) + c × (63 − r)、重さ倍。
各 rank (14..63) に 2 枚以上。重い紙ほど安い席へ（並べ替え不等式で最適）。c を振って (切り詰め, 掘り出し) の境界を出す。"""
import sys
GS, N = 14, 64
W = [3] * 32 + [2] * 128 + [1] * 32
W.sort(reverse=True)
def posc(i): return 0.5 if i < 2 else float(i)
def solve(c):
    slots = [(posc(i) + c * (N - 1 - r), r, i) for r in range(GS, N) for i in range(2)]
    extra = sorted((posc(i) + c * (N - 1 - r), r, i) for r in range(GS, N) for i in range(2, 40))[:len(W) - len(slots)]
    sl = sorted(slots + extra)
    tr = sum(w * (N - 1 - r) for w, (s, r, i) in zip(W, sl)) / 256
    ex = sum(w * posc(i) for w, (s, r, i) in zip(W, sl)) / 256
    cap = [0] * N
    for s, r, i in sl: cap[r] += 1
    return tr, ex, cap[GS:]
pts = []
for k in range(1, 400):
    c = k * 0.0025
    tr, ex, cap = solve(c)
    pts.append((tr, ex, c, cap))
# 実物の点 (引数: 切り詰め 掘り出し) に対して、同じ切り詰め以下で最小の掘り出し
if len(sys.argv) >= 3:
    t0, e0 = float(sys.argv[1]), float(sys.argv[2])
    best = min((p for p in pts if p[0] <= t0 + 1e-9), key=lambda p: p[1])
    print(f"actual trunc={t0:.3f} expo={e0:.3f} | slot model at trunc<={t0:.2f}: expo={best[1]:.3f} (c={best[2]:.4f}, trunc={best[0]:.3f})")
    best2 = min((p for p in pts if p[1] <= e0 + 1e-9), key=lambda p: p[0])
    print(f"  slot model at expo<={e0:.3f}: trunc={best2[0]:.3f} (c={best2[2]:.4f}) cap={best2[3]}")
for tr, ex, c, cap in pts[::20]:
    print(f"c={c:.3f} trunc={tr:.3f} expo={ex:.3f} cap={cap}")

# ---- 2 つの重さ: 掘り出しの重さ e（使う目標の数）と切り詰めの値段 d（深い窓 1 つで覆えなくなる目標の数、実物から測る）----
# 費用（机上の単位）= Σ κ·e·位置の費用 + 0.5·d·(63 − r)、/256。min-cost の割り当て（各 rank の上 2 席は必ず埋める）
def two_weight(dA, kap=1.25, extra_pos=14):
    import numpy as np
    from scipy.optimize import linear_sum_assignment
    E = [3, 2, 2, 2, 2, 1]
    papers = [x for x in range(6) for _ in range(32)]
    slots = [(r, i) for r in range(GS, N) for i in range(extra_pos)]
    M = 1e6
    C = np.zeros((len(papers), len(slots)))
    for a, x in enumerate(papers):
        for b, (r, i) in enumerate(slots):
            C[a, b] = kap * E[x] * posc(i) + 0.5 * dA[x] * (N - 1 - r) - (M if i < 2 else 0)
    ri, ci = linear_sum_assignment(C)
    ex = sum(E[papers[a]] * posc(slots[b][1]) for a, b in zip(ri, ci)) / 256
    dm = sum(dA[papers[a]] * (N - 1 - slots[b][0]) for a, b in zip(ri, ci)) / 256
    rk = [[] for _ in range(6)]
    for a, b in zip(ri, ci): rk[papers[a]].append(slots[b][0])
    cap = [0] * N
    for a, b in zip(ri, ci): cap[slots[b][0]] += 1
    return ex, dm, [sum(v) / len(v) for v in rk], cap[GS:]
if len(sys.argv) >= 9:
    dA = [float(v) for v in sys.argv[3:9]]
    ex, dm, avr, cap = two_weight(dA)
    print(f"two-weight slot optimum: expo={ex:.3f} dmg={dm:.3f} desk-part={1.25*ex+0.5*dm:.3f} avgRank(A..F)={[round(v,1) for v in avr]} cap={cap}")

# 区間の色つきの掘り出しの足し (adjC) の式が、実際の最後の並べ方 (eFP - eWP) と一致するか
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from dfeat import *
def adjC(c):  # c[w][col]
    n = {w: c[w][0] + c[w][1] for w in (1, 2, 3)}
    if n[1] + n[2] + n[3] < 3: return 0.0
    wt = 3 if n[3] else (2 if n[2] else 1)
    if c[wt][0] and c[wt][1]: return 0.0
    col = 0 if c[wt][0] else 1
    if n[wt] >= 2: w1 = wt
    else:
        w1 = next(w for w in (2, 1) if w < wt and n[w])
        if c[w1][1 - col]: return 0.0
    wbs = [w for w in (3, 2, 1) if w < wt and c[w][1 - col]]
    if not wbs: return 0.0
    wb = wbs[0]
    extra = (n[wt] - 1) * (wt - wb) + sum(n[w] * (w - wb) for w in (2,) if wb < w < wt)
    return extra + 0.5 * (w1 - wb)
bad = 0; tot = 0
for i in range(30):
    for s in range(1, 9):
        tg, dc = design(f'{i:04d}', 't', s)
        GS, rank, papers, roles = dc
        segs = {}
        for k, q in enumerate(papers): segs.setdefault(q['win'], []).append(k)
        for w, ks in segs.items():
            ws = [papers[k]['wP'] for k in ks]; sw_ = sorted(ws, reverse=True)
            eW = sum(x * j for j, x in enumerate(sw_)) + (0.5 * sw_[0] - 0.5 * sw_[1] if len(ws) >= 2 else 0)
            eF = sum(x * j for j, x in enumerate(ws)) + (0.5 * ws[0] - 0.5 * ws[1] if len(ws) >= 2 else 0)
            c = {1: [0, 0], 2: [0, 0], 3: [0, 0]}
            for k in ks: c[papers[k]['wP']][(papers[k]['colr'] >> w) & 1] += 1
            tot += 1
            if abs((eF - eW) - adjC(c)) > 1e-9:
                bad += 1
                if bad <= 5: print('mismatch', i, s, w, [(papers[k]['wP'], (papers[k]['colr'] >> w) & 1) for k in ks], eF - eW, adjC(c))
print('segments', tot, 'mismatch', bad)

# 主の段 (主を一番上へ + 掘り出し) の手数を、区間の大きさ・家の状態の位置で説明する
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from dfeat import *
R = np.load(f'{D}/ptrecs_t.npy')
cols = ['i', 's', 'a', 'n', 'cost', 'rem', 'A', 'main', 'B', 'flip', 'role', 'nm', 'unc', 'uncDeep', 'h20', 'wrongHome', 'above', 'rtop', 'rbot', 'uncRank']
C = {c: R[:, j] for j, c in enumerate(cols)}
# 目標ごと: 主の紙それぞれの区間の大きさ、区間の中の重さの順位
seg = []; cur = None
for j in range(len(R)):
    k = (int(C['i'][j]), int(C['s'][j]))
    if k != cur:
        tg, dc = design(f'{k[0]:04d}', 't', k[1]); GS, rank, papers, roles = dc; cur = k
        sz = {}
        for q in papers: sz[q['win']] = sz.get(q['win'], 0) + 1
        segfirst = {}
        for kk, q in enumerate(papers): segfirst.setdefault(q['win'], kk)
        # 区間の中の、自分より重い紙の数
        heav = []
        for kk, q in enumerate(papers):
            heav.append(sum(1 for k2, q2 in enumerate(papers) if q2['win'] == q['win'] and q2['wP'] > q['wP']))
    ml = roles[int(C['a'][j])]['ml']
    s1 = [sz[papers[k]['win']] for k in ml]; h = [heav[k] for k in ml]; ab = [k - segfirst[papers[k]['win']] for k in ml]; wp = [papers[k]['wP'] for k in ml]
    seg.append([s1[-1], s1[0] if len(ml) == 2 else 0, h[-1], h[0] if len(ml) == 2 else 0, ab[-1], ab[0] if len(ml) == 2 else 0, wp[-1]])
seg = np.array(seg, float)
np.save(f'{D}/mainfeat_t.npy', seg)
n = C['n']; sw = np.sqrt(n); role = C['role'].astype(int)
def fitr2(X, y):
    X = np.column_stack(X); c, *_ = np.linalg.lstsq(X * sw[:, None], y * sw, rcond=None); r = y - X @ c
    return np.average(r ** 2, weights=n), c
rd = [np.where(role == r, 1.0, 0.0) for r in range(8)]
y = C['main']
print('main stage var %.3f' % np.average((y - np.average(y, weights=n)) ** 2, weights=n))
for nm, X in [('roles', rd), ('roles+above(home)', rd + [C['above']]), ('roles+abTop+abBot', rd + [seg[:, 4], seg[:, 5]]),
              ('roles+segsize top/bot', rd + [seg[:, 0], seg[:, 1]]), ('roles+heavier top/bot', rd + [seg[:, 2], seg[:, 3]]),
              ('roles+all', rd + [seg[:, j] for j in range(6)] + [C['rtop'], C['rbot']])]:
    v, c = fitr2(X, y); print('%-26s resid var %.3f  coef(after roles) %s' % (nm, v, np.round(c[8:], 3)))

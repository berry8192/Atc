# 目標ごとの残り (手数 - 静的な模型) を追加の特徴で説明する + 設計ごとに集計
import sys, numpy as np, os
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from load import *
from dfeat import *
from tfeat2 import tfeat2
tag = sys.argv[1] if len(sys.argv) > 1 else 't'
R = np.load(f'{D}/ptrecs_{tag}.npy')
cols = ['i', 's', 'a', 'n', 'cost', 'rem', 'A', 'main', 'B', 'flip', 'role', 'nm', 'unc', 'uncDeep', 'h20', 'wrongHome', 'above', 'rtop', 'rbot', 'uncRank']
C = {c: R[:, j] for j, c in enumerate(cols)}
f2 = f'{D}/tfeat2_{tag}.npy'
if os.path.exists(f2): F2 = np.load(f2)
else:
    F2 = []
    cur = None
    for j in range(len(R)):
        k = (int(C['i'][j]), int(C['s'][j]))
        if k != cur:
            tg, dc = design(f'{k[0]:04d}', tag, k[1]); FF = tfeat2(tg, dc); cur = k
        f = FF[int(C['a'][j])]
        F2.append([f['qs'], f['q05'], f['apot'], f['apot2'], f['uback'], f['umid']])
    F2 = np.array(F2); np.save(f2, F2)
for j, nm in enumerate(['qs', 'q05', 'apot', 'apot2', 'uback', 'umid']): C[nm] = F2[:, j]
n = C['n']; sw = np.sqrt(n)
base = [np.where(C['role'] == r, 1.0, 0.0) for r in range(8)] + [C['uncDeep'], C['uncDeep'] ** 2, C['h20'], C['above'], C['rtop'], C['rbot'] * (C['nm'] == 2)]
dk = sorted(set(zip(C['i'].astype(int), C['s'].astype(int))))
dkey = C['i'].astype(int) * 100 + C['s'].astype(int)
inputs = sorted(set(k[0] for k in dk))
ev = None
def cen(a):
    a = np.array(a, float)
    for i in inputs:
        idx = [j for j, k in enumerate(dk) if k[0] == i]; a[idx] -= a[idx].mean()
    return a
ev = cen([np.mean([v['T'] for v in load_ev(tag, f'{k[0]:04d}', k[1]).values()]) for k in dk])
def fit(extra, ycol='cost'):
    X = np.column_stack(base + extra)
    c, *_ = np.linalg.lstsq(X * sw[:, None], C[ycol] * sw, rcond=None)
    pred = X @ c
    pu = cen([pred[dkey == k[0] * 100 + k[1]].mean() for k in dk])
    cc = np.dot(pu, ev) / np.dot(pu, pu)
    r2 = 1 - np.sum((ev - cc * pu) ** 2) / np.sum(ev ** 2)
    return c, r2, cc
c, r2, cc = fit([]); print('base: ev R2=%.3f slope %.3f' % (r2, cc))
for nm in ['qs', 'q05', 'apot', 'apot2', 'uback', 'umid', 'wrongHome', 'uncRank']:
    c, r2, cc = fit([C[nm]]); print('base+%s: coef %+.4f  ev R2=%.3f slope %.3f' % (nm, c[-1], r2, cc))
c, r2, cc = fit([C['q05'], C['apot'], C['apot2'], C['uback'], C['umid']]); print('base+all: coef', np.round(c[-5:], 4), 'ev R2=%.3f' % r2)
# 設計の段の flip だけで
for nm in ['q05', 'apot', 'apot2']:
    c, r2, cc = fit([C[nm]], 'flip'); print('flip model +%s: coef %+.4f' % (nm, c[-1]))

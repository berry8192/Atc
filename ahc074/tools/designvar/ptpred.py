# 目標の模型の予測を一様の重みで集計し、ev (列 1-32) と比べる
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from load import *
tag = sys.argv[1] if len(sys.argv) > 1 else 't'
R = np.load(f'{D}/ptrecs_{tag}.npy')
cols = ['i', 's', 'a', 'n', 'cost', 'rem', 'A', 'main', 'B', 'flip', 'role', 'nm', 'unc', 'uncDeep', 'h20', 'wrongHome', 'above', 'rtop', 'rbot', 'uncRank']
C = {c: R[:, j] for j, c in enumerate(cols)}
n = C['n']; sw = np.sqrt(n)
X = np.column_stack([np.where(C['role'] == r, 1.0, 0.0) for r in range(8)] + [C['uncDeep'], C['uncDeep'] ** 2, C['h20'], C['above'], C['rtop'], C['rbot'] * (C['nm'] == 2)])
c, *_ = np.linalg.lstsq(X * sw[:, None], C['cost'] * sw, rcond=None)
pred = X @ c
dk = sorted(set(zip(C['i'].astype(int), C['s'].astype(int))))
dkey = C['i'].astype(int) * 100 + C['s'].astype(int)
inputs = sorted(set(k[0] for k in dk))
def cen(a):
    a = np.array(a, float)
    for i in inputs:
        idx = [j for j, k in enumerate(dk) if k[0] == i]; a[idx] -= a[idx].mean()
    return a
pu = cen([pred[dkey == k[0] * 100 + k[1]].mean() for k in dk])
pw = cen([np.sum((n * pred)[dkey == k[0] * 100 + k[1]]) / np.sum(n[dkey == k[0] * 100 + k[1]]) for k in dk])
pt = cen([np.sum((n * C['cost'])[dkey == k[0] * 100 + k[1]]) / np.sum(n[dkey == k[0] * 100 + k[1]]) for k in dk])
ev = cen([np.mean([v['T'] for v in load_ev(tag, f'{k[0]:04d}', k[1]).values()]) for k in dk])
desk = cen([load_design(tag, f'{k[0]:04d}', k[1])['desk'] for k in dk])
def r2(y, xs):
    M = np.column_stack(xs); cc, *_ = np.linalg.lstsq(M, y, rcond=None); return 1 - np.sum((y - M @ cc) ** 2) / np.sum(y ** 2), cc
for nm, y in [('ev', ev), ('pt', pt)]:
    for xn, xs in [('desk', [desk]), ('pred_uniform', [pu]), ('pred_nweighted', [pw]), ('desk+pred_uniform', [desk, pu])]:
        v, cc = r2(y, xs); print(f'{nm} ~ {xn}: R2={v:.3f} coef={cc}')
print('r(pu, desk)=%.3f' % np.corrcoef(pu, desk)[0, 1])

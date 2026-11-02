# ev - (目標の模型の予測) の残りと、計画の統計 (設計ごとの平均) の相関
import sys, numpy as np, glob, re
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from load import *
tag = 't'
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
# 計画の統計を全部読む
def allstats(i, s):
    acc = {}; cnt = 0
    for f in glob.glob(f'{D}/ev/{tag}_{i:04d}_{s}_*.txt'):
        for line in open(f):
            if line.startswith('O '): cnt += 1; continue
            for m in re.finditer(r'([A-Za-z0-9_/]+)=(-?[0-9][0-9.eE+-]*)', line):
                acc[m.group(1)] = acc.get(m.group(1), 0) + float(m.group(2))
    return {k: v / cnt for k, v in acc.items()}
S = [allstats(*k) for k in dk]
ev = cen([s['T'] / 1024 for s in S])
res = ev - pu
print('var ev %.5f  var res %.5f' % (np.mean(ev ** 2), np.mean(res ** 2)))
out = []
for key in S[0]:
    v = cen([s.get(key, 0) for s in S])
    if np.std(v) < 1e-12: continue
    out.append((abs(np.corrcoef(v, res)[0, 1]), key, np.corrcoef(v, res)[0, 1], np.corrcoef(v, ev)[0, 1], np.corrcoef(v, pu)[0, 1], np.std(v)))
out.sort(reverse=True)
print('stat               r(resid)  r(ev)  r(pred)  sd')
for o in out[:30]: print('%-22s %+.3f %+.3f %+.3f %.4g' % o[1:])

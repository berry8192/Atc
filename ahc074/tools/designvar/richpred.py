# 目標の模型を豊かにして、設計ごとの一様平均で ev を説明できるか
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from load import *
R = np.load(f'{D}/ptrecs_t.npy'); F2 = np.load(f'{D}/tfeat2_t.npy'); SG = np.load(f'{D}/mainfeat_t.npy')
cols = ['i', 's', 'a', 'n', 'cost', 'rem', 'A', 'main', 'B', 'flip', 'role', 'nm', 'unc', 'uncDeep', 'h20', 'wrongHome', 'above', 'rtop', 'rbot', 'uncRank']
C = {c: R[:, j] for j, c in enumerate(cols)}
for j, nm in enumerate(['qs', 'q05', 'apot', 'apot2', 'uback', 'umid']): C[nm] = F2[:, j]
for j, nm in enumerate(['szT', 'szB', 'hvT', 'hvB', 'abT', 'abB', 'wpT']): C[nm] = SG[:, j]
n = C['n']; sw = np.sqrt(n); role = C['role'].astype(int)
dk = sorted(set(zip(C['i'].astype(int), C['s'].astype(int))))
dkey = C['i'].astype(int) * 100 + C['s'].astype(int)
inputs = sorted(set(k[0] for k in dk))
def cen(a):
    a = np.array(a, float)
    for i in inputs:
        idx = [j for j, k in enumerate(dk) if k[0] == i]; a[idx] -= a[idx].mean()
    return a
ev = cen([np.mean([v['T'] for v in load_ev('t', f'{k[0]:04d}', k[1]).values()]) for k in dk])
desk = cen([load_design('t', f'{k[0]:04d}', k[1])['desk'] for k in dk])
idx = [np.nonzero(dkey == k[0] * 100 + k[1])[0] for k in dk]
rd = [np.where(role == r, 1.0, 0.0) for r in range(8)]
base = rd + [C['uncDeep'], C['uncDeep'] ** 2, C['h20'], C['above'], C['rtop'], C['rbot'] * (C['nm'] == 2)]
mainx = [C['szT'], C['szB'], C['hvT'], C['hvB'], C['abT'], C['abB']]
inter = [np.where(role == r, C['uncDeep'], 0) for r in range(8)]
# 半分の設計で当てはめ、もう半分で確かめる (入力で分ける)
trainI = set(inputs[::2])
tr = np.isin(C['i'].astype(int), list(trainI))
def run(name, X, ycol='cost'):
    X = np.column_stack(X); y = C[ycol]
    out = {}
    for part, m in [('all', np.ones(len(y), bool)), ('cv', tr)]:
        c, *_ = np.linalg.lstsq(X[m] * sw[m, None], y[m] * sw[m], rcond=None)
        pred = X @ c
        pu = cen([pred[ix].mean() for ix in idx])
        if part == 'cv':
            te = np.array([k[0] not in trainI for k in dk])
            yy, pp = ev[te], pu[te]
        else: yy, pp = ev, pu
        b = np.dot(pp, yy) / np.dot(pp, pp)
        out[part] = (1 - np.sum((yy - b * pp) ** 2) / np.sum(yy ** 2), b)
    print('%-28s R2 all=%.3f (slope %.2f)  R2 held-out inputs=%.3f (slope %.2f)' % (name, *out['all'], *out['cv']))
run('base', base)
run('base+main feats', base + mainx)
run('base+main+q05+apot', base + mainx + [C['q05'], C['apot'], C['apot2']])
run('base+main+q05+apot+inter', base + mainx + [C['q05'], C['apot'], C['apot2']] + inter)
b = np.dot(desk, ev) / np.dot(desk, desk); print('desk R2=%.3f' % (1 - np.sum((ev - b * desk) ** 2) / np.sum(ev ** 2)))

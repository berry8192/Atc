# 設計の単位の特徴 (stderr + 掘り出しの式の変種 + 区間の形) で、desk に足して効くものを交差検証で探す (任意の tag)
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from load import *
from dfeat import *
from expo import expo_variants
tag = sys.argv[1]
rows = []
for i in range(30):
    for s in range(1, 9):
        x = load_design(tag, f'{i:04d}', s); e = load_ev(tag, f'{i:04d}', s)
        if x is None or not e or x['fb']: continue
        tg, dc = design(f'{i:04d}', tag, s)
        v = expo_variants(dc); v.update(x); v['ev'] = np.mean([o['T'] for o in e.values()]); v['i'] = i
        c = np.array(x['cap']); v['capFront10'] = c[:10].sum(); v['capVar'] = c.var(); v['capMax'] = c.max()
        rows.append(v)
inputs = sorted(set(r['i'] for r in rows))
def cen(f):
    a = np.array([r[f] for r in rows], float)
    for i in inputs:
        ix = [j for j, r in enumerate(rows) if r['i'] == i]; a[ix] -= a[ix].mean()
    return a
ev = cen('ev')
groups = [set(inputs[j::5]) for j in range(5)]
def cv(fs):
    A = np.column_stack([cen(f) for f in fs]); pred = np.zeros(len(ev))
    for g in groups:
        te = np.array([r['i'] in g for r in rows]); c, *_ = np.linalg.lstsq(A[~te], ev[~te], rcond=None); pred[te] = A[te] @ c
    return 1 - np.sum((ev - pred) ** 2) / np.sum(ev ** 2)
feats = ['deskFlips', 'deskExpo', 'eF', 'eFP', 'adjCost', 'groupObj', 'avgSupp', 'repCost', 'expFix', 'shErr', 'grpPen', 'obj1', 'nS1', 'n5nGain', 'rk1', 'rk2', 'rk3', 'multi', 'holes', 'capFront10', 'capVar', 'capMax', 'unc', 'inf']
b0 = cv(['desk']); print(f'{tag}: CV R2 desk = {b0:.3f}')
res = sorted([(cv(['desk', f]) - b0, f) for f in feats], reverse=True)
print('  add to desk:', ' '.join(f'{f} {d:+.3f}' for d, f in res[:8]))
sel = ['desk']; cur = b0
for step in range(5):
    best = max((cv(sel + [f]), f) for f in feats if f not in sel)
    if best[0] - cur < 0.005: break
    sel.append(best[1]); cur = best[0]; print('  forward:', '+'.join(sel), f'CV R2 {cur:.3f}')

# 設計間のばらつきと、設計のときの値での説明
# usage: python3 anal.py <tag> [inputs a-b] [seeds 1-8] [--excl-fb]
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from load import *
tag = sys.argv[1]
ia, ib = map(int, (sys.argv[2] if len(sys.argv) > 2 else '0-29').split('-'))
sa, sb = map(int, (sys.argv[3] if len(sys.argv) > 3 else '1-8').split('-'))
exfb = '--excl-fb' in sys.argv
rows = []  # (i, s, design dict, ev dict)
for i in range(ia, ib + 1):
    for s in range(sa, sb + 1):
        x = load_design(tag, f'{i:04d}', s); e = load_ev(tag, f'{i:04d}', s)
        if x is None or not e: continue
        rows.append((i, s, x, e))
# 共通の注文の列
inputs = sorted(set(r[0] for r in rows))
O = None
for r in rows:
    k = set(r[3].keys()); O = k if O is None else O & k
O = sorted(O)
print(f'designs={len(rows)} inputs={len(inputs)} ordseeds={len(O)}  E>0 runs={sum(1 for r in rows for o in O if r[3][o]["E"]>0)}')
fbl = [(r[0], r[1]) for r in rows if r[2]['fb']]
print('SHX fallback designs:', fbl, [round(np.mean([r[3][o]['T'] for o in O]), 3) for r in rows if r[2]['fb']])
if exfb: rows = [r for r in rows if not r[2]['fb']]
# 2 元の分解 (入力ごと): y[d, o] = mu + a_d + b_o + e
resid = []; dv = []; perinp = []
Y = {}
for i in inputs:
    rr = [r for r in rows if r[0] == i]
    if len(rr) < 2: continue
    M = np.array([[r[3][o]['T'] for o in O] for r in rr])
    rm = M.mean(1); cm = M.mean(0); gm = M.mean()
    E = M - rm[:, None] - cm[None, :] + gm
    S, Oo = M.shape
    ve = (E ** 2).sum() / ((S - 1) * (Oo - 1))
    resid.append((ve, (S - 1) * (Oo - 1)))
    vr = rm.var(ddof=1)
    perinp.append((i, gm, np.sqrt(vr), np.sqrt(max(0, vr - ve / Oo)), np.sqrt(ve), M.std(1, ddof=1).mean()))
    for r, y in zip(rr, rm): Y[(r[0], r[1])] = y
ve = sum(v * d for v, d in resid) / sum(d for v, d in resid)
print(f'interaction (design x orderstream) sd per run = {np.sqrt(ve):.4f}  -> noise sd of design mean = {np.sqrt(ve/len(O)):.4f}')
print(f'raw per-run sd (orderstream, within design) avg = {np.mean([p[5] for p in perinp]):.4f}')
vr_all = np.mean([p[2] ** 2 for p in perinp])
print(f'within-input sd of design means = {np.sqrt(vr_all):.4f}, minus noise -> true design sd = {np.sqrt(max(0, vr_all - ve/len(O))):.4f}')
print(f'mean over all = {np.mean([p[1] for p in perinp]):.4f}')
if '--perinp' in sys.argv:
    for p in perinp: print('  inp %04d mean %.3f sd_means %.4f true %.4f' % (p[0], p[1], p[2], p[3]))
# 回帰: 入力ごとに中心化
feats = ['groupObj', 'desk', 'deskFlips', 'deskExpo', 'unc', 'shErr', 'inf', 'avgSupp', 'grpPen', 'obj1', 'obj0', 'repCost', 'holes', 'tgtWithHole', 'multi', 'expFix', 'req', 'nS1', 'n5nSwaps', 'n5nGain', 'rk3', 'rk2', 'rk1', 'groupIt', 'SAit', 'GS', 'Town']
evf = ['baseLen', 'b0rem', 'b0A', 'b0main', 'b0B', 'b0flip', 'flipDeep', 'gMainExp', 'gRem', 'L2A', 'holeOrders', 'fixMoves', 'endPainted']
keys = [(r[0], r[1]) for r in rows if (r[0], r[1]) in Y]
rd = {(r[0], r[1]): r for r in rows}
def cen(vals):
    v = np.array(vals, float); out = v.copy()
    for i in inputs:
        idx = [j for j, k in enumerate(keys) if k[0] == i]
        if idx: out[idx] -= v[idx].mean()
    return out
y = cen([Y[k] for k in keys])
dof = len(keys) - len(inputs)
noise_frac = (ve / len(O)) / (np.sum(y ** 2) / dof)
print(f'within-input var(y)={np.sum(y**2)/dof:.5f}, noise part={ve/len(O):.5f} ({noise_frac*100:.0f}%) -> max explainable R2 ~ {1-noise_frac:.2f}')
print('single-feature within-input correlation (r), slope:')
X = {}
for f in feats:
    try: X[f] = cen([rd[k][2][f] for k in keys])
    except KeyError: continue
for f in evf:
    try: X['ev_' + f] = cen([np.mean([rd[k][3][o][f] for o in O]) for k in keys])
    except KeyError: continue
for f, x in X.items():
    if np.std(x) == 0: continue
    r = np.corrcoef(x, y)[0, 1]; b = np.dot(x, y) / np.dot(x, x)
    print(f'  {f:14s} r={r:+.3f}  r2={r*r:.3f}  slope={b:+.4g}  sd_x={np.sqrt(np.sum(x**2)/dof):.4g}')
def ols(fs):
    A = np.column_stack([X[f] for f in fs])
    c, *_ = np.linalg.lstsq(A, y, rcond=None)
    res = y - A @ c
    r2 = 1 - np.sum(res ** 2) / np.sum(y ** 2)
    adj = 1 - (np.sum(res ** 2) / (dof - len(fs))) / (np.sum(y ** 2) / dof)
    return r2, adj, c, res
for fs in [['groupObj'], ['desk'], ['groupObj', 'desk'], ['groupObj', 'deskFlips', 'deskExpo'], ['groupObj', 'deskFlips', 'deskExpo', 'unc', 'shErr', 'avgSupp'],
           ['groupObj', 'deskFlips', 'deskExpo', 'unc', 'shErr', 'avgSupp', 'grpPen', 'repCost', 'expFix', 'holes', 'nS1', 'rk3', 'rk2', 'rk1']]:
    fs = [f for f in fs if f in X]
    r2, adj, c, res = ols(fs)
    print(f'OLS {"+".join(fs)}: R2={r2:.3f} adjR2={adj:.3f} coef=' + ' '.join(f'{v:+.4g}' for v in c) + f'  resid sd={np.sqrt(np.sum(res**2)/(dof-len(fs))):.4f}')

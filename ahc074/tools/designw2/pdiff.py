# 同じ設計を 2 つの計画で回した差を、設計の値で回帰する: pdiff.py tagA tagB feat... [-s 1-16]
#   d = T(tagB) - T(tagA)。入力ごとに平均を引く。設計の値は tagA の log から
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designw2/py')
from load import *
def rng(s): a, b = s.split('-'); return list(range(int(a), int(b) + 1))
args = sys.argv[1:]; S = rng('1-16'); O = rng('1-16'); feats = []; tags = []; ys = 'T'
k = 0
while k < len(args):
    if args[k] == '-s': S = rng(args[k + 1]); k += 2
    elif args[k] == '-y': ys = args[k + 1]; k += 2
    elif args[k].startswith('+'): tags.append(args[k][1:]); k += 1
    else: feats.append(args[k]); k += 1
A, B = tags
rows = []
for i in range(30):
    for s in S:
        x = load_design(A, f'{i:04d}', s); ea = load_ev(A, f'{i:04d}', s); eb = load_ev(B, f'{i:04d}', s)
        if x is None or x['fb'] or not all(o in ea and o in eb for o in O): continue
        if ys == 'T': x['d'] = np.mean([eb[o]['T'] - ea[o]['T'] for o in O])
        else: x['d'] = np.mean([eb[o][ys] - ea[o][ys] for o in O]); x['ya'] = np.mean([ea[o][ys] for o in O]); x['yb'] = np.mean([eb[o][ys] for o in O])
        x['inp'] = i; rows.append(x)
y = np.array([r['d'] for r in rows]); print(f'n={len(rows)} mean d={y.mean():+.4f} ±{y.std(ddof=1)/np.sqrt(len(y)):.4f}')
if ys != 'T': print(f'  mean {ys}: A {np.mean([r["ya"] for r in rows]):.4f} B {np.mean([r["yb"] for r in rows]):.4f}')
X = np.array([[r[f] for f in feats] for r in rows], float); g = np.array([r['inp'] for r in rows])
for a in np.unique(g):
    m = g == a; y[m] -= y[m].mean(); X[m] -= X[m].mean(0)
b, *_ = np.linalg.lstsq(X, y, rcond=None)
res = y - X @ b; n, p = X.shape; s2 = res @ res / (n - p - 30); cov = s2 * np.linalg.inv(X.T @ X)
print(f'  R2={1 - res.var() / y.var():.3f} sd(d within)={y.std():.4f}')
for f, bb, se in zip(feats, b, np.sqrt(np.diag(cov))): print(f'  {f:10s} {bb:+.5f} ±{se:.5f}')

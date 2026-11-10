# 設計の単位の回帰 (入力ごとに平均を引いて): reg.py tag [-s 1-8] [-o 1-16] feat1 feat2 ...
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designw2/py')
from load import *
def rng(s): a, b = s.split('-'); return list(range(int(a), int(b) + 1))
args = sys.argv[1:]; S = rng('1-8'); O = rng('1-16'); tags = []; feats = []
k = 0
while k < len(args):
    if args[k] == '-s': S = rng(args[k + 1]); k += 2
    elif args[k] == '-o': O = rng(args[k + 1]); k += 2
    elif args[k].startswith('+'): tags.append(args[k][1:]); k += 1
    else: feats.append(args[k]); k += 1
rows = []
for tag in tags:
    for i in range(30):
        for s in S:
            x = load_design(tag, f'{i:04d}', s); e = load_ev(tag, f'{i:04d}', s)
            if x is None or x['fb'] or not all(o in e for o in O): continue
            x['T'] = np.mean([e[o]['T'] for o in O]); x['inp'] = i; x['tag'] = tag
            rows.append(x)
y = np.array([r['T'] for r in rows]); X = np.array([[r[f] for f in feats] for r in rows], float); g = np.array([r['inp'] for r in rows])
for a in np.unique(g):
    m = g == a; y[m] -= y[m].mean(); X[m] -= X[m].mean(0)
b, *_ = np.linalg.lstsq(X, y, rcond=None)
res = y - X @ b; r2 = 1 - res.var() / y.var()
n, p = X.shape; s2 = res @ res / (n - p - 30); cov = s2 * np.linalg.inv(X.T @ X)
print(f'n={n} R2={r2:.3f} sd(y)={y.std():.4f}')
for f, bb, se, sx in zip(feats, b, np.sqrt(np.diag(cov)), X.std(0)): print(f"  {f:10s} {bb:+.5f} ±{se:.5f}  x256 {bb*256:+.3f} ±{se*256:.3f}  (sd within {sx:.4f})")

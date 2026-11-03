# 版・つまみの水準どうしの比べ: 同じ入力・同じ乱数の設計を対にして、注文の列の平均の差
# usage: cmp.py base tag1 tag2 ... [-s 1-8] [-o 1-16] [-i 0-29]
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designw2/py')
from load import *
def rng(s): a, b = s.split('-'); return list(range(int(a), int(b) + 1))
args = sys.argv[1:]; S = rng('1-8'); O = rng('1-16'); I = rng('0-29'); tags = []
k = 0
while k < len(args):
    if args[k] == '-s': S = rng(args[k + 1]); k += 2
    elif args[k] == '-o': O = rng(args[k + 1]); k += 2
    elif args[k] == '-i': I = rng(args[k + 1]); k += 2
    else: tags.append(args[k]); k += 1
def vals(tag):
    out = {}
    for i in I:
        for s in S:
            x = load_design(tag, f'{i:04d}', s); e = load_ev(tag, f'{i:04d}', s)
            if x is None or not all(o in e for o in O): continue
            out[(i, s)] = (np.mean([e[o]['T'] for o in O]), x, sum(e[o]['E'] > 0 for o in O))
    return out
F = ['desk', 'deskFlips', 'deskExpo', 'unc', 'shErr', 'groupObj', 'repCost', 'holes', 'expFix', 'nS1']
base = tags[0]; B = vals(base)
print(f'{base}: n={len(B)} mean={np.mean([v[0] for v in B.values()]):.4f} desk={np.mean([v[1]["desk"] for v in B.values()]):.4f} fb={sum(v[1]["fb"] for v in B.values())} Eruns={sum(v[2] for v in B.values())}')
for tag in tags[1:]:
    T = vals(tag)
    ks = [k for k in B if k in T]
    if not ks: print(tag, 'no data'); continue
    ks2 = [k for k in ks if not T[k][1]['fb'] and not B[k][1]['fb']]
    d = np.array([T[k][0] - B[k][0] for k in ks]); d2 = np.array([T[k][0] - B[k][0] for k in ks2])
    fd = {f: np.mean([(T[k][1].get(f) or 0) - (B[k][1].get(f) or 0) for k in ks2]) for f in F}
    print(f'{tag}: n={len(ks)} mean={np.mean([T[k][0] for k in ks]):.4f} diff={d.mean():+.4f} ±{d.std(ddof=1)/np.sqrt(len(d)):.4f} '
          f'exfb={d2.mean():+.4f} ±{d2.std(ddof=1)/np.sqrt(len(d2)):.4f} fb={sum(T[k][1]["fb"] for k in ks)} Eruns={sum(T[k][2] for k in ks)} | '
          + ' '.join(f'{f} {fd[f]:+.3f}' for f in F))

# 版・反復の水準どうしの比べ: 同じ入力・同じ乱数の設計を対にして、注文の列 1..16 の平均の差
# usage: cmp.py base tag1 tag2 ...
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from load import *
O = list(range(1, 17))
def vals(tag):
    out = {}
    for i in range(30):
        for s in range(1, 9):
            x = load_design(tag, f'{i:04d}', s); e = load_ev(tag, f'{i:04d}', s)
            if x is None or not all(o in e for o in O): continue
            out[(i, s)] = (np.mean([e[o]['T'] for o in O]), x)
    return out
base = sys.argv[1]; B = vals(base)
print(f'{base}: n={len(B)} mean={np.mean([v[0] for v in B.values()]):.4f} desk={np.mean([v[1]["desk"] for v in B.values()]):.4f} fb={sum(v[1]["fb"] for v in B.values())}')
for tag in sys.argv[2:]:
    T = vals(tag)
    ks = [k for k in B if k in T]
    d = np.array([T[k][0] - B[k][0] for k in ks])
    # 入力ごとの平均の差 (入力の中の設計の対は独立なので、対の差の標準誤差でよい)
    di = {}
    for k, v in zip(ks, d): di.setdefault(k[0], []).append(v)
    dm = np.array([np.mean(v) for v in di.values()])
    fbs = sum(T[k][1]['fb'] for k in ks)
    # 戻す道の設計を両方から除いた差
    ks2 = [k for k in ks if not T[k][1]['fb'] and not B[k][1]['fb']]
    d2 = np.array([T[k][0] - B[k][0] for k in ks2])
    print(f'{tag}: n={len(ks)} mean={np.mean([T[k][0] for k in ks]):.4f}  diff={d.mean():+.4f} ±{d.std(ddof=1)/np.sqrt(len(d)):.4f} (per-input se {dm.std(ddof=1)/np.sqrt(len(dm)):.4f})  '
          f'excl-fb diff={d2.mean():+.4f} ±{d2.std(ddof=1)/np.sqrt(len(d2)):.4f} fb={fbs}  desk {np.mean([T[k][1]["desk"] for k in ks]) - np.mean([B[k][1]["desk"] for k in ks]):+.4f}  '
          f'groupObj {np.mean([T[k][1]["groupObj"] for k in ks]) - np.mean([B[k][1]["groupObj"] for k in ks]):+.3f}  within-input sd {np.sqrt(np.mean([np.var([T[k][0] for k in ks if k[0]==i], ddof=1) for i in di])):.4f}')

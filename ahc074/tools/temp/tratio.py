# 基準との時間の比 (設計ごとの比の平均): tratio.py base tag1 tag2 ...
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/temp/py')
from load import *
def tg(tag):
    o = {}
    for i in range(30):
        for s in range(1, 17):
            x = load_design(tag, f'{i:04d}', s)
            if x and 'tGroup' in x and 'groupIt' in x: o[(i, s)] = (x['tGroup'], x['tPark'], x['groupIt'], x['SAit'])
    return o
B = tg(sys.argv[1])
for t in sys.argv[2:]:
    T = tg(t); ks = [k for k in B if k in T]
    g = np.array([(T[k][0] / T[k][2]) / (B[k][0] / B[k][2]) for k in ks]); p = np.array([(T[k][1] / T[k][3]) / (B[k][1] / B[k][3]) for k in ks])
    print(f'{t}: n={len(ks)} group ns/it ratio {g.mean():.3f}  park ns/it ratio {p.mean():.3f}')

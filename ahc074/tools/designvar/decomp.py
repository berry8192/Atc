# 設計間の差を、計画の段ごとの手数に分ける (入力ごとに中心化)
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from load import *
tag = sys.argv[1] if len(sys.argv) > 1 else 't'
rows = []
for i in range(30):
    for s in range(1, 9):
        x = load_design(tag, f'{i:04d}', s); e = load_ev(tag, f'{i:04d}', s)
        if x is None or not e or x['fb']: continue
        rows.append((i, s, x, e))
O = sorted(set.intersection(*[set(r[3].keys()) for r in rows]))
inputs = sorted(set(r[0] for r in rows))
def cen(v):
    v = np.array(v, float); out = v.copy()
    for i in inputs:
        idx = [j for j, r in enumerate(rows) if r[0] == i]; out[idx] -= v[idx].mean()
    return out
def evm(f): return cen([np.mean([r[3][o][f] for o in O]) for r in rows])
y = evm('T')
comp = {k: evm(k) for k in ['b0rem', 'b0A', 'b0main', 'b0B', 'b0flip', 'baseLen', 'gMainExp', 'gRem', 'flipDeep', 'L2A', 'fixMoves', 'endPainted']}
comp['final-base'] = y - comp['baseLen']
desk = cen([r[2]['desk'] for r in rows]); dF = cen([r[2]['deskFlips'] for r in rows]); dE = cen([r[2]['deskExpo'] for r in rows])
b = np.dot(desk, y) / np.dot(desk, desk); res = y - b * desk
print('var(y)=%.5f  var(resid after desk)=%.5f' % (np.mean(y**2), np.mean(res**2)))
print('component        share of var(y)   share of var(resid)   sd      r(desk)  r(deskFlips) r(deskExpo)')
for k in ['b0rem', 'b0A', 'b0main', 'b0B', 'b0flip', 'final-base', 'gMainExp', 'gRem', 'flipDeep', 'L2A', 'fixMoves', 'endPainted']:
    c = comp[k]
    print('%-14s %8.3f %18.3f %12.4f %8.3f %8.3f %8.3f' % (k, np.dot(c, y) / np.dot(y, y), np.dot(c, res) / np.dot(res, res), np.std(c), np.corrcoef(c, desk)[0, 1], np.corrcoef(c, dF)[0, 1], np.corrcoef(c, dE)[0, 1]))

# 段ごとの目標の模型 → 設計ごとの残り (入力の中) の分散が、どの段にあるか
import sys, numpy as np
D = '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar'
tag = sys.argv[1] if len(sys.argv) > 1 else 't'
R = np.load(f'{D}/ptrecs_{tag}.npy')
cols = ['i', 's', 'a', 'n', 'cost', 'rem', 'A', 'main', 'B', 'flip', 'role', 'nm', 'unc', 'uncDeep', 'h20', 'wrongHome', 'above', 'rtop', 'rbot', 'uncRank']
C = {c: R[:, j] for j, c in enumerate(cols)}
C['other'] = C['cost'] - C['rem'] - C['A'] - C['main'] - C['B'] - C['flip']
n = C['n']
X = [np.where(C['role'] == r, 1.0, 0.0) for r in range(8)] + [C['uncDeep'], C['uncDeep'] ** 2, C['h20'], C['above'], C['rtop'], C['rbot'] * (C['nm'] == 2)]
X = np.column_stack(X)
dk = sorted(set(zip(C['i'].astype(int), C['s'].astype(int))))
dkey = C['i'].astype(int) * 100 + C['s'].astype(int)
inputs = sorted(set(C['i'].astype(int)))
def agg(v):
    out = {}
    for k in dk:
        m = dkey == k[0] * 100 + k[1]; out[k] = np.sum(n[m] * v[m]) / np.sum(n[m])
    a = np.array([out[k] for k in dk])
    for i in inputs:
        idx = [j for j, k in enumerate(dk) if k[0] == i]; a[idx] -= a[idx].mean()
    return a
tot = agg(C['cost'])
print('within-input var of design mean cost (pt runs) = %.5f' % np.mean(tot ** 2))
sw = np.sqrt(n)
print('stage     var(agg)  share(cov with total)  var(agg resid after per-target model)  share of total resid')
resid_tot = None
store = {}
for st in ['rem', 'A', 'main', 'B', 'flip', 'other', 'cost']:
    yv = C[st]
    c, *_ = np.linalg.lstsq(X * sw[:, None], yv * sw, rcond=None)
    res = yv - X @ c
    a = agg(yv); ar = agg(res); store[st] = (a, ar, c)
for st in ['rem', 'A', 'main', 'B', 'flip', 'other']:
    a, ar, c = store[st]
    print('%-6s %9.5f %10.3f %18.5f %18.3f   coef uncDeep=%+.3f h20=%+.3f above=%+.3f' % (st, np.mean(a ** 2), np.dot(a, tot) / np.dot(tot, tot), np.mean(ar ** 2), np.dot(ar, store['cost'][1]) / np.dot(store['cost'][1], store['cost'][1]), c[8], c[10], c[11]))
a, ar, c = store['cost']
print('cost   var(agg resid)=%.5f (= %.0f%% of var); noise of pt mean ~ %.5f' % (np.mean(ar ** 2), 100 * np.mean(ar ** 2) / np.mean(tot ** 2), 0.105 ** 2 / 16))
np.save(f'{D}/ptresid_{tag}.npy', np.array([[k[0], k[1], store['cost'][1][j], store['flip'][1][j], store['rem'][1][j], store['A'][1][j], store['main'][1][j], tot[j]] for j, k in enumerate(dk)]))

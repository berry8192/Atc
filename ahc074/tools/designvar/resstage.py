import sys, numpy as np
D = '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar'
R = np.load(f'{D}/ptrecs_t.npy'); F2 = np.load(f'{D}/tfeat2_t.npy')
cols = ['i', 's', 'a', 'n', 'cost', 'rem', 'A', 'main', 'B', 'flip', 'role', 'nm', 'unc', 'uncDeep', 'h20', 'wrongHome', 'above', 'rtop', 'rbot', 'uncRank']
C = {c: R[:, j] for j, c in enumerate(cols)}
for j, nm in enumerate(['qs', 'q05', 'apot', 'apot2', 'uback', 'umid']): C[nm] = F2[:, j]
n = C['n']; sw = np.sqrt(n)
role = C['role'].astype(int)
base = [np.where(role == r, 1.0, 0.0) for r in range(8)] + [C['uncDeep'], C['uncDeep'] ** 2, C['h20'], C['above'], C['rtop'], C['rbot'] * (C['nm'] == 2)]
rich = list(base) + [C['q05'], C['apot'], C['apot2']] + [np.where(role == r, C['uncDeep'], 0) for r in range(8)] + [np.where(role == r, C['above'], 0) for r in range(8)] + [np.where(role == r, C['rtop'], 0) for r in range(8)]
def fit(X, y):
    X = np.column_stack(X); c, *_ = np.linalg.lstsq(X * sw[:, None], y * sw, rcond=None); return y - X @ c
tot = fit(base, C['cost'])
print('per-target resid var: base %.3f' % np.average(tot ** 2, weights=n))
rr = fit(rich, C['cost']); print('rich %.3f (noise ~0.083)' % np.average(rr ** 2, weights=n))
for st in ['rem', 'A', 'main', 'B', 'flip']:
    r = fit(base, C[st])
    print('%-5s resid var %.3f  share of cost-resid %.3f' % (st, np.average(r ** 2, weights=n), np.average(r * tot, weights=n) / np.average(tot ** 2, weights=n)))

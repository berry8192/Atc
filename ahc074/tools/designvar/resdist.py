# 目標ごとの残りの散らばり: 設計の残りは少数の目標から来るか、全体に薄く広がるか
import sys, numpy as np
D = '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar'
R = np.load(f'{D}/ptrecs_t.npy')
cols = ['i', 's', 'a', 'n', 'cost', 'rem', 'A', 'main', 'B', 'flip', 'role', 'nm', 'unc', 'uncDeep', 'h20', 'wrongHome', 'above', 'rtop', 'rbot', 'uncRank']
C = {c: R[:, j] for j, c in enumerate(cols)}
n = C['n']; sw = np.sqrt(n)
X = np.column_stack([np.where(C['role'] == r, 1.0, 0.0) for r in range(8)] + [C['uncDeep'], C['uncDeep'] ** 2, C['h20'], C['above'], C['rtop'], C['rbot'] * (C['nm'] == 2)])
c, *_ = np.linalg.lstsq(X * sw[:, None], C['cost'] * sw, rcond=None)
res = C['cost'] - X @ c
dkey = C['i'].astype(int) * 100 + C['s'].astype(int)
# 目標ごとの残りの分散 = 測りの誤差 (1 目標あたり約 64 回の平均) + 本当の目標ごとの残り
# 測りの誤差: 1 注文の手数の分散 / n。1 注文の分散は pt の sumsq から
print('per-target resid sd %.3f, mean n %.1f' % (res.std(), n.mean()))
# 役ごと
for r in range(8):
    m = C['role'] == r; print('role %d resid mean %+.3f sd %.3f  flip %.2f main %.2f' % (r, res[m].mean(), res[m].std(), C['flip'][m].mean(), C['main'][m].mean()))
# 設計の残りの平均に、残りの大きい目標がどれだけ寄与するか
keys = sorted(set(dkey))
dm = np.array([res[dkey == k].mean() for k in keys])
ii = np.array([k // 100 for k in keys])
for i in set(ii): dm[ii == i] -= dm[ii == i].mean()
print('design-level resid sd (within input) %.4f' % dm.std())
# 目標の数で割った寄与: 上位 13 個 (5%) の目標を除いた平均の残り
dm2 = []
for k in keys:
    r = res[dkey == k]; o = np.argsort(-np.abs(r)); dm2.append(np.delete(r, o[:13]).mean())
dm2 = np.array(dm2)
for i in set(ii): dm2[ii == i] -= dm2[ii == i].mean()
print('after dropping 5%% largest |resid| targets: sd %.4f, corr with full %.3f' % (dm2.std(), np.corrcoef(dm, dm2)[0, 1]))
# ブロックごと

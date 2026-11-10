# 設計の単位の特徴 (目標の特徴の平均・区間の大きさの形など) を desk に 1 つずつ足して、入力で分けた交差検証で効くかを見る
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from load import *
R = np.load(f'{D}/ptrecs_t.npy'); F2 = np.load(f'{D}/tfeat2_t.npy'); SG = np.load(f'{D}/mainfeat_t.npy')
cols = ['i', 's', 'a', 'n', 'cost', 'rem', 'A', 'main', 'B', 'flip', 'role', 'nm', 'unc', 'uncDeep', 'h20', 'wrongHome', 'above', 'rtop', 'rbot', 'uncRank']
C = {c: R[:, j] for j, c in enumerate(cols)}
for j, nm in enumerate(['qs', 'q05', 'apot', 'apot2', 'uback', 'umid']): C[nm] = F2[:, j]
for j, nm in enumerate(['szT', 'szB', 'hvT', 'hvB', 'abT', 'abB', 'wpT']): C[nm] = SG[:, j]
C['apot>=2'] = (C['apot'] >= 2).astype(float); C['apot>=3'] = (C['apot'] >= 3).astype(float)
C['uncDeep2'] = C['uncDeep'] ** 2; C['h20>0'] = (C['h20'] > 0).astype(float)
C['unc_r7'] = np.where(C['role'] == 7, C['uncDeep'], 0); C['unc_r012'] = np.where(C['role'] <= 2, C['uncDeep'], 0); C['unc_r3456'] = np.where((C['role'] >= 3) & (C['role'] <= 6), C['uncDeep'], 0)
C['ab_r7'] = np.where(C['role'] == 7, C['above'], 0)
dk = sorted(set(zip(C['i'].astype(int), C['s'].astype(int))))
dkey = C['i'].astype(int) * 100 + C['s'].astype(int)
idx = [np.nonzero(dkey == k[0] * 100 + k[1])[0] for k in dk]
inputs = sorted(set(k[0] for k in dk))
def cen(a):
    a = np.array(a, float)
    for i in inputs:
        ix = [j for j, k in enumerate(dk) if k[0] == i]; a[ix] -= a[ix].mean()
    return a
ev = cen([np.mean([v['T'] for v in load_ev('t', f'{k[0]:04d}', k[1]).values()]) for k in dk])
DS = [load_design('t', f'{k[0]:04d}', k[1]) for k in dk]
X = {}
for f in ['desk', 'deskFlips', 'deskExpo', 'groupObj', 'avgSupp', 'repCost', 'expFix', 'shErr', 'grpPen', 'obj1', 'nS1', 'n5nGain', 'rk1', 'rk2', 'rk3', 'multi', 'holes']:
    X[f] = cen([d[f] for d in DS])
# 区間の大きさの形
caps = [np.array(d['cap']) for d in DS]
X['capVar'] = cen([c.var() for c in caps]); X['capMax'] = cen([c.max() for c in caps]); X['capPairs'] = cen([(c * (c - 1) / 2).sum() for c in caps])
X['capFront10'] = cen([c[:10].sum() for c in caps]); X['capBack10'] = cen([c[-10:].sum() for c in caps])
for f in ['uncDeep', 'uncDeep2', 'h20', 'h20>0', 'above', 'rtop', 'rbot', 'q05', 'apot', 'apot2', 'apot>=2', 'apot>=3', 'uback', 'umid', 'szT', 'szB', 'hvT', 'hvB', 'abT', 'abB', 'unc_r7', 'unc_r012', 'unc_r3456', 'ab_r7', 'wrongHome', 'uncRank']:
    X['m_' + f] = cen([C[f][ix].mean() for ix in idx])
groups = [set(inputs[j::5]) for j in range(5)]
def cvr2(fs):
    A = np.column_stack([X[f] for f in fs]); pred = np.zeros(len(ev))
    for g in groups:
        te = np.array([k[0] in g for k in dk])
        c, *_ = np.linalg.lstsq(A[~te], ev[~te], rcond=None); pred[te] = A[te] @ c
    return 1 - np.sum((ev - pred) ** 2) / np.sum(ev ** 2)
b0 = cvr2(['desk'])
print('CV R2 desk = %.3f' % b0)
res = []
for f in X:
    if f == 'desk': continue
    res.append((cvr2(['desk', f]) - b0, f, np.corrcoef(X[f], ev)[0, 1], np.corrcoef(X[f], X['desk'])[0, 1]))
res.sort(reverse=True)
print('feature added to desk: dCV-R2, r(ev), r(desk)')
for r in res[:15]: print('  %-14s %+.3f  %+.3f %+.3f' % (r[1], r[0], r[2], r[3]))
# 前向き選択
sel = ['desk']; cur = b0
for step in range(5):
    best = None
    for f in X:
        if f in sel: continue
        v = cvr2(sel + [f])
        if best is None or v > best[0]: best = (v, f)
    if best[0] - cur < 0.005: break
    sel.append(best[1]); cur = best[0]; print('forward:', sel, 'CV R2 %.3f' % cur)
def coefs(fs):
    A = np.column_stack([X[f] for f in fs]); c, *_ = np.linalg.lstsq(A, ev, rcond=None)
    se = np.sqrt(np.diag(np.linalg.inv(A.T @ A)) * np.sum((ev - A @ c) ** 2) / (len(ev) - len(inputs) - len(fs)))
    return ' '.join(f'{f}={v:+.4g}(±{s:.2g}, sd_x {np.std(X[f]):.3g})' for f, v, s in zip(fs, c, se))
for fs in [['desk', 'capFront10', 'n5nGain', 'm_above', 'deskFlips'], ['deskFlips', 'deskExpo', 'm_above'], ['deskFlips', 'deskExpo'], ['deskFlips', 'deskExpo', 'm_above', 'capFront10'],
           ['deskFlips', 'deskExpo', 'm_above', 'capFront10', 'n5nGain', 'shErr'], ['deskFlips', 'deskExpo', 'capFront10'], ['deskFlips', 'm_above']]:
    print('CV %.3f  ' % cvr2(fs) + coefs(fs))
print('r(deskExpo, m_above)=%.3f' % np.corrcoef(X['deskExpo'], X['m_above'])[0, 1])

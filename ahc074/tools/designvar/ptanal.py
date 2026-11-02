# 目標ごとの手数 (pt/) と目標ごとの設計の特徴で、設計間の差を説明する
import sys, numpy as np, glob, json, os
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from load import *
from dfeat import *
from homefeat import homefeat
tag = sys.argv[1] if len(sys.argv) > 1 else 't'
recs = []  # 1 行 = (設計, 目標)
dkeys = []
for i in range(30):
    for s in range(1, 9):
        x = load_design(tag, f'{i:04d}', s)
        if x is None or x['fb']: continue
        fs = glob.glob(f'{D}/pt/{tag}_{i:04d}_{s}_*.txt')
        fs = [f for f in fs if not f.endswith('.tmp')]
        if not fs: continue
        n = np.zeros(256); sm = np.zeros(256); sq = np.zeros(256); b0 = np.zeros((256, 5))
        for f in fs:
            for line in open(f):
                p = line.split(); a = int(p[1]); n[a] += int(p[2]); sm[a] += int(p[3]); sq[a] += float(p[4]); b0[a] += list(map(int, p[5:10]))
        tg, dc = design(f'{i:04d}', tag, s)
        F = tfeat(tg, dc); H = homefeat(tg, dc)
        GS, rank, papers, roles = dc
        for a in range(256):
            f = F[a]; h = H[a]
            r = dict(i=i, s=s, a=a, n=n[a], cost=sm[a] / max(1, n[a]), b0=b0[a] / max(1, n[a]), role=f['role'], nm=f['nm'], unc=f['unc'], uncDeep=h['uncDeep'], h20=f['h20'],
                     wrongHome=h['wrongHome'], above=sum(f['above']), rtop=f['rmain'][-1], rbot=f['rmain'][0], uncRank=f['uncRankMean'], x=x)
            recs.append(r)
        dkeys.append((i, s))
print('designs', len(dkeys), 'targets', len(recs))
# 目標ごとの回帰 (役ごとの定数 + 特徴)
def design_matrix(rs, feats):
    cols = []
    for role in range(8): cols.append([1.0 if r['role'] == role else 0.0 for r in rs])
    for f in feats: cols.append([float(f(r)) for r in rs])
    return np.array(cols).T
feats = [lambda r: r['uncDeep'], lambda r: r['uncDeep'] ** 2, lambda r: r['h20'], lambda r: r['above'], lambda r: r['wrongHome'], lambda r: r['rtop'], lambda r: r['rbot'] * (r['nm'] == 2)]
names = ['uncDeep', 'uncDeep^2', 'h20', 'above', 'wrongHome', 'rtop', 'rbot2']
A = design_matrix(recs, feats); yv = np.array([r['cost'] for r in recs]); w = np.array([r['n'] for r in recs])
sw = np.sqrt(w)
c, *_ = np.linalg.lstsq(A * sw[:, None], yv * sw, rcond=None)
pred = A @ c
print('per-target model coef: roles', ' '.join('%.2f' % v for v in c[:8]), '|', ' '.join(f'{nm}={v:+.4f}' for nm, v in zip(names, c[8:])))
res = yv - pred
print('per-target R2 (weighted) = %.3f' % (1 - np.sum(w * res ** 2) / np.sum(w * (yv - np.average(yv, weights=w)) ** 2)))
# 設計ごとに集計: 実測の平均 (pt の注文の列 101-116)、予測の平均、ev の平均 (列 1-32)
agg = {}
for r, p in zip(recs, pred):
    k = (r['i'], r['s']); d = agg.setdefault(k, dict(n=0, c=0, p=0, x=r['x']))
    d['n'] += r['n']; d['c'] += r['n'] * r['cost']; d['p'] += r['n'] * p
Y = {}
for k in dkeys:
    e = load_ev(tag, f'{k[0]:04d}', k[1]); Y[k] = np.mean([e[o]['T'] for o in e])
inputs = sorted(set(k[0] for k in dkeys))
def cen(v):
    v = np.array(v, float); out = v.copy()
    for i in inputs:
        idx = [j for j, k in enumerate(dkeys) if k[0] == i]; out[idx] -= v[idx].mean()
    return out
yev = cen([Y[k] for k in dkeys]); ypt = cen([agg[k]['c'] / agg[k]['n'] for k in dkeys]); ypr = cen([agg[k]['p'] / agg[k]['n'] for k in dkeys])
desk = cen([agg[k]['x']['desk'] for k in dkeys])
print('within-input: r(ev, pt)=%.3f  r(ev, pred)=%.3f  r(pt, pred)=%.3f  r(ev, desk)=%.3f r(pred, desk)=%.3f' % (np.corrcoef(yev, ypt)[0, 1], np.corrcoef(yev, ypr)[0, 1], np.corrcoef(ypt, ypr)[0, 1], np.corrcoef(yev, desk)[0, 1], np.corrcoef(ypr, desk)[0, 1]))
for nm, X in [('desk', [desk]), ('pred', [ypr]), ('desk+pred', [desk, ypr])]:
    M = np.column_stack(X); cc, *_ = np.linalg.lstsq(M, yev, rcond=None); rr = yev - M @ cc
    print('  ev ~ %s: R2=%.3f coef %s' % (nm, 1 - np.sum(rr ** 2) / np.sum(yev ** 2), cc))
np.save(f'{D}/ptrecs_{tag}.npy', np.array([(r['i'], r['s'], r['a'], r['n'], r['cost'], *r['b0'], r['role'], r['nm'], r['unc'], r['uncDeep'], r['h20'], r['wrongHome'], r['above'], r['rtop'], r['rbot'], r['uncRank']) for r in recs]))

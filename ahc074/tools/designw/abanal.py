# A/B の集計: abanal.py <outdir>
import sys, glob, re, os, numpy as np
d = sys.argv[1]
def load(tag):
    out = {}
    for f in glob.glob(f'{d}/{tag}_*.err'):
        s = open(f).read(); i = int(os.path.basename(f).split('_')[1].split('.')[0])
        m = re.findall(r'Score = (\d+)', s); w = re.findall(r'WALL ([0-9.]+)', s); et = re.findall(r'E=(\d+) T=(\d+)', s)
        dt = re.findall(r'designTime=([0-9.]+)', s); ad = re.findall(r'adjCost/target=([0-9.e-]+)', s); pit = re.findall(r'SAit=(\d+)', s); git = re.findall(r'groupIt=(\d+)', s)
        fb = 'SHX fallback' in s
        if m: out[i] = dict(score=int(m[-1]), wall=float(w[-1]) if w else 0, E=int(et[-1][0]) if et else -1, dt=float(dt[-1]) if dt else 0, adj=float(ad[-1]) if ad else None, pit=int(pit[-1]) if pit else 0, git=int(git[-1]) if git else 0, fb=fb)
    return out
A = load('A'); B = load('B')
ks = sorted(set(A) & set(B))
d_ = np.array([(B[k]['score'] - A[k]['score']) / 1024 for k in ks])
ev = np.array([k % 2 == 0 for k in ks])
print(f'pairs={len(ks)}  B-A = {d_.mean():+.4f} ±{d_.std(ddof=1)/np.sqrt(len(ks)):.4f}  win(B better)/lose = {(d_<0).sum()}/{(d_>0).sum()}')
print(f'  even (A first) {d_[ev].mean():+.4f} ±{d_[ev].std(ddof=1)/np.sqrt(ev.sum()):.4f}  odd (B first) {d_[~ev].mean():+.4f} ±{d_[~ev].std(ddof=1)/np.sqrt((~ev).sum()):.4f}')
for nm, X in [('A', A), ('B', B)]:
    v = [X[k] for k in ks]
    print(f'  {nm}: mean {np.mean([x["score"] for x in v])/1024:.4f}  zero-score {sum(x["score"]==0 for x in v)}  E>0 {sum(x["E"]>0 for x in v)}  wall max {max(x["wall"] for x in v):.3f} median {np.median([x["wall"] for x in v]):.3f}  designTime mean {np.mean([x["dt"] for x in v]):.3f}  parkIt {np.mean([x["pit"] for x in v]):.3g} groupIt {np.mean([x["git"] for x in v]):.3g}  fb {sum(x["fb"] for x in v)}' + (f'  adj {np.mean([x["adj"] for x in v if x["adj"] is not None]):.4f}' if any(x['adj'] is not None for x in v) else ''))

# 2 回の A/B を合わせる: abpool.py <dir1> <dir2> ...
import sys, glob, re, os, numpy as np
d = []
for D in sys.argv[1:]:
    def load(tag):
        o = {}
        for f in glob.glob(f'{D}/{tag}_*.err'):
            m = re.findall(r'Score = (\d+)', open(f).read())
            if m: o[int(os.path.basename(f).split('_')[1].split('.')[0])] = int(m[-1])
        return o
    A = load('A'); B = load('B')
    d += [(B[k] - A[k]) / 1024 for k in sorted(set(A) & set(B))]
d = np.array(d)
print(f'pairs={len(d)}  B-A = {d.mean():+.4f} ±{d.std(ddof=1)/np.sqrt(len(d)):.4f}  win/lose {(d<0).sum()}/{(d>0).sum()}')

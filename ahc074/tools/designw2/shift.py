# 計画を変えたことで、つまみの差がどれだけ動いたか: shift.py <tag> ... [-s 1-8]
#   設計ごとに s = (V_yo - V_yl) - (b_yo - b_yl)。V_yl = <tag>yl、b_yl = byl。戻す道の設計は除く
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designw2/py')
from load import *
O = list(range(1, 17))
def T(tag, i, s):
    e = load_ev(tag, f'{i:04d}', s)
    if not all(o in e for o in O): return None
    return np.mean([e[o]['T'] for o in O])
args=sys.argv[1:]; S=range(1,9)
if '-s' in args:
    k=args.index('-s'); a,b=args[k+1].split('-'); S=range(int(a),int(b)+1); args=args[:k]+args[k+2:]
for tag in args:
    dyo = []; dyl = []; sh = []
    for i in range(30):
        for s in S:
            xv = load_design(tag, f'{i:04d}', s); xb = load_design('b', f'{i:04d}', s)
            if xv is None or xb is None or xv['fb'] or xb['fb']: continue
            a = T(tag, i, s); b = T(tag + 'yl', i, s); c = T('b', i, s); d = T('byl', i, s)
            if None in (a, b, c, d): continue
            dyo.append(a - c); dyl.append(b - d); sh.append((a - b) - (c - d))
    if not sh: print(tag, 'no data'); continue
    f = lambda v: f'{np.mean(v):+.4f} ±{np.std(v, ddof=1)/np.sqrt(len(v)):.4f}'
    print(f'{tag}: n={len(sh)}  diff under yo {f(dyo)}  under yl {f(dyl)}  shift (yo - yl) {f(sh)}')

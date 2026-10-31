#!/usr/bin/env python3
"""第42〜45回: rw_r42_run.py の出力から、任意の数値（key=値）の対の差を出す。
使い方: python3 tools/rw_r42_desk.py <dir> <基準の arm> <arm...> [--keys desk,deskFlips,deskExpo,...]"""
import sys, glob, os, re, math
args = [a for a in sys.argv[1:] if not a.startswith("--")]
keys = "moves,desk,deskFlips,deskExpo,groupObj,parkIt,gMainExp/order,remove/order,L2/order,flipDeep/order,flipPure/order".split(",")
for a in sys.argv[1:]:
    if a.startswith("--keys="): keys = a[7:].split(",")
d, base, arms = args[0], args[1], args[2:]
def load(arm):
    out = {}
    for f in glob.glob(os.path.join(d, f"v{arm}_*.txt")):
        s = open(f).read(); v = {}
        for k in keys:
            if k == "moves":
                m = re.search(r"\bT=(\d+)", s); e = re.search(r"\bE=(\d+)", s)
                if m: v[k] = (int(m.group(1)) + 384 * int(e.group(1))) / 1024
                continue
            m = re.search(r"(?:^|[ :])" + re.escape(k) + r"=([-0-9.e+]+)", s, re.M)
            if m: v[k] = float(m.group(1))
        out[os.path.basename(f)[len(arm) + 2:-4]] = v
    return out
b = load(base)
print(f"base {base}: n={len(b)} " + " ".join(f"{k}={sum(x.get(k,0) for x in b.values())/max(1,len(b)):.4f}" for k in keys))
for a in arms:
    x = load(a); ks = sorted(set(x) & set(b))
    line = [f"arm {a}: n={len(ks)}"]
    for k in keys:
        diff = [x[s][k] - b[s][k] for s in ks if k in x[s] and k in b[s]]
        n = len(diff)
        if n < 2: continue
        m = sum(diff) / n; sd = math.sqrt(sum((v - m) ** 2 for v in diff) / (n - 1))
        line.append(f"{k}={m:+.4f}±{sd/math.sqrt(n):.4f}")
    print(" ".join(line))

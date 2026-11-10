#!/usr/bin/env python3
"""第35回: rw_ivs の A/B の集計（対の比較）。使い方: python3 tools/rw_ivs_ab.py <dir> <基準の arm> <arm...>
ファイル名は v<arm>_<seed>.txt、中身に "T=<総手数>" と "E=<誤り>"。"""
import sys, glob, os, re, math
d, base, arms = sys.argv[1], sys.argv[2], sys.argv[3:]
def load(arm):
    out = {}
    for f in glob.glob(os.path.join(d, f"v{arm}_*.txt")):
        s = open(f).read()
        m = re.search(r"T=(\d+)", s); e = re.search(r"E=(\d+)", s)
        if m: out[os.path.basename(f).split("_")[1]] = (int(m.group(1)) + 384 * int(e.group(1))) / 1024
    return out
b = load(base)
print(f"arm {base}: n={len(b)} mean={sum(b.values())/len(b):.4f}")
for a in arms:
    x = load(a); ks = sorted(set(x) & set(b))
    diff = [x[k] - b[k] for k in ks]
    n = len(diff); m = sum(diff) / n; sd = math.sqrt(sum((v - m) ** 2 for v in diff) / (n - 1))
    w = sum(v < 0 for v in diff); l = sum(v > 0 for v in diff)
    print(f"arm {a}: n={n} mean={sum(x[k] for k in ks)/n:.4f} diff={m:+.4f} ±{sd/math.sqrt(n):.4f} (1σ) win/lose={w}/{l}")

#!/usr/bin/env python3
"""第70回: rw_r42_run.py の出力 (SK design 行) から arm ごとの机上の値を平均する。
使い方: python3 tools/rw_r70_desk.py <dir> <arm> [<arm> ...]"""
import sys, glob, os, re
d = sys.argv[1]
keys = ["groupObj", "deskFlips", "deskExpo", "desk", "unc/target"]
for arm in sys.argv[2:]:
    acc = {k: [] for k in keys}; gs = []
    for f in glob.glob(os.path.join(d, f"v{arm}_*.txt")):
        for l in open(f):
            if l.startswith("SK design"):
                for k in keys:
                    m = re.search(r"\b" + re.escape(k) + r"=([-\d.]+)", l)
                    if m: acc[k].append(float(m.group(1)))
                m = re.search(r"GS=(\d+)", l); gs.append(int(m.group(1)))
    n = len(gs)
    print(f"[{arm}] n={n} " + " ".join(f"{k}={sum(v)/len(v):.3f}" for k, v in acc.items() if v) + f" GS<18:{sum(g < 18 for g in gs)}")

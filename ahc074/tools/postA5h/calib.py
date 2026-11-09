#!/usr/bin/env python3
"""A_CALIB の記録（注文ごと: q t 組か 束 後ろの取っ手のビット 穴 掘る深さ 外に出ていた 手数 束の大きさ）から、
手数を 後ろの取っ手のビット・穴・掘る深さ で回帰して、設計の点の重みと比べる。
  python3 tools/postA5h/calib.py others/post/A5h/calib
"""
import glob
import os
import sys

import numpy as np

rows = []
for f in sorted(glob.glob(os.path.join(sys.argv[1], "*.txt"))):
    for l in open(f):
        v = list(map(int, l.split()))
        if len(v) == 10:
            rows.append(v)
X = np.array(rows, dtype=float)
q, t, pair, b, tail, hole, dep, outS, nops, msz = X.T
print("orders", len(X), "mean ops %.3f" % nops.mean())
for nm, msk in [("all", np.ones(len(X), bool)), ("single", pair == 0), ("pair", pair == 1)]:
    print("%-6s n %5d ops %.3f tail %.2f hole %.2f dep %.2f out %.3f" % (nm, msk.sum(), nops[msk].mean(), tail[msk].mean(), hole[msk].mean(), dep[msk].mean(), outS[msk].mean()))
A = np.column_stack([np.ones(len(X)), pair, tail, hole, dep, outS])
coef, *_ = np.linalg.lstsq(A, nops, rcond=None)
res = nops - A @ coef
se = np.sqrt(np.diag(np.linalg.inv(A.T @ A)) * res.var())
for nm, c, e in zip(["const", "pair", "tail", "hole", "dep", "out"], coef, se):
    print("%-6s %+.3f ±%.3f" % (nm, c, e))
print("dig depth -> ops (not out):")
for d in range(0, 14):
    m = (dep == d) & (outS == 0)
    if m.sum() > 50:
        print("  dep %2d n %5d ops %.2f tail %.1f pair %.2f" % (d, m.sum(), nops[m].mean(), tail[m].mean(), pair[m].mean()))
print("tail -> ops (single, dep 0..1, not out):")
for tl in range(0, 24, 2):
    m = (tail >= tl) & (tail < tl + 2) & (pair == 0) & (dep <= 1) & (outS == 0)
    if m.sum() > 50:
        print("  tail %2d-%2d n %5d ops %.2f dep %.2f" % (tl, tl + 1, m.sum(), nops[m].mean(), dep[m].mean()))

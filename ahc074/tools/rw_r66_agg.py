#!/usr/bin/env python3
"""第66回: TRB 行の集計。使い方: python3 tools/rw_r66_agg.py <dir> <arm> [<arm> ...]
TRB の欄: 0 外す+直しの段, 1 範囲塗りA, 2 主(掘り出し+置く), 3 B, 4 反転の段, 5 計, 6 主が覆う窓, 7 主の掘り出し, 8 範囲塗りの回数,
 ... 15 覆われない窓で最初から色違い, 18 主の最深 rank, 20 主の枚数, 24 役, ..., 29 直しの段の手, 30 浅い穴の数"""
import sys, glob, os, re, statistics as st
from collections import defaultdict
d = sys.argv[1]
def load(arm):
    rows = {}
    for f in glob.glob(os.path.join(d, f"v{arm}_*.txt")):
        s = int(re.search(r"_(\d+)\.txt$", f).group(1))
        R = [list(map(int, l.split()[1:])) for l in open(f) if l.startswith("TRB")]
        rows[s] = R
    return rows
ROLE = ["A", "B", "C", "DA", "DB", "EA", "EC", "F"]
for arm in sys.argv[2:]:
    rows = load(arm)
    allr = [r for s in sorted(rows) for r in rows[s]]
    n = len(allr)
    def m(i): return sum(r[i] for r in allr) / n
    shx = sum(r[29] for r in allr) / n
    print(f"[{arm}] seeds={len(rows)} orders={n} tot={m(5):.3f} rem={m(0)-shx:.3f} shx={shx:.3f} A={m(1):.3f} main={m(2):.3f}(dig {m(7):.3f}, place {m(2)-m(7):.3f}) B={m(3):.3f} flips={m(4):.3f} unc={64-m(6):.2f} wrong0={m(15):.2f} L2={m(8):.3f} nm={m(20):.3f} holes={sum(r[30] for r in allr)/n:.3f}")
    by = defaultdict(list)
    for r in allr: by[r[24]].append(r)
    print("  role  frac   tot   rem   A    main  dig  flips  unc  mxr")
    for k in sorted(by):
        R = by[k]; c = len(R)
        f = lambda i: sum(r[i] for r in R) / c
        print(f"  {ROLE[k]:4s} {c/n:.3f} {f(5):6.2f} {f(0):5.2f} {f(1):4.2f} {f(2):5.2f} {f(7):4.2f} {f(4):5.2f} {64-f(6):5.2f} {f(18):5.1f}")
    band = defaultdict(list)
    for r in allr: band[min(r[18] // 8, 7)].append(r)
    print("  mxr-band frac  tot   unc  dig  flips")
    for k in sorted(band):
        R = band[k]; c = len(R); f = lambda i: sum(r[i] for r in R) / c
        print(f"  {8*k:2d}-{8*k+7:2d}   {c/n:.3f} {f(5):6.2f} {64-f(6):5.2f} {f(7):4.2f} {f(4):5.2f}")

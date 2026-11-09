#!/usr/bin/env python3
"""出力から、注文ごとの最後の表示が目標と違う注文（誤り）を数える。判定機は誤りの数を出さないので、こちらで数える。

  python3 -I tools/topcode/errcount.py <runs/名前>... [--seeds 100]
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from opstat import load  # noqa: E402
from opstat2 import display  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("runs", nargs="+")
    ap.add_argument("--seeds", type=int, default=100)
    ap.add_argument("--in", dest="inp", default="external_tools/in")
    a = ap.parse_args()
    for run in a.runs:
        tot = 0; bad = []
        for sd in range(a.seeds):
            if not os.path.exists(os.path.join(run, "%04d.out" % sd)):
                continue
            try:
                N, K, pats, orders, ops = load(run, a.inp, sd)
            except Exception:
                bad.append((sd, "読めない")); continue
            I = open(os.path.join(a.inp, "%04d.txt" % sd)).read().split()
            T = [int(s[::-1], 2) for s in I[4:4 + 256]]
            mask = [sum(1 << j for j, ch in enumerate(p) if ch != ".") for p in pats]
            black = [sum(1 << j for j, ch in enumerate(p) if ch == "1") for p in pats]
            stack = list(range(K)); e = 0
            for r, o in enumerate(ops):
                for k, d in o:
                    p = stack.index(k); stack.pop(p); stack.insert(d, k)
                b, _ = display(stack, mask, black)
                e += b != T[orders[r]]
            tot += e
            if e:
                bad.append((sd, e))
        print("%-28s 誤り 計 %d  ケース: %s" % (os.path.basename(run.rstrip("/")), tot, " ".join("%04d(%s)" % x for x in bad) or "なし"))


if __name__ == "__main__":
    main()

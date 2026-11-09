#!/usr/bin/env python3
"""注文の終わりの表示の作りと、「動かしたのに終わりに見えない紙」の内訳（11/9 に上位と 08yp を比べた表）。コードは読まない。

  python3 -I tools/topcode/opstat3.py <runs/名前>... [--seeds 5]
表 1: 終わりに 4 ビット以上見せる紙 / 1〜3 ビットだけ見せる紙（枚数とビット数）
表 2: その注文で動かしたのに終わりに見えない紙を、注文の始めの状態で 3 つに分ける
      前の主（始めに 4 ビット以上見せていた）/ 始めに 1〜3 ビット見せていた / 始めは見えていなかった
"""
import argparse
import os
import statistics as st
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from opstat import load  # noqa: E402


def vismap(stack, mask):
    cov = 0; v = {}
    for k in stack:
        nb = mask[k] & ~cov
        if nb:
            v[k] = bin(nb).count("1"); cov |= nb
    return v


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("runs", nargs="+")
    ap.add_argument("--seeds", type=int, default=5)
    ap.add_argument("--in", dest="inp", default="external_tools/in")
    a = ap.parse_args()
    print("%-24s | %5s | 終わり: 大きく見せる紙/ビット  小さく見せる紙/ビット | 動かして終わりに見えない紙: 前の主 / 始め1〜3ビット / 始め見えない" % ("名前", "手"))
    for run in a.runs:
        R = dict(mv=[], nb=[], bb=[], ns=[], bs=[], h1=[], h2=[], h3=[])
        for sd in range(a.seeds):
            N, K, pats, orders, ops = load(run, a.inp, sd)
            mask = [sum(1 << j for j, ch in enumerate(p) if ch != ".") for p in pats]
            stack = list(range(K)); before = vismap(stack, mask)
            for o in ops:
                moved = set()
                for k, d in o:
                    pos = stack.index(k); stack.pop(pos); stack.insert(d, k); moved.add(k)
                after = vismap(stack, mask)
                big = [c for c in after.values() if c >= 4]; sm = [c for c in after.values() if c < 4]
                R["mv"].append(len(o)); R["nb"].append(len(big)); R["bb"].append(sum(big)); R["ns"].append(len(sm)); R["bs"].append(sum(sm))
                hid = [k for k in moved if k not in after]
                R["h1"].append(sum(before.get(k, 0) >= 4 for k in hid))
                R["h2"].append(sum(0 < before.get(k, 0) < 4 for k in hid))
                R["h3"].append(sum(k not in before for k in hid))
                before = after
        m = {k: st.mean(v) for k, v in R.items()}
        print("%-24s | %5.2f | %10.2f / %5.1f %10.2f / %5.1f | %10.2f / %6.2f / %6.2f" % (
            os.path.basename(run.rstrip("/"))[:24], m["mv"], m["nb"], m["bb"], m["ns"], m["bs"], m["h1"], m["h2"], m["h3"]))


if __name__ == "__main__":
    main()

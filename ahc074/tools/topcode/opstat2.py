#!/usr/bin/env python3
"""手ごとに「表示が変わったビットの数」と「目標と合うビットの増減」を数え、手を種類に分ける。コードは読まない。

  python3 -I tools/topcode/opstat2.py <runs/名前>... [--seeds 10]
手の種類（1 注文あたりの回数）:
  0変: 表示が 1 ビットも変わらない手（掘り出し・戻し・下ごしらえ）
  小: 1〜3 ビット変わる手（覆えないビットの直しなど）
  大: 4 ビット以上変わる手（主の紙を出す・入れ替える）
始めの誤り: 注文が来た時点で目標と違うビットの数
"""
import argparse
import os
import statistics as st
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from opstat import load  # noqa: E402


def display(stack, mask, black):
    cov = 0; b = 0
    for k in stack:
        nb = mask[k] & ~cov
        if nb:
            b |= nb & black[k]; cov |= nb
    return b, cov


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("runs", nargs="+")
    ap.add_argument("--seeds", type=int, default=10)
    ap.add_argument("--in", dest="inp", default="external_tools/in")
    a = ap.parse_args()
    print("%-26s %6s | %6s %6s %6s | %8s %8s | %8s" % ("名前", "手", "0変", "小", "大", "始めの誤り", "大の直し", "小の直し"))
    for run in a.runs:
        c0 = c1 = c2 = 0; nord = 0; mis0 = []; fixbig = []; fixsmall = []; allmv = 0
        for sd in range(a.seeds):
            N, K, pats, orders, ops = load(run, a.inp, sd)
            I = open(os.path.join(a.inp, "%04d.txt" % sd)).read().split()
            T = [int(s[::-1], 2) for s in I[4:4 + 256]]  # 文字 j をビット j に
            mask = [sum(1 << j for j, ch in enumerate(p) if ch != ".") for p in pats]
            black = [sum(1 << j for j, ch in enumerate(p) if ch == "1") for p in pats]
            stack = list(range(K))
            cur, _ = display(stack, mask, black)
            for r, o in enumerate(ops):
                tg = T[orders[r]]
                mis = bin(cur ^ tg).count("1"); mis0.append(mis); nord += 1; allmv += len(o)
                for k, d in o:
                    pos = stack.index(k); stack.pop(pos); stack.insert(d, k)
                    nxt, _ = display(stack, mask, black)
                    ch = bin(nxt ^ cur).count("1")
                    m2 = bin(nxt ^ tg).count("1")
                    if ch == 0: c0 += 1
                    elif ch <= 3: c1 += 1; fixsmall.append(mis - m2)
                    else: c2 += 1; fixbig.append(mis - m2)
                    cur, mis = nxt, m2
        print("%-26s %6.3f | %6.3f %6.3f %6.3f | %8.2f %8.2f | %8.2f" % (
            os.path.basename(run.rstrip("/"))[:26], allmv / nord, c0 / nord, c1 / nord, c2 / nord,
            st.mean(mis0), st.mean(fixbig) if fixbig else 0, st.mean(fixsmall) if fixsmall else 0))


if __name__ == "__main__":
    main()

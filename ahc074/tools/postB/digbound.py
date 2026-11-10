#!/usr/bin/env python3
"""08yp の設計で、束の中をいつも「使われる確率の高い順」に並べておけたときの、1 注文あたりの掘り出しの手数を出す。
（目標は一様に来る。主の紙 q を使うには、同じ束で q より上の紙をすべてどかす）
  python3 -I tools/postB/digbound.py <dc> <in> [seed 数]
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from colorbias import key  # noqa: E402


def main():
    dc, ind = sys.argv[1], sys.argv[2]
    ns = int(sys.argv[3]) if len(sys.argv) > 3 else 30
    S_sorted = S_rand = S_wp = 0; n = 0; sizes = []
    for sd in range(ns):
        L = open(os.path.join(ind, "%04d.txt" % sd)).read().split()
        tgt = [sum(1 << j for j in range(64) if s[j] == "1") for s in L[4:4 + 256]]
        f = os.path.join(dc, key(tgt) + ".txt")
        if not os.path.exists(f): continue
        tok = iter(open(f).read().split())
        GS = int(next(tok)); np_ = int(next(tok)); rank = [int(next(tok)) for _ in range(64)]
        P = [(int(next(tok)), int(next(tok)), int(next(tok)), int(next(tok)), float(next(tok))) for _ in range(np_)]
        use = [0] * np_
        for a in range(256):
            next(tok); next(tok); c = int(next(tok))
            for _ in range(c): use[int(next(tok))] += 1
        bund = {}
        for i, p in enumerate(P):
            if p[3] >= 0 and p[0]: bund.setdefault(p[3], []).append(i)
        for w, xs in bund.items():
            pr = sorted((use[i] / 256 for i in xs), reverse=True)
            sizes.append(len(xs))
            S_sorted += sum(p * i for i, p in enumerate(pr))
            S_rand += sum(pr) * (len(pr) - 1) / 2
            wp = sorted(xs, key=lambda i: -P[i][4])
            S_wp += sum(use[x] / 256 * i for i, x in enumerate(wp))
        n += 1
    print("設計 %d 個、束 %.1f 本、束の大きさ 平均 %.2f 最大 %d" % (n, len(sizes) / n, sum(sizes) / len(sizes), max(sizes)))
    print("1 注文あたりの掘り出し: 使われる順に並べた場合 %.3f / でたらめな順 %.3f / 設計の重さ wP の順 %.3f" % (S_sorted / n, S_rand / n, S_wp / n))


if __name__ == "__main__":
    main()

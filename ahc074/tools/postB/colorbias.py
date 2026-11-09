#!/usr/bin/env python3
"""08yp の設計（AHC_DCACHE）で、主の紙に覆われない取っ手のビットに要る色が、どれくらい片方に偏っているかを数える。
  python3 -I tools/postB/colorbias.py <dc ディレクトリ> <in ディレクトリ> [seed 数]
偏りが大きければ、束の一番上を「よく要る色」にしておくだけで反転の手が減る（実験 B の 1 の見込み）。
"""
import glob
import os
import sys

M = (1 << 64) - 1


def key(tgt):
    h = 1469598103934665603
    for t in tgt:
        h ^= t; h = (h * 1099511628211) & M; h ^= h >> 29
    h ^= (8 * 0x9E3779B97F4A7C15) & M
    return "%016x" % h


def main():
    dc, ind = sys.argv[1], sys.argv[2]
    ns = int(sys.argv[3]) if len(sys.argv) > 3 else 30
    tot_unc = tot_min = tot_half = 0; n = 0; per_w = []
    for sd in range(ns):
        L = open(os.path.join(ind, "%04d.txt" % sd)).read().split()
        A = L[4:4 + 256]
        tgt = [sum(1 << j for j in range(64) if s[j] == "1") for s in A]
        f = os.path.join(dc, key(tgt) + ".txt")
        if not os.path.exists(f):
            continue
        tok = iter(open(f).read().split())
        GS = int(next(tok)); np_ = int(next(tok))
        rank = [int(next(tok)) for _ in range(64)]
        P = []
        for i in range(np_):
            P.append((int(next(tok)), int(next(tok)), int(next(tok)), int(next(tok)), float(next(tok))))
        cnt = [[0, 0] for _ in range(64)]
        for a in range(256):
            next(tok); next(tok); c = int(next(tok)); ml = [int(next(tok)) for _ in range(c)]
            cov = 0
            for x in ml: cov |= P[x][0]
            for w in range(64):
                if rank[w] >= GS and not (cov >> w & 1):
                    cnt[w][tgt[a] >> w & 1] += 1
        n += 1
        for w in range(64):
            u = cnt[w][0] + cnt[w][1]
            if u == 0: continue
            tot_unc += u; tot_min += min(cnt[w]); per_w.append(max(cnt[w]) / u)
    print("設計 %d 個" % n)
    print("1 注文あたりの覆われない取っ手のビット: %.2f" % (tot_unc / n / 256))
    print("  一番上の色がでたらめなら反転が要る数: %.2f" % (tot_unc / n / 256 / 2))
    print("  いつも多い方の色を上にしておけば要る数: %.2f" % (tot_min / n / 256))
    per_w.sort()
    print("ビットごとの多い方の色の割合: 中央 %.2f / 1 割点 %.2f / 9 割点 %.2f" % (per_w[len(per_w) // 2], per_w[len(per_w) // 10], per_w[9 * len(per_w) // 10]))


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""各目標が「紙1枚」または「紙2枚重ね（上 T・下 B）」で何窓まで正しく出せるかを数える。
使い方: python3 tools/rw_cover_count.py <入力> <出力>
正しく出せる = 重ねた紙のどちらかが色を持つ窓で、その色が目標と一致（違う色を出す窓が 0 個の組み合わせだけ数える）。
どちらも穴の窓は「覆えない窓」（注文のときに直す）。
"""
import sys
inp = open(sys.argv[1]).read().split()
N, K, P, R = map(int, inp[:4])
A = inp[4:4 + P]
out = open(sys.argv[2]).read().split('\n')
S = out[:K]
FULL = (1 << N) - 1
supp, blk = [], []
for s in S:
    m = b = 0
    for j, c in enumerate(s):
        if c != '.':
            m |= 1 << j
            if c == '1':
                b |= 1 << j
    supp.append(m); blk.append(b)
tb = [sum(1 << j for j, c in enumerate(a) if c == '1') for a in A]
pc = lambda x: bin(x).count('1')
best = []
for t in range(P):
    T = tb[t]
    # 1枚: 違う色を出さない紙
    ok1 = [k for k in range(K) if (blk[k] ^ T) & supp[k] == 0]
    b1 = max((pc(supp[k]), k) for k in ok1) if ok1 else (0, -1)
    # 2枚: 上 u・下 v。u は自分の色の窓で正しい、v は u の穴の窓で正しい
    b2 = (0, -1, -1)
    okTop = [k for k in range(K) if (blk[k] ^ T) & supp[k] == 0]
    for u in okTop:
        hu = FULL & ~supp[u]
        for v in range(K):
            if v == u:
                continue
            m = supp[v] & hu
            if (blk[v] ^ T) & m == 0:
                c = pc(supp[u] | m)
                if c > b2[0]:
                    b2 = (c, u, v)
    best.append((max(b1[0], b2[0]), b1[0], b2[0]))
import collections
cov = [b[0] for b in best]
print('目標 256 個。1枚か2枚重ねで正しく出せる窓の数（最大）')
print('  64 窓すべて:', sum(1 for c in cov if c == 64))
for lo, hi in ((60, 63), (56, 59), (50, 55), (40, 49), (0, 39)):
    print(f'  {lo}〜{hi} 窓:', sum(1 for c in cov if lo <= c <= hi))
print('  平均 覆える窓', round(sum(cov) / P, 2), '/ 覆えない窓', round(64 - sum(cov) / P, 2))
print('  1枚で一番よい:', sum(1 for b in best if b[1] >= b[2]), ' 2枚重ねの方がよい:', sum(1 for b in best if b[2] > b[1]))
one = [b[1] for b in best]
print('紙1枚だけで: 正しく出せる紙がある目標', sum(1 for c in one if c > 0), '個、その平均', round(sum(c for c in one if c > 0) / max(1, sum(1 for c in one if c > 0)), 2), '窓')
print('  64 窓すべてを1枚で:', sum(1 for c in one if c == 64))

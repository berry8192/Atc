#!/usr/bin/env python3
"""出力を再生して、紙ごとの「動かした回数」と「注文の終わりに表示を受け持った窓の数」を数える。
使い方: python3 tools/rw_usage.py <入力> <出力>
"""
import sys, statistics as st
inp = open(sys.argv[1]).read().split()
N, K, P, R = map(int, inp[:4])
A = inp[4:4 + P]
orders = list(map(int, inp[4 + P:4 + P + R]))
lines = open(sys.argv[2]).read().split('\n')
S = lines[:K]
pos = K
stack = list(range(K))
moves = [0] * K
shown = [0] * K          # 注文の終わりに、その紙が見えている窓の数の合計
shown_orders = [0] * K   # 注文の終わりに1窓以上見えていた注文の数
top_orders = [0] * K     # 注文の終わりに一番上にいた注文の数
per_order_main = []      # 各注文の終わりに一番多くの窓を受け持った紙の窓数
supp = [sum(1 for c in s if c != '.') for s in S]
for r in range(R):
    m = int(lines[pos]); pos += 1
    for _ in range(m):
        k, d = map(int, lines[pos].split()); pos += 1
        stack.remove(k); stack.insert(d, k); moves[k] += 1
    cnt = {}
    for j in range(N):
        for k in stack:
            if S[k][j] != '.':
                cnt[k] = cnt.get(k, 0) + 1
                break
    for k, c in cnt.items():
        shown[k] += c; shown_orders[k] += 1
    top_orders[stack[0]] += 1
    per_order_main.append(max(cnt.values()))
q = lambda xs: (min(xs), st.quantiles(xs, n=4), max(xs))
print('総手数', sum(moves), ' 1注文あたり', round(sum(moves) / R, 2))
mv = sorted(moves)
print('紙ごとの動かした回数: 最少', mv[0], ' 25%', mv[K // 4], ' 中央', mv[K // 2], ' 75%', mv[3 * K // 4], ' 最多', mv[-1], ' 平均', round(sum(mv) / K, 1))
print('  一度も動かさなかった紙', sum(1 for x in moves if x == 0))
sp = sorted(supp)
print('紙が色を持つ窓の数（64窓中）: 最少', sp[0], ' 25%', sp[K // 4], ' 中央', sp[K // 2], ' 75%', sp[3 * K // 4], ' 最多', sp[-1], ' 平均', round(sum(sp) / K, 1))
print('注文の終わりに一番上にいた回数: 最多', max(top_orders), ' 0回の紙', sum(1 for x in top_orders if x == 0))
print('1注文の表示64窓のうち、一番多く受け持った紙の窓数: 平均', round(sum(per_order_main) / R, 1))
# 表示を受け持った窓の合計（紙ごと）
sh = sorted(shown, reverse=True)
print('表示を受け持った窓の合計（1024注文）: 上位10枚', sh[:10], ' 全体の合計', sum(shown), '=', 64 * R)
# 動かした回数で分けて
import collections
b = collections.Counter(min(x // 5 * 5, 40) for x in moves)
print('動かした回数の分布（5回ごと）:', sorted(b.items()))

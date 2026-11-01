#!/usr/bin/env python3
"""白い床の効果の机上計算（ユーザー案「白ベース + 黒の紙」）。
1 つの窓で、8目標6枚の組（A,B,C,F 単独 / D∘A, D∘B, E∘A, E∘C）の 6 枚の色 {穴,白,黒}^6 を全部試し、
8 目標の色の組 256 通りのうち「全目標が正しく出せる」割合を数える。
 - 床なし（今の浅い窓の決まり）: 穴が一番下まで抜けたら失敗
 - 白い床: 穴が抜けたら白が出る
"""
import itertools
H, W, B = -1, 0, 1
roles = [('A',), ('B',), ('C',), ('F',), ('D', 'A'), ('D', 'B'), ('E', 'A'), ('E', 'C')]
papers = 'ABCDEF'


def show(pat, stack, bg):
    for p in stack:
        c = pat[papers.index(p)]
        if c != H:
            return c
    return bg


for bg_name, bg in (('床なし', None), ('白い床', W)):
    ok = set()
    for pat in itertools.product((H, W, B), repeat=6):
        v = tuple(show(pat, r, bg) for r in roles)
        if None not in v:
            ok.add(v)
    print(bg_name, len(ok), '/ 256 =', round(len(ok) / 256, 3))

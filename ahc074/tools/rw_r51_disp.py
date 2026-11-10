#!/usr/bin/env python3
"""第51回: 1 つの窓で、ブロックの全目標を穴なしで表示できる色の組の割合（厳密、総当たり）。
形: 目標ごとに上から重ねる紙の列。紙 p の色 = 自分の「元の目標」の色（持つかどうかだけ選べる）。"""
import itertools
SHAPES = {
    "07 (X,Y,Z∘X,Z∘Y)": (3, [[0], [1], [2, 0], [2, 1]], [0, 1, 2]),
    "S0 (08 v6)": (6, [[0], [1], [2], [3, 0], [3, 1], [4, 0], [4, 2], [5]], [0, 1, 2, 3, 5, 7]),
    "S1 (t6=E∘B)": (6, [[0], [1], [2], [3, 0], [3, 1], [4, 0], [4, 1], [5]], [0, 1, 2, 3, 5, 7]),
    "S2 (07 x2)": (6, [[0], [1], [3, 0], [3, 1], [2], [5], [4, 2], [4, 5]], [0, 1, 4, 2, 6, 5]),
}
for name, (m, stacks, own) in SHAPES.items():
    nt = len(stacks)
    ok = 0
    for col in itertools.product([0, 1], repeat=nt):
        good = False
        for hold in range(1 << m):
            fine = True
            for t, st in enumerate(stacks):
                v = None
                for p in st:
                    if hold >> p & 1: v = col[own[p]]; break
                if v != col[t]: fine = False; break
            if fine: good = True; break
        ok += good
    print(f"{name}: {ok}/{2**nt} = {ok/2**nt:.4f}")

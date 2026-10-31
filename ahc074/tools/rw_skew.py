#!/usr/bin/env python3
"""rw_skew.py — ランダム枝探索 第20回: 紙ごとの使われる回数に偏りを付けると、掘り出し＋切り詰めの綱引きの床はどれだけ下がるか。

第17回の模型（tools/rw_floor.py）を紙ごとの重みつきにしたもの。
  待機の場所 = (待機の深さ r, 区間の何番目 j)。掘り出し j 手、切り詰め T_r = W-1-r 窓（深いほど小さい）
  紙 p の費用 = a_p * j + b_p * phi * T_r
    a_p = 1 注文あたりの利用確率（= 使う目標の数 / 256）
    b_p = 切り詰めが実際に覆えずに残る重み = Σ_利用 f_利用 / 256
          f_単独 = 1（その紙だけで出す目標は、切り詰めた窓が全部覆えない）
          f_組 = 0.175（2 枚で出す目標は深い方の紙の切り詰めだけが残る。今の 07 の形で第11回の 切り詰め 11.5 窓 を再現する値）
  各深さの 0, 1 番目は必ず使う（両色の条件）。最適な割り当てを線形割り当て（scipy）で厳密に解く。
  反転で区間の上 2 枚が入れ替わることは、0 番目と 1 番目の費用を平均 0.5 にして扱う（--pair）。
紙 192 = 土台 128 + 上乗せ 64、目標 256（土台だけの目標 128 + 上乗せ∘土台の目標 128）は形によらず同じ。利用は 1 注文 1.5 回のまま。
形: 土台の「次数」（何枚の上乗せ紙と組むか）の分布。今の 4 目標 3 枚の組 = 全部 1。
  次数 d の土台: a = (1+d)/256, b = (1 + 0.175 d)/256。上乗せ紙: a = 2/256, b = 0.35/256
使い方: python3 tools/rw_skew.py
"""
import numpy as np
from scipy.optimize import linear_sum_assignment

W, PHI, FPAIR = 50, 0.39, 0.175


def papers(degs):
    assert len(degs) == 128 and sum(degs) == 128, (len(degs), sum(degs))
    P = [((1 + d) / 256, (1 + FPAIR * d) / 256) for d in degs]
    P += [(2 / 256, 2 * FPAIR / 256)] * 64
    return P


def solve(P, pair=True, jmax=24, cmin=2):
    slots = []
    for r in range(W):
        for j in range(jmax):
            jj = 0.5 if (pair and j < 2) else j
            slots.append((r, j, jj, W - 1 - r))
    BIG = 1e3
    C = np.zeros((len(P), len(slots)))
    for i, (a, b) in enumerate(P):
        for s, (r, j, jj, T) in enumerate(slots):
            C[i, s] = a * jj + b * PHI * T - (BIG if j < cmin else 0)
    ri, ci = linear_sum_assignment(C)
    dig = sum(P[i][0] * slots[s][2] for i, s in zip(ri, ci))
    tr = sum(P[i][1] * PHI * slots[s][3] for i, s in zip(ri, ci))
    unc = sum(P[i][1] * slots[s][3] for i, s in zip(ri, ci))
    forced = sum(1 for s in ci if slots[s][1] < cmin)
    assert forced == W * cmin
    return dig, tr, unc


def main():
    cases = {
        "今（次数 1 ×128）": [1] * 128,
        "次数 0/1/2 = 32/64/32": [0] * 32 + [1] * 64 + [2] * 32,
        "次数 0/2 = 64/64": [0] * 64 + [2] * 64,
        "次数 0/1/4 = 48/64/16": [0] * 48 + [1] * 64 + [4] * 16,
        "次数 0/4 = 96/32": [0] * 96 + [4] * 32,
    }
    base = None
    for name, degs in cases.items():
        dig, tr, unc = solve(papers(degs))
        tot = dig + tr
        if base is None: base = tot
        print(f"  {name}: 掘り出し {dig:.2f} + 切り詰めの直し {tr:.2f}（覆えない {unc:.1f} 窓）= {tot:.2f}  差 {tot-base:+.2f}")


if __name__ == "__main__":
    main()

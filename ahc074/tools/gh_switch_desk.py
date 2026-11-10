#!/usr/bin/env python3
"""机上モデル（第11回の綱引きモデルの拡張）: 「切替窓」案の見積もり。

言葉:
  切替窓 = 最も深い k 個の窓を階段から外し、その窓だけに色を持つ単セル紙 2 枚（白・黒）を
           山の一番上（主の直下）に常駐させる。大きな紙はその窓に自由に色を持てる（切り詰めなし）。
           主がその窓に穴なら単セル 2 枚の上下を入れ替えて直す（1 手、必要なのは半分）。
  B = 待機する大きな紙の枚数、L = 待機に使える窓（段）の数、u = 1 枚 1 注文あたりの利用回数。

費用（1 注文あたり）= Σ_j n_j u [2 + (n_j-1)/2]            … 出す・戻す + 掘り出し
                   + Σ_j n_j u cw f (L-j)                   … 段 j より深い窓の切り詰め（割合 f、1 窓 cw 手）
                   + 5.4 * cw                               … 模様の穴（今の実測、定数）
                   + k * h * 0.5                            … 切替窓: 主に穴 (率 h) のとき半分の確率で 1 手
                   + extra                                   … 紙の予算を削る代償（8目標5枚ブロックの増加分）
n_j ≥ 2（両色）。目的が凸なので貪欲で最適。
"""
import sys


def solve(B, L, u, cw, f, nmin=2):
    n = [nmin] * L
    rem = B - nmin * L
    assert rem >= 0

    def marg(j):
        # n_j -> n_j+1 の増分: 出す戻す 2u + 掘り出し u*((n+1)n/2 - n(n-1)/2) = u*n + 切り詰め u cw f (L-1-j)
        return u * (2 + n[j]) + u * cw * f * (L - 1 - j)

    for _ in range(rem):
        j = min(range(L), key=marg)
        n[j] += 1
    dig = sum(u * nj * (nj - 1) / 2 for nj in n)
    trunc_win = sum(u * nj * f * (L - 1 - j) for j, nj in enumerate(n))  # 1 注文あたりの切り詰め窓
    return n, dig, trunc_win


def main():
    cw = float(sys.argv[1]) if len(sys.argv) > 1 else 0.43
    # 較正: 今の設計 B=192, L=50, 利用 1.5/注文 → 掘り出し 2.6 (+0.42 範囲塗り分は別) , 切り詰め窓 11.6/注文
    B0, L0, U0 = 192, 50, 1.5
    best = None
    for fi in range(20, 80):
        f = fi / 100
        n, dig, tw = solve(B0, L0, U0 / B0, cw, f)
        if best is None or abs(dig - 2.6) < abs(best[1] - 2.6):
            best = (f, dig, tw, n)
    f, dig, tw, n = best
    print(f"calib: f={f:.2f} dig={dig:.2f} truncWin/order={tw:.2f} (measured 2.6 / 11.6)  sizes={n}")
    base_cost = 2 * U0 + dig + cw * tw + 5.4 * cw
    print(f"base model cost = {base_cost:.2f}  (uses*2={2*U0:.2f} dig={dig:.2f} trunc={cw*tw:.2f} holes={5.4*cw:.2f})")
    print()
    print("k  B    L   uses  dig   truncW  switch  extra  total  diff")
    for h in (0.12, 0.25):
        for extra_hole_per_target in (0.0, 1.5):
            print(f"-- h(切替窓で主に穴の率)={h}  8目標5枚ブロックの穴の増え={extra_hole_per_target} 窓/目標（該当ブロックのみ）")
            for k in (0, 2, 4, 6, 8, 10, 12, 16):
                B = B0 - 2 * k
                L = L0 - k
                # 紙の予算: 8目標5枚ブロックを y 個にすると 6(32-y)+5y = B → y = 192-B = 2k
                y = 2 * k
                frac5 = y / 32
                uses = 1.5 + 0.25 * frac5  # 8目標5枚は 1 目標 1.75 枚
                n, dig, tw = solve(B, L, uses / B, cw, f)
                switch = k * h * 0.5
                extra = frac5 * extra_hole_per_target * cw
                total = 2 * uses + dig + cw * tw + 5.4 * cw + switch + extra
                print(f"{k:2d} {B:4d} {L:3d}  {uses:.3f} {dig:5.2f} {tw:6.2f}  {switch:5.2f}  {extra:5.2f}  {total:5.2f}  {total-base_cost:+.2f}")
            print()


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""rw_floor.py — ランダム枝探索 第17回: 「大きな紙を掘り出す」型の手数の床を、直しの単価 phi などの関数として出す。

模型（第11回の綱引きの模型を一般化。どの重ね順の状態にも当てはまる下界の形、RANDOM_WALK.md 第17回）:
  - 紙 B 枚。どの紙も 1 注文あたり u/B の確率で使われる（u = 1 注文の利用回数）
  - 待機に使える窓 W 個（rank 0..W-1、浅い→深い）。rank r の区間に c_r 枚
  - 区間の j 番目（0 始まり）の紙: 掘り出し j 手、切り詰め (W-1-r) 窓。そのうち割合 f が実際に覆えずに残る
  - 1 回の利用 = 出す・戻す 2 手 + 掘り出し + phi * f * 切り詰め
  - 1 注文 = u * (2 + 平均掘り出し) + phi * (u * f * 平均切り詰め + h)   （h = パターンの穴, 窓/注文）
  - 目的は凸（区間に 1 枚足す限界費用 = c_r + phi f (W-1-r) は c_r について単調）なので貪欲で厳密
使い方: python3 tools/rw_floor.py
"""
import heapq


def floor(B=192, u=1.5, W=50, f=0.45, phi=0.5, h=6.2, cmin=2):
    c = [cmin] * W
    left = B - cmin * W
    assert left >= 0
    # 限界費用 = 今の枚数（新しい紙の掘り出し）+ phi f (W-1-r)
    pq = [(c[r] + phi * f * (W - 1 - r), r) for r in range(W)]
    heapq.heapify(pq)
    for _ in range(left):
        m, r = heapq.heappop(pq)
        c[r] += 1
        heapq.heappush(pq, (c[r] + phi * f * (W - 1 - r), r))
    dig = sum(j for r in range(W) for j in range(c[r])) / B
    trunc = sum(c[r] * (W - 1 - r) for r in range(W)) / B
    unc = u * f * trunc + h
    total = u * (2 + dig) + phi * unc
    return dict(total=total, dig=u * dig, unc=unc, fix=phi * unc, c=c)


def main():
    # 1) 較正: phi=0.5（反転だけ）・両色の条件ありで、第11回の 掘り出し 3.02 / 切り詰め 11.5 窓 / 床 14.9 を再現する f
    print("較正（phi=0.5, cmin=2, W=50, u=1.5, h=6.2）")
    for f in (0.35, 0.40, 0.45, 0.50):
        r = floor(f=f)
        print(f"  f={f:.2f}: 計 {r['total']:.2f}  掘り出し {r['dig']:.2f}  覆えない窓 {r['unc']:.1f}（うち切り詰め {r['unc']-6.2:.1f}）")
    f = 0.45
    print()
    print("直しの単価 phi（覆えない窓 1 つあたりの手数）ごとの床。今の設計の形（u=1.5, h=6.2, W=50, 両色あり）")
    for phi in (0.5, 0.35, 0.27, 0.2, 0.15, 0.1, 0.05, 0.0):
        r = floor(phi=phi, f=f)
        print(f"  phi={phi:.2f}: 計 {r['total']:5.2f} = 出す戻す {2*1.5:.1f} + 掘り出し {r['dig']:.2f} + 直し {r['fix']:.2f}（覆えない {r['unc']:.1f} 窓）")
    print()
    print("形を変えたとき（phi=0.27）")
    cases = [
        ("今: u=1.5, h=6.2, W=50, 両色", dict()),
        ("両色なし（cmin=1）", dict(cmin=1)),
        ("待機窓 64（W=64）", dict(W=64)),
        ("K=4N 相当: 専用の全面紙 256 枚, u=1, h=0", dict(B=256, u=1.0, h=0.0)),
        ("専用紙で紙 192 枚のまま（u=1, h=0, B=192 の仮想）", dict(B=192, u=1.0, h=0.0)),
        ("利用 1.5 回でパターンの穴なし（h=0）", dict(h=0.0)),
    ]
    for name, kw in cases:
        r = floor(phi=0.27, f=f, **kw)
        print(f"  {name}: 計 {r['total']:.2f}（掘り出し {r['dig']:.2f}, 覆えない {r['unc']:.1f}）")
    print()
    print("11 手 / 10 手に届く phi（今の形）")
    for target in (12.0, 11.0, 10.0, 9.0):
        lo, hi = 0.0, 0.6
        if floor(phi=0.0, f=f)["total"] > target:
            print(f"  {target}: phi=0 でも届かない（{floor(phi=0.0, f=f)['total']:.2f}）")
            continue
        for _ in range(40):
            mid = (lo + hi) / 2
            if floor(phi=mid, f=f)["total"] <= target: lo = mid
            else: hi = mid
        print(f"  {target}: phi <= {lo:.3f}")


if __name__ == "__main__":
    main()

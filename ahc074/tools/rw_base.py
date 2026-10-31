#!/usr/bin/env python3
"""rw_base.py — ランダム枝探索 第18回: 「持続する下地」「前の表示の再利用」の上限を、07 の実際の設計で測る。

入力: rw_share の設計の書き出し（AHC_DUMP=1 の標準エラー出力: DW/DP/DT 行）
各目標 t の覆えない窓 U_t（主の紙の台の和の外）について、窓 w で覆えなくなる目標の白黒の数 n0, n1 を数え、
覆えない窓 1 つあたりの「誤りの確率」を 4 つの模型で出す:
  random   : 待機の層の色が目標と無関係（今の数え方）= 1/2
  prev     : 前の注文の表示（前の目標の色）が残る = 次の目標と独立なので 1/2（実データで確認）
  history  : 窓の色は「最後にそこを必要とした目標の色」（N5h の模型）= 2 n0 n1 / (n0+n1)^2
  canon    : 窓ごとに決めた下地の色がいつも正しく保たれる（維持の手は 0 と仮定した上限）= min(n0,n1)/(n0+n1)
さらに「下地の色に合わせて目標ごとの覆えない窓を選び直せる」理想（組の形を保ったまま）の余地として、
深さの帯ごとの多数派の割合を出す。
使い方: python3 tools/rw_base.py dump0.txt [dump1.txt ...]
"""
import sys
import random


def load(fn):
    supp, colr, rank, tg, ml = {}, {}, {}, {}, {}
    for line in open(fn):
        p = line.split()
        if not p:
            continue
        if p[0] == 'DW':
            rank[int(p[1])] = int(p[2])
        elif p[0] == 'DP':
            k = int(p[1]); supp[k] = int(p[3]); colr[k] = int(p[4])
        elif p[0] == 'DT':
            a = int(p[1]); tg[a] = int(p[2]); ml[a] = [int(x) for x in p[3:]]
    return supp, colr, rank, tg, ml


def main():
    for fn in sys.argv[1:]:
        supp, colr, rank, tg, ml = load(fn)
        P = len(tg)
        U = {}
        for a in range(P):
            cov = 0
            for k in ml[a]:
                cov |= supp[k]
            U[a] = ~cov & ((1 << 64) - 1)
        n = [[0, 0] for _ in range(64)]
        for a in range(P):
            for w in range(64):
                if U[a] >> w & 1:
                    n[w][tg[a] >> w & 1] += 1
        tot = sum(n0 + n1 for n0, n1 in n)
        hist = sum(2 * n0 * n1 / (n0 + n1) for n0, n1 in n if n0 + n1)
        canon = sum(min(n0, n1) for n0, n1 in n)
        # prev: 連続する 2 目標 (t, t') で、t' の覆えない窓に t の色が出たときの誤り（実データ、乱数の注文列）
        rng = random.Random(1)
        cnt = mis = 0
        a = rng.randrange(P)
        for _ in range(20000):
            b = rng.randrange(P - 1); b = b + (b >= a)
            u = U[b]
            cnt += bin(u).count('1'); mis += bin(u & (tg[a] ^ tg[b])).count('1')
            a = b
        print(f"{fn.split('/')[-1]}: 覆えない窓/目標 {tot/P:.2f}")
        print(f"   誤りの確率（覆えない窓 1 つあたり）: random 0.500 / prev {mis/cnt:.3f} / history {hist/tot:.3f} / canon {canon/tot:.3f}")
        # 深さの帯ごと（rank 0-15, 16-31, 32-47, 48-63）の覆えない目標数と canon
        bands = [(0, 16), (16, 32), (32, 48), (48, 64)]
        s = []
        for lo, hi in bands:
            ws = [w for w in range(64) if lo <= rank[w] < hi]
            t = sum(sum(n[w]) for w in ws); c = sum(min(n[w]) for w in ws)
            s.append(f"rank{lo}-{hi-1}: 覆えない {t/P:.2f}/目標, canon {c/max(t,1):.3f}")
        print("   " + " | ".join(s))
        # 1 注文あたりの手数の差（覆えない窓 1 つの誤り 1 回 ≈ 0.78 手 = 実測 0.39/0.5）
        print(f"   手数の見積もり（誤り 1 回 0.78 手）: history −{(0.5-hist/tot)*tot/P*0.78:.2f}, canon −{(0.5-canon/tot)*tot/P*0.78:.2f} 手/注文")


if __name__ == '__main__':
    main()

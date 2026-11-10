#!/usr/bin/env python3
"""「設計された助け紙」の上限の見積もり（設計の保存 AHC_DCACHE と入力から）。

言葉:
  尾      = 目標 t の主（最深 rank r）より深くて、主が覆わない窓。
  走り    = 深い紙 H（anchor rank a > r）を区間 (u, a] に差し込む範囲塗りで直せる窓の列。a から浅い方へ、
            「H が色を持ち、t の主が覆わない窓」が全部 t の色と一致する限り伸ばせる（最初の不一致で止まる）。
            走りの中で直るのは色が違っていた窓（約半分）。
  上限    = 255 個のどの目標でも（穴なし・最深で）助け紙に使える場合の最良の走り。設計で助け紙を選べる場合の天井。

使い方: python3 tools/gh_helper_run.py <dcache dir> <seed...>
"""
import sys, os

FNV = 1469598103934665603
PR = 1099511628211
M64 = (1 << 64) - 1


def load_in(seed):
    with open(f'external_tools/in/{seed:04d}.txt') as f:
        f.readline()
        tg = []
        for _ in range(256):
            s = f.readline().strip()
            m = 0
            for j, ch in enumerate(s):
                if ch == '1':
                    m |= 1 << j
            tg.append(m)
    return tg


def dc_name(tgt):
    h = FNV
    for t in tgt:
        h ^= t
        h = (h * PR) & M64
        h ^= h >> 29
    h ^= (8 * 0x9E3779B97F4A7C15) & M64
    return f'{h:016x}.txt'


def load_dc(fn):
    f = open(fn).read().split()
    GS = int(f[0]); np_ = int(f[1]); i = 2
    rank = [int(x) for x in f[i:i + 64]]; i += 64
    papers = []
    for p in range(np_):
        papers.append((int(f[i]), int(f[i + 1]), int(f[i + 3]))); i += 5
    ml = []
    for a in range(256):
        c = int(f[i + 2]); i += 3
        ml.append([int(x) for x in f[i:i + c]]); i += c
    return GS, rank, papers, ml


def main():
    d = sys.argv[1]
    seeds = [int(x) for x in sys.argv[2:]]
    bands = {}
    for seed in seeds:
        tgt = load_in(seed)
        fn = os.path.join(d, dc_name(tgt))
        if not os.path.exists(fn):
            print('no cache for seed', seed); continue
        GS, rank, papers, ml = load_dc(fn)
        wr = [0] * 64
        for w in range(64):
            wr[rank[w]] = w
        anc_rank = [rank[w] if s else -1 for (s, c, w) in papers]
        for a in range(256):
            cov = 0; r = -1
            for q in ml[a]:
                cov |= papers[q][0]; r = max(r, anc_rank[q])
            T = tgt[a]
            tail = [wr[k] for k in range(r + 1, 64) if not (cov >> wr[k] & 1)]
            ntail = len(tail)
            # (1) 今の設計の深い紙
            best = 0
            for q, (s, c, w) in enumerate(papers):
                aq = anc_rank[q]
                if aq <= r or q in ml[a]:
                    continue
                run = 0
                for k in range(aq, r, -1):
                    ww = wr[k]
                    if cov >> ww & 1 or not (s >> ww & 1):
                        continue
                    if (c >> ww & 1) == (T >> ww & 1):
                        run += 1
                    else:
                        break
                best = max(best, run)
            # (2) 上限: どの目標でも全面・最深の助け紙に
            best2 = 0
            for b in range(256):
                if b == a:
                    continue
                run = 0
                for ww in reversed(tail):  # tail は rank 昇順なので深い方から
                    if (tgt[b] >> ww & 1) == (T >> ww & 1):
                        run += 1
                    else:
                        break
                best2 = max(best2, run)
            band = min(r // 8, 7)
            e = bands.setdefault(band, [0, 0, 0, 0])
            e[0] += 1; e[1] += ntail; e[2] += best; e[3] += best2
    print('主の最深 rank 帯 | 目標数 | 尾の窓 | 今の深い紙の最良の走り | 設計の上限の走り（255 目標から）')
    for b in sorted(bands):
        n, nt, b1, b2 = bands[b]
        print(f'{b*8:2d}-{b*8+7:2d} | {n:5d} | {nt/n:6.2f} | {b1/n:6.2f} | {b2/n:6.2f}')
    n = sum(v[0] for v in bands.values())
    print(f'all | {n} | {sum(v[1] for v in bands.values())/n:.2f} | {sum(v[2] for v in bands.values())/n:.2f} | {sum(v[3] for v in bands.values())/n:.2f}')


if __name__ == '__main__':
    main()

#!/usr/bin/env python3
# 08yp の設計キャッシュ（AHC_DCACHE）を読み、机上見積もりに使う統計を出す。
# 使い方: python3 dcstat.py <dc のディレクトリ（seed ごと）> <入力ファイル>
import sys, os, glob
def load(dcdir, inp):
    f = glob.glob(os.path.join(dcdir, '*.txt'))[0]
    tok = open(f).read().split()
    it = iter(tok)
    GS = int(next(it)); np_ = int(next(it))
    rank = [int(next(it)) for _ in range(64)]
    papers = []
    for i in range(np_):
        supp = int(next(it)); colr = int(next(it)); sg = int(next(it)); win = int(next(it)); wP = float(next(it))
        papers.append(dict(supp=supp, colr=colr, single=sg, win=win, wP=wP))
    tg = []
    for a in range(256):
        role = int(next(it)); grp = int(next(it)); c = int(next(it))
        ml = [int(next(it)) for _ in range(c)]
        tg.append(dict(role=role, grp=grp, ml=ml))
    L = open(inp).read().split()
    A = L[4:4+256]
    tgt = [sum((1 << j) for j in range(64) if s[j] == '1') for s in A]
    return GS, rank, papers, tg, tgt
if __name__ == '__main__':
    GS, rank, P, T, tgt = load(sys.argv[1], sys.argv[2])
    pc = lambda x: bin(x).count('1')
    print('GS', GS, 'papers', len(P))
    # 紙ごとの利用（目標の数）
    use = [0]*len(P)
    for t in T:
        for x in t['ml']: use[x] += 1
    # 取っ手のビットの rank ごとの束
    seg = {}
    for i, p in enumerate(P):
        seg.setdefault(rank[p['win']], []).append(i)
    print('束の大きさ（rank: 枚数）', ' '.join(f"{r}:{len(seg[r])}" for r in sorted(seg)))
    # 目標ごとの覆い・覆えない
    unc = []; trunc = []; hole = []; nm = []
    for a, t in enumerate(T):
        cov = 0
        for x in t['ml']: cov |= P[x]['supp']
        u = 64 - pc(cov)
        mr = max(rank[P[x]['win']] for x in t['ml'])
        tr = sum(1 for w in range(64) if rank[w] > mr)
        unc.append(u); trunc.append(tr); hole.append(u - tr); nm.append(len(t['ml']))
    n = 256
    print('覆えないビット/目標 %.2f  うち主より後ろ（切り詰め） %.2f  穴 %.2f  主の枚数 %.3f' % (sum(unc)/n, sum(trunc)/n, sum(hole)/n, sum(nm)/n))
    print('紙の色のあるビット 平均 %.1f' % (sum(pc(p['supp']) for p in P)/len(P)))
    # 利用の分布
    from collections import Counter
    print('紙の利用（目標の数: 枚数）', sorted(Counter(use).items()))

def roles(dcdir, inp):
    GS, rank, P, T, tgt = load(dcdir, inp)
    pc = lambda x: bin(x).count('1')
    # 紙の役: 単独で目標になる紙（主の 1 枚目）か、上乗せだけか
    alone = set(); over = set(); base = set()
    for t in T:
        if len(t['ml']) == 1: alone.add(t['ml'][0])
        else:
            # ml の並び: 0 が上? 1 が上? 支持の大きさで判定
            for x in t['ml']: pass
    use = [0]*len(P)
    for t in T:
        for x in t['ml']: use[x] += 1
    byr = {}
    for i, p in enumerate(P):
        r = rank[p['win']]
        byr.setdefault(r, []).append((use[i], pc(p['supp']), i in alone))
    for r in sorted(byr):
        print(r, byr[r])

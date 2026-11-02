#!/usr/bin/env python3
# notes_skeleton.md の見積もり（08ye の設計キャッシュから、仕組みごとの得の上限・値段を数える）
# 使い方:
#   1) 設計を作る（反復固定の経路、seed ごとに別のディレクトリ）
#      AHC_DTIME=0 AHC_GIT=2e7 AHC_PIT=4e6 AHC_PSTOP=1e9 AHC_PLANTL=99 AHC_TL=99 AHC_LOCAL=1 \
#      AHC_DCACHE=<DC>/0000 bin/08ye_plan < external_tools/in/0000.txt > /dev/null
#   2) python3 tools/skel_bounds.py <dig|chandle|dynexp|blockrp> <DC> 0000 0001 ...
# 設計キャッシュの形式: GS 枚数 / 窓の rank 64 個 / 紙ごとに supp colr single win 重み / 目標ごとに 役 組 枚数 紙...
#   紙の並び = 初期の重ね順（rank の浅い順、区間の中は上から）
import sys, glob, random, statistics
N = 64
IN = 'external_tools/in'

def load_input(path):
    with open(path) as f:
        n, k, p, r = map(int, f.readline().split())
        tg = []
        for _ in range(p):
            s = f.readline().strip(); m = 0
            for j, ch in enumerate(s):
                if ch == '1': m |= 1 << j
            tg.append(m)
    return tg

def load_design(path):
    tok = open(path).read().split(); it = iter(tok)
    GS = int(next(it)); npp = int(next(it))
    rank = [int(next(it)) for _ in range(N)]
    P = []
    for _ in range(npp):
        supp, colr, sg, win, wp = (int(next(it)) for _ in range(5))
        P.append(dict(supp=supp, colr=colr, win=win))
    T = []
    for _ in range(256):
        role, grp, c = int(next(it)), int(next(it)), int(next(it))
        T.append(dict(role=role, mains=[int(next(it)) for _ in range(c)]))
    return GS, rank, P, T

def common(dc, s):
    GS, rank, P, T = load_design(glob.glob(f'{dc}/{s}/*.txt')[0])
    use = [0.0] * len(P)
    for t in T:
        for p in t['mains']: use[p] += 1 / 256
    byw, pos = {}, [0] * len(P)
    for i, p in enumerate(P):
        byw.setdefault(p['win'], []).append(i); pos[i] = len(byw[p['win']]) - 1
    return GS, rank, P, T, use, byw, pos

def cmd_dig(dc, seeds):
    # 静的な掘り出しの見積もり、取っ手を k 個ただで増やせたときの上限（貪欲: 1 枚を区間から抜くと下の紙が 1 つずつ上がる）
    curves = []
    for s in seeds:
        GS, rank, P, T, use, byw, pos = common(dc, s)
        dig = sum(use[i] * pos[i] for i in range(len(P)))
        lists = {w: list(v) for w, v in byw.items()}; tot = 0; cur = {}
        for k in range(1, 65):
            best = max(((use[i] * idx + sum(use[j] for j in L[idx + 1:]), w, idx)
                        for w, L in lists.items() for idx, i in enumerate(L)))
            tot += best[0]; lists[best[1]].pop(best[2])
            if k in (8, 18, 32, 46, 64): cur[k] = tot
        curves.append((dig, cur))
        print(s, f'static main dig/order={dig:.3f}', ' '.join(f'k{k}:{v:.3f}' for k, v in cur.items()))
    print('mean static dig', round(statistics.mean(c[0] for c in curves), 3),
          {k: round(statistics.mean(c[1][k] for c in curves), 3) for k in curves[0][1]})

def cmd_chandle(dc, seeds):
    # 浅い窓 h を紙 z の取っ手にする値段: z より上の紙をすべて h で穴に → それらでしか h を覆えない目標に浅い穴（1 つ 0.5 手）
    for s in seeds:
        GS, rank, P, T, use, byw, pos = common(dc, s)
        Cw = [w for w in range(N) if rank[w] < GS]
        res = []
        for z in range(len(P)):
            L = byw[P[z]['win']]
            gain = use[z] * pos[z] + sum(use[j] for j in L[pos[z] + 1:])
            best = None
            for h in Cw:
                lost = 0
                for t in T:
                    ca = any(P[p]['supp'] >> h & 1 for p in t['mains'] if p < z)
                    co = any(P[p]['supp'] >> h & 1 for p in t['mains'] if p >= z)
                    if ca and not co: lost += 1
                c = 0.5 * lost / 256
                if best is None or c < best: best = c
            res.append((gain - best, gain, best, rank[P[z]['win']], pos[z]))
        res.sort(reverse=True)
        print(s, 'top net:', [(round(r[0], 3), 'rank', r[3], 'pos', r[4]) for r in res[:3]],
              'sum of positive nets', round(sum(r[0] for r in res if r[0] > 0), 3))

def cmd_dynexp(dc, seeds):
    # 動的な隠し方: 紙 σ に待機窓より深い窓 q の色を 1 つ足す。得 = 0.39 × q を覆えるようになる利用者 / 256、
    # 損の下界 = σ が q の列の一番上に乗るので区間 q の紙を q で掘り出すたび +1 手（区間 q の利用率の和）
    for s in seeds:
        tg = load_input(f'{IN}/{s}.txt')
        GS, rank, P, T, use, byw, pos = common(dc, s)
        users = [[] for _ in P]
        for a, t in enumerate(T):
            for p in t['mains']: users[p].append(a)
        Lq = {w: sum(use[i] for i in v) for w, v in byw.items()}
        cov = [0] * 256
        for a, t in enumerate(T):
            for p in t['mains']: cov[a] |= P[p]['supp']
        rat = []
        for i, p in enumerate(P):
            r = rank[p['win']]
            for q in Lq:
                if rank[q] <= r: continue
                for c in (0, 1):
                    g = sum(1 for a in users[i] if not (cov[a] >> q & 1) and ((tg[a] >> q) & 1) == c)
                    if g: rat.append(0.39 * g / 256 / Lq[q])
        rat.sort(reverse=True)
        print(s, 'cells', len(rat), 'best gain/loss', round(rat[0], 3), 'median', round(statistics.median(rat), 3))

def cmd_blockrp(dc, seeds):
    # 掘り出しでどける紙を範囲塗りに兼ねられたら（物理的には不可）の上限: 主の接頭辞の中の穴だけに見え、
    # 深い側から色が全部合う範囲だけ使う。得 = max(0, 直る色違いの窓 − 戻す 1 手)。区間の一番上の色は半分ずつ
    random.seed(1); allg = []
    for s in seeds:
        tg = load_input(f'{IN}/{s}.txt')
        GS, rank, P, T, use, byw, pos = common(dc, s)
        tot = 0
        for a, t in enumerate(T):
            cov = 0
            for p in t['mains']: cov |= P[p]['supp']
            bl = []
            for p in t['mains']:
                L = byw[P[p]['win']]; bl += L[:L.index(p)]
            mr = max(rank[P[p]['win']] for p in t['mains'])
            holes = [x for x in range(N) if not (cov >> x & 1) and rank[x] <= mr]
            acc = 0
            for _ in range(50):
                wrong = {x for x in holes if random.random() < 0.5}; best = 0
                for b in bl:
                    V = sorted((x for x in holes if P[b]['supp'] >> x & 1), key=lambda x: -rank[x]); fx = 0
                    for x in V:
                        if ((P[b]['colr'] >> x) & 1) != ((tg[a] >> x) & 1): break
                        if x in wrong: fx += 1
                        best = max(best, fx - 1)
                acc += best
            tot += acc / 50 / 256
        allg.append(tot); print(s, f'gain/order <= {tot:.3f}')
    print('mean', round(statistics.mean(allg), 3))

if __name__ == '__main__':
    {'dig': cmd_dig, 'chandle': cmd_chandle, 'dynexp': cmd_dynexp, 'blockrp': cmd_blockrp}[sys.argv[1]](sys.argv[2], sys.argv[3:])

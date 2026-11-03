#!/usr/bin/env python3
# notes_beyond の追加の机上見積もり
#  (D) 最近使った主の山（戻さずに積む）: でたらめな重ね順で、紙を動かせるまでの最小の掘り出し
#  (E) 並べ順の隣どうしの入れ替えに要る手
#  (F) 主の真下の予備の紙: 予備の紙が次の主の覆えないビットに出す色
import sys, os, random
sys.path.insert(0, os.path.dirname(__file__))
from dcstat import load
pc = lambda x: bin(x).count('1')
ROOT = '/home/berry/Atc/ahc074'
MASK = (1 << 64) - 1
def mindig(order, y, supp):
    # 紙 y を動かすのに上からどける必要のある紙の数の最小（y の色のあるビットのどれかで）
    above = order[:order.index(y)]
    best = 10**9
    s = supp[y]
    while s:
        b = (s & -s).bit_length() - 1; s &= s - 1
        k = sum(1 for z in above if (supp[z] >> b) & 1)
        best = min(best, k)
    return best
def run(dcdir, inp, rng):
    GS, rank, P, T, tgt = load(dcdir, inp)
    nP = len(P)
    supp = [p['supp'] for p in P]
    cov = []
    for t in T:
        c = 0
        for x in t['ml']: c |= supp[x]
        cov.append(c)
    out = {}
    # (D) でたらめな重ね順（一様な注文での最近使った順と同じ分布）。実際の支持 / 目標の全ビットに色（単独の紙を全面に）
    for name, sp in (('real', supp), ('full', [MASK if len([1 for t in T if x in t['ml']]) else 0 for x in range(nP)])):
        tot = 0; vis = 0; n = 0
        for _ in range(40):
            order = list(range(nP)); rng.shuffle(order)
            # 見えている紙の数
            seen = set(); cover = 0
            for z in order:
                if sp[z] & ~cover: seen.add(z)
                cover |= sp[z]
            vis += len(seen)
            for _ in range(10):
                a = rng.randrange(256)
                for x in T[a]['ml']:
                    tot += mindig(order, x, sp); n += 1
        out['deck_' + name + '_vis'] = vis / 40; out['deck_' + name + '_dig/use'] = tot / n
    # (E) 並べ順の隣の 2 つ (r, r+1) を入れ替えるとき、束 r+1 の紙のうち r のビットに色のある紙の数（束を移す必要がある紙）
    winOfRank = [0]*64
    for w in range(64): winOfRank[rank[w]] = w
    segs = {}
    for i, p in enumerate(P): segs.setdefault(rank[p['win']], []).append(i)
    sw = []
    for r in range(GS, 63):
        a = winOfRank[r]
        movers = sum(1 for i in segs.get(r + 1, []) if (supp[i] >> a) & 1)
        stay = len(segs.get(r, []))
        sw.append(min(movers, stay) if movers else 0)
    out['swap_moves_avg'] = sum(sw) / len(sw)
    # (F) 主の真下に予備の紙 R を 1 枚置いたとき、次の主の覆えないビットのうち R が色を出すビットの数と、その色が合う割合
    s1 = s2 = n = 0
    for _ in range(20000):
        a = rng.randrange(256); r = rng.randrange(nP)
        m = supp[r] & ~cov[a] & MASK
        s1 += pc(m); s2 += pc(m & ~(P[r]['colr'] ^ tgt[a])); n += 1
    out['reserve_shown'] = s1 / n; out['reserve_agree'] = s2 / max(1, s1)
    return out
if __name__ == '__main__':
    base = sys.argv[1]; seeds = sys.argv[2:]
    rng = random.Random(2)
    acc = {}
    for s in seeds:
        o = run(os.path.join(base, s), os.path.join(ROOT, 'external_tools/in', s + '.txt'), rng)
        print(s, ' '.join(f'{k}={v:.3f}' for k, v in o.items()))
        for k, v in o.items(): acc.setdefault(k, []).append(v)
    print('平均', ' '.join(f'{k}={sum(v)/len(v):.3f}' for k, v in acc.items()))

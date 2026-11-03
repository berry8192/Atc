#!/usr/bin/env python3
# notes_beyond の机上見積もり。08yp の設計キャッシュ（tools/beyond/dcstat.py の load）を使う。
# 使い方: python3 est.py <dc の親ディレクトリ> <seed...>   （dc/<seed>/*.txt と external_tools/in/<seed>.txt）
import sys, os, random
sys.path.insert(0, os.path.dirname(__file__))
from dcstat import load
pc = lambda x: bin(x).count('1')
ROOT = '/home/berry/Atc/ahc074'

def analyze(dcdir, inp, rng):
    GS, rank, P, T, tgt = load(dcdir, inp)
    nP = len(P)
    use = [0]*nP
    for t in T:
        for x in t['ml']: use[x] += 1
    segOf = [rank[p['win']] for p in P]
    segs = {}
    for i in range(nP): segs.setdefault(segOf[i], []).append(i)
    for r in segs: segs[r].sort(key=lambda i: -use[i])   # 重さの順（今の解の並べ方に近い）
    cov = []; colT = []
    for a, t in enumerate(T):
        c = 0
        for x in t['ml']: c |= P[x]['supp']
        cov.append(c)
    out = {}
    # (A) 束の中の並べ方: 重さの順で固定 / 使ったら束の一番上 / 使ったら束の一番下 / でたらめ
    def simdig(policy, n=200000):
        st = {r: list(v) for r, v in segs.items()}
        if policy == 'rand':
            for r in st: rng.shuffle(st[r])
        tot = 0; prev = -1
        for _ in range(n):
            a = rng.randrange(256)
            while a == prev: a = rng.randrange(256)
            prev = a
            for x in T[a]['ml']:
                s = st[segOf[x]]; i = s.index(x); tot += i
                if policy == 'mtf': s.pop(i); s.insert(0, x)
                elif policy == 'mtb': s.pop(i); s.append(x)
        return tot / n
    out['dig_static'] = simdig('static'); out['dig_mtf'] = simdig('mtf'); out['dig_mtb'] = simdig('mtb'); out['dig_rand'] = simdig('rand')
    # (A2) 掘り出しの下限（どんな状態でも、掘り出し j 手以下で動かせる紙は 64(j+1) 枚まで）
    ws = sorted(use, reverse=True)
    lb = sum(w * (i // 64) for i, w in enumerate(ws)) / 256
    out['dig_lb64'] = lb
    nh = 64 - GS
    out['dig_lb_handles'] = sum(w * (i // nh) for i, w in enumerate(ws)) / 256
    # (B) 前の主を残して次の土台にする: 次の主の覆えないビットのうち、前の主が覆うビットの数と、色が合う割合
    s1 = 0; s2 = 0; n = 0
    for _ in range(20000):
        a = rng.randrange(256); b = rng.randrange(256)
        if a == b: continue
        m = cov[a] & ~cov[b] & ((1 << 64) - 1)
        s1 += pc(m); s2 += pc(m & ~(tgt[a] ^ tgt[b])); n += 1
    out['prev_cover_unc'] = s1 / n; out['prev_agree'] = s2 / max(1, s1)
    out['unc'] = sum(64 - pc(c) for c in cov) / 256
    # (C) 全員に後ろへの延長（主の色を取っ手のビットより後ろにも持たせる）: 取っ手のビットで上に乗る紙の数
    #   紙 z が目標の色を全ビットに持つとする（単独の目標の紙だけ、または全員）
    order = sorted(range(nP), key=lambda i: (segOf[i], segs[segOf[i]].index(i)))  # 重ねの上から
    pos = {z: k for k, z in enumerate(order)}
    # 紙ごとに「目標の色を持たせたいビット」: その紙を一番上の主に使う目標の、紙が今は穴のビットのうち、主の誰も覆わないビット
    want = [0]*nP
    for a, t in enumerate(T):
        top = t['ml'][-1] if len(t['ml']) > 0 else None
        for x in t['ml']:
            want[x] |= ((1 << 64) - 1) & ~cov[a]
    extra_dig = 0.0; gain_unc = 0.0
    for a, t in enumerate(T):
        for x in t['ml']:
            h = P[x]['win']
            # x の取っ手のビット h で、x より上にいて h に延長を持つ紙の数
            k = sum(1 for z in order[:pos[x]] if (want[z] >> h) & 1)
            extra_dig += k
    out['ext_extra_dig'] = extra_dig / 256
    return out

if __name__ == '__main__':
    base = sys.argv[1]; seeds = sys.argv[2:]
    rng = random.Random(1)
    acc = {}
    for s in seeds:
        o = analyze(os.path.join(base, s), os.path.join(ROOT, 'external_tools/in', s + '.txt'), rng)
        print(s, ' '.join(f'{k}={v:.3f}' for k, v in o.items()))
        for k, v in o.items(): acc.setdefault(k, []).append(v)
    print('平均', ' '.join(f'{k}={sum(v)/len(v):.3f}' for k, v in acc.items()))

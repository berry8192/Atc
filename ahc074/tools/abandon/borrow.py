import sys, glob, collections
sys.path.insert(0, 'tools/beyond')
from dcstat import load
import numpy as np
S = sys.argv[1]
pc = lambda x: bin(x).count('1')
print('GS  seed  T/order  single:ok  single:min-mismatch(median,min)  pair:ok  pair:min-mismatch(median)')
for gs in (8, 12, 16, 20):
    for seed in ('0000', '0001', '0002'):
        d = '%s/dc_%d_%s' % (S, gs, seed)
        GS, rank, P, T, tgt = load(d, 'in_big/in/%s.txt' % seed)
        Tt = int(open('%s/st_%d_%s.txt' % (S, gs, seed)).read().split('T=')[-1].split()[0])
        supp = [p['supp'] for p in P]; colr = [p['colr'] for p in P]
        own = [set(t['ml']) for t in T]
        ok1 = 0; mins = []; ok2 = 0; mins2 = []
        for a in range(256):
            t = tgt[a]
            mm = [pc((colr[k] ^ t) & supp[k]) if k not in own[a] else 99 for k in range(len(P))]
            m1 = min(mm); mins.append(m1); ok1 += (m1 == 0)
            # 2 枚: 上 X、下 Y（どちらも自分の紙でない）。見える = X の色のビットは X、残りの Y の色のビットは Y
            best2 = 99
            order = sorted(range(len(P)), key=lambda k: mm[k])[:40]  # 上の紙は外れの少ない 40 枚から
            for x in order:
                if x in own[a]: continue
                ex = mm[x]
                if ex >= best2: continue
                for y in range(len(P)):
                    if y == x or y in own[a]: continue
                    m = ex + pc((colr[y] ^ t) & supp[y] & ~supp[x])
                    if m < best2: best2 = m
            mins2.append(best2); ok2 += (best2 == 0)
        ms = sorted(mins); ms2 = sorted(mins2)
        print('%2d  %s  %.2f     %3d        %2d,%2d                          %3d      %2d' % (gs, seed, Tt / 1024, ok1, ms[128], ms[0], ok2, ms2[128]))

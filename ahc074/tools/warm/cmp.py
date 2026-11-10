import sys, glob, os
sys.path.insert(0, '/home/berry/Atc/ahc074/tools/beyond')
from dcstat import load
S = os.environ.get('WARM_DIR', os.path.dirname(os.path.abspath(__file__)))  # run.sh の置き場と同じ
pc = lambda x: bin(x).count('1')
def stats(tag, seed):
    GS, rank, P, T, tgt = load(f'{S}/dc_{tag}_{seed}', f'/home/berry/Atc/ahc074/in_big/in/{seed}.txt')
    use = [0]*len(P)
    for t in T:
        for x in t['ml']: use[x] += 1
    seg = [0]*64
    for p in P: seg[rank[p['win']]] += 1
    unc = trunc = shh = 0
    for t in T:
        cov = 0
        for x in t['ml']: cov |= P[x]['supp']
        unc += 64 - pc(cov)
        mr = max(rank[P[x]['win']] for x in t['ml'])
        trunc += sum(1 for w in range(64) if rank[w] > mr)
        # 先頭 GS ビットのうち、一番上の紙の穴（下の紙で見える所も含む）
        top = P[t['ml'][0]]['supp']
        shh += sum(1 for w in range(64) if rank[w] < GS and not (top >> w) & 1)
    w3 = sum(1 for u in use if u == 3)
    # 重さごとの取っ手の位置の平均
    byw = {}
    for i, p in enumerate(P): byw.setdefault(use[i], []).append(rank[p['win']])
    zones = [sum(seg[20:38]), sum(seg[38:50]), sum(seg[50:64])]
    return dict(unc=unc/256, trunc=trunc/256, shh=shh, w3=w3, nm=sum(len(t['ml']) for t in T)/256,
                cells=sum(pc(p['supp']) for p in P)/len(P), zones=zones,
                byw={k: sum(v)/len(v) for k, v in byw.items()}, seg=seg, GS=GS)
seeds = sorted({os.path.basename(d)[-4:] for d in glob.glob(f'{S}/dc_x1_*')} & {os.path.basename(d)[-4:] for d in glob.glob(f'{S}/dc_x100_*')})
import statistics as st
keys = ['unc', 'trunc', 'shh', 'w3', 'nm', 'cells']
agg = {t: {k: [] for k in keys + ['z0', 'z1', 'z2']} for t in ['x1', 'x100']}
segsum = {t: [0]*64 for t in ['x1', 'x100']}
bw = {t: {} for t in ['x1', 'x100']}
for s in seeds:
    for t in ['x1', 'x100']:
        r = stats(t, s)
        for k in keys: agg[t][k].append(r[k])
        for i, z in enumerate(r['zones']): agg[t]['z%d' % i].append(z)
        for i in range(64): segsum[t][i] += r['seg'][i]
        for k, v in r['byw'].items(): bw[t].setdefault(k, []).append(v)
print('seeds', len(seeds))
for k in keys + ['z0', 'z1', 'z2']:
    a, b = agg['x1'][k], agg['x100'][k]
    d = [y - x for x, y in zip(a, b)]
    print('%-6s x1 %7.2f  x100 %7.2f  diff %+.2f ± %.2f' % (k, st.mean(a), st.mean(b), st.mean(d), st.stdev(d)/len(d)**0.5 if len(d) > 1 else 0))
print('重さごとの取っ手の並べ順の位置（平均）')
for k in sorted(bw['x1']):
    print('  重さ', k, 'x1 %.1f  x100 %.1f' % (st.mean(bw['x1'][k]), st.mean(bw['x100'].get(k, [0]))))
n = len(seeds)
print('束の大きさ（並べ順 20〜63、ケース平均）')
print('  x1  ', ' '.join('%.1f' % (segsum['x1'][i]/n) for i in range(20, 64)))
print('  x100', ' '.join('%.1f' % (segsum['x100'][i]/n) for i in range(20, 64)))

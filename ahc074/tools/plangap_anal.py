# plangap: mode 1 の出力 (PG_MODE=1 の S 行) を集計する。使い方: python3 tools/plangap_anal.py <出力の dir>
import sys, re, glob, math, collections
# mode 1 の出力 (S 行) を集計
files = sorted(glob.glob(sys.argv[1] + '/*.out'))
HS = [1, 2, 4, 8, 16, 32]
def cum(s):
    v = [int(x) for x in s.strip('/').split('/') if x]
    return v
rows = []
for f in files:
    seed = f.split('/')[-1][:4]
    recs = []
    for line in open(f):
        line = line.rstrip('\n')
        if line.startswith('S '): recs.append(line)
        elif line.startswith('  BEAM:') and ' | ' in line and recs:
            recs[-1] += ' | ' + line.split(' | ', 1)[1]
    for line in recs:
        parts = line.split(' | ')
        head = parts[0]
        d = dict(re.findall(r'(\w+)=(\S+)', head))
        r = dict(seed=seed, r=int(d['r']), L=int(d['L']), outP=int(d['outP']), outPI=int(d['outPI']), cP=cum(d['cP']), cPI=cum(d['cPI']), tags=d['tags'], W={})
        for p in parts[1:]:
            m = re.match(r'W(\d+) tot=(\d+)', p)
            W = int(m.group(1)); tot = int(m.group(2))
            e = dict(re.findall(r'(\w+)=(\S+)', p))
            w = dict(tot=tot)
            if tot < r['L']:
                w.update(cut=int(e['cut']), cuttag=e['cuttag'], outB=int(e['outB']), cB=cum(e['cB']), ptail=e['ptail'], pcls=[int(x) for x in e['pcls'].split(',')], bcls=[int(x) for x in e['bcls'].split(',')], bB=int(e['bB']), fbB=int(e['fbB']))
            r['W'][W] = w
        rows.append(r)
nW = max(len(r['W']) for r in rows)
rows = [r for r in rows if len(r['W']) == nW]
n = len(rows)
print('samples', n, 'seeds', len(files), 'mean L', sum(r['L'] for r in rows) / n)
def ms(v):
    m = sum(v) / len(v)
    sd = math.sqrt(sum((x - m) ** 2 for x in v) / (len(v) - 1)) if len(v) > 1 else 0
    return m, sd / math.sqrt(len(v))
# 推定の帳簿の対照: cP と cPI の差
for h in range(len(HS)):
    v = [(r['cPI'][h] - r['cP'][h]) for r in rows if len(r['cP']) > h]
    m, se = ms(v)
    print(f' inferBook control h={HS[h]}: cPI-cP = {m:+.3f} ± {se:.3f}')
Ws = sorted(rows[0]['W'].keys())
for W in Ws:
    g = [r['L'] - r['W'][W]['tot'] for r in rows]
    m, se = ms(g)
    imp = [r for r in rows if r['W'][W]['tot'] < r['L']]
    print(f'W={W}: gross {m:.3f} ± {se:.3f} moves/order ({100*m/ (sum(r["L"] for r in rows)/n):.2f}%), improved {len(imp)}/{n} = {100*len(imp)/n:.1f}%')
    dist = collections.Counter(r['L'] - r['W'][W]['tot'] for r in rows)
    print('   dist', sorted(dist.items()))
    # 正味 (h ごと)
    for h in range(len(HS)):
        v = []
        for r in rows:
            w = r['W'][W]
            if w['tot'] < r['L'] and len(w['cB']) > h and len(r['cP']) > h:
                v.append((r['L'] + r['cP'][h]) - (w['tot'] + w['cB'][h]))
            elif w['tot'] >= r['L']:
                v.append(0)
        m, se = ms(v)
        vi = [(r['L'] + r['cP'][h]) - (r['W'][W]['tot'] + r['W'][W]['cB'][h]) for r in imp if len(r['W'][W]['cB']) > h]
        mi, sei = ms(vi)
        # 推定の帳簿の対照を引いた版 (ビームの側は推定の帳簿なので、計画も推定の帳簿 cPI で比べる)
        vI = []
        for r in rows:
            w = r['W'][W]
            if w['tot'] < r['L'] and len(w['cB']) > h:
                vI.append((r['L'] + r['cPI'][h]) - (w['tot'] + w['cB'][h]))
            elif w['tot'] >= r['L']:
                vI.append(0)
        mI, seI = ms(vI)
        print(f'   net h={HS[h]:2d}: {m:+.3f} ± {se:.3f} /order  (vs inferred-planner {mI:+.3f} ± {seI:.3f});  per improved order {mi:+.3f} ± {sei:.3f}')
    # 外の紙
    dout = [r['W'][W]['outB'] - r['outPI'] for r in imp]
    print(f'   out-of-home papers at end: beam - planner(inferred) = {sum(dout)/len(dout):+.2f} per improved order')
    # 段: 切る位置の段
    ct = collections.Counter(r['W'][W]['cuttag'] for r in imp)
    print('   cut tag', ct.most_common())
    # 段: 置き換えた計画の尾の段 (改善した注文の合計)
    pt = collections.Counter()
    for r in imp:
        for kv in r['W'][W]['ptail'].strip(',').split(','):
            if not kv: continue
            k, v = kv.split(':'); pt[k] += int(v)
    print('   replaced planner tail tags (sum over improved):', pt.most_common())
    pc = [sum(r['W'][W]['pcls'][i] for r in imp) for i in range(5)]
    bc = [sum(r['W'][W]['bcls'][i] for r in imp) for i in range(5)]
    names = ['main', 'ret', 'in', 'out', 'mv']
    print('   classes planner tail:', dict(zip(names, pc)))
    print('   classes beam tail   :', dict(zip(names, bc)))
    print('   diff (planner-beam) per order:', {nm: round((pc[i] - bc[i]) / n, 4) for i, nm in enumerate(names)})
    # 長さ帯
    band = collections.defaultdict(list)
    for r in rows:
        band[min(r['L'] // 4, 6)].append(r['L'] - r['W'][W]['tot'])
    print('   by L band:', {f'{4*k}-{4*k+3}': (len(v), round(sum(v)/len(v), 3)) for k, v in sorted(band.items())})
    bb = sum(r['W'][W]['bB'] for r in imp); fb = sum(r['W'][W]['fbB'] for r in imp)
    print(f'   errors in beam-branch rollouts {bb}, fallback triggers {fb}')

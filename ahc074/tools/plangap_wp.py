# plangap: mode 1 の出力で、ビームの近道が後で払う手を「外の紙の増え」と「区間の中の並びの重さの増え」で回帰する。使い方: python3 tools/plangap_wp.py <出力の dir>
import sys, re, glob, math
rows = []
for f in sorted(glob.glob(sys.argv[1] + '/*.out')):
    for line in open(f):
        if not line.startswith('S '): continue
        head, *ws = line.rstrip('\n').split(' | ')
        d = dict(re.findall(r'(\w+)=(\S+)', head))
        cP = [int(x) for x in d['cPI'].strip('/').split('/') if x]
        L = int(d['L']); wpPI = int(d['wpPI']); outPI = int(d['outPI']); wp0 = int(d['wp0'])
        e = dict(re.findall(r'(\w+)=(\S+)', ws[0])); tot = int(re.match(r'W\d+ tot=(\d+)', ws[0]).group(1))
        if tot >= L:
            rows.append(dict(imp=False, wp0=wp0, wpP=wpPI)); continue
        cB = [int(x) for x in e['cB'].strip('/').split('/') if x]
        rows.append(dict(imp=True, g=L - tot, dout=int(e['outB']) - outPI, dwp=int(e['wpB']) - wpPI, wp0=wp0, wpP=wpPI,
                         net=[(L + cP[h]) - (tot + cB[h]) for h in range(min(len(cP), len(cB)))]))
imp = [r for r in rows if r['imp']]
print('samples', len(rows), 'improved', len(imp))
print('planner: mean wpos change per order (end - start)', sum(r['wpP'] - r['wp0'] for r in rows) / len(rows))
print('improved: mean gross %.2f, dOut %.2f, dWpos %.2f' % (sum(r['g'] for r in imp)/len(imp), sum(r['dout'] for r in imp)/len(imp), sum(r['dwp'] for r in imp)/len(imp)))
# least squares: lost = g - net@h  ~ a*dout + b*dwp
for hi, h in [(2, 4), (3, 8), (4, 16)]:
    X = [(r['dout'], r['dwp'], r['g'] - r['net'][hi]) for r in imp if len(r['net']) > hi]
    sxx = sum(a*a for a,b,y in X); syy = sum(b*b for a,b,y in X); sxy = sum(a*b for a,b,y in X)
    sxz = sum(a*y for a,b,y in X); syz = sum(b*y for a,b,y in X)
    det = sxx*syy - sxy*sxy
    ca = (sxz*syy - syz*sxy)/det; cb = (syz*sxx - sxz*sxy)/det
    print(f'h={h}: later cost ≈ {ca:.2f} × dOut + {cb:.3f} × dWpos  (n={len(X)}, mean later cost {sum(y for a,b,y in X)/len(X):.2f})')
for lo, hi_ in [(-999, 0), (1, 5), (6, 999)]:
    sel = [r for r in imp if lo <= r['dwp'] <= hi_ and len(r['net']) > 2]
    if sel: print(f'dWpos in [{lo},{hi_}]: n={len(sel)} gross {sum(r["g"] for r in sel)/len(sel):.2f} net@4 {sum(r["net"][2] for r in sel)/len(sel):+.2f} dOut {sum(r["dout"] for r in sel)/len(sel):.2f}')

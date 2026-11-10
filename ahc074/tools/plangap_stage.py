import sys, re, collections
import os
exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'plangap_anal.py')).read().split("nW = max")[0])
nW = max(len(r['W']) for r in rows); rows = [r for r in rows if len(r['W']) == nW]
n = len(rows)
st = collections.Counter()
for r in rows:
    for kv in r['tags'].strip(',').split(','):
        if kv: k, v = kv.split(':'); st[k] += int(v)
print('planner moves per order by stage:', {k: round(v / n, 3) for k, v in st.most_common()}, 'total', round(sum(st.values()) / n, 3))
for W in sorted(rows[0]['W']):
    sv = collections.Counter(); cnt = collections.Counter(); netc = collections.Counter()
    for r in rows:
        w = r['W'][W]
        if w['tot'] < r['L']:
            sv[w['cuttag']] += r['L'] - w['tot']; cnt[w['cuttag']] += 1
            h = 2  # h=4
            if len(w['cB']) > h and len(r['cPI']) > h: netc[w['cuttag']] += (r['L'] + r['cPI'][h]) - (w['tot'] + w['cB'][h])
    print(f'W={W} gross saving by first changed stage (moves/order): ' + ', '.join(f'{k}: {sv[k]/n:.3f} ({cnt[k]} orders, net@4 {netc[k]/n:+.3f})' for k, _ in sv.most_common()))

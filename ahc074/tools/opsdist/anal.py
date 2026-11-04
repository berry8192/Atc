import sys, glob, collections, statistics as st
S = sys.argv[1]
allv = []; per_case = []; tgt_means = []; within_var = []; first = []
for f in sorted(glob.glob(S + '/*.err')):
    rows = [l.split() for l in open(f) if l.startswith('OPS ')]
    v = [int(x[3]) for x in rows]
    allv += v; per_case.append(sum(v) / len(v)); first.append(v[0])
    by = collections.defaultdict(list)
    for x in rows: by[int(x[2])].append(int(x[3]))
    for a, l in by.items():
        if len(l) >= 2:
            tgt_means.append(st.mean(l)); within_var.append(st.variance(l))
n = len(allv)
c = collections.Counter(allv)
print('orders', n, 'mean %.3f sd %.3f' % (st.mean(allv), st.pstdev(allv)))
q = sorted(allv)
print('percentiles', {p: q[int(p / 100 * (n - 1))] for p in (1, 5, 10, 25, 50, 75, 90, 95, 99)}, 'max', q[-1], 'min', q[0])
cum = 0
for k in range(0, max(c) + 1):
    cum += c[k]
    if c[k]: print('%3d %6d %5.2f%% cum %6.2f%% %s' % (k, c[k], 100 * c[k] / n, 100 * cum / n, '#' * round(200 * c[k] / n)))
print('per-case mean: min %.3f max %.3f sd %.3f' % (min(per_case), max(per_case), st.pstdev(per_case)))
print('first order mean %.2f' % st.mean(first))
print('target means (targets with >=2 orders): n %d sd %.3f; within-target sd %.3f' % (len(tgt_means), st.pstdev(tgt_means), st.mean(within_var) ** .5))
tq = sorted(tgt_means); m = len(tq)
print('target-mean percentiles', {p: round(tq[int(p / 100 * (m - 1))], 2) for p in (5, 25, 50, 75, 95)})

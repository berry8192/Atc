#!/usr/bin/env python3
"""2 つの cmp.sh の結果を同じ seed どうしで比べる: python3 tools/postA3k/diff.py base other"""
import sys, statistics as st
def ld(n):
    return {int(l.split()[0]): int(l.split()[1]) for l in open("others/post/A3k/cmp_%s/scores.txt" % n)}
a, b = ld(sys.argv[1]), ld(sys.argv[2])
ks = sorted(set(a) & set(b))
d = [(b[k] - a[k]) / 1024 for k in ks]
w = sum(x < 0 for x in d); l = sum(x > 0 for x in d)
print("%s → %s: %d ケース  差 %+.4f ± %.4f 手/注文  (良く %d / 悪く %d)" % (sys.argv[1], sys.argv[2], len(ks), st.mean(d), st.stdev(d) / len(d) ** 0.5, w, l))

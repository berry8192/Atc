# 設計ごとの反復の数の平均: its.py tag1 tag2 ... [-s 1-8]
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/temp/py')
from load import *
def rng(s): a, b = s.split('-'); return list(range(int(a), int(b) + 1))
args = sys.argv[1:]; S = rng('1-8'); tags = []; k = 0
while k < len(args):
    if args[k] == '-s': S = rng(args[k + 1]); k += 2
    else: tags.append(args[k]); k += 1
for t in tags:
    g = []; p = []
    for i in range(30):
        for s in S:
            x = load_design(t, f'{i:04d}', s)
            if x and 'groupIt' in x: g.append(x['groupIt']); p.append(x['SAit'])
    print(f'{t}: n={len(g)} groupIt {np.mean(g):.3g} SAit {np.mean(p):.3g}')

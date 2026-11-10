# つまみごとの設計の値の平均: nS1・組分けの時間・待たせ方の時間・待たせ方の 1 反復・形の手の受理・戻す道
# usage: stat.py tag1 tag2 ... [-s 1-8]
import sys, re, glob, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/shape/py')
from load import *
def rng(s): a, b = s.split('-'); return list(range(int(a), int(b) + 1))
args = sys.argv[1:]; S = rng('1-8'); tags = []; k = 0
while k < len(args):
    if args[k] == '-s': S = rng(args[k + 1]); k += 2
    else: tags.append(args[k]); k += 1
for tag in tags:
    r = {'nS1': [], 'tGroup': [], 'tPark': [], 'ns': [], 'gacc': [], 'gtry': [], 'pacc': [], 'ptry': [], 'fb': [], 'pin': []}
    for i in range(30):
        for s in S:
            f = f'{D}/log/gen_{tag}_{i:04d}_{s}.err'
            try: L = open(f).read()
            except: continue
            x = load_design(tag, f'{i:04d}', s)
            r['nS1'].append(x.get('nS1', 0)); r['tGroup'].append(x.get('tGroup', 0)); r['tPark'].append(x.get('tPark', 0)); r['fb'].append(x['fb'])
            m = re.search(r'nsPerIt=([0-9.]+)', L); r['ns'].append(float(m.group(1)) if m else 0)
            m = re.search(r'groupFlip (\d+)/(\d+) parkFlip (\d+)/(\d+)', L)
            if m: r['gacc'].append(int(m.group(1))); r['gtry'].append(int(m.group(2))); r['pacc'].append(int(m.group(3))); r['ptry'].append(int(m.group(4)))
            m = re.search(r'pinOk=(\d)', L); r['pin'].append(int(m.group(1)) if m else -1)
    n = len(r['nS1'])
    if n == 0: print(tag, 'no data'); continue
    print(f"{tag}: n={n} nS1={np.mean(r['nS1']):.2f} tGroup={np.mean(r['tGroup']):.3f} tPark={np.mean(r['tPark']):.3f} park_ns/it={np.mean(r['ns']):.1f} "
          f"groupFlip acc/try={np.sum(r['gacc'])/max(1,np.sum(r['gtry'])):.3f} ({np.mean(r['gtry']):.3g}/design) parkFlip acc/try={np.sum(r['pacc'])/max(1,np.sum(r['ptry'])):.3f} ({np.mean(r['ptry']):.3g}/design) fb={sum(r['fb'])} pinOk={np.mean(r['pin']):.2f}")

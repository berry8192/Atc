# 設計の stderr (log/gen_<tag>_<id>_<seed>.err) と本当の手数 (ev/<tag>_<id>_<seed>_<a>_<b>.txt) を読む
import re, glob, os, collections
D = '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar'
num = r'(-?[0-9.eE+-]+)'
def kv(line):
    d = {}
    for m in re.finditer(r'([A-Za-z0-9_/]+)=(-?[0-9][0-9.eE+-]*)', line):
        d[m.group(1)] = float(m.group(2))
    return d
def load_design(tag, i, s):
    f = f'{D}/log/gen_{tag}_{i}_{s}.err'
    if not os.path.exists(f): return None
    x = {}
    fb = 0
    for line in open(f):
        if line.startswith('SHX fallback'): fb = 1
        if line.startswith('N5X1'): 
            d = kv(line); x.update({'grpPen': d.get('grpPen'), 'fail0': d.get('fail0'), 'rep': d.get('rep'), 'obj0': d.get('obj0'), 'obj1': d.get('obj1'), 'repCost': d.get('repCost/order')})
        elif line.startswith('08yh:'):
            d = kv(line); x.update({'req': d['req'], 'Dfix': d['Dfix'], 'Efix': d['Efix']})
        elif line.startswith('SHX check'):
            d = kv(line); x.update({'holes': d['holes'], 'tgtWithHole': d['tgtWithHole'], 'multi': d['multi'], 'expFix': d['expFix']})
        elif line.startswith('SK shapes'):
            m = re.search(r'S0/S1=(\d+)/(\d+)', line); x['nS1'] = float(m.group(2))
        elif line.startswith('SK time'):
            d = kv(line); x.update({'tPark': d['park'], 'tGroup': d['groupSA']})
        elif line.startswith('SK design'):
            d = kv(line)
            for k in ['GS', 'groupObj', 'groupIt', 'SAit', 'deskFlips', 'deskExpo', 'desk', 'unc/target', 'inf', 'shErr', 'n5nSwaps', 'n5nGain/order', 'avgSupp']:
                x[k.split('/')[0] if k != 'n5nGain/order' else 'n5nGain'] = d[k]
            m = re.search(r'avgRank w3/w2/w1=([0-9.]+)/([0-9.]+)/([0-9.]+)', line)
            x['rk3'], x['rk2'], x['rk1'] = map(float, m.groups())
            m = re.search(r'capByRank=([0-9 ]+)', line)
            x['cap'] = list(map(int, m.group(1).split()))
        elif line.startswith('E='):
            d = kv(line); x['Town'] = d['T'] / 1024
    x['fb'] = fb
    return x
def load_ev(tag, i, s):
    res = {}
    for f in glob.glob(f'{D}/ev/{tag}_{i}_{s}_*.txt'):
        if f.endswith('.tmp'): continue
        o = None; cur = {}
        for line in open(f):
            if line.startswith('O '):
                o = int(line.split()[1]); cur = {}
            elif line.startswith('E='):
                d = kv(line); cur['T'] = d['T'] / 1024; cur['E'] = d['E']; res[o] = cur
            else:
                d = kv(line)
                for k in ['baseLen', 'b0rem', 'b0A', 'b0main', 'b0B', 'b0flip', 'flipDeep/order', 'gMainExp/order', 'gMainMoves/order', 'gRem/order', 'L2A/order', 'L2B/order', 'holeOrders', 'fixMoves', 'endPainted', 'remove/order', 'cov/order', 'mcov/order']:
                    if k in d: cur[k.split('/')[0]] = d[k]
    return res

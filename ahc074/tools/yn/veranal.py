import glob, re, numpy as np
D = '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/gspeed/yn/verify'
gits = []; pits = []
n = 0; Epos = 0; vi = vw = vo = 0; fbt = 0; shxfb = []; maxops = 0; walls = []; Ts = []; mism = 0; fbw = []; adj = []
for f in sorted(glob.glob(D + '/*.err')):
    s = open(f).read(); n += 1
    m = re.search(r'E=(\d+) T=(\d+)', s)
    if not m: print('no result', f); continue
    E, T = int(m.group(1)), int(m.group(2)); Epos += E > 0; Ts.append(T / 1024)
    vi += int(re.search(r'verInvis=(\d+)', s).group(1)); vw += int(re.search(r'verWrong=(\d+)', s).group(1)); vo += int(re.search(r'verOrd=(\d+)', s).group(1))
    fbt += int(re.search(r'fbTrig=(\d+)', s).group(1))
    maxops = max(maxops, int(re.search(r'maxOps=(\d+)', s).group(1)))
    w = float(re.search(r'WALL ([0-9.]+)', s).group(1)); walls.append(w)
    if 'SHX fallback' in s: shxfb.append((f.split('/')[-1][:4], w))
    if 'expo mismatch' in s: mism += 1
    g_ = re.findall(r'groupIt=(\d+) SAit=(\d+)', s)
    if g_: gits.append(int(g_[-1][0])); pits.append(int(g_[-1][1]))
    a = re.findall(r'adjCost/target=([0-9.e-]+)', s)
    if a: adj.append(float(a[-1]))
print(f'cases {n}  E>0 cases {Epos}  verInvis {vi} verWrong {vw} verOrd {vo}  fbTrig {fbt}  SHX fallback {shxfb}  maxOps {maxops}')
print(f'mean {np.mean(Ts):.4f}  wall max {max(walls):.3f} mean {np.mean(walls):.3f}  >1.75s {sum(w > 1.75 for w in walls)}  expo mismatch {mism}  adjCost mean {np.mean(adj) if adj else -1:.5f} (nonzero {sum(a > 0 for a in adj)})')
print(f'groupIt mean {np.mean(gits):.4g}  parkIt mean {np.mean(pits):.4g}')

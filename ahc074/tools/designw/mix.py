# 設計の保存ファイルから、覆えないビットの色のそろい方 (N5n の式) を数える
import numpy as np, os
M64 = (1 << 64) - 1
W = '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designw'
_tg = {}
def targets(i):
    if i in _tg: return _tg[i]
    L = open(f'/home/berry/Atc/ahc074/in_big/in/{i:04d}.txt').read().split()
    P = int(L[2]); tg = []
    for a in range(P):
        s = L[4 + a]; m = 0
        for j in range(64):
            if s[j] == '1': m |= 1 << j
        tg.append(m)
    h = 1469598103934665603
    for t in tg:
        h ^= t; h = (h * 1099511628211) & M64; h ^= h >> 29
    h ^= (8 * 0x9E3779B97F4A7C15) & M64
    _tg[i] = (tg, f'{h:016x}.txt'); return _tg[i]
def mixstat(tag, i, s):
    tg, fn = targets(i)
    f = f'{W}/dc/{tag}_s{s}/{fn}'
    if not os.path.exists(f): return None
    L = open(f).read().split(); p = 0
    GS = int(L[0]); npp = int(L[1]); p = 2
    rank = [int(x) for x in L[p:p + 64]]; p += 64
    sup = []
    for k in range(npp):
        sup.append(int(L[p])); p += 5
    n = np.zeros(64); Wb = np.zeros(64)
    for a in range(256):
        p += 2; c = int(L[p]); p += 1
        ml = [int(x) for x in L[p:p + c]]; p += c
        cov = 0
        for x in ml: cov |= sup[x]
        unc = ~cov & M64
        for w in range(64):
            if unc >> w & 1 and rank[w] >= GS:
                n[w] += 1; Wb[w] += tg[a] >> w & 1
    mix = np.where(n > 1, 2 * Wb * (n - Wb) / np.maximum(n - 1, 1), 0)
    return dict(n=n.sum() / 256, mixEx=(mix - n / 2).sum() / 256, mix=mix.sum() / 256)
if __name__ == '__main__':
    import sys
    print(mixstat(sys.argv[1], int(sys.argv[2]), int(sys.argv[3])))

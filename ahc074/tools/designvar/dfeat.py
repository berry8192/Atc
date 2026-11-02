# 保存した設計 (AHC_DCACHE の 1 ファイル) から、目標ごとの特徴を作る
import os
M64 = (1 << 64) - 1
INP = '/home/berry/Atc/ahc074/in_big/in'
D = '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar'
def read_input(i):
    L = open(f'{INP}/{i}.txt').read().split()
    N, K, P, R = map(int, L[:4])
    tg = []
    for s in L[4:4 + P]:
        m = 0
        for j, c in enumerate(s):
            if c == '1': m |= 1 << j
        tg.append(m)
    return tg
def dhash(tg, form=8):
    h = 1469598103934665603
    for t in tg:
        h ^= t; h = (h * 1099511628211) & M64; h ^= h >> 29
    h ^= (form * 0x9E3779B97F4A7C15) & M64
    return '%016x' % h
def pc(x): return bin(x).count('1')
def load_dc(path, P=256):
    L = open(path).read().split()
    p = 0
    GS = int(L[p]); np_ = int(L[p + 1]); p += 2
    rank = list(map(int, L[p:p + 64])); p += 64
    papers = []
    for i in range(np_):
        supp, colr, sg, win, wP = int(L[p]), int(L[p + 1]), int(L[p + 2]), int(L[p + 3]), int(L[p + 4]); p += 5
        papers.append(dict(supp=supp, colr=colr, win=win, wP=wP))
    roles = []
    for a in range(P):
        role, grp, c = int(L[p]), int(L[p + 1]), int(L[p + 2]); p += 3
        ml = list(map(int, L[p:p + c])); p += c
        roles.append(dict(role=role, grp=grp, ml=ml))
    return GS, rank, papers, roles
def design(i, tag, s):
    tg = read_input(i)
    path = f'{D}/dc/{tag}_s{s}/{dhash(tg)}.txt'
    return tg, load_dc(path)
def tfeat(tg, dc):
    GS, rank, papers, roles = dc
    SH = 0
    for w in range(64):
        if rank[w] < GS: SH |= 1 << w
    # 区間の中の位置 (重ねの上からの枚数)
    segfirst = {}
    for k, q in enumerate(papers):
        segfirst.setdefault(q['win'], k)
    out = []
    for a, t in enumerate(tg):
        ml = roles[a]['ml']
        cov = 0; disp = 0
        for k in ml:  # [下, 上] の順 → 上が後で上書き
            q = papers[k]
            disp = (disp & ~q['supp']) | (q['colr'] & q['supp']); cov |= q['supp']
        wrong = (disp ^ t) & cov
        unc = 64 - pc(cov)
        f = dict(a=a, role=roles[a]['role'], grp=roles[a]['grp'], nm=len(ml), unc=unc, wrong=pc(wrong), h20=pc(SH & ~cov),
                 rmain=[rank[papers[k]['win']] for k in ml], above=[k - segfirst[papers[k]['win']] for k in ml])
        # 覆えないビットの並べ順の位置 (後ろほど区間の紙が少ない)
        uw = [rank[w] for w in range(64) if not (cov >> w & 1)]
        f['uncRankMean'] = sum(uw) / len(uw) if uw else 0
        out.append(f)
    return out

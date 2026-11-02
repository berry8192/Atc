# 家の状態 (全部の紙が区間にいる初めの重ね順) で主を一番上に置いたときの、覆えないビットの誤りの数と反転の手の見込み
import sys, numpy as np
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from dfeat import *
def homefeat(tg, dc):
    GS, rank, papers, roles = dc
    K = len(papers)
    S = np.array([[(q['supp'] >> w) & 1 for w in range(64)] for q in papers], bool)  # K x 64
    C = np.array([[(q['colr'] >> w) & 1 for w in range(64)] for q in papers], np.int8)
    T = np.array([[(t >> w) & 1 for w in range(64)] for t in tg], np.int8)  # P x 64
    # 各ビット w と色 c について、上から見て最初に色 c を持つ紙までの、色が違う紙の枚数 (= 反転の手の見込み)
    J = np.full((64, 2), 99, int)
    for w in range(64):
        idx = np.nonzero(S[:, w])[0]
        for c in (0, 1):
            m = np.nonzero(C[idx, w] == c)[0]
            if len(m): J[w, c] = m[0]
    SH = np.array([rank[w] < GS for w in range(64)])
    out = []
    for a in range(len(tg)):
        cov = np.zeros(64, bool)
        for k in roles[a]['ml']: cov |= S[k]
        unc = ~cov
        j = J[np.arange(64), T[a]]
        deep = unc & ~SH
        out.append(dict(unc=unc.sum(), uncDeep=deep.sum(), h20=(unc & SH).sum(), wrongHome=((j > 0) & deep).sum(), flipHome=np.minimum(j, 5)[deep].sum(),
                        flip2=((j >= 2) & deep).sum(), wrongH20=((j > 0) & unc & SH).sum()))
    return out
if __name__ == '__main__':
    tg, dc = design(sys.argv[1], sys.argv[2], int(sys.argv[3]))
    F = homefeat(tg, dc)
    for k in F[0]: print(k, np.mean([f[k] for f in F]))

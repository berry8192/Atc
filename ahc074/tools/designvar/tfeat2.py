# 目標ごとの追加の特徴: 覆えないビットで、前の注文の表示 (= 前の目標の色) と違う見込み q、範囲塗りの見込みなど
import sys, numpy as np, json, os
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from dfeat import *
def tfeat2(tg, dc):
    GS, rank, papers, roles = dc
    K = len(papers); P = len(tg)
    S = np.array([[(q['supp'] >> w) & 1 for w in range(64)] for q in papers], bool)
    C = np.array([[(q['colr'] >> w) & 1 for w in range(64)] for q in papers], np.int8)
    T = np.array([[(t >> w) & 1 for w in range(64)] for t in tg], np.int8)
    ones = T.sum(0)  # 64
    rk = np.array(rank); deep = rk >= GS
    hr = np.array([rank[q['win']] for q in papers])  # 紙の取っ手のビットの並べ順
    out = []
    for a in range(P):
        cov = np.zeros(64, bool)
        for k in roles[a]['ml']: cov |= S[k]
        U = (~cov) & deep
        # q: 他の目標がこのビットで違う色である割合
        same = np.where(T[a] == 1, ones - 1, (P - ones) - 1)
        q = 1 - same / (P - 1)
        qs = q[U].sum()
        # 範囲塗りの見込み (簡単な版): 主でない紙 k について、U ∩ supp(k) の中で、並べ順で取っ手から前へ見て
        # 「色が合う - 合わない」の累積の最大 (前の表示が五分五分なら、得の期待はその半分)
        best = 0.0; best2 = 0.0
        ml = set(roles[a]['ml'])
        Uw = np.nonzero(U)[0]
        if len(Uw):
            for k in range(K):
                if k in ml: continue
                m = S[k, Uw] & (rk[Uw] <= hr[k])
                if not m.any(): continue
                ws = Uw[m]
                order = np.argsort(-rk[ws])
                v = np.where(C[k, ws[order]] == T[a, ws[order]], 1, -1)
                cs = np.cumsum(v).max()
                if cs > best: best2 = best; best = cs
                elif cs > best2: best2 = cs
        ur = rk[U]
        out.append(dict(qs=qs, q05=qs - 0.5 * U.sum(), apot=best, apot2=best2, uback=(ur >= 48).sum(), umid=((ur >= GS) & (ur < 36)).sum()))
    return out

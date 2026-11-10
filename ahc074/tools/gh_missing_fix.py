#!/usr/bin/env python3
"""片色の区間（白か黒しか待機しない窓）で、欠けた色が要る目標に、範囲塗りで直せる深い紙があるかを数える。
助け紙 H: anchor rank a > rank(w)、w で要る色を持ち、t が覆わず H が色を持つ (w, a] の窓すべてで t と一致。
費用の見込み = 1（差し込む）+ 1（戻す）+ 区間の中の位置（枚数の半分で近似）。
使い方: python3 tools/gh_missing_fix.py <dcache dir> <seed...>"""
import sys, os
sys.path.insert(0, os.path.dirname(__file__))
from gh_helper_run import load_in, dc_name, load_dc

def main():
    d = sys.argv[1]; seeds = [int(x) for x in sys.argv[2:]]
    tot_pairs = 0; have = 0; digsum = 0; onecol = 0; miss_by_rank = {}
    for seed in seeds:
        tgt = load_in(seed); fn = os.path.join(d, dc_name(tgt))
        if not os.path.exists(fn): print('no cache', seed); continue
        GS, rank, papers, ml = load_dc(fn)
        wr = [0] * 64
        for w in range(64): wr[rank[w]] = w
        anc = [rank[w] if s else -1 for (s, c, w) in papers]
        reg = {}
        for q, (s, c, w) in enumerate(papers):
            if s: reg.setdefault(w, []).append(q)
        cov = [0] * 256; rmax = [0] * 256
        for a in range(256):
            for q in ml[a]: cov[a] |= papers[q][0]; rmax[a] = max(rmax[a], anc[q])
        for w, qs in reg.items():
            cols = {(papers[q][1] >> w) & 1 for q in qs}
            if len(cols) == 2: continue
            onecol += 1
            missing = 1 - next(iter(cols))
            for a in range(256):
                if cov[a] >> w & 1 or ((tgt[a] >> w) & 1) != missing: continue
                tot_pairs += 1
                miss_by_rank[rank[w]] = miss_by_rank.get(rank[w], 0) + 1
                bestd = None
                for q, (s, c, ww) in enumerate(papers):
                    if anc[q] <= rank[w] or not (s >> w & 1) or ((c >> w) & 1) != missing: continue
                    ok = True
                    for k in range(rank[w] + 1, anc[q] + 1):
                        x = wr[k]
                        if cov[a] >> x & 1 or not (s >> x & 1): continue
                        if ((c >> x) & 1) != ((tgt[a] >> x) & 1): ok = False; break
                    if ok:
                        dg = len(reg[ww]) / 2
                        if bestd is None or dg < bestd: bestd = dg
                if bestd is not None: have += 1; digsum += bestd
    print(f'one-colour regions: {onecol} ({onecol/len(seeds):.1f}/seed)  (target,window) needing missing colour: {tot_pairs} ({tot_pairs/len(seeds)/256:.2f}/target)')
    print(f'helper exists: {have/tot_pairs*100:.1f}%  avg est. dig of best helper {digsum/max(1,have):.2f}  -> est. fix cost 2+dig = {2+digsum/max(1,have):.2f}')
    print('missing pairs by rank:', sorted(miss_by_rank.items()))
if __name__ == '__main__': main()

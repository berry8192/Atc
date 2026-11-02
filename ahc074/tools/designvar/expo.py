# 掘り出しの見込みの式の比べ: 重さの順 / 実際の初めの並び / 上 2 枚を 0.5 とみなす (PAIRE) の有無
import sys, numpy as np, json, os
sys.path.insert(0, '/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designvar/py')
from load import *
from dfeat import *
def expo_variants(dc):
    GS, rank, papers, roles = dc
    segs = {}
    for k, q in enumerate(papers): segs.setdefault(q['win'], []).append(k)
    out = dict(eW=0.0, eWP=0.0, eF=0.0, eFP=0.0, nAdj=0, adjCost=0.0, sameTop=0)
    for w, ks in segs.items():
        ws = [papers[k]['wP'] for k in ks]           # 実際の並び (上から)
        sw_ = sorted(ws, reverse=True)               # 重さの順
        eW = sum(x * i for i, x in enumerate(sw_)); eF = sum(x * i for i, x in enumerate(ws))
        pW = 0.5 * sw_[0] - 0.5 * sw_[1] if len(ws) >= 2 else 0
        pF = 0.5 * ws[0] - 0.5 * ws[1] if len(ws) >= 2 else 0
        out['eW'] += eW; out['eWP'] += eW + pW; out['eF'] += eF; out['eFP'] += eF + pF
        if eF != eW: out['nAdj'] += 1; out['adjCost'] += eF - eW
        cols = [(papers[k]['colr'] >> w) & 1 for k in ks]
        if len(ks) >= 2 and cols[0] == cols[1]: out['sameTop'] += 1
    for k in list(out): 
        if k.startswith('e') or k == 'adjCost': out[k] /= 256
    return out
if __name__ == '__main__':
    tag = sys.argv[1] if len(sys.argv) > 1 else 't'
    rows = []
    for i in range(30):
        for s in range(1, 9):
            x = load_design(tag, f'{i:04d}', s)
            if x is None or x['fb']: continue
            e = load_ev(tag, f'{i:04d}', s)
            if not e: continue
            tg, dc = design(f'{i:04d}', tag, s)
            v = expo_variants(dc); v.update(x); v['ev'] = np.mean([o['T'] for o in e.values()]); v['i'] = i
            rows.append(v)
    inputs = sorted(set(r['i'] for r in rows))
    def cen(f):
        a = np.array([r[f] for r in rows], float)
        for i in inputs:
            ix = [j for j, r in enumerate(rows) if r['i'] == i]; a[ix] -= a[ix].mean()
        return a
    ev = cen('ev')
    print('mean deskExpo %.4f  eWP %.4f eW %.4f eF %.4f eFP %.4f  nAdj %.2f adjCost %.4f sameTop %.2f' % tuple(np.mean([r[f] for r in rows]) for f in ['deskExpo', 'eWP', 'eW', 'eF', 'eFP', 'nAdj', 'adjCost', 'sameTop']))
    groups = [set(inputs[j::5]) for j in range(5)]
    def cv(fs):
        A = np.column_stack([cen(f) for f in fs]); pred = np.zeros(len(ev))
        for g in groups:
            te = np.array([r['i'] in g for r in rows]); c, *_ = np.linalg.lstsq(A[~te], ev[~te], rcond=None); pred[te] = A[te] @ c
        c, *_ = np.linalg.lstsq(A, ev, rcond=None)
        return 1 - np.sum((ev - pred) ** 2) / np.sum(ev ** 2), c
    for fs in [['deskFlips', 'deskExpo'], ['deskFlips', 'eWP'], ['deskFlips', 'eW'], ['deskFlips', 'eF'], ['deskFlips', 'eFP'], ['deskFlips', 'eW', 'adjCost'], ['deskFlips', 'eWP', 'adjCost'], ['deskFlips', 'eWP', 'sameTop'], ['deskFlips', 'eF', 'capFront10'] if False else ['deskFlips', 'eF', 'groupObj']]:
        r2, c = cv(fs); print('CV R2 %.3f  %s  coef %s' % (r2, '+'.join(fs), np.round(c, 3)))
    print('r(deskExpo,eWP)=%.4f r(eW,eF)=%.3f sd: eW %.4f adjCost %.4f eWP-eW %.4f' % (np.corrcoef(cen('deskExpo'), cen('eWP'))[0, 1], np.corrcoef(cen('eW'), cen('eF'))[0, 1], cen('eW').std(), cen('adjCost').std(), (cen('eWP') - cen('eW')).std()))

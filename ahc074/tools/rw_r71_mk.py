#!/usr/bin/env python3
"""第71回: tools/rw_r66.cc (08v + 第66〜69回の計測) に、直し役を「1〜3 つ深い区間の紙を直し役の区間の上へ出す」ことで
まかなう選択肢を足した tools/rw_r71.cc を作る。AHC_RW69=1 AHC_RW71P=<1 要求あたりの値段 (机上の単位)> AHC_RW71D=<何区間深くまで>"""
import os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
src = open(os.path.join(ROOT, "tools", "rw_r66.cc")).read()
def rep(old, new, cnt=1):
    global src
    n = src.count(old)
    assert n == cnt, (old[:60], n)
    src = src.replace(old, new)
src = "// rw_r71: ランダム枝探索 第71回。rw_r66 + 深い区間の直し役の選択肢 (AHC_RW71P, AHC_RW71D)\n" + src
rep("""            const u64 ALL = nOpen == 64 ? ~0ULL : ((1ULL << nOpen) - 1);
            vector<int> cand; for (int k = 0; k < NPp; k++) if (cost[k] < 1e17) cand.push_back(k);""",
"""            const u64 ALL = nOpen == 64 ? ~0ULL : ((1ULL << nOpen) - 1);
            // 第71回: 深い区間 (rank GS+1 .. GS+D) の紙 x を区間 GS の上へ出す直し。x が主の外で見せる窓 (sp[x] & ~cov) の色が全部合うこと
            const double P71 = envd("AHC_RW71P", -1); const int D71 = (int)envd("AHC_RW71D", 3);
            int deepOK = 0, deepCnt = 0;
            if (P71 >= 0) {
                cost.resize(NPp + nOpen, 1e18); cm.resize(NPp + nOpen, 0);
                for (int i = 0; i < nOpen; i++) {
                    const Req& q = req[open[i]];
                    u64 cov = 0; for (int j = 0; j < 2; j++) { int x = SK::STK[q.t][j]; if (x >= 0) cov |= sp[MB * q.g + x]; }
                    int nx = 0;
                    for (int k = 0; k < NPp; k++) {
                        if (rk[k] <= GS || rk[k] > GS + D71) continue;
                        if (k / MB == q.g && (k % MB == SK::STK[q.t][0] || k % MB == SK::STK[q.t][1])) continue;
                        if ((sp[k] & q.Hr) != q.Hr) continue;
                        if ((colK[k] ^ q.tg) & sp[k] & ~cov) continue;
                        nx++;
                    }
                    if (nx) { deepOK++; deepCnt += nx; cost[NPp + i] = P71; cm[NPp + i] = 1ULL << i; }
                }
            }
            vector<int> cand; for (int k = 0; k < (int)cost.size(); k++) if (cost[k] < 1e17) cand.push_back(k);""")
rep("""                for (int k : bestS) { cerr << "RW69p k=" << k""", """                int nDeep = 0; for (int k : bestS) nDeep += k >= NPp;
                cerr << "RW71 open=" << nOpen << " deepOK=" << deepOK << " deepCnt=" << deepCnt << " chosenDeep=" << nDeep << " best/order=" << best / P_ << endl;
                bestS.erase(remove_if(bestS.begin(), bestS.end(), [&](int k) { return k >= NPp; }), bestS.end());
                for (int k : bestS) { cerr << "RW69p k=" << k""")
open(os.path.join(ROOT, "tools", "rw_r71.cc"), "w").write(src)
print("ok")

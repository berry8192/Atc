#!/usr/bin/env python3
"""第66回: 08v_plan.cc に rw_r58 の注文ごとの内訳 (TRB 行) を足した tools/rw_r66.cc を作る。
ghTR[25] = 直しの段 (N5x) の手。AHC_TRACE=1 で TRB/TRC 行、RANKS 行。"""
import os, re
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
src = open(os.path.join(ROOT, "08v_plan.cc")).read()
def rep(old, new, cnt=1):
    global src
    n = src.count(old)
    assert n == cnt, (old[:60], n)
    src = src.replace(old, new)
src = "// rw_r66: ランダム枝探索 第66回。08v_plan + rw_r58 の TRB 行 (注文ごとの内訳)。AHC_TRACE=1\n" + src
rep("void planGroup(State& s, u64 T, int b, const PlanOpt& o, vector<pair<int, int>>& ops) {\n    ops.clear();\n",
    "long long ghTR[26], ghBest[26];\nvoid planGroup(State& s, u64 T, int b, const PlanOpt& o, vector<pair<int, int>>& ops) {\n    ops.clear();\n"
    "    long long gh0exp = statGMainExp, gh0l2 = statL2, gh0l2e = statL2Exp, gh0rep = statRepos, gh0cov = statCov, gh0mcov = statMcov, gh0rem = statRemove, gh0l2g = statL2Gain, gh0shx = statShxMoves;\n"
    "    u64 ghDisp0 = s.disp; State ghS0 = s;\n")
blk = r'''    {
        ghTR[0] = opsRem; ghTR[1] = opsA - opsRem; ghTR[2] = opsMain - opsA; ghTR[3] = opsB - opsMain; ghTR[4] = ops.size() - opsB; ghTR[5] = ops.size();
        ghTR[24] = (long long)covM; ghTR[6] = __builtin_popcountll(covM); ghTR[7] = statGMainExp - gh0exp; ghTR[8] = statL2 - gh0l2; ghTR[9] = statL2Exp - gh0l2e; ghTR[10] = statRepos - gh0rep;
        ghTR[11] = statCov - gh0cov; ghTR[12] = statMcov - gh0mcov; ghTR[13] = statRemove - gh0rem; ghTR[14] = statL2Gain - gh0l2g;
        ghTR[15] = __builtin_popcountll((ghDisp0 ^ T) & ~covM);
        u64 ph = 0; for (int x = 0; x < K; x++) if (painted[x] && supp[x]) ph |= topMask(ghS0, x);
        ghTR[16] = __builtin_popcountll((ghDisp0 ^ T) & ~covM & ~ph); ghTR[17] = __builtin_popcountll(~covM & ph & ((1ULL << N) - 1));
        int mxr = -1, dig = 0, nm = 0;
        for (int q : ML) { nm++; if (anchorWin[q] >= 0) { mxr = max(mxr, rankOfWin[anchorWin[q]]); for (uint8_t x : anchList_[anchorWin[q]]) if (!painted[x] && x != q && ghS0.pos[x] < ghS0.pos[q] && !inML(x)) dig++; } }
        ghTR[18] = mxr; ghTR[19] = dig; ghTR[20] = nm;
        { long long pc = 0, isz = 0;
          for (int q : ML) if (anchorWin[q] >= 0) { auto &L = anchList_[anchorWin[q]]; int i = 0; while (i < (int)L.size() && L[i] != q) i++; pc += i < 2 ? 50 : 100 * i; isz += L.size(); }
          ghTR[22] = pc; ghTR[23] = isz; }
        int npm = 0; for (int q : ML) if (painted[q]) npm++; ghTR[21] = npm;
        ghTR[25] = statShxMoves - gh0shx;
    }
'''
rep("    if (DBG_TRACE) {\n        cerr << \"TR rem=\" << opsRem << \" A=\"", blk + "    if (DBG_TRACE && getenv(\"AHC_TR0\")) {\n        cerr << \"TR rem=\" << opsRem << \" A=\"")
rep("bestOps = ops; bestS = s; bestSc = sc; bestPV = pv; bestPN = pn;", "bestOps = ops; bestS = s; bestSc = sc; bestPV = pv; bestPN = pn; memcpy(ghBest, ghTR, sizeof(ghTR));", 2)
rep("    statEndPV += bestPV; statEndP += bestPN;\n    memcpy(painted, ptBest, sizeof(painted));",
    "    statEndPV += bestPV; statEndP += bestPN;\n    if (DBG_TRACE) {\n        int hp = 0; for (int q : G7::mainList[b]) if (pt0[q]) hp++;\n        cerr << \"TRB\";\n        for (int i = 0; i < 24; i++) cerr << \" \" << ghBest[i];\n        cerr << \" \" << G7::roleOf[b] << \" \" << hp << \" \" << bestV << \" \" << bestPN << \" \" << bestPV << \" \" << ghBest[25] << \" \" << __builtin_popcountll(shH[b]) << endl;\n        cerr << \"TRC \" << hex << (unsigned long long)ghBest[24] << dec << endl;\n    }\n    memcpy(painted, ptBest, sizeof(painted));")
rep("        string rkS;\n        for (int r = GS; r < N; r++) rkS += to_string(mem[r].size()) + \" \";\n",
    "        string rkS;\n        for (int r = GS; r < N; r++) rkS += to_string(mem[r].size()) + \" \";\n        if (getenv(\"AHC_TRACE\")) { cerr << \"PRK\"; for (int k = 0; k < NPp; k++) cerr << \" \" << rk[k]; cerr << endl; }\n")
rep("    int shxFail0 = 0, shxFail1 = 0, shxRep = 0, shxRef = 0; double shxCostEnd = 0;\n",
    "    int shxFail0 = 0, shxFail1 = 0, shxRep = 0, shxRef = 0; double shxCostEnd = 0;\n    if (getenv(\"AHC_TRACE\")) { cerr << \"PRK0\"; for (int k = 0; k < NPp; k++) cerr << \" \" << rk[k]; cerr << endl; }\n")
rep("        shxSup();\n        int fr[4];\n        int nf = shxFails(fr);\n        shxFail0 = nf;\n",
    "        shxSup();\n        int fr[4];\n        int nf = shxFails(fr);\n        shxFail0 = nf;\n        const double rwObj0 = objv();\n")
rep("        shxFail1 = nf; shxCostEnd = shxCostV;\n", "        shxFail1 = nf; shxCostEnd = shxCostV;\n        cerr << \"RW66 obj0=\" << rwObj0 << \" obj1=\" << objv() << \" d/order=\" << (objv() - rwObj0) / P_ << \" fail0=\" << shxFail0 << \" rep=\" << shxRep << endl;\n")
pol = r"""        // 第66回: 修復の後の磨き。区間の紙 k (修復で動いた紙と、rank GS の区間の紙) を別の rank nr へ戻し、代わりに別の紙 k3 を k の元の区間へ入れる 2 手を、
        // 失敗 0 のまま駐車の目的が下がるときだけ採る (AHC_RW66POL 周)
        { const int POL = (int)envd("AHC_RW66POL", 0); int polMoves = 0; double polGain = 0; auto mvK = [&](int k, int nr) { moveRank(k, nr); supG(k / MB); };
          for (int pass = 0; pass < POL && nf == 0; pass++) {
            bool imp = false;
            vector<int> cand;
            for (int k = 0; k < NPp; k++) if (rk[k] != rwRk0[k] || rk[k] == GS) cand.push_back(k);
            for (int k : cand) {
                const int m0 = missing, o0 = ordc; const int r0 = rk[k];
                double base = objv(), best = base - 1e-9; int bnr = -1, bk3 = -1;
                // k 単独の移動先を目的の良い順に 6 つ
                vector<pair<double,int>> dests;
                for (int nr = GS; nr < N; nr++) if (nr != r0) { mvK(k, nr); dests.push_back({objv(), nr}); mvK(k, r0); }
                sort(dests.begin(), dests.end());
                if (dests.size() > 6) dests.resize(6);
                for (auto& dn : dests) {
                    int nr = dn.second;
                    mvK(k, nr);
                    if (dn.first < best && missing <= m0 && ordc <= o0 && shxFails(nullptr) == 0) { best = dn.first; bnr = nr; bk3 = -1; }
                    for (int k3 = 0; k3 < NPp; k3++) {
                        if (k3 == k || rk[k3] == r0) continue;
                        int r3 = rk[k3];
                        mvK(k3, r0);
                        double v = objv();
                        if (v < best && missing <= m0 && ordc <= o0 && shxFails(nullptr) == 0) { best = v; bnr = nr; bk3 = k3; }
                        mvK(k3, r3);
                    }
                    mvK(k, r0);
                }
                if (bnr >= 0) { mvK(k, bnr); if (bk3 >= 0) mvK(bk3, r0); polMoves++; polGain += base - objv(); imp = true; nf = shxFails(fr); }
            }
            if (!imp) break;
          }
          if (POL) cerr << "RW66 pol moves=" << polMoves << " gain/order=" << polGain / P_ << " nf=" << nf << " t=" << since0() << endl;
        }
"""
rep("        // 08s: 期待の直しの費用 (直し役でない紙が区間の一番上にいる割合) を下げる山登り (AHC_SHXREF 回まで)\n", pol + "        // 08s: 期待の直しの費用 (直し役でない紙が区間の一番上にいる割合) を下げる山登り (AHC_SHXREF 回まで)\n")
rep("        const double rwObj0 = objv();\n", "        const double rwObj0 = objv();\n        vector<int> rwRk0 = rk;\n")
sa68 = r"""        // 第68回: 修復の後に、失敗 0 を守る焼きなましを続ける (AHC_RW68SA 回、温度 AHC_RW68T0 -> AHC_RW68T1)。
        // sp (紙の色のある窓) は失敗を数えるときだけ、触ったブロックについて作り直す
        { const long long IT68 = (long long)envd("AHC_RW68SA", 0); const double T0x = envd("AHC_RW68T0", 0.3), T1x = envd("AHC_RW68T1", 0.03);
          long long acc = 0, chk = 0; const double v00 = objv(); const double t68 = since0();
          const int m0 = missing, o0 = ordc;
          double cur = objv();
          for (long long it = 0; it < IT68 && nf == 0; it++) {
            double tp = T0x * pow(T1x / T0x, (double)it / IT68);
            double thr = cur - tp * log((rg.u32() + 0.5) / 4294967296.0);
            if (rg.u32() & 1) {
                int k = rg.u32() % NPp, r0 = rk[k];
                int nr = (rg.u32() & 1) ? GS + (int)(rg.u32() % (N - GS)) : r0 + (int)(rg.u32() % 7) - 3;
                if (nr < GS || nr >= N || nr == r0) continue;
                moveRank(k, nr); double v = objv();
                bool ok = v <= thr && missing <= m0 && ordc <= o0;
                if (ok) { chk++; supG(k / MB); ok = shxFails(nullptr) == 0; if (!ok) { moveRank(k, r0); supG(k / MB); } }
                else moveRank(k, r0);
                if (ok) { cur = v; acc++; }
            } else {
                int k1 = rg.u32() % NPp, k2 = rg.u32() % NPp; int r1 = rk[k1], r2 = rk[k2];
                if (r1 == r2) continue;
                moveRank(k1, r2); moveRank(k2, r1); double v = objv();
                bool ok = v <= thr && missing <= m0 && ordc <= o0;
                if (ok) { chk++; supG(k1 / MB); if (k2 / MB != k1 / MB) supG(k2 / MB); ok = shxFails(nullptr) == 0;
                          if (!ok) { moveRank(k2, r2); moveRank(k1, r1); supG(k1 / MB); if (k2 / MB != k1 / MB) supG(k2 / MB); } }
                else { moveRank(k2, r2); moveRank(k1, r1); }
                if (ok) { cur = v; acc++; }
            }
          }
          if (IT68) { nf = shxFails(fr); cerr << "RW68 sa it=" << IT68 << " acc=" << acc << " chk=" << chk << " gain/order=" << (v00 - objv()) / P_ << " nf=" << nf << " sec=" << since0() - t68 << endl; }
        }
"""
rep("        // 08s: 期待の直しの費用 (直し役でない紙が区間の一番上にいる割合) を下げる山登り (AHC_SHXREF 回まで)\n", sa68 + "        // 08s: 期待の直しの費用 (直し役でない紙が区間の一番上にいる割合) を下げる山登り (AHC_SHXREF 回まで)\n")
sc69 = r"""        // 第69回: 直し役の区間 (rank GS) へ紙を足すだけの修復の、最小の値段 (重みつきの集合被覆を総当たり)。AHC_RW69=1
        if (envd("AHC_RW69", 0) != 0 && nf > 0) {
            auto mvK = [&](int k, int nr) { moveRank(k, nr); supG(k / MB); };
            int r1w[64]; for (int w = 0; w < N; w++) r1w[w] = 1000;
            for (int k = 0; k < NPp; k++) { u64 m = sp[k] & SH; while (m) { int w = __builtin_ctzll(m); m &= m - 1; r1w[w] = min(r1w[w], rk[k]); } }
            struct Req { int g, t; u64 Hr, tg; bool needWp; };
            vector<Req> req; int other = 0;
            const int wp = wr[GS];
            for (int g = 0; g < G; g++) for (int t = 0; t < TB; t++) {
                u64 tg = tgt[grp[g][t]], cov = 0;
                for (int i = 0; i < 2; i++) { int x = SK::STK[t][i]; if (x >= 0) cov |= sp[MB * g + x]; }
                u64 H = SH & ~cov; if (!H) continue;
                u64 Hr = 0; { u64 m = H; while (m) { int w = __builtin_ctzll(m); m &= m - 1; if (r1w[w] == GS) Hr |= 1ULL << w; else other++; } }
                if (Hr) req.push_back({g, t, Hr, tg, !(cov >> wp & 1)});
            }
            auto covers = [&](int k, const Req& q) {
                if (k / MB == q.g && (k % MB == SK::STK[q.t][0] || k % MB == SK::STK[q.t][1])) return false;
                if ((sp[k] & q.Hr) != q.Hr || ((colK[k] ^ q.tg) & q.Hr)) return false;
                if (q.needWp && ((colK[k] ^ q.tg) >> wp & 1)) return false;
                return true;
            };
            vector<char> done(req.size(), 0);
            for (size_t i = 0; i < req.size(); i++) for (int k : mem[GS]) if (covers(k, req[i])) done[i] = 1;
            vector<int> open; for (size_t i = 0; i < req.size(); i++) if (!done[i]) open.push_back(i);
            { int oS = 0, oM = 0, oW = 0, aS = 0, aM = 0, aW = 0, sameC = 0;
              for (size_t i = 0; i < req.size(); i++) { bool mu = __builtin_popcountll(req[i].Hr) > 1; (mu ? aM : aS)++; if (req[i].needWp) aW++; if (!done[i]) { (mu ? oM : oS)++; if (req[i].needWp) oW++; } }
              // 単穴で wp 不要なのに直せない = 区間 GS の紙が穴の窓で全部同じ色 (要る色と逆)
              for (int i : open) if (__builtin_popcountll(req[i].Hr) == 1 && !req[i].needWp) sameC++;
              cerr << "RW69mix all single=" << aS << " multi=" << aM << " needWp=" << aW << " | open single=" << oS << " multi=" << oM << " needWp=" << oW << " singleNoWp=" << sameC << " gsN=" << mem[GS].size() << endl; }
            // 紙ごとの値段 (1 枚だけ rank GS へ動かしたときの目的の増え) と、まだの要求のうちまかなえるもの
            const double base = objv();
            vector<double> cost(NPp, 1e18); vector<u64> cm(NPp, 0);  // 要求は 64 個まで
            int nOpen = min((int)open.size(), 64);
            for (int k = 0; k < NPp; k++) {
                if (rk[k] == GS) continue;
                for (int i = 0; i < nOpen; i++) if (covers(k, req[open[i]])) cm[k] |= 1ULL << i;
                if (!cm[k]) continue;
                int r0 = rk[k]; mvK(k, GS); double v = objv(); int mi = missing, oc = ordc; mvK(k, r0);
                if (mi > missing || oc > ordc) continue;
                cost[k] = v - base;
            }
            const u64 ALL = nOpen == 64 ? ~0ULL : ((1ULL << nOpen) - 1);
            vector<int> cand; for (int k = 0; k < NPp; k++) if (cost[k] < 1e17) cand.push_back(k);
            sort(cand.begin(), cand.end(), [&](int a, int b) { return cost[a] < cost[b]; });
            double best = 1e18; vector<int> bestS, curS; long long nodes = 0; bool complete = true;
            function<void(u64, double)> dfs = [&](u64 got, double c) {
                if (++nodes > 3000000) { complete = false; return; }
                if (got == ALL) { if (c < best) { best = c; bestS = curS; } return; }
                if (c >= best) return;
                int i = __builtin_ctzll(~got & ALL);
                for (int k : cand) {
                    if (!(cm[k] >> i & 1)) continue;
                    if (c + cost[k] >= best) continue;
                    curS.push_back(k); dfs(got | cm[k], c + cost[k]); curS.pop_back();
                }
            };
            dfs(0, 0);
            // 見つけた組を実際に当てた値段と、失敗の数
            double realC = -1; int nfC = -1;
            if (best < 1e17) {
                vector<int> r0s; const double sc0 = sumC, ex0 = KAP * expo;
                for (int k : bestS) { cerr << "RW69p k=" << k << " role=" << "ABCDEF"[k % MB] << " from=" << rk[k] << " cost=" << cost[k]; r0s.push_back(rk[k]); double a = sumC, b = KAP * expo; mvK(k, GS); cerr << " dSumC=" << sumC - a << " dExpo=" << KAP * expo - b << endl; }
                realC = objv() - base; nfC = shxFails(nullptr);
                cerr << "RW69split dSumC/order=" << (sumC - sc0) / P_ << " dExpo/order=" << (KAP * expo - ex0) / P_ << endl;
                for (int i = (int)bestS.size() - 1; i >= 0; i--) mvK(bestS[i], r0s[i]);
            }
            cerr << "RW69 req=" << req.size() << " open=" << open.size() << " otherR1=" << other << " cand=" << cand.size() << " best/order=" << best / P_ << " nPapers=" << bestS.size()
                 << " real/order=" << realC / P_ << " nfAfter=" << nfC << " complete=" << complete << " nodes=" << nodes << endl;
        }
"""
rep("        for (int rep = 0; rep < 200 && nf > 0; rep++) {\n            double best = objv() + SHXBIG * nf - 1e-9;\n", sc69 + "        for (int rep = 0; rep < 200 && nf > 0; rep++) {\n            double best = objv() + SHXBIG * nf - 1e-9;\n")
sc69b = r"""        // 第69回 (2): 区間 GS の紙を最初から選び直す被覆 (今の 2 枚も外してよい)。AHC_RW69=2
        if (envd("AHC_RW69", 0) == 2 && nf > 0) {
            auto mvK = [&](int k, int nr) { moveRank(k, nr); supG(k / MB); };
            int r1w[64]; for (int w = 0; w < N; w++) r1w[w] = 1000;
            for (int k = 0; k < NPp; k++) { u64 m = sp[k] & SH; while (m) { int w = __builtin_ctzll(m); m &= m - 1; r1w[w] = min(r1w[w], rk[k]); } }
            struct Req { int g, t; u64 Hr, tg; bool needWp; };
            vector<Req> req; const int wp = wr[GS];
            for (int g = 0; g < G; g++) for (int t = 0; t < TB; t++) {
                u64 tg = tgt[grp[g][t]], cov = 0;
                for (int i = 0; i < 2; i++) { int x = SK::STK[t][i]; if (x >= 0) cov |= sp[MB * g + x]; }
                u64 H = SH & ~cov; if (!H) continue;
                u64 Hr = 0; { u64 m = H; while (m) { int w = __builtin_ctzll(m); m &= m - 1; if (r1w[w] == GS) Hr |= 1ULL << w; } }
                if (Hr) req.push_back({g, t, Hr, tg, !(cov >> wp & 1)});
            }
            int nR = min((int)req.size(), 127);
            typedef unsigned __int128 u128;
            auto covers = [&](int k, const Req& q) {
                if (k / MB == q.g && (k % MB == SK::STK[q.t][0] || k % MB == SK::STK[q.t][1])) return false;
                if ((sp[k] & q.Hr) != q.Hr || ((colK[k] ^ q.tg) & q.Hr)) return false;
                if (q.needWp && ((colK[k] ^ q.tg) >> wp & 1)) return false;
                return true;
            };
            const double base = objv();
            vector<double> cost(NPp, 1e18); vector<u128> cm(NPp, 0);
            double B = 0; vector<int> gs0 = mem[GS];
            for (int k = 0; k < NPp; k++) {
                for (int i = 0; i < nR; i++) if (covers(k, req[i])) cm[k] |= (u128)1 << i;
                int r0 = rk[k];
                if (r0 == GS) {
                    double bo = 0;  // 外したときの一番の得 (目的の減り、負なら 0)
                    for (int nr = GS + 1; nr < N; nr++) { mvK(k, nr); double v = objv() - base; int mi = missing, oc = ordc; mvK(k, r0); if (mi <= missing && oc <= ordc && v < bo) bo = v; }
                    B += bo; cost[k] = -bo;
                } else {
                    if (!cm[k]) continue;
                    mvK(k, GS); double v = objv(); int mi = missing, oc = ordc; mvK(k, r0);
                    if (mi > missing || oc > ordc) continue;
                    cost[k] = v - base;
                }
            }
            const u128 ALL = ((u128)1 << nR) - 1;
            vector<int> cand; for (int k = 0; k < NPp; k++) if (cost[k] < 1e17 && cm[k]) cand.push_back(k);
            sort(cand.begin(), cand.end(), [&](int a, int b) { return cost[a] < cost[b]; });
            double best = 1e18; vector<int> bestS, curS; long long nodes = 0; bool complete = true;
            function<void(u128, double)> dfs = [&](u128 got, double c) {
                if (++nodes > 5000000) { complete = false; return; }
                if (got == ALL) { if (c < best) { best = c; bestS = curS; } return; }
                if (c >= best) return;
                u128 miss = ~got & ALL; int i = 0; while (!((miss >> i) & 1)) i++;
                for (int k : cand) {
                    if (!((cm[k] >> i) & 1)) continue;
                    if (c + cost[k] >= best) continue;
                    curS.push_back(k); dfs(got | cm[k], c + cost[k]); curS.pop_back();
                }
            };
            dfs(0, 0);
            int keep = 0; for (int k : bestS) if (rk[k] == GS) keep++;
            cerr << "RW69b req=" << nR << " cand=" << cand.size() << " bound/order=" << (B + best) / P_ << " papers=" << bestS.size() << " keptOld=" << keep << " complete=" << complete << " nodes=" << nodes << endl;
        }
"""
rep("        for (int rep = 0; rep < 200 && nf > 0; rep++) {\n            double best = objv() + SHXBIG * nf - 1e-9;\n", sc69b + "        for (int rep = 0; rep < 200 && nf > 0; rep++) {\n            double best = objv() + SHXBIG * nf - 1e-9;\n")
open(os.path.join(ROOT, "tools", "rw_r66.cc"), "w").write(src)
print("ok")

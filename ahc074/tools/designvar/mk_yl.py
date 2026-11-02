# 08yk_plan.cc → 08yl_plan.cc: 待たせ方の焼きなまし (ParkFast) の掘り出しの式に「上 2 枚の色の手直し」の費用を足す
src = open('/home/berry/Atc/ahc074/08yk_plan.cc').read()
def rep(s, old, new, cnt=1):
    assert s.count(old) == cnt, (old[:80], s.count(old))
    return s.replace(old, new)
hdr = ("// 08yl_plan: 08yk の写し。待たせ方の焼きなまし (ParkFast) の掘り出しの見込みに、紙を作る最後の「上 2 枚の色の手直し」\n"
       "//   (区間の上 2 枚の取っ手のビットの色が同じなら、違う色の一番重い紙を 2 番目へ上げる) で増える費用を足したもの (notes_designvar.md)。\n"
       "//   区間ごとの (重さ 3/2/1 × 取っ手のビットの色 0/1) の枚数 cntWC から adjC で数える。AHC_KADJ (既定 1) が係数、AHC_KADJ=0 で 08yk と同じ出力\n")
src = hdr + src
a = src.index('struct ParkFast {'); b = src.index('struct GroupFast {')
pf = src[a:b]
# 1) 欄と関数
pf = rep(pf, "    int cntW[N][4], hasC[N][2];\n",
         "    int cntW[N][4], hasC[N][2];\n"
         "    int cntWC[N][4][2]; double KADJ = 1.0;  // 08yl: 区間ごとの (重さ × 取っ手のビットの色) の枚数、手直しの費用の係数\n"
         "    // 08yl: 手直しの費用。重さの順で上 2 枚の色が同じ (同じ重さの中で色を選んでも避けられない) とき、違う色の一番重い紙 (重さ wb) を 2 番目へ上げると、\n"
         "    //   その紙より重い紙 (一番上を除く) がみな 1 つ下がる: Σ (w − wb)。上 2 枚の 0.5 (PAIRE) の差 0.5 (w1 − wb) も足す。区間が 3 枚未満か違う色がなければ 0 (missing の罰が見る)\n"
         "    static inline double adjC6(int a0, int a1, int b0, int b1, int c0, int c1, int paire) {  // a = 重さ 3、b = 重さ 2、c = 重さ 1 の (色 0, 色 1) の枚数\n"
         "        const int n3 = a0 + a1, n2 = b0 + b1, n1 = c0 + c1;\n"
         "        if (n1 + n2 + n3 < 3) return 0;\n"
         "        int wt, top0, top1, ntop;\n"
         "        if (n3) { wt = 3; top0 = a0; top1 = a1; ntop = n3; } else if (n2) { wt = 2; top0 = b0; top1 = b1; ntop = n2; } else { wt = 1; top0 = c0; top1 = c1; ntop = n1; }\n"
         "        if (top0 && top1) return 0;\n"
         "        const int oc = top0 ? 1 : 0;  // 違う色\n"
         "        const int hb = oc ? b1 : b0, hc = oc ? c1 : c0;  // 違う色の枚数 (重さ 2, 1)\n"
         "        int w1;\n"
         "        if (ntop >= 2) w1 = wt;\n"
         "        else { w1 = (wt == 3 && n2) ? 2 : 1; if ((w1 == 2 ? hb : hc) != 0) return 0; }\n"
         "        int wb = (wt == 3 && hb) ? 2 : (wt >= 2 && hc ? 1 : 0);\n"
         "        if (!wb) return 0;\n"
         "        double e = (ntop - 1) * (wt - wb) + ((wb == 1 && wt == 3) ? n2 : 0);\n"
         "        if (paire) e += 0.5 * (w1 - wb);\n"
         "        return e;\n"
         "    }\n"
         "    inline double adjC(const int (*c)[2]) const { return adjC6(c[3][0], c[3][1], c[2][0], c[2][1], c[1][0], c[1][1], PAIRE); }\n"
         "    double adjCur[N];  // 08yl: 区間ごとの KADJ × 手直しの費用 (cntWC が変わるたびに fixAdj で直す)\n"
         "    inline double adjR(int r) const { return adjCur[r]; }\n"
         "    inline void fixAdj(int r) { adjCur[r] = KADJ != 0 ? KADJ * adjC(cntWC[r]) : 0.0; }\n"
         "    inline double expoRfBase(int r) const { int a = cntW[r][3], b = cntW[r][2], c = cntW[r][1]; return (a < 16 && b < 16 && c < 16) ? 0.5 * expT2[a][b][c] : expoCnt(a, b, c); }\n"
         "    // 区間 r に (重さ w, 色 c) を s 枚足したときの手直しの費用 (書き換えずに)\n"
         "    inline double adjR1(int r, int w, int c, int s) const {\n"
         "        const int (*q)[2] = cntWC[r];\n"
         "        int a0 = q[3][0], a1 = q[3][1], b0 = q[2][0], b1 = q[2][1], c0 = q[1][0], c1 = q[1][1];\n"
         "        const int i = w * 2 + c; a0 += (i == 6) * s; a1 += (i == 7) * s; b0 += (i == 4) * s; b1 += (i == 5) * s; c0 += (i == 2) * s; c1 += (i == 3) * s;\n"
         "        return KADJ * adjC6(a0, a1, b0, b1, c0, c1, PAIRE);\n"
         "    }\n"
         "    inline double adjR2(int r, int w, int c, int s, int w2, int c2, int s2) const {\n"
         "        const int (*q)[2] = cntWC[r];\n"
         "        int a0 = q[3][0], a1 = q[3][1], b0 = q[2][0], b1 = q[2][1], c0 = q[1][0], c1 = q[1][1];\n"
         "        const int i = w * 2 + c, j = w2 * 2 + c2;\n"
         "        a0 += (i == 6) * s + (j == 6) * s2; a1 += (i == 7) * s + (j == 7) * s2; b0 += (i == 4) * s + (j == 4) * s2; b1 += (i == 5) * s + (j == 5) * s2; c0 += (i == 2) * s + (j == 2) * s2; c1 += (i == 3) * s + (j == 3) * s2;\n"
         "        return KADJ * adjC6(a0, a1, b0, b1, c0, c1, PAIRE);\n"
         "    }\n")
pf = rep(pf, "    inline double expoR(int r) const { return expoCnt(cntW[r][3], cntW[r][2], cntW[r][1]); }\n",
         "    inline double expoR(int r) const { return expoCnt(cntW[r][3], cntW[r][2], cntW[r][1]) + adjR(r); }\n")
pf = rep(pf, "    inline double expoRf(int r) const { int a = cntW[r][3], b = cntW[r][2], c = cntW[r][1]; return (a < 16 && b < 16 && c < 16) ? 0.5 * expT2[a][b][c] : expoCnt(a, b, c); }\n",
         "    inline double expoRf(int r) const { int a = cntW[r][3], b = cntW[r][2], c = cntW[r][1]; return ((a < 16 && b < 16 && c < 16) ? 0.5 * expT2[a][b][c] : expoCnt(a, b, c)) + adjR(r); }\n")
# 2) moveRank
pf = rep(pf, "        cntW[r0][wk]--; hasC[r0][colAtPark(k)]--;\n        memRm(r0, k);\n        rk[k] = nr; memPush(nr, k);\n        cntW[nr][wk]++; hasC[nr][colAtPark(k)]++;\n",
         "        cntW[r0][wk]--; hasC[r0][colAtPark(k)]--; cntWC[r0][wk][colAtPark(k)]--;\n        memRm(r0, k);\n        rk[k] = nr; memPush(nr, k);\n        cntW[nr][wk]++; hasC[nr][colAtPark(k)]++; cntWC[nr][wk][colAtPark(k)]++;\n        if (KADJ != 0) { fixAdj(r0); fixAdj(nr); }\n")
# 3) deltaSwapWin: 手直しの費用の差
pf = rep(pf, "        if (WFP != 0 && a == GS) d += WFP * (fpw[wb] - fpw[wa]);\n        return d + WMISS * (m1 - m0);\n",
         "        if (WFP != 0 && a == GS) d += WFP * (fpw[wb] - fpw[wa]);\n"
         "        if (KADJ != 0) {  // 08yl: 窓を入れ替えると、両方の区間の紙の取っ手のビットの色が変わる\n"

         "            const double base = d + WMISS * (m1 - m0) - KAP * (adjR(a) + adjR(b2));\n"
         "            if (curv0 + base > thr0) return base;  // 手直しの費用は 0 以上: これで捨てられるなら数えない\n"
         "            return base + KAP * KADJ * (adjC(ta) + adjC(tb));\n"
         "        }\n"
         "        return d + WMISS * (m1 - m0);\n")
pf = rep(pf, "    inline double deltaSwapWin(int a, int b2) {\n", "    inline double deltaSwapWin(int a, int b2, double curv0 = 0, double thr0 = 1e300) {\n")
pf = rep(pf, "                double nv = curv + deltaSwapWin(a, b2);\n", "                double nv = curv + deltaSwapWin(a, b2, curv, thr);\n")
pf = rep(pf, "        { const uint8_t* v = memP(a); for (int i = 0; i < na; i++) { u64 c = colK[v[i]]; a1a += (int)(c >> wa & 1); a1b += (int)(c >> wb & 1); } }\n        { const uint8_t* v = memP(b2); for (int i = 0; i < nb; i++) { u64 c = colK[v[i]]; b1a += (int)(c >> wa & 1); b1b += (int)(c >> wb & 1); } }\n",
         "        int ta[4][2] = {}, tb[4][2] = {};  // 08yl: 入れ替えた後の区間の (重さ × 取っ手のビットの色) の枚数\n"
         "        if (KADJ != 0) {\n"
         "            { const uint8_t* v = memP(a); for (int i = 0; i < na; i++) { u64 c = colK[v[i]]; int ca = (int)(c >> wa & 1), cb = (int)(c >> wb & 1); a1a += ca; a1b += cb; ta[wP[v[i]]][cb]++; } }\n"
         "            { const uint8_t* v = memP(b2); for (int i = 0; i < nb; i++) { u64 c = colK[v[i]]; int ca = (int)(c >> wa & 1), cb = (int)(c >> wb & 1); b1a += ca; b1b += cb; tb[wP[v[i]]][ca]++; } }\n"
         "        } else {\n"
         "        { const uint8_t* v = memP(a); for (int i = 0; i < na; i++) { u64 c = colK[v[i]]; a1a += (int)(c >> wa & 1); a1b += (int)(c >> wb & 1); } }\n"
         "        { const uint8_t* v = memP(b2); for (int i = 0; i < nb; i++) { u64 c = colK[v[i]]; b1a += (int)(c >> wa & 1); b1b += (int)(c >> wb & 1); } }\n"
         "        }\n")
# 4) swapWin: cntWC と expo を直す
pf = rep(pf, "    void swapWin(int a, int b2) {\n        int wa = wr[a], wb = wr[b2];\n        missing -= missR(a) + missR(b2);\n",
         "    void swapWin(int a, int b2) {\n        int wa = wr[a], wb = wr[b2];\n        missing -= missR(a) + missR(b2);\n        expo -= adjR(a) + adjR(b2);  // 08yl\n"
         "        { const uint8_t* v = memP(a); int n = memC(a); for (int i = 0; i < n; i++) cntWC[a][wP[v[i]]][colAtPark(v[i])]--; }\n"
         "        { const uint8_t* v = memP(b2); int n = memC(b2); for (int i = 0; i < n; i++) cntWC[b2][wP[v[i]]][colAtPark(v[i])]--; }\n")
pf = rep(pf, "        { const uint8_t* v = memP(b2); int n = memC(b2); for (int i = 0; i < n; i++) hasC[b2][colAtPark(v[i])]++; }\n        missing += missR(a) + missR(b2);\n",
         "        { const uint8_t* v = memP(b2); int n = memC(b2); for (int i = 0; i < n; i++) hasC[b2][colAtPark(v[i])]++; }\n        missing += missR(a) + missR(b2);\n"
         "        { const uint8_t* v = memP(a); int n = memC(a); for (int i = 0; i < n; i++) cntWC[a][wP[v[i]]][colAtPark(v[i])]++; }\n"
         "        { const uint8_t* v = memP(b2); int n = memC(b2); for (int i = 0; i < n; i++) cntWC[b2][wP[v[i]]][colAtPark(v[i])]++; }\n"
         "        if (KADJ != 0) { fixAdj(a); fixAdj(b2); }\n        expo += adjR(a) + adjR(b2);  // 08yl\n")
# 5) applyIvs: 行の入れ替え
pf = rep(pf, "        for (int i = 0; i < 2; i++) swap(hasC[a][i], hasC[b][i]);\n        for (int g = 0; g < 32; g++) swap(cntRB[a][g], cntRB[b][g]);\n",
         "        for (int i = 0; i < 2; i++) swap(hasC[a][i], hasC[b][i]);\n        for (int i = 0; i < 4; i++) for (int j = 0; j < 2; j++) swap(cntWC[a][i][j], cntWC[b][i][j]);\n        swap(adjCur[a], adjCur[b]);  // 08yl\n        for (int g = 0; g < 32; g++) swap(cntRB[a][g], cntRB[b][g]);\n")
# 6) 1 枚の移動の差分
pf = rep(pf, "                double e1 = ev(q0[3] - (wk == 3), q0[2] - (wk == 2), q0[1] - (wk == 1)) + ev(q1[3] + (wk == 3), q1[2] + (wk == 2), q1[1] + (wk == 1));\n",
         "                double e1 = ev(q0[3] - (wk == 3), q0[2] - (wk == 2), q0[1] - (wk == 1)) + ev(q1[3] + (wk == 3), q1[2] + (wk == 2), q1[1] + (wk == 1));\n"
)
pf = rep(pf, "                double nv = curv + deltaMove(k, nr) + KAP * (e1 - e0) + WMISS * dmiss;\n",
         "                double nv = curv + deltaMove(k, nr) + KAP * (e1 - e0) + WMISS * dmiss;\n"
         "                if (KADJ != 0) { nv -= KAP * (adjR(r0) + adjR(nr)); if (nv <= thr) nv += KAP * (adjR1(r0, wk, c0, -1) + adjR1(nr, wk, c1, +1)); }  // 08yl: 手直しの費用は 0 以上なので、下限で捨てられる手は数えない\n")
# 7) 2 枚の入れ替え (同じブロック): 重さが同じでも色で変わる
pf = rep(pf, "                    double de = 0;\n                    if (w1 != w2) {\n",
         "                    double de = 0;\n"
         "                    if (KADJ != 0) {  // 08yl: 色つきの手直しの費用も (重さが同じでも色が変わる)\n"
         "                        int ca1 = colAtPark(k1), ca2 = colAtPark(k2), cb1 = colAtW(k1, wr[r2]), cb2 = colAtW(k2, wr[r1]);\n"
         "                        double e0 = expoRf(r1) + expoRf(r2);\n"
         "                        cntW[r1][w1]--; cntW[r1][w2]++; cntW[r2][w2]--; cntW[r2][w1]++;\n"
         "                        cntWC[r1][w1][ca1]--; cntWC[r1][w2][cb2]++; cntWC[r2][w2][ca2]--; cntWC[r2][w1][cb1]++;\n"
         "                        double e1 = expoRfBase(r1) + expoRfBase(r2) + KADJ * (adjC(cntWC[r1]) + adjC(cntWC[r2]));\n"
         "                        cntW[r1][w1]++; cntW[r1][w2]--; cntW[r2][w2]++; cntW[r2][w1]--;\n"
         "                        cntWC[r1][w1][ca1]++; cntWC[r1][w2][cb2]--; cntWC[r2][w2][ca2]++; cntWC[r2][w1][cb1]--;\n"
         "                        de = e1 - e0;\n"
         "                    } else if (w1 != w2) {\n")
# 8) 2 枚の入れ替え (違うブロック)
pf = rep(pf, "                double e1 = ev(q1[3] + d3, q1[2] + d2, q1[1] + d1) + ev(q2[3] - d3, q2[2] - d2, q2[1] - d1);\n                int ca1 = colAtPark(k1), ca2 = colAtPark(k2), cb1 = colAtW(k1, wr[r2]), cb2 = colAtW(k2, wr[r1]);\n",
         "                double e1 = ev(q1[3] + d3, q1[2] + d2, q1[1] + d1) + ev(q2[3] - d3, q2[2] - d2, q2[1] - d1);\n                int ca1 = colAtPark(k1), ca2 = colAtPark(k2), cb1 = colAtW(k1, wr[r2]), cb2 = colAtW(k2, wr[r1]);\n"
)
pf = rep(pf, "                double nv = curv + deltaMove(k1, r2) + deltaMove(k2, r1) + KAP * (e1 - e0) + WMISS * dmiss;\n",
         "                double nv = curv + deltaMove(k1, r2) + deltaMove(k2, r1) + KAP * (e1 - e0) + WMISS * dmiss;\n"
         "                if (KADJ != 0) { nv -= KAP * (adjR(r1) + adjR(r2)); if (nv <= thr) nv += KAP * (adjR2(r1, w1, ca1, -1, w2, cb2, +1) + adjR2(r2, w2, ca2, -1, w1, cb1, +1)); }  // 08yl\n")
src = src[:a] + pf + src[b:]
# 9) designSkew: ParkFast に cntWC を作り、色つきの expo で始める。終わったら designSkew の式 (色なし) で expo を数え直す
src = rep(src, "        PF.logT4 = logT4; PF.curv = curv + (PF.WFP != 0 ? PF.WFP * PF.fpw[PF.wr[GS]] : 0.0);",
          "        // 08yl: 色つきの手直しの費用\n"
          "        PF.KADJ = envd(\"AHC_KADJ\", 1.0);\n"
          "        memset(PF.cntWC, 0, sizeof(PF.cntWC));\n"
          "        for (int k = 0; k < NPp; k++) PF.cntWC[PF.rk[k]][PF.wP[k]][PF.colAtPark(k)]++;\n"
          "        for (int r = 0; r < N; r++) PF.fixAdj(r);\n"
          "        if (PF.KADJ != 0) { PF.expo = 0; for (int r = 0; r < N; r++) PF.expo += PF.expoR(r); curv = PF.objv() - (PF.WFP != 0 ? PF.WFP * PF.fpw[PF.wr[GS]] : 0.0); }\n"
          "        PF.logT4 = logT4; PF.curv = curv + (PF.WFP != 0 ? PF.WFP * PF.fpw[PF.wr[GS]] : 0.0);")
src = rep(src, "        sumC = PF.sumC; expo = PF.expo; missing = PF.missing; ordc = PF.ordc;\n",
          "        sumC = PF.sumC; expo = PF.expo; missing = PF.missing; ordc = PF.ordc;\n"
          "        if (PF.KADJ != 0) {  // 08yl: 焼きなましの後の段 (designSkew の式) と合わせるため、手直しなしの式で数え直す。手直しの費用は表示だけ\n"
          "            double ad = 0; for (int r = 0; r < N; r++) ad += PF.adjC(PF.cntWC[r]);\n"
          "            { double chk = 0; for (int r = 0; r < N; r++) chk += PF.expoRfBase(r) + PF.KADJ * PF.adjC(PF.cntWC[r]); if (fabs(chk - PF.expo) > 1e-6 * max(1.0, fabs(chk))) cerr << \"08yl expo mismatch incr=\" << PF.expo << \" full=\" << chk << endl; }\n"
          "            cerr << \"08yl: adjCost/target=\" << ad / P_ << \" KADJ=\" << PF.KADJ << endl;\n"
          "            expo = PF.expo - PF.KADJ * ad;\n"
          "        }\n")
open('/home/berry/Atc/ahc074/08yl_plan.cc', 'w').write(src)
print('ok')

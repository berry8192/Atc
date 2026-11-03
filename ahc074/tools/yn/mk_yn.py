# 08yn_plan.cc を 08ym_plan.cc から作る: python3 tools/yn/mk_yn.py   (notes_08yn.md)
A = '/home/berry/Atc/ahc074/'
s = open(A + '08ym_plan.cc').read()
def rep(old, new, cnt=1):
    global s
    assert s.count(old) == cnt, (old[:100], s.count(old))
    s = s.replace(old, new)
hdr = ("// 08yn_plan: 08ym の写し。組分けの焼きなましを、計算の中身 (乱数の列・受理と却下の判定・状態の変化・出力) を変えずに速くしたもの (notes_08yn.md)。\n"
       "//   (1) ブロックの罰を目標の組 3 つ (A = t0,t3,t5 / B = t1,t4 / C = t2,t6) ごとに持ち (pG)、動かした役が関わらない組の罰を下限に足す → 罰を数えずに捨てる手が増える。\n"
       "//   (2) 直し役 E だけの色が変わる手: どの目標も「D で直せない」は変わらないので、ほかのブロックの新しい罰にも下限がある (LBT)。\n"
       "//   (3) 先頭 20 ビットの手 (shMove7): 費用が下がる側でも受理の乱数を先に見て、捨てると決まった所で罰の数え直しを打ち切る。罰が正のブロックから数える。\n"
       "//       入れ替える 2 ビットが「穴か覆えないビット」に入らないブロック (平均 30 個中 16.5 個) は費用も罰も今のまま (数えない)。\n"
       "//   (4) 部品の手を、下限で捨てるまで (gps7) と続き (gps7t) に分ける。直し役の色が変わる手の数え直し (fxSlow9) でも、色の変わったビットに穴が掛からないブロックは数えない。\n"
       "//   AHC_YN=0 で 08ym の道 (innerG<., ., 0>)\n")
s = hdr + s
# ---- 状態 ----
rep("""    uint32_t holeM = 0;  // 浅い穴を持つブロックの集合 (罰が 0 でありうるのはこれ以外)
""", """    uint32_t holeM = 0;  // 浅い穴を持つブロックの集合 (罰が 0 でありうるのはこれ以外)
    alignas(64) u64 HM[G];  // 08yn: ブロック g の穴のビットの和集合 (先頭 GS 個の中)。holeM のビット g = (HM[g] != 0)。innerG の道で保つ
    bool YN = true;  // 08yn: AHC_YN (既定 1)。0 で 08ym の道
    int YNV = 1;
    static inline u64 holeMk(u64 P, u64 Q, u64 U, u64 V, u64 R1, u64 R2, u64 SHl) { return ((P & (U | R1)) | (Q & (V | R2))) & SHl; }
    inline u64 holeMkG(int g) const { const u64* x = PR[g]; return holeMk(x[0] | PMK[g], x[1] | QMK[g], x[2], x[3], x[4], x[5], SH); }
    inline void setHM(int g, u64 h) { HM[g] = h; holeM = (holeM & ~(1u << g)) | (uint32_t)(h != 0) << g; }
    // ======== 08yn: 罰を「目標の組」ごとに持つ ========
    //   ブロックの罰は目標ごとの項の和 (目標の項 = c2 ab + w1d a + w1e b。a = D で直せない、b = E で直せない、c2 = WF2 - w1d - w1e。penS の和と同じ値)。
    //   7 目標を 3 つの組に分ける: A 組 = t0, t3, t5 (穴 hA)、B 組 = t1, t4 (穴 X。形 S1 なら t6 も)、C 組 = t2, t6 (穴 Y。S1 では t2 の穴はなく 0)。
    //   役 r の目標を変えて変わる組は決まっている (AFF)。直し役の色が変わらない手では、変わらない組の罰は今のまま → 正確な差の下限に足せる。
    //   pG[g] = A | B << 8 | C << 16 (組ごとの罰。GOK のとき各 256 未満、和 = penI[g])
    alignas(64) unsigned pG[G], ngG[G];
    unsigned KEEPM[2][8], KEEPP[2][10];  // [形][役] / [形][部品] で変わらない組のバイトが 0xff のマスク
    // E だけが変わる手の下限 (fxSlow9 の説明): LBT[v] = w1d ceil(v / WF2) (EOK でなければ 0)、LBtot = Σ LBT[penI[g]]
    int LBT[256], LBtot = 0;
    int FXRD[G];  // D の色を変える役のビット (FXR のうち直し役 D の分)
    bool GOK = false;
    long long ynRej = 0, ynRej2 = 0;
    static inline int bs3(unsigned v) { return (int)(((v * 0x010101u) >> 16) & 255u); }  // 3 つの組の罰の和 (各組と途中の和が 256 未満)
    inline void setPG(int g, unsigned v) { pG[g] = v; }
""")
# ---- 組ごとの罰、fxSlow9 (shMove4 の前に) ----
rep("""    __attribute__((noinline)) void shMove4(double Tt) {""", r"""    // 08yn: ブロックの組ごとの罰 (penS と同じ式を組に分けたもの。和は penS と同じ)。M は (D0, DX, E0, EX)
    static inline __attribute__((always_inline)) unsigned grpS(u64 x0, u64 x1, u64 x2, u64 P, u64 Q, u64 U, u64 V, u64 R1, u64 R5, u64 m, u64 SHl, u64 D0, u64 DX, u64 E0, u64 EX, int wf2) {
        const u64 hA = ((P & U) | (Q & V)) & SHl, X = P & R1 & SHl, Y = Q & R5 & SHl;
        const u64 Ym = Y & m;
        const u64 h1 = X | Ym, h4 = X | (Ym & P), h2 = Y & ~m, h6 = Y | (X & Q & m);
        const u64 x6 = (x2 ^ ((x1 ^ x2) & m)) ^ R5;
        const int w1d = sW1D, w1e = sW1E;
        unsigned nab = 0, na = 0, nb = 0;  // 組ごとの数 (バイトごと)
#define GT(h, xc, sh) { const unsigned a_ = (unsigned)(((h) & (D0 ^ ((xc) & DX))) != 0), b_ = (unsigned)(((h) & (E0 ^ ((xc) & EX))) != 0); nab += (a_ & b_) << (sh); na += a_ << (sh); nb += b_ << (sh); }
        const unsigned s6 = 16u - ((unsigned)m & 8u);  // t6: S0 なら C 組、S1 なら B 組
        GT(hA, x0, 0) GT(hA & P, x0 ^ U, 0) GT(hA & Q, x0 ^ V, 0) GT(h1, x1, 8) GT(h4, x1 ^ R1, 8) GT(h2, x2, 16) GT(h6, x6, s6)
#undef GT
        return (unsigned)(wf2 - w1d - w1e) * nab + (unsigned)w1d * na + (unsigned)w1e * nb;  // 組ごとの値は 0 以上 256 未満なので、符号なしの掛け算の和がそのまま詰めた値
    }
    inline unsigned grpOfX(const u64* x, int g, u64 SHl, const u64* M) const {  // 7 目標 x (ブロック g の形)
        const u64 m = PR[g][6];
        const u64 P = (x[3] ^ x[4]) | PMK[g], Q = (x[5] ^ x[6]) | QMK[g];
        return grpS(x[0], x[1], x[2], P, Q, x[0] ^ x[3], x[0] ^ x[5], x[1] ^ x[4], r5Of(x, m), m, SHl, M[0], M[0] ^ M[1], M[2], M[2] ^ M[3], WF2);
    }
    inline unsigned grpBlk(int g, u64 SHl, u64 D0, u64 DX, u64 E0, u64 EX) const {  // 今の中身 (bmk[g]、組 PR[g])
        const u64* p = PR[g]; const u64* x = bmk[g];
        return grpS(x[0], x[1], x[2], p[0] | PMK[g], p[1] | QMK[g], p[2], p[3], p[4], p[5], p[6], SHl, D0, DX, E0, EX, WF2);
    }
    // 08yn: fxSlow8 と同じ値 (受理なら ngP・罰の和・nM が同じ、捨てるなら -1)。組ごとの罰 ngG も出す。
    //   eOnly (直し役 E だけの色が変わる手、D の色の出し方 nM[0], nM[1] は同じ): ほかのブロックのどの目標も「D で直せない」(a) は変わらない。
    //   w1e = 0 なら罰 v = (WF2 - w1d) f2 + w1d fa (fa = a の数、f2 = a かつ b の数) なので、新しい罰 >= w1d fa、今の罰 v0 <= WF2 fa から
    //   fa >= ceil(v0 / WF2)。よって新しい罰 >= LBT[v0] = w1d ceil(v0 / WF2) を、まだ数えていないブロックの下限に使う (打ち切りが早くなる)
    __attribute__((noinline)) int fxSlow9(int a, const u64* Xa, int b2, const u64* Xb, u64* nM, int lb0, int kr, bool eOnly) {
        fxSlowN++;
        fxMk2(fxg0 == a ? Xa : (fxg0 == b2 ? Xb : bmk[fxg0]), fxg1 == a ? Xa : (fxg1 == b2 ? Xb : bmk[fxg1]), SH, nM);
        const u64 SHl = SH;
        const unsigned ga = grpOfX(Xa, a, SHl, nM);
        int s = bs3(ga);
        uint32_t m = holeM & ~(1u << a);
        unsigned gb = 0;
        if (b2 >= 0) { gb = grpOfX(Xb, b2, SHl, nM); s += bs3(gb); m &= ~(1u << b2); }
        int LB = 1; while (LB < KTN && KT[LB] > kr) LB++;
        const int lim = LB < KTN && ES ? LB - lb0 : 1 << 30;
        if (s >= lim) return -1;
        if (eOnly) { s += LBtot - LBT[penI[a]] - (b2 >= 0 ? LBT[penI[b2]] : 0); if (s >= lim) return -1; }
        memcpy(ngP, penI, sizeof(ngP)); memcpy(ngG, pG, sizeof(ngG));  // 穴のないブロックは罰 0 のまま (penI = 0)
        ngP[a] = bs3(ga); ngG[a] = ga; if (b2 >= 0) { ngP[b2] = bs3(gb); ngG[b2] = gb; }
        const u64 D0 = nM[0], DX = nM[0] ^ nM[1], E0 = nM[2], EX = nM[2] ^ nM[3];
        // 直し役の色の出し方が変わったビット Dl に穴が掛からないブロックは、罰が今のまま (ngP・ngG は写したまま)
        const u64 Dl = (nM[0] ^ fxM[0]) | (nM[1] ^ fxM[1]) | (nM[2] ^ fxM[2]) | (nM[3] ^ fxM[3]);
        uint32_t cm = 0;  // 数えるブロック (分岐なしで先に分ける)
        for (uint32_t t = m; t; t &= t - 1) { const int g = __builtin_ctz(t); cm |= (uint32_t)((HM[g] & Dl) != 0) << g; }
        if (eOnly) {
            for (uint32_t t = m & ~cm; t; t &= t - 1) { const int g = __builtin_ctz(t); s += penI[g] - LBT[penI[g]]; }
            if (s >= lim) return -1;
            for (uint32_t t = cm; t; t &= t - 1) {
                const int g = __builtin_ctz(t);
                const unsigned v = grpBlk(g, SHl, D0, DX, E0, EX); const int pv = bs3(v);
                ngP[g] = pv; ngG[g] = v; s += pv - LBT[penI[g]];
                if (s >= lim) return -1;
            }
        } else {
            for (uint32_t t = m & ~cm; t; t &= t - 1) { const int g = __builtin_ctz(t); s += penI[g]; }
            if (s >= lim) return -1;
            for (uint32_t t = cm; t; t &= t - 1) {
                const int g = __builtin_ctz(t);
                const unsigned v = grpBlk(g, SHl, D0, DX, E0, EX); const int pv = bs3(v);
                ngP[g] = pv; ngG[g] = v; s += pv;
                if (s >= lim) return -1;
            }
        }
        return s;
    }
    // 08yn: 直し役の色が変わる手を受理したときの更新 (全ブロックの罰・組ごとの罰・LBtot)
    inline void takeAll(const u64* nM, int nPT) {
        for (int i = 0; i < 4; i++) fxM[i] = nM[i];
        LBtot = 0;
        for (int g = 0; g < G; g++) { gcI[g] += ngP[g] - penI[g]; penI[g] = ngP[g]; setPG(g, ngG[g]); LBtot += LBT[ngP[g]]; }
        PenTot = nPT;
    }
    __attribute__((noinline)) void shMove4(double Tt) {""")
# ---- shMove7 (inner4 の前に) ----
rep("""    template <int GENK> __attribute__((noinline)) void inner4(int n) {""", r"""    // 08yn: shMove6 と同じ処理・同じ判定・同じ乱数の使い方。違いは:
    //   (1) 費用の和が下がる側 (ntB <= totI) でも、受理の乱数 u (罰の和が増えて nt > totI になったときだけ使う) を先に見て、
    //       「nt >= N なら受理されない」境 N (> totI) を求め、罰の和を足す途中で ntB + s >= N になったら打ち切る (このとき nt > totI なので u は使う)。
    //       08ym では罰の和 PenTot が大きく、ほとんどの手がこちら側で、32 ブロックを全部数えていた
    //   (2) 罰を数えるブロックの順: 今の罰が正のブロックを先に (打ち切りの境に早く届く)。最後まで数えたときの値は同じ。組ごとの罰 ngG も出す
    //   (3) 下の Hf の説明: i, j に関わらないブロックは費用も罰も数えない
    __attribute__((noinline)) void shMove7(double Tt) {
        unsigned p = rp;
        int i = (int)(rb[p++] >> 32) & 63, j = (int)(rb[p++] >> 32) & 63;
        if (((SH >> i) & 1) != ((SH >> j) & 1)) {
            const u64 old = SH; SH ^= (1ULL << i) | (1ULL << j);
            const u64 nSH = ~SH, SHl = SH;
            const u64 pm0 = PMK[fxg0], qm1 = QMK[fxg1];
            PMK[fxg0] = nSH; QMK[fxg1] = nSH;
            // (3) 変わるビット i, j が、ブロックの「穴か覆えないビット」の和 Hf = nA | B (先頭 GS 個に限らない) に入らないブロックは、
            //     費用 (gcS の項はどれも Hf の中のビットの数) も罰 (穴 ⊆ Hf、直し役の色の出し方は i, j 以外で同じ) も今のまま。数えずに今の値を使う。
            //     直し役のブロック (PMK・QMK が先頭 GS 個で変わる) はいつも数える
            const u64 ij = (1ULL << i) | (1ULL << j);
            int ntB = 0, totI = 0, su = 0; uint32_t aff = (1u << fxg0) | (1u << fxg1);
            for (int g = 0; g < G; g++) {
                totI += gcI[g];
                const u64* x = PR[g];
                const u64 Hf = (x[0] & (x[2] | x[4])) | (x[1] & (x[3] | x[5]));
                aff |= (uint32_t)((Hf & ij) != 0) << g;
            }
            for (uint32_t t = aff; t; t &= t - 1) { const int g = __builtin_ctz(t); ngB[g] = baseG(g, SHl, WSH2); ntB += ngB[g]; }
            for (uint32_t t = ~aff; t; t &= t - 1) { const int g = __builtin_ctz(t); ngB[g] = gcI[g] - penI[g]; ngP[g] = penI[g]; ngG[g] = pG[g]; su += penI[g]; ntB += ngB[g]; }
            u64 nM[4];
            uint32_t pm = 0; for (int g = 0; g < G; g++) pm |= (uint32_t)(penI[g] > 0) << g;
            pm &= aff;
            auto calc = [&](int lim) -> int {  // 数えるブロックの罰 (今の罰が正のブロックから) と、数えないブロックの今の罰の和 su。和が lim 以上になったら打ち切って -1
                fxMk2(bmk[fxg0], bmk[fxg1], SHl, nM);
                const u64 D0 = nM[0], DX = nM[0] ^ nM[1], E0 = nM[2], EX = nM[2] ^ nM[3];
                int s = su;
                if (s >= lim) return -1;
                for (uint32_t t = pm; t; t &= t - 1) {
                    const int g = __builtin_ctz(t);
                    const unsigned v = grpBlk(g, SHl, D0, DX, E0, EX); const int pv = bs3(v);
                    ngP[g] = pv; ngG[g] = v; s += pv;
                    if (s >= lim) return -1;
                }
                for (uint32_t t = aff & ~pm; t; t &= t - 1) {
                    const int g = __builtin_ctz(t);
                    const unsigned v = grpBlk(g, SHl, D0, DX, E0, EX); const int pv = bs3(v);
                    ngP[g] = pv; ngG[g] = v; s += pv;
                    if (s >= lim) return -1;
                }
                return s;
            };
            // 境 N: ok(n) = exp(0.5 (totI - n) / Tt) > u が偽になる最小の n (> lo、ok(lo) は真と分かっている)。打ち切らないなら 1 << 30
            auto limOf = [&](double u, long long lo) -> int {
                if (!(u > 0 && ES)) return 1 << 30;
                auto ok = [&](long long n) { return exp(0.5 * (double)(totI - n) / Tt) > u; };
                const double est = totI - 2.0 * Tt * log(u);
                long long N = est < 1e9 ? (long long)ceil(est) : (long long)1e9;
                if (N <= lo) N = lo + 1;
                if (ok(N)) { while (ok(N)) N++; }
                else { while (N - 1 > lo && !ok(N - 1)) N--; }
                return N - ntB < (1 << 30) ? (int)(N - ntB) : 1 << 30;
            };
            bool acc;
            if (ntB > totI) {
                const double u = (rb[p++] >> 11) * (1.0 / 9007199254740992.0);
                if (!(exp(0.5 * (totI - ntB) / Tt) > u)) acc = false;
                else {
                    const int s = calc(limOf(u, ntB));
                    acc = s >= 0 && exp(0.5 * (totI - (ntB + s)) / Tt) > u;
                }
            } else {
                // u はまだ使わない (rb[p] を見るだけ)。nt <= totI なら使わずに受理、nt > totI なら使う
                const double u = (rb[p] >> 11) * (1.0 / 9007199254740992.0);
                const int s = calc(limOf(u, totI));
                if (s < 0) { p++; acc = false; }  // 打ち切り: nt >= N > totI
                else {
                    const int nt = ntB + s;
                    if (nt <= totI) acc = true;
                    else { p++; acc = exp(0.5 * (totI - nt) / Tt) > u; }
                }
            }
            if (acc) {
                for (int k = 0; k < 4; k++) fxM[k] = nM[k];
                PenTot = 0; LBtot = 0;
                for (int g = 0; g < G; g++) { penI[g] = ngP[g]; setPG(g, ngG[g]); gcI[g] = ngB[g] + ngP[g]; PenTot += ngP[g]; LBtot += LBT[ngP[g]]; }
                holeM = 0; for (int g = 0; g < G; g++) setHM(g, holeMkG(g));
            } else { SH = old; PMK[fxg0] = pm0; QMK[fxg1] = qm1; }
        }
        rp = p;
    }
    template <int GENK> __attribute__((noinline)) void inner4(int n) {""")
# ---- gps7, shp7, exact7 (innerG の説明の前に) ----
rep("""    // 08yg: 組分けの本体 (inner4S と同じ処理・同じ乱数・同じ判定・同じ状態の変化)。n 反復 (n <= 64)、その間 Tt・WSH2 は一定。""", r"""    // ---- 08yn: gps6 / shp6 / exact6 と同じ処理・同じ判定・同じ乱数の使い方。下限に「変わらない組の罰」(直し役の色が変わらない手)、
    //   「E だけが変わる手の下限 LBT」(fxSlow9 の説明) を足す。下限が正なら受理の乱数をそこで使う (下限が正なら d も正で、元の道でも使う)。
    //   ブロックの罰は grpS (組ごと) で数え、受理したら pG・LBtot も更新する
    __attribute__((noinline)) const u64* gps7(const u64* rd) {
        // 頭: 下限 (変わらない組の罰・LBT 込み) で捨てるまで。捨てなかった手の続きは gps7t で (a, b2, pk) から計算し直す (頭のレジスタを空ける)
        const int a = (int)(NXH6(rd, 2) >> 27), b2 = (int)(NXH6(rd, 3) >> 27);
        if (a == b2) return rd + 4;
        const int pk = psel[(((u64)NXH6(rd, 4) * (unsigned)npsel) >> 32)];
        rd += 5;
        const u64 SHl = SH; const int W2 = WSH2;
        const u64* SM = SMK[pk];
        const u64* A = bmk[a]; const u64* B = bmk[b2];
#define XY(i) const u64 t##i = (A[i] ^ B[i]) & SM[i], X##i = A[i] ^ t##i, Y##i = B[i] ^ t##i
        XY(0); XY(1); XY(2); XY(3); XY(4); XY(5); XY(6);
#undef XY
        const u64 ma = PR[a][6], mb = PR[b2][6];
        const int na = gcS((X3 ^ X4) | PMK[a], (X5 ^ X6) | QMK[a], X0 ^ X3, X0 ^ X5, X1 ^ X4, X6 ^ (X2 ^ ((X1 ^ X2) & ma)), ma, SHl, W2);
        const int nb = gcS((Y3 ^ Y4) | PMK[b2], (Y5 ^ Y6) | QMK[b2], Y0 ^ Y3, Y0 ^ Y5, Y1 ^ Y4, Y6 ^ (Y2 ^ ((Y1 ^ Y2) & mb)), mb, SHl, W2);
        const int pa0 = penI[a], pb0 = penI[b2];
        const int dB = na + nb - (gcI[a] - pa0) - (gcI[b2] - pb0);
        const bool touched = ((FXR[a] | FXR[b2]) & RSM[pk]) != 0;
        int lbx;
        if (!touched) lbx = dB - pa0 - pb0 + bs3(pG[a] & KEEPP[ma & 1][pk]) + bs3(pG[b2] & KEEPP[mb & 1][pk]);
        else lbx = dB - PenTot + (((FXRD[a] | FXRD[b2]) & RSM[pk]) == 0 ? LBtot - LBT[pa0] - LBT[pb0] : 0);
        gpsTry++;
        int kr = -1;
        if (lbx > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(lbx)) { ynRej2++; return rd; } }
        return gps7t(rd, a, b2, pk, kr, na, nb);
    }
    __attribute__((noinline)) const u64* gps7t(const u64* rd, int a, int b2, int pk, int kr, int na, int nb) {
        const u64 SHl = SH;
        const u64* SM = SMK[pk];
        const u64* A = bmk[a]; const u64* B = bmk[b2];
#define XY(i) const u64 t##i = (A[i] ^ B[i]) & SM[i], X##i = A[i] ^ t##i, Y##i = B[i] ^ t##i
        XY(0); XY(1); XY(2); XY(3); XY(4); XY(5); XY(6);
#undef XY
        const u64 XP = (X3 ^ X4) | PMK[a], XQ = (X5 ^ X6) | QMK[a], YP = (Y3 ^ Y4) | PMK[b2], YQ = (Y5 ^ Y6) | QMK[b2];
        const u64 ma = PR[a][6], mb = PR[b2][6], X5r = X6 ^ (X2 ^ ((X1 ^ X2) & ma)), Y5r = Y6 ^ (Y2 ^ ((Y1 ^ Y2) & mb));
        const int pa0 = penI[a], pb0 = penI[b2];
        const int dB = na + nb - (gcI[a] - pa0) - (gcI[b2] - pb0);
        const bool touched = ((FXR[a] | FXR[b2]) & RSM[pk]) != 0;
        const int lb = touched ? dB - PenTot : dB - pa0 - pb0;
        int pan = 0, pbn = 0, nPT = 0, d; u64 nM[4]; unsigned gan = 0, gbn = 0;
        if (touched) {
            const u64 X[8] = {X0, X1, X2, X3, X4, X5, X6, 0}, Y[8] = {Y0, Y1, Y2, Y3, Y4, Y5, Y6, 0};
            nPT = fxSlow9(a, X, b2, Y, nM, dB - PenTot, kr >= 0 ? kr : (int)(NXH6(rd, 0) & 4095), ((FXRD[a] | FXRD[b2]) & RSM[pk]) == 0);
            if (nPT < 0) return kr >= 0 ? rd : rd + 1;
            d = dB + nPT - PenTot;
        } else {
            const u64 D0 = fxM[0], DX = fxM[0] ^ fxM[1], E0 = fxM[2], EX = fxM[2] ^ fxM[3];
            gan = grpS(X0, X1, X2, XP, XQ, X0 ^ X3, X0 ^ X5, X1 ^ X4, X5r, ma, SHl, D0, DX, E0, EX, WF2); pan = bs3(gan);
            const int lb2 = lb + pan + bs3(pG[b2] & KEEPP[mb & 1][pk]);
            if (lb2 > 0) { const int k2 = kr >= 0 ? kr : (int)(NXH6(rd, 0) & 4095); if (k2 >= KTC6(lb2)) return kr >= 0 ? rd : rd + 1; }
            gbn = grpS(Y0, Y1, Y2, YP, YQ, Y0 ^ Y3, Y0 ^ Y5, Y1 ^ Y4, Y5r, mb, SHl, D0, DX, E0, EX, WF2); pbn = bs3(gbn);
            d = dB + pan - pa0 + pbn - pb0;
        }
        if (kr < 0) { if (d > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(d)) return rd; } }
        else if (kr >= KTC6(d)) return rd;
        if (touched) { takeAll(nM, nPT); gcI[a] = na + ngP[a]; gcI[b2] = nb + ngP[b2]; }
        else {
            gcI[a] = na + pan; gcI[b2] = nb + pbn; LBtot += LBT[pan] - LBT[pa0] + LBT[pbn] - LBT[pb0];
            penI[a] = pan; penI[b2] = pbn; setPG(a, gan); setPG(b2, gbn); PenTot += pan - pa0 + pbn - pb0;
        }
        const int* ps = PSET6[pk];
        for (int i = 0; i < 4 && ps[i] >= 0; i++) { swap(bmk[a][ps[i]], bmk[b2][ps[i]]); swap(grp[a][ps[i]], grp[b2][ps[i]]); posBR[grp[a][ps[i]]] = a << 3 | ps[i]; posBR[grp[b2][ps[i]]] = b2 << 3 | ps[i]; }
        mkPRS(bmk[a], PR[a], ma); mkPRS(bmk[b2], PR[b2], mb);
        setHM(a, holeMkG(a)); setHM(b2, holeMkG(b2));
        gpsAcc++;
        return rd;
    }
    // 形の手: 形を変えても A 組 (穴 hA、色 x0, x3, x5) は変わらない
    __attribute__((noinline)) const u64* shp7(const u64* rd) {
        const int a = (int)(NXH6(rd, 2) >> 27);
        rd += 3;
        if (a < SHFX) return rd;
        const u64 SHl = SH; const int W2 = WSH2;
        u64* p = PR[a];
        const u64 m2 = ~p[6], r5 = r5Of(bmk[a], m2), P = p[0] | PMK[a], Q = p[1] | QMK[a];
        const int na = gcS(P, Q, p[2], p[3], p[4], r5, m2, SHl, W2);
        const int pa0 = penI[a], sbd = ((int)m2 & (2 * SHB1I)) - SHB1I;
        const int dB = na - (gcI[a] - pa0) + sbd, lb = dB - pa0, lbx = lb + (int)(pG[a] & 255u);
        shTry++;
        int kr = -1;
        if (lbx > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(lbx)) { ynRej2++; return rd; } }
        const unsigned gan = grpS(bmk[a][0], bmk[a][1], bmk[a][2], P, Q, p[2], p[3], p[4], r5, m2, SHl, fxM[0], fxM[0] ^ fxM[1], fxM[2], fxM[2] ^ fxM[3], WF2);
        const int pan = bs3(gan);
        const int d = dB + pan - pa0;
        if (kr < 0) { if (d > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(d)) return rd; } }
        else if (kr >= KTC6(d)) return rd;
        gcI[a] = na + pan; PenTot += pan - pa0; LBtot += LBT[pan] - LBT[pa0]; penI[a] = pan;
        p[5] = r5; p[6] = m2; shp[a] ^= 1; shAcc++;
        setPG(a, gan);
        setHM(a, holeMk(P, Q, p[2], p[3], p[4], r5, SHl));
        return rd;
    }
    // 普通の手・近い手の続き。ループで下限 (変わらない組の罰・LBT 込み) で捨てなかった手
    template <int CHK> __attribute__((noinline)) const u64* exact7(const u64* rd, int code, int na, int nb) {
        const int a = code & 31, r = (code >> 5) & 7, b2 = (code >> 8) & 31, q = (code >> 13) & 7;
        const bool nn = (code >> 16) & 1;
        const u64 SHl = SH;
        const bool same = a == b2;
        const u64 va = bmk[a][r], vb = bmk[b2][q], dl = va ^ vb;
        const u64 *PA = PR[a], *PB = PR[b2];
        const int pq = PATM[q] ^ (D5[q] & (int)PB[6]), pa = PATM[r] ^ (D5[r] & (int)PA[6]) ^ (same ? pq : 0), pb = same ? 0 : pq;
        const u64 *MA = MK[pa], *MB = MK[pb];
        const u64 A0 = (PA[0] ^ (dl & MA[0])) | PMK[a], A1 = (PA[1] ^ (dl & MA[1])) | QMK[a], A2 = PA[2] ^ (dl & MA[2]), A3 = PA[3] ^ (dl & MA[3]), A4 = PA[4] ^ (dl & MA[4]), A5 = PA[5] ^ (dl & MA[5]);
        const u64 B0 = (PB[0] ^ (dl & MB[0])) | PMK[b2], B1 = (PB[1] ^ (dl & MB[1])) | QMK[b2], B2 = PB[2] ^ (dl & MB[2]), B3 = PB[3] ^ (dl & MB[3]), B4 = PB[4] ^ (dl & MB[4]), B5 = PB[5] ^ (dl & MB[5]);
        const int pa0 = penI[a], pb0 = same ? 0 : penI[b2];
        const int dB = na - (gcI[a] - pa0) + (same ? 0 : nb - (gcI[b2] - pb0));
        const bool touched = ((FXR[a] >> r) | (FXR[b2] >> q)) & 1;
        const int lb = touched ? dB - PenTot : dB - pa0 - pb0;
        int kr = -1;
        if (CHK) {  // ループでは下限 lb だけを確かめた: ここで変わらない組の罰・LBT を足した下限で確かめる
            int lbx = lb;
            if (!touched) { const int sa = (int)PA[6] & 1; lbx += bs3(pG[a] & KEEPM[sa][r] & (same ? KEEPM[sa][q] : ~0u)) + (same ? 0 : bs3(pG[b2] & KEEPM[(int)PB[6] & 1][q])); }
            else if (!(((FXRD[a] >> r) | (FXRD[b2] >> q)) & 1)) lbx += LBtot - LBT[pa0] - LBT[pb0];
            if (lbx > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(lbx)) { ynRej++; return rd; } }
        } else if (lb > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; }  // ループで kr < KT[下限] を確かめ済み (捨てない)
        fxExN++;
        int pan = 0, pbn = 0, nPT = 0, d; u64 nM[4]; unsigned gan = 0, gbn = 0;
        if (touched) {
            u64 Xa[8], Xb[8];
            for (int i = 0; i < 7; i++) Xa[i] = bmk[a][i];
            const int k2 = kr >= 0 ? kr : (int)(NXH6(rd, 0) & 4095);
            const bool eOnly = !(((FXRD[a] >> r) | (FXRD[b2] >> q)) & 1);
            if (same) { Xa[r] = vb; Xa[q] = va; nPT = fxSlow9(a, Xa, -1, Xa, nM, dB - PenTot, k2, eOnly); }
            else { for (int i = 0; i < 7; i++) Xb[i] = bmk[b2][i]; Xa[r] = vb; Xb[q] = va; nPT = fxSlow9(a, Xa, b2, Xb, nM, dB - PenTot, k2, eOnly); }
            if (nPT < 0) return kr >= 0 ? rd : rd + 1;
            d = dB + nPT - PenTot;
        } else {
            const u64 D0 = fxM[0], DX = fxM[0] ^ fxM[1], E0 = fxM[2], EX = fxM[2] ^ fxM[3];
            const int ca = (1 << r) | (same ? 1 << q : 0), cb = 1 << q;
            const u64* xa = bmk[a];
            gan = grpS(xa[0] ^ (dl & (0 - (u64)(ca & 1))), xa[1] ^ (dl & (0 - (u64)((ca >> 1) & 1))), xa[2] ^ (dl & (0 - (u64)((ca >> 2) & 1))), A0, A1, A2, A3, A4, A5, PA[6], SHl, D0, DX, E0, EX, WF2);
            pan = bs3(gan);
            if (same) d = dB + pan - pa0;
            else {
                const int lb2 = lb + pan + bs3(pG[b2] & KEEPM[PB[6] & 1][q]);  // b2 の変わらない組の罰
                if (lb2 > 0) { const int k2 = kr >= 0 ? kr : (int)(NXH6(rd, 0) & 4095); if (k2 >= KTC6(lb2)) return kr >= 0 ? rd : rd + 1; }
                const u64* xb = bmk[b2];
                gbn = grpS(xb[0] ^ (dl & (0 - (u64)(cb & 1))), xb[1] ^ (dl & (0 - (u64)((cb >> 1) & 1))), xb[2] ^ (dl & (0 - (u64)((cb >> 2) & 1))), B0, B1, B2, B3, B4, B5, PB[6], SHl, D0, DX, E0, EX, WF2);
                pbn = bs3(gbn);
                d = dB + pan - pa0 + pbn - pb0;
            }
        }
        if (kr < 0) { if (d > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(d)) return rd; } }
        else if (kr >= KTC6(d)) return rd;
        if (touched) { takeAll(nM, nPT); gcI[b2] = nb + ngP[b2]; gcI[a] = na + ngP[a]; }
        else {
            if (!same) { gcI[b2] = nb + pbn; LBtot += LBT[pbn] - LBT[pb0]; penI[b2] = pbn; setPG(b2, gbn); }
            gcI[a] = na + pan; LBtot += LBT[pan] - LBT[pa0]; penI[a] = pan; setPG(a, gan); PenTot += pan - pa0 + (same ? 0 : pbn - pb0);
        }
        bmk[a][r] = vb; bmk[b2][q] = va;
        for (int j = 0; j < 6; j++) PR[b2][j] ^= dl & MB[j];
        for (int j = 0; j < 6; j++) PR[a][j] ^= dl & MA[j];
        const int ya = grp[b2][q], yb = grp[a][r];
        grp[a][r] = ya; grp[b2][q] = yb;
        posBR[ya] = a << 3 | r; posBR[yb] = b2 << 3 | q;
        setHM(a, holeMk(A0, A1, A2, A3, A4, A5, SHl));
        if (!same) setHM(b2, holeMk(B0, B1, B2, B3, B4, B5, SHl));
        if (nn) nnAcc++;
        return rd;
    }
    // 08yg: 組分けの本体 (inner4S と同じ処理・同じ乱数・同じ判定・同じ状態の変化)。n 反復 (n <= 64)、その間 Tt・WSH2 は一定。""")
# ---- innerG に YNT ----
rep("""    template <int K, int CST> __attribute__((noinline)) void innerG(int n) {""",
    """    // 08yn: YNT = 1 で gps7 / shp7 / exact7 / shMove7 と、下限 (変わらない組の罰・LBT 込み) で捨てる判定
    template <int K, int CST, int YNT> __attribute__((noinline)) void innerG(int n) {""")
rep("""            if ((int)(NXH6(rd, 0) & 1023) < SHSWl) { rp = (unsigned)(rd - rb) + 1; shMove6(Tt); rd = rb + rp; SHl = SH; continue; }
            if ((int)(NXH6(rd, 1) & 31) < GPSl) { rd = gps6(rd); continue; }
            if ((int)((NXH6(rd, 1) >> 5) & 31) < SHPl) { rd = shp6(rd); continue; }""",
    """            if ((int)(NXH6(rd, 0) & 1023) < SHSWl) { rp = (unsigned)(rd - rb) + 1; if (YNT) shMove7(Tt); else shMove6(Tt); rd = rb + rp; SHl = SH; continue; }
            if ((int)(NXH6(rd, 1) & 31) < GPSl) { rd = YNT ? gps7(rd) : gps6(rd); continue; }
            if ((int)((NXH6(rd, 1) >> 5) & 31) < SHPl) { rd = YNT ? shp7(rd) : shp6(rd); continue; }""")
rep("""            if (lb > 0) { const int kr = (int)(NXH6(rd, 0) & 4095); if (kr >= KTC6(lb)) { rd++; fxLbRej++; continue; } }
            rd = exact6(rd, a | r << 5 | b2 << 8 | q << 13 | nn << 16, na, nb);""",
    """            if (YNT == 3) {  // 08yn: 足した下限で 1 回だけ確かめる
                int lbx = lb;
                if (!touched) {
                    const int sa = (int)PA[6] & 1;
                    lbx += bs3(pG[a] & KEEPM[sa][r] & (same ? KEEPM[sa][q] : ~0u)) + (same ? 0 : bs3(pG[b2] & KEEPM[(int)PB[6] & 1][q]));
                } else if (!(((FXRD[a] >> r) | (FXRD[b2] >> q)) & 1)) lbx += LBtot - LBT[pa0] - LBT[pb0];
                if (lbx > 0) { const int kr = (int)(NXH6(rd, 0) & 4095); if (kr >= KTC6(lbx)) { rd++; fxLbRej++; continue; } }
                rd = exact7<0>(rd, a | r << 5 | b2 << 8 | q << 13 | nn << 16, na, nb);
                continue;
            }
            if (lb > 0) { const int kr = (int)(NXH6(rd, 0) & 4095); if (kr >= KTC6(lb)) { rd++; fxLbRej++; continue; } }
            if (YNT == 1) {
                // 08yn: 下限に、直し役の色が変わらない手では a, b2 の変わらない組の罰を、E だけが変わる手では LBT を足す
                int lbx = lb;
                if (!touched) {
                    const int sa = (int)PA[6] & 1;
                    lbx += bs3(pG[a] & KEEPM[sa][r] & (same ? KEEPM[sa][q] : ~0u)) + (same ? 0 : bs3(pG[b2] & KEEPM[(int)PB[6] & 1][q]));
                } else if (!(((FXRD[a] >> r) | (FXRD[b2] >> q)) & 1)) lbx += LBtot - LBT[pa0] - LBT[pb0];
                if (lbx > 0 && lbx > lb) { const int kr = (int)(NXH6(rd, 0) & 4095); if (kr >= KTC6(lbx)) { rd++; ynRej++; continue; } }
                rd = exact7<0>(rd, a | r << 5 | b2 << 8 | q << 13 | nn << 16, na, nb);
                continue;
            }
            if (YNT == 2) { rd = exact7<1>(rd, a | r << 5 | b2 << 8 | q << 13 | nn << 16, na, nb); continue; }  // 下限の足しは exact7 の頭で
            rd = exact6(rd, a | r << 5 | b2 << 8 | q << 13 | nn << 16, na, nb);""")
# ---- run4: 準備と呼び分け ----
rep("""        ES = WF2 >= 0 && sW1D >= 0 && sW1E >= 0;
""", """        ES = WF2 >= 0 && sW1D >= 0 && sW1E >= 0;
        // 08yn: 組ごとの罰の準備。GOK (組ごとの罰が 1 バイトに収まり、罰が 0 以上) でなければ 08ym の道
        HM[0] = 0; for (int g = 0; g < G; g++) setHM(g, holeMkG(g));
        YN = envd("AHC_YN", 1) != 0;
        YNV = (int)envd("AHC_YNV", 3);  // 08yn: 足した下限をどこで確かめるか (1: ループで lb の後にもう 1 回、2: exact7 の頭、3: ループで lb の代わりに 1 回)
        GOK = YN && ES && max(WF2, max(sW1D, sW1E)) <= 36 && SHAPED;
        {
            const bool EOK = sW1E == 0 && WF2 > 0 && WF2 >= sW1D && sW1D >= 0;
            for (int v = 0; v < 256; v++) LBT[v] = EOK ? sW1D * ((v + WF2 - 1) / WF2) : 0;
            for (int g = 0; g < G; g++) FXRD[g] = g == fxg0 ? (1 << 3 | 1 << 4) : 0;
            // 役 r で変わる組 (A = 1, B = 2, C = 4)。形 S0: t0 → A、t1 → B、t2 → C、t3・t4 → A, B、t5・t6 → A, C、t7 → なし。
            //   S1 (B が D と E の両方の下): t1 → B、t2 → なし、t3〜t6 → A, B
            static const unsigned AFF[2][8] = {{1, 2, 4, 3, 3, 5, 5, 0}, {1, 2, 0, 3, 3, 3, 3, 0}};
            auto keep = [](unsigned af) { unsigned k = 0; for (int c = 0; c < 3; c++) if (!(af >> c & 1)) k |= 255u << (8 * c); return k; };
            for (int sh = 0; sh < 2; sh++) {
                for (int r = 0; r < 8; r++) KEEPM[sh][r] = keep(AFF[sh][r]);
                for (int k = 0; k < 10; k++) { unsigned af = 0; for (int i = 0; i < 4 && PSET[k][i] >= 0; i++) af |= AFF[sh][PSET[k][i]]; KEEPP[sh][k] = keep(af); }
            }
            LBtot = 0;
            for (int g = 0; g < G; g++) {
                setPG(g, grpOfX(bmk[g], g, SH, fxM)); LBtot += GOK ? LBT[penI[g]] : 0;
                if (GOK && bs3(pG[g]) != penI[g]) { cerr << "08yn: grp sum mismatch g=" << g << " -> YN off" << endl; GOK = false; }
            }
        }
""")
rep("""                    if (CSTOK) { if (lead < 700) innerG<4, 1>(n); else if (lead < 3000) innerG<3, 1>(n); else innerG<1, 1>(n); }
                    else { if (lead < 700) innerG<4, 0>(n); else if (lead < 3000) innerG<3, 0>(n); else innerG<1, 0>(n); }""",
    """                    if (GOK && YNV == 1) {
                        if (CSTOK) { if (lead < 700) innerG<4, 1, 1>(n); else if (lead < 3000) innerG<3, 1, 1>(n); else innerG<1, 1, 1>(n); }
                        else { if (lead < 700) innerG<4, 0, 1>(n); else if (lead < 3000) innerG<3, 0, 1>(n); else innerG<1, 0, 1>(n); }
                    } else if (GOK && YNV == 2) {
                        if (CSTOK) { if (lead < 700) innerG<4, 1, 2>(n); else if (lead < 3000) innerG<3, 1, 2>(n); else innerG<1, 1, 2>(n); }
                        else { if (lead < 700) innerG<4, 0, 2>(n); else if (lead < 3000) innerG<3, 0, 2>(n); else innerG<1, 0, 2>(n); }
                    } else if (GOK) {
                        if (CSTOK) { if (lead < 700) innerG<4, 1, 3>(n); else if (lead < 3000) innerG<3, 1, 3>(n); else innerG<1, 1, 3>(n); }
                        else { if (lead < 700) innerG<4, 0, 3>(n); else if (lead < 3000) innerG<3, 0, 3>(n); else innerG<1, 0, 3>(n); }
                    } else {
                        if (CSTOK) { if (lead < 700) innerG<4, 1, 0>(n); else if (lead < 3000) innerG<3, 1, 0>(n); else innerG<1, 1, 0>(n); }
                        else { if (lead < 700) innerG<4, 0, 0>(n); else if (lead < 3000) innerG<3, 0, 0>(n); else innerG<1, 0, 0>(n); }
                    }""")
# 検査
rep("""                        bad |= pg != penI[g] || baseG(g, SH, WSH2) + pg != gcI[g] || (((holeM >> g) & 1) != (uint32_t)hasHoleG(g));""",
    """                        bad |= pg != penI[g] || baseG(g, SH, WSH2) + pg != gcI[g] || (((holeM >> g) & 1) != (uint32_t)hasHoleG(g));
                        if (GOK && (HM[g] != holeMkG(g) || pG[g] != grpOfX(bmk[g], g, SH, fxM))) { static int nh = 0; if (nh++ < 5) cerr << "GF4 08yn HM/pG bad g=" << g << " it=" << i0 << endl; }""")
rep("""                    if (pt != PenTot) { static int nb = 0; if (nb++ < 5) cerr << "GF4 PenTot bad" << endl; }""",
    """                    if (pt != PenTot) { static int nb = 0; if (nb++ < 5) cerr << "GF4 PenTot bad" << endl; }
                    if (GOK) { int lt = 0; for (int g = 0; g < G; g++) lt += LBT[penI[g]]; if (lt != LBtot) { static int nb = 0; if (nb++ < 5) cerr << "GF4 08yn LBtot bad" << endl; } }""")
rep("""                if (getenv("AHC_GTIME")) cerr << "FX4 slow=" << GF.fxSlowN << " lbRej=" << GF.fxLbRej << " exact=" << GF.fxExN << " it=" << GF.itG << endl;""",
    """                if (getenv("AHC_GTIME")) cerr << "FX4 slow=" << GF.fxSlowN << " lbRej=" << GF.fxLbRej << " exact=" << GF.fxExN << " it=" << GF.itG << " ynRej=" << GF.ynRej << " ynRej2=" << GF.ynRej2 << " GOK=" << GF.GOK << endl;""")
open(A + '08yn_plan.cc', 'w').write(s)
print('ok')

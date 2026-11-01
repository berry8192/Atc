// 第54回: 組分け（8 目標 6 枚のブロック 32 個）の目的の下界（ラグランジュ緩和）
// 使い方: rw_r54_lb <入力> <組分けの書き出し (rw_r54 の AHC_GDUMP)> [反復=1500]
// 目的 = 浅い窓以外の穴の数（gcostI と同じ: 穴 1 つ = 1）。浅い窓には穴を許さない（決まり）。
// ブロックの役は道 t1-t4-t3-t0-t5-t6-t2（+ 単独 t7）。
//   L = d34&d03, R = d56&d05, f = |L∪R| + |(L∪R)&d34| + |(L∪R)&d56| + 2|d34&d14| + 2|d56&d26|
//   f ≥ 1.5|L| + 1.5|R| + 2|d34&d14| + 2|d56&d26| = 左(t0;t3,t4,t1) + 右(t0;t5,t6,t2)（分けられる形）
// LB(λ) = Σλ + 32·( min_t0 [2·mL(t0) − λ0] − max λ )、mL(t0) = min_{t3,t4,t1} [左 − λ3 − λ4 − λ1]
// 左右に同じ 3 目標を使うこと・ブロックをまたいで同じ目標を使うことを許した緩和なので、どの λ でも正しい下界。
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "usage\n"); return 1; }
    int ITER = argc > 3 ? atoi(argv[3]) : 1500;
    ifstream fin(argv[1]);
    int n, k, P, R; fin >> n >> k >> P >> R;
    vector<u64> t(P);
    for (int a = 0; a < P; a++) { string s; fin >> s; u64 m = 0; for (int j = 0; j < 64; j++) if (s[j] == '1') m |= 1ULL << j; t[a] = m; }
    ifstream fd(argv[2]);
    unsigned long long SHu; fd >> SHu; u64 SH = SHu, nSH = ~SH;
    const int G = P / 8;
    vector<array<int, 8>> grp(G);
    for (int g = 0; g < G; g++) for (int r = 0; r < 8; r++) fd >> grp[g][r];
    auto pc = [](u64 x) { return __builtin_popcountll(x); };
    // 実物の費用と、分けた形の費用、内訳
    double UB = 0, SEP = 0; double sL = 0, sR = 0, sB = 0, sC = 0, sLR = 0, h34 = 0, h56 = 0; int shbad = 0;
    for (auto& x : grp) {
        u64 a[8]; for (int r = 0; r < 8; r++) a[r] = t[x[r]];
        u64 d34 = a[3] ^ a[4], d56 = a[5] ^ a[6];
        u64 L = d34 & (a[0] ^ a[3]), Rm = d56 & (a[0] ^ a[5]);
        u64 B = d34 & (a[1] ^ a[4]), C = d56 & (a[2] ^ a[6]);
        u64 LR = L | Rm;
        if ((LR | B | C) & SH) shbad++;
        UB += pc(LR & nSH) + pc(LR & d34 & nSH) + pc(LR & d56 & nSH) + 2 * pc(B & nSH) + 2 * pc(C & nSH);
        SEP += 1.5 * pc(L & nSH) + 1.5 * pc(Rm & nSH) + 2 * pc(B & nSH) + 2 * pc(C & nSH);
        sL += pc(L & nSH); sR += pc(Rm & nSH); sB += pc(B & nSH); sC += pc(C & nSH); sLR += pc(LR & nSH);
        h34 += pc(d34 & nSH); h56 += pc(d56 & nSH);
    }
    printf("UB(holes, nonSH)=%.0f perBlock=%.3f groupObj=%.4f  SEPofUB=%.1f  shbad=%d GS=%d\n", UB, UB / G, UB / G / 2, SEP, shbad, pc(SH));
    printf("breakdown/block: |L|=%.2f |R|=%.2f |LuR|=%.2f |B|=%.2f |C|=%.2f h34=%.2f h56=%.2f\n", sL / G, sR / G, sLR / G, sB / G, sC / G, h34 / G, h56 / G);
    // 費用の表: c1[(a,b)][x] = 2|d_ab & d_bx| (x=t1 は b=t4 に付く), c0[(a,b)][y] = 1.5|d_ab & d_ay| → 2 倍して整数で
    // 左: t3=a, t4=b, t1=x, t0=y。費用 ×2 の整数: 4|S&(b^x)| + 3|S&(a^y)|, S = a^b
    const int NP = P * P;
    vector<uint8_t> c1((size_t)NP * P), c0((size_t)NP * P);
    const uint8_t INF8 = 255;
    for (int a = 0; a < P; a++) for (int b = 0; b < P; b++) {
        size_t base = ((size_t)a * P + b) * P;
        u64 S = t[a] ^ t[b];
        for (int x = 0; x < P; x++) {
            u64 m1 = S & (t[b] ^ t[x]);
            c1[base + x] = (a == b || x == a || x == b || (m1 & SH)) ? INF8 : (uint8_t)min(254, 4 * pc(m1 & nSH));
            u64 m0 = S & (t[a] ^ t[x]);
            c0[base + x] = (a == b || x == a || x == b || (m0 & SH)) ? INF8 : (uint8_t)min(254, 3 * pc(m0 & nSH));
        }
    }
    vector<double> lam(P, 0.0);
    // 初期 λ: 実物の費用をブロックの 8 目標に等分
    {
        for (auto& x : grp) {
            u64 a[8]; for (int r = 0; r < 8; r++) a[r] = t[x[r]];
            u64 d34 = a[3] ^ a[4], d56 = a[5] ^ a[6];
            u64 L = d34 & (a[0] ^ a[3]), Rm = d56 & (a[0] ^ a[5]);
            u64 B = d34 & (a[1] ^ a[4]), C = d56 & (a[2] ^ a[6]);
            double s = 1.5 * pc(L & nSH) + 1.5 * pc(Rm & nSH) + 2 * pc(B & nSH) + 2 * pc(C & nSH);
            for (int r = 0; r < 7; r++) lam[x[r]] = s / 7;
            lam[x[7]] = 0;
        }
    }
    double bestLB = -1e18; vector<double> bestLam = lam;
    vector<double> M1v((size_t)NP), M1v2((size_t)NP); vector<int> M1a((size_t)NP);
    double theta = 1.0; int noImp = 0;
    for (int it = 0; it < ITER; it++) {
        // M1(a,b): top-2 over x of c1/2 − λx
        for (int ab = 0; ab < NP; ab++) {
            const uint8_t* row = &c1[(size_t)ab * P];
            double b1 = 1e18, b2 = 1e18; int a1 = -1;
            for (int x = 0; x < P; x++) {
                if (row[x] == INF8) continue;
                double v = row[x] * 0.5 - lam[x];
                if (v < b1) { b2 = b1; b1 = v; a1 = x; } else if (v < b2) b2 = v;
            }
            M1v[ab] = b1; M1v2[ab] = b2; M1a[ab] = a1;
        }
        // mL(y) = min_{a,b} c0[(a,b)][y]/2 − λa − λb + M1 (x ≠ y)
        double bestPath = 1e18; int by = -1, ba = -1, bb = -1, bx = -1;
        for (int y = 0; y < P; y++) {
            double best = 1e18; int ka = -1, kb = -1, kx = -1;
            for (int a = 0; a < P; a++) {
                if (a == y) continue;
                double la = lam[a];
                for (int b = 0; b < P; b++) {
                    size_t ab = (size_t)a * P + b;
                    uint8_t c = c0[ab * P + y];
                    if (c == INF8 || b == y) continue;
                    double m = M1a[ab] == y ? M1v2[ab] : M1v[ab];
                    double v = c * 0.5 - la - lam[b] + m;
                    if (v < best) { best = v; ka = a; kb = b; }
                }
            }
            if (ka < 0) continue;
            size_t ab = (size_t)ka * P + kb;
            if (M1a[ab] == y) { // 2 番目の x を探し直す
                const uint8_t* row = &c1[ab * P]; double b1 = 1e18;
                for (int x = 0; x < P; x++) if (row[x] != INF8 && x != y) { double v = row[x] * 0.5 - lam[x]; if (v < b1) { b1 = v; kx = x; } }
            } else kx = M1a[ab];
            double v = 2 * best - lam[y];
            if (v < bestPath) { bestPath = v; by = y; ba = ka; bb = kb; bx = kx; }
        }
        int smax = 0; for (int x = 1; x < P; x++) if (lam[x] > lam[smax]) smax = x;
        double sl = 0; for (int x = 0; x < P; x++) sl += lam[x];
        double LB = sl + G * (bestPath - lam[smax]);
        if (LB > bestLB + 1e-9) { bestLB = LB; bestLam = lam; noImp = 0; } else if (++noImp >= 30) { theta *= 0.7; noImp = 0; }
        // 劣勾配: 1 − G·(道での回数) − G·[単独]
        vector<double> gr(P, 1.0);
        gr[by] -= G; gr[ba] -= 2 * G; gr[bb] -= 2 * G; gr[bx] -= 2 * G; gr[smax] -= G;
        double nn = 0; for (double v : gr) nn += v * v;
        double step = theta * (UB - LB) / nn;
        for (int x = 0; x < P; x++) lam[x] += step * gr[x];
        if (it % 100 == 0 || it == ITER - 1)
            printf("it=%d LB=%.2f best=%.2f perBlock=%.3f (UB %.3f) theta=%.4f path=%.2f lamMax=%.2f\n", it, LB, bestLB, bestLB / G, UB / G, theta, bestPath, lam[smax]);
        fflush(stdout);
        if (theta < 1e-4) break;
    }
    printf("FINAL UB=%.1f LB=%.1f perBlock UB=%.3f LB=%.3f ratio=%.3f\n", UB, bestLB, UB / G, bestLB / G, bestLB / UB);
}

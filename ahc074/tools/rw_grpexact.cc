// rw_grpexact.cc — ランダム枝探索 第28回（N2g × 小さく厳密に解く）
// 08_skew の組分け（256 目標を 8 目標 × 32 ブロックへ、役 A,B,C,DA,DB,EA,EC,F 付きで割り当てる焼きなまし）が、
// 小さな近傍の厳密な最適からどれだけ離れているかを測る。
//   (a) 1 ブロック: 8 目標の役の割り当て 8! 通りを総当たり
//   (b) 2 ブロック: 16 目標の分け方（12870 通りの 8 目標の組）× 役 8! 通りを総当たり（同じ 2 ブロックの中の最適な組み直し）
// 費用は 08 の組分けの閉じた形 gcost と同じ（全紙が使えるときのセルの費用、浅い窓は罰 WSH=50）。
// 入力: 問題の入力ファイルと、08（AHC_DCACHE）の設計キャッシュ（rank と目標ごとの役・ブロック）
// 使い方: rw_grpexact input.txt dcache_dir [npairs=8] [seed=1]
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
const int N = 64;
vector<u64> tgt;
u64 SH;
const double WSH = 50;

static inline double gcost8(const int* x) {
    u64 a0 = tgt[x[0]], a1 = tgt[x[1]], a2 = tgt[x[2]], a3 = tgt[x[3]], a4 = tgt[x[4]], a5 = tgt[x[5]], a6 = tgt[x[6]];
    u64 D1 = ~(a3 ^ a4), E1 = ~(a5 ^ a6);
    u64 nA = ~((D1 | ~(a0 ^ a3)) & (E1 | ~(a0 ^ a5)));
    u64 nB = ~(D1 | ~(a1 ^ a4));
    u64 nC = ~(E1 | ~(a2 ^ a6));
    u64 nSH = ~SH;
    double c = 0.5 * (__builtin_popcountll(nA & nSH) + __builtin_popcountll(nA & ~D1 & nSH) + __builtin_popcountll(nA & ~E1 & nSH))
             + __builtin_popcountll(nB & nSH) + __builtin_popcountll(nC & nSH);
    return c + WSH * __builtin_popcountll((nA | nB | nC) & SH);
}

// 8 目標の最適な役の割り当て（8! 通り）
double bestRoles(const int* s, int* outPerm = nullptr) {
    int p[8]; for (int i = 0; i < 8; i++) p[i] = s[i];
    sort(p, p + 8);
    double best = 1e18;
    do {
        double c = gcost8(p);
        if (c < best) { best = c; if (outPerm) memcpy(outPerm, p, sizeof(p)); }
    } while (next_permutation(p, p + 8));
    return best;
}

int main(int argc, char** argv) {
    ifstream in(argv[1]);
    string dcdir = argv[2];
    int npairs = argc > 3 ? atoi(argv[3]) : 8;
    unsigned seed = argc > 4 ? atoi(argv[4]) : 1;
    int n_, k_, P, R; in >> n_ >> k_ >> P >> R;
    tgt.resize(P);
    for (int i = 0; i < P; i++) { string s; in >> s; u64 m = 0; for (int j = 0; j < N; j++) if (s[j] == '1') m |= 1ULL << j; tgt[i] = m; }
    u64 h = 1469598103934665603ULL;
    for (u64 t : tgt) { h ^= t; h *= 1099511628211ULL; h ^= h >> 29; }
    h ^= (u64)8 * 0x9E3779B97F4A7C15ULL;
    char buf[64]; snprintf(buf, sizeof(buf), "/%016llx.txt", (unsigned long long)h);
    ifstream dc(dcdir + buf);
    if (!dc) { fprintf(stderr, "no dcache %s\n", buf); return 1; }
    int GS, np; dc >> GS >> np;
    vector<int> rankOfWin(N);
    for (int w = 0; w < N; w++) dc >> rankOfWin[w];
    for (int i = 0; i < np; i++) { u64 a, b; int sg, win, wp; dc >> a >> b >> sg >> win >> wp; }
    int G = P / 8;
    vector<array<int, 8>> grp(G);
    for (int a = 0; a < P; a++) { int role, g, c; dc >> role >> g >> c; for (int i = 0; i < c; i++) { int x; dc >> x; } grp[g][role] = a; }
    SH = 0; for (int w = 0; w < N; w++) if (rankOfWin[w] < GS) SH |= 1ULL << w;
    double tot = 0; vector<double> gc(G);
    for (int g = 0; g < G; g++) { gc[g] = gcost8(grp[g].data()); tot += gc[g]; }
    // (a) 1 ブロックの役の総当たり
    double totA = 0; int impA = 0;
    vector<double> bestA(G);
    for (int g = 0; g < G; g++) { bestA[g] = bestRoles(grp[g].data()); totA += bestA[g]; if (bestA[g] < gc[g] - 1e-9) impA++; }
    printf("GS=%d groupObj/blk=%.3f  (a) best roles per block: %.3f  improved blocks=%d/%d\n", GS, tot / G, totA / G, impA, G);
    // ブロックの費用の分布
    vector<double> s = gc; sort(s.begin(), s.end());
    printf("  block cost: min %.1f q1 %.1f med %.1f q3 %.1f max %.1f\n", s[0], s[G / 4], s[G / 2], s[3 * G / 4], s[G - 1]);
    // (b) 2 ブロックの組み直しの総当たり
    mt19937 rg(seed);
    double sumGain = 0; int nimp = 0;
    for (int it = 0; it < npairs; it++) {
        int g1 = rg() % G, g2; do { g2 = rg() % G; } while (g2 == g1);
        int u[16]; for (int i = 0; i < 8; i++) { u[i] = grp[g1][i]; u[8 + i] = grp[g2][i]; }
        double cur = gc[g1] + gc[g2];
        // 8 目標の組ごとの最適を覚える（mask は 16 bit 中 8 bit）
        unordered_map<int, double> memo;
        auto best8 = [&](int mask) {
            auto itm = memo.find(mask);
            if (itm != memo.end()) return itm->second;
            int s8[8], k = 0; for (int i = 0; i < 16; i++) if (mask >> i & 1) s8[k++] = u[i];
            double v = bestRoles(s8);
            memo[mask] = v;
            return v;
        };
        double best = 1e18;
        for (int mask = 0; mask < (1 << 16); mask++) {
            if (__builtin_popcount(mask) != 8 || !(mask & 1)) continue;
            double v = best8(mask) + best8(0xFFFF ^ mask);
            if (v < best) best = v;
        }
        double gain = cur - best;
        sumGain += gain; if (gain > 1e-9) nimp++;
        printf("  pair %d,%d: cur %.1f -> best %.1f (gain %.1f)\n", g1, g2, cur, best, gain);
        fflush(stdout);
    }
    printf("(b) pairs=%d improved=%d avg gain per pair %.3f  => if all %d disjoint pairs: %.3f per block\n", npairs, nimp, sumGain / max(1, npairs), G / 2, sumGain / max(1, npairs) / 2);
    return 0;
}

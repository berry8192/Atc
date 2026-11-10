// ana07: 07 系の机上評価（設計の上限見積もり）
//   A) 目標ペアの一致集合（貪欲 + 2-opt 焼きなまし）: ペア 1 枚あたりの被覆
//   B) 4 目標 3 枚グループ（X=t1 全面, Y=t2 の差分パッチ, Z=t3 の差分パッチ, t4=X∘Y∘Z or X∘Z∘Y）:
//      t1..t3 は厳密、t4 の誤り窓数を焼きなましで最小化
//   C) ランダムな重ね順での「見えている紙」の枚数（紙の密度 ρ 別）
// usage: ./ana07 < external_tools/in/0000.txt
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
int P;
vector<u64> A;
mt19937_64 rng(1);
static inline int pc(u64 x) { return __builtin_popcountll(x); }

// t4 の誤り: order X,Y,Z (Z が上)
static inline int err4(int t1, int t2, int t3, int t4) {
    u64 a1 = A[t1], a2 = A[t2], a3 = A[t3], a4 = A[t4];
    u64 d13 = a1 ^ a3, d12 = a1 ^ a2;
    // t3!=t1: t4 は a3 を見る → a4!=a3 で誤り
    // t3==t1: a4==a1 なら OK、a4!=a1 なら Y が非穴 (t2!=t1) で a2 を見せる → a2==a4 なら OK
    u64 e = (d13 & (a4 ^ a3)) | (~d13 & (a4 ^ a1) & ~d12);
    return pc(e);
}
static inline int errG(const array<int, 4>& g) {
    return min(err4(g[0], g[1], g[2], g[3]), err4(g[0], g[2], g[1], g[3]));
}

int main() {
    int N, K, R;
    cin >> N >> K >> P >> R;
    A.resize(P);
    for (int i = 0; i < P; i++) {
        string s; cin >> s;
        u64 x = 0;
        for (int j = 0; j < N; j++) if (s[j] == '1') x |= 1ULL << j;
        A[i] = x;
    }
    // ---- A) ペア ----
    {
        vector<int> mate(P, -1);
        vector<tuple<int, int, int>> pr;
        for (int a = 0; a < P; a++) for (int b = a + 1; b < P; b++) pr.push_back({64 - pc(A[a] ^ A[b]), a, b});
        sort(pr.rbegin(), pr.rend());
        for (auto [ag, a, b] : pr) if (mate[a] < 0 && mate[b] < 0) { mate[a] = b; mate[b] = a; }
        auto agr = [&](int a, int b) { return 64 - pc(A[a] ^ A[b]); };
        long long tot = 0;
        for (int a = 0; a < P; a++) if (a < mate[a]) tot += agr(a, mate[a]);
        double g0 = tot / 128.0;
        // 2-opt SA
        double T = 2.0;
        for (int it = 0; it < 2000000; it++) {
            T = 2.0 * pow(0.01, it / 2000000.0);
            int a = rng() % P, c = rng() % P;
            int b = mate[a], d = mate[c];
            if (a == c || b == c) continue;
            int cur = agr(a, b) + agr(c, d);
            int nw1 = agr(a, c) + agr(b, d), nw2 = agr(a, d) + agr(b, c);
            int nw = max(nw1, nw2);
            if (nw >= cur || exp((nw - cur) / T) > (rng() % 1000000) / 1e6) {
                if (nw1 >= nw2) { mate[a] = c; mate[c] = a; mate[b] = d; mate[d] = b; }
                else { mate[a] = d; mate[d] = a; mate[b] = c; mate[c] = b; }
            }
        }
        tot = 0;
        vector<int> hist(65, 0);
        for (int a = 0; a < P; a++) if (a < mate[a]) { tot += agr(a, mate[a]); hist[agr(a, mate[a])]++; }
        double g1 = tot / 128.0;
        printf("A) pair agree: greedy %.2f  SA %.2f  -> residual/2 = %.2f flips (free access, no lottery)\n", g0, g1, (64 - g1) / 2);
    }
    // ---- B) 4 目標 3 枚グループ ----
    {
        vector<array<int, 4>> G(P / 4);
        vector<int> perm(P);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        for (int g = 0; g < P / 4; g++) for (int r = 0; r < 4; r++) G[g][r] = perm[4 * g + r];
        vector<int> e(P / 4);
        long long tot = 0;
        for (int g = 0; g < P / 4; g++) { e[g] = errG(G[g]); tot += e[g]; }
        double init = tot / 64.0;
        long long IT = 20000000;
        for (long long it = 0; it < IT; it++) {
            double T = 3.0 * pow(0.01, (double)it / IT);
            int g = rng() % (P / 4), h = rng() % (P / 4), r = rng() % 4, s = rng() % 4;
            if (g == h && r == s) continue;
            swap(G[g][r], G[h][s]);
            int ng = errG(G[g]), nh = (g == h) ? ng : errG(G[h]);
            int d = (ng + (g == h ? 0 : nh)) - (e[g] + (g == h ? 0 : e[h]));
            if (d <= 0 || exp(-d / T) > (rng() % 1000000) / 1e6) { e[g] = ng; if (g != h) e[h] = nh; tot += d; }
            else swap(G[g][r], G[h][s]);
        }
        vector<int> hs(65, 0);
        for (int g = 0; g < P / 4; g++) hs[e[g]]++;
        printf("B) 4-group t4 errors: random %.2f -> SA %.2f  (per target avg flips %.2f; t1..t3 exact)\n", init, tot / 64.0, tot / 256.0);
        printf("   hist:");
        for (int i = 0; i <= 64; i++) if (hs[i]) printf(" %d:%d", i, hs[i]);
        printf("\n");
        // コストモデル: 1 回の利用 = 塗る1 + 外す1 + 露出 x
        // Y を全面 (=A_t2) にすると t2=Y 単独、t4=Z∘Y で同じ誤り → 利用回数 1+1+2+2=6
        for (double u : {2.0, 3.0, 4.7, 8.0}) {
            double grp = (tot / 64.0 + 6 * u) / 4;
            double pairc = 10.7 + u;
            printf("   use-cost u=%.1f: group %.2f/target  pair %.2f/target\n", u, grp, pairc);
        }
    }
    // ---- C) 可視性 ----
    {
        printf("C) visible papers in a random stack of 192 papers (random support density rho):\n");
        for (double rho : {0.05, 0.1, 0.2, 0.4, 0.6, 0.8, 0.95}) {
            double avgv = 0; int trials = 200;
            vector<double> visAtDepth(8, 0);
            for (int t = 0; t < trials; t++) {
                vector<u64> S(192);
                for (auto& x : S) { x = 0; for (int j = 0; j < 64; j++) if ((rng() % 1000000) < rho * 1e6) x |= 1ULL << j; }
                u64 cov = 0; int v = 0;
                for (int k = 0; k < 192; k++) {
                    if (S[k] & ~cov) { v++; if (k < 8) visAtDepth[k] += 1; }
                    cov |= S[k];
                }
                avgv += v;
            }
            printf("   rho=%.2f: visible %.1f / 192  (P(visible) at depth 0..7:", rho, avgv / trials);
            for (int k = 0; k < 8; k++) printf(" %.2f", visAtDepth[k] / trials);
            printf(")\n");
        }
    }
}

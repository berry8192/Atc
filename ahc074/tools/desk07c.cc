// desk07: 「4 目標 3 枚グループ」を階段構造に載せたときの机上コスト
//   グループ (t1,t2,t3,t4): X=A_t1, Y=A_t2 (どちらも支持=prefix(r)), Z=t3 用パッチ (dis(t1,t3) ∪ 任意窓)
//   t1=X, t2=Y, t3=Z∘X, t4=Z∘Y。浅い窓 (rank<s) は駐車窓を持たず、必ず X/Y が覆う → 単セル不要
//   コスト/目標 = Σ利用 (塗る1+外す1+露出(c-1)/2) + 確定誤り(1/窓) + 未被覆 (1/2/窓)
//   t4 の誤りが浅い窓に出ると直せない → 罰則（E=0 のため 0 必須）
// usage: ./desk07 s [iters] < in
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
static inline int pc(u64 x) { return __builtin_popcountll(x); }
int P; vector<u64> A; mt19937_64 rng(7);
double U01() { return (rng() >> 11) * (1.0 / 9007199254740992.0); }

int main(int argc, char** argv) {
    int S = argc > 1 ? atoi(argv[1]) : 24;
    long long IT = argc > 2 ? atoll(argv[2]) : 3000000;
    int N, K, R; cin >> N >> K >> P >> R;
    A.resize(P);
    for (int i = 0; i < P; i++) { string s; cin >> s; u64 x = 0; for (int j = 0; j < N; j++) if (s[j] == '1') x |= 1ULL << j; A[i] = x; }
    // 窓の並び: 窓 j の rank = j (目標はランダムなので並びは任意)。浅い集合 = rank < S
    u64 SH = S >= 64 ? ~0ULL : ((1ULL << S) - 1);  // 浅い窓集合 (焼きなましで入れ替える)
    // ---- 1) グループ: t4 の誤りを最小化、浅い窓の誤りに重い罰則 ----
    const int G = P / 4;
    vector<array<int, 4>> g(G);
    vector<int> perm(P); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
    for (int i = 0; i < G; i++) for (int r = 0; r < 4; r++) g[i][r] = perm[4 * i + r];
    auto errmask = [&](int t1, int t2, int t3, int t4) {
        u64 a1 = A[t1], a2 = A[t2], a3 = A[t3], a4 = A[t4];
        u64 d13 = a1 ^ a3, d12 = a1 ^ a2;
        return (d13 & (a4 ^ a3)) | (~d13 & (a4 ^ a1) & ~d12);
    };
    const double WSH = 50;
    // パターン (c1,c2,c3,c4) ごとの最小コスト (確定誤りなし、全紙が使える深い窓)。浅い窓はコスト 0 が必須
    double pcost[16];
    for (int p = 0; p < 16; p++) {
        int c1 = p & 1, c2 = p >> 1 & 1, c3 = p >> 2 & 1, c4 = p >> 3 & 1;
        double best = 1e9;
        for (int m = 0; m < 8; m++) {
            int x = m & 1, y = m >> 1 & 1, z = m >> 2 & 1;
            double e1 = x ? 0 : 0.5, e2 = y ? 0 : 0.5, e3, e4;
            if (z) e3 = 0; else if (x) e3 = (c1 == c3) ? 0 : 1e9; else e3 = 0.5;
            if (z) e4 = (c3 == c4) ? 0 : 1e9; else if (y) e4 = (c2 == c4) ? 0 : 1e9; else e4 = 0.5;
            best = min(best, e1 + e2 + e3 + e4);
        }
        pcost[p] = best;
    }
    fprintf(stderr, "pattern costs:"); for (int p = 0; p < 16; p++) fprintf(stderr, " %.1f", pcost[p]); fprintf(stderr, "\n");
    auto gcost1 = [&](int t1, int t2, int t3, int t4) {
        double c = 0;
        u64 a1 = A[t1], a2 = A[t2], a3 = A[t3], a4 = A[t4];
        for (int p = 0; p < 16; p++) {
            if (pcost[p] == 0) continue;
            u64 m = ((p & 1) ? a1 : ~a1) & ((p >> 1 & 1) ? a2 : ~a2) & ((p >> 2 & 1) ? a3 : ~a3) & ((p >> 3 & 1) ? a4 : ~a4);
            c += pcost[p] * pc(m & ~SH) + WSH * pc(m & SH);
        }
        return c;
    };
    auto gcost = [&](const array<int, 4>& x, int& sw) {
        double c1 = gcost1(x[0], x[1], x[2], x[3]), c2 = gcost1(x[1], x[0], x[2], x[3]);
        sw = c2 < c1; return min(c1, c2);
    };
    vector<double> gc(G); double tot = 0; int dummy;
    for (int i = 0; i < G; i++) { gc[i] = gcost(g[i], dummy); tot += gc[i]; }
    for (long long it = 0; it < IT; it++) {
        double T = 4.0 * pow(0.005, (double)it / IT);
        if (S > 0 && S < 64 && rng() % 64 == 0) {
            // 浅い窓と深い窓を 1 つ入れ替える
            int i = rng() % 64, j = rng() % 64;
            if (((SH >> i) & 1) == ((SH >> j) & 1)) continue;
            u64 old = SH; SH ^= (1ULL << i) | (1ULL << j);
            double nt = 0; vector<double> ng(G);
            for (int x = 0; x < G; x++) { ng[x] = gcost(g[x], dummy); nt += ng[x]; }
            if (nt <= tot || exp((tot - nt) / T) > U01()) { tot = nt; gc = ng; } else SH = old;
            continue;
        }
        int a = rng() % G, b = rng() % G, r = rng() % 4, q = rng() % 4;
        if (a == b && r == q) continue;
        swap(g[a][r], g[b][q]);
        double na = gcost(g[a], dummy), nb = a == b ? na : gcost(g[b], dummy);
        double d = na + (a == b ? 0 : nb) - gc[a] - (a == b ? 0 : gc[b]);
        if (d <= 0 || exp(-d / T) > U01()) { gc[a] = na; if (a != b) gc[b] = nb; tot += d; }
        else swap(g[a][r], g[b][q]);
    }
    fprintf(stderr, "group objective (deep pattern cost) %.2f per group = %.2f per target\n", tot / G, tot / P);
    int shErr = 0, dpErr = 0;
    for (int i = 0; i < G; i++) {
        int sw; gcost(g[i], sw);
        if (sw) swap(g[i][0], g[i][1]);
        u64 e = errmask(g[i][0], g[i][1], g[i][2], g[i][3]);
        shErr += pc(e & SH); dpErr += pc(e & ~SH);
    }
    printf("S=%d  t4 errors: shallow %d (must be 0), deep %.2f/group\n", S, shErr, dpErr / (double)G);
    // 窓を並べ替え: 浅い集合を rank 0..S-1 へ (以降 bit r = rank r)
    {
        vector<int> ord;
        for (int j = 0; j < 64; j++) if (SH >> j & 1) ord.push_back(j);
        for (int j = 0; j < 64; j++) if (!(SH >> j & 1)) ord.push_back(j);
        for (auto& x : A) { u64 y = 0; for (int r = 0; r < 64; r++) if (x >> ord[r] & 1) y |= 1ULL << r; x = y; }
        SH = S >= 64 ? ~0ULL : ((1ULL << S) - 1);
    }
    // ---- 2) 駐車: 紙 3G 枚の駐車 rank ∈ [S,63]。支持 = 望む支持 ∩ prefix(r) (∪ 駐車窓) ----
    // 紙 k: 0..G-1 = X, G..2G-1 = Y, 2G..3G-1 = Z
    int NPp = 3 * G;
    vector<u64> want(NPp), col(NPp);
    for (int i = 0; i < G; i++) {
        int t1 = g[i][0], t2 = g[i][1], t3 = g[i][2], t4 = g[i][3];
        want[i] = ~0ULL; col[i] = A[t1];
        want[G + i] = ~0ULL; col[G + i] = A[t2];
        // Z: 強制 dis(t1,t3)、任意窓 = t1==t3 かつ (Y が t4 に対して誤り, t1 が t4 に正しい)
        u64 d13 = A[t1] ^ A[t3];
        u64 opt = ~d13 & (A[t2] ^ A[t4]) & ~(A[t1] ^ A[t4]);
        want[2 * G + i] = d13 | opt; col[2 * G + i] = A[t3];
    }
    vector<int> rk(NPp);
    for (int k = 0; k < NPp; k++) rk[k] = 63 - (int)(rng() % (64 - S));
    auto pre = [&](int r) { return r >= 63 ? ~0ULL : ((1ULL << (r + 1)) - 1); };
    // 1 グループの目標コスト (露出を除く): 確定誤り + 未被覆/2
    // Z の任意窓は駐車が決まった後に窓ごとに最適化する (t1==t3 の窓: 穴 or A_t1)
    double brk[4] = {0, 0, 0, 0};
    int avail[64][2];  // rank r の区間に色 c の紙があるか (未被覆にできるのは必要色がある窓だけ)
    memset(avail, 0, sizeof(avail));  // 内訳: t1/t2 の未被覆, t3, t4
    // 窓ごとに (x,y,z) の有無を選ぶ。上に載った紙が誤色を出すと直せない (確定誤りは禁止)。
    // 未被覆の深い窓は区間の反転で直す (1/2)。浅い窓は全目標で正しく覆う必要あり (desk の t4 制約で保証)。
    auto groupFlips = [&](int i) {
        int t1 = g[i][0], t2 = g[i][1], t3 = g[i][2], t4 = g[i][3];
        int kx = i, ky = G + i, kz = 2 * G + i;
        double f12 = 0, f3 = 0, f4 = 0;
        u64 a1 = A[t1], a2 = A[t2], a3 = A[t3], a4 = A[t4];
        for (int w = 0; w < 64; w++) {
            int c1 = a1 >> w & 1, c2 = a2 >> w & 1, c3 = a3 >> w & 1, c4 = a4 >> w & 1;
            bool avX = w <= rk[kx], avY = w <= rk[ky], avZ = w <= rk[kz];
            bool shallow = w < S;
            double best = 1e9, b12 = 0, b3 = 0, b4 = 0;
            for (int m = 0; m < 8; m++) {
                int x = m & 1, y = m >> 1 & 1, z = m >> 2 & 1;
                if ((x && !avX) || (y && !avY) || (z && !avZ)) continue;
                if (w == rk[kx] && !x) continue;
                if (w == rk[ky] && !y) continue;
                if (w == rk[kz] && !z) continue;
                double U = 0.5;
                auto unc = [&](int cc) { return (shallow || !avail[w][cc]) ? 1e6 : U; };
                double e1 = x ? 0 : unc(c1), e2 = y ? 0 : unc(c2), e3, e4;
                if (z) e3 = 0; else if (x) e3 = (c1 == c3) ? 0 : 1e9; else e3 = unc(c3);
                if (z) e4 = (c3 == c4) ? 0 : 1e9; else if (y) e4 = (c2 == c4) ? 0 : 1e9; else e4 = unc(c4);
                double c = e1 + e2 + e3 + e4;
                if (c < best) { best = c; b12 = e1 + e2; b3 = e3; b4 = e4; }
            }
            if (best >= 1e6) { best = 1e6; }
            f12 += b12; f3 += b3; f4 += b4;
            if (best >= 1e6) f4 += 100;  // 不可能 (浅い窓の矛盾 / 駐車窓の矛盾)
        }
        brk[0] += f12; brk[2] += f3; brk[3] += f4;
        return f12 + f3 + f4;
    };
    auto zParkOK = [&](int k) { (void)k; return true; };  // Z の駐車窓は支持に含める (forced 扱い)
    // 評価: Σ_targets[ flips ] + Σ_uses[2 + (c-1)/2]、利用回数 X:2 (t1,t3), Y:2 (t2,t4), Z:2 (t3,t4)
    auto evalAll = [&](double& flips, double& expo, int& missing) {
        vector<int> cnt(64, 0); vector<array<int, 2>> has(64, {0, 0});
        for (int k = 0; k < NPp; k++) { cnt[rk[k]]++; has[rk[k]][col[k] >> rk[k] & 1] = 1; }
        for (int r = 0; r < 64; r++) { avail[r][0] = has[r][0]; avail[r][1] = has[r][1]; }
        flips = 0; for (int i = 0; i < G; i++) flips += groupFlips(i);
        expo = 0; for (int k = 0; k < NPp; k++) expo += 2 * (cnt[rk[k]] - 1) / 2.0;
        missing = 0; for (int r = S; r < 64; r++) missing += !has[r][0] + !has[r][1];
        int bad = 0; for (int k = 0; k < NPp; k++) bad += !zParkOK(k);
        return flips + expo + 0.0 * missing + 30.0 * bad;
    };
    double fl, ex; int ms;
    double cur = evalAll(fl, ex, ms);
    long long IT2 = argc > 3 ? atoll(argv[3]) : 300000;
    for (long long it = 0; it < IT2; it++) {
        double T = 3.0 * pow(0.01, (double)it / IT2);
        int k = rng() % NPp; int old = rk[k];
        int nr;
        if (rng() % 2) nr = S + rng() % (64 - S); else nr = max(S, min(63, old + (int)(rng() % 5) - 2));
        if (nr == old) continue;
        rk[k] = nr;
        double nv = evalAll(fl, ex, ms);
        if (nv <= cur || exp((cur - nv) / T) > U01()) cur = nv; else rk[k] = old;
    }
    brk[0] = brk[2] = brk[3] = 0;
    cur = evalAll(fl, ex, ms);
    printf("  flips breakdown per group: t1+t2 uncovered %.2f, t3 %.2f, t4 %.2f\n", brk[0] / G, brk[2] / G, brk[3] / G);
    double uses = 6.0 * G;  // 1 グループ 6 回
    printf("  desk: flips %.2f + paint/remove %.2f + expose %.2f = %.2f per target  (missing colors %d)\n",
           fl / P, 2 * uses / P, ex / P, (fl + 2 * uses + ex) / P, ms);
    vector<int> cnt(64, 0); for (int k = 0; k < NPp; k++) cnt[rk[k]]++;
    printf("  capByRank:"); for (int r = S; r < 64; r++) printf(" %d", cnt[r]); printf("\n");
}

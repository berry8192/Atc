// 12_cmp.cc — 実験 A（コンテスト終了後、手元だけで測る。AtCoder には出さない）
//
// 上位 7 人に共通の核を自分で組んだもの:
//   - 並べ順で前の F ビット（前のビット）の色を「比べる紙」C 枚の上下で決める。
//     前のビット 1 つにつき、比べる紙のうち 2 枚（黒の紙 cu・白の紙 cv）だけが色を持つ。
//     黒の紙が白の紙より上ならそのビットは 1、下なら 0。
//   - 主の紙は 1 目標 1 枚。両立する 2 目標は 1 枚を共有し、2 目標で違うビットを穴にする。
//     前のビットの穴は比べる紙の並べ替えで、取っ手のビットの穴は束の一番上の色で出す。
//   - 残りの H = 64 - F ビットは階段の束（取っ手のビット）。束 i の紙は前のビットと
//     取っ手のビットの rank 0..i にだけ色を持つ。
// 重ね: 上から [今の主の紙] [比べる紙 C 枚] [束 0] [束 1] ... [束 H-1]
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
static const int N = 64, K = 192, P = 256, R = 1024;
static chrono::steady_clock::time_point T0;
static double elapsed() { return chrono::duration<double>(chrono::steady_clock::now() - T0).count(); }
static double envd(const char* n, double d) { const char* s = getenv(n); return s ? atof(s) : d; }
static int envi(const char* n, int d) { const char* s = getenv(n); return s ? atoi(s) : d; }

struct RNG {
    u64 x;
    RNG(u64 s = 88172645463325252ULL) : x(s) {}
    u64 next() { x ^= x << 7; x ^= x >> 9; return x; }
    int rnd(int n) { return (int)(next() % (u64)n); }
    double uni() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
} rng;

static inline int pc(u64 x) { return __builtin_popcountll(x); }

u64 A[P];
int C, F, H, NP;
u64 frontMask, handleMask;
int fbit[64], fidx[64];  // 前のビット: 番号 f → ビット、ビット → f（-1 は取っ手のビット）
int hb[64], rnk[64];     // 取っ手のビット: rank → ビット、ビット → rank（-1 は前のビット）
u64 rankBefore[65];      // rank < i の取っ手のビットのマスク
int cu[64], cv[64];      // 前のビット f の黒の紙・白の紙
int shareC[8];           // 比べる紙 c と同じビットを持つ比べる紙の集合

// ---------------- 比べる紙の制約 ----------------
// 目標 t を、相方 s と共有する主の紙で出すときの制約: adj[x] の y は「x が y より上」
static void consFor(int t, int s, int* adj) {
    for (int c = 0; c < C; c++) adj[c] = 0;
    u64 d = (A[t] ^ A[s]) & frontMask;
    while (d) {
        int b = __builtin_ctzll(d); d &= d - 1;
        int f = fidx[b];
        if (A[t] >> b & 1) adj[cu[f]] |= 1 << cv[f];
        else adj[cv[f]] |= 1 << cu[f];
    }
}
static void consMask(int t, u64 d, int* adj) {
    for (int c = 0; c < C; c++) adj[c] = 0;
    d &= frontMask;
    while (d) {
        int b = __builtin_ctzll(d); d &= d - 1;
        int f = fidx[b];
        if (A[t] >> b & 1) adj[cu[f]] |= 1 << cv[f];
        else adj[cv[f]] |= 1 << cu[f];
    }
}
static bool acyc(const int* adj);
// どの並びでも破られる制約の最小数（比べる紙の部分集合の DP）
static int minFAS(const int* adj) {
    static int dp[1 << 8];
    int full = (1 << C) - 1;
    for (int m = 0; m <= full; m++) dp[m] = 1 << 20;
    dp[0] = 0;
    for (int m = 0; m < full; m++) {
        if (dp[m] >= (1 << 20)) continue;
        for (int v = 0; v < C; v++) if (!(m >> v & 1)) {
            int c = dp[m] + __builtin_popcount(adj[v] & m);
            if (c < dp[m | 1 << v]) dp[m | 1 << v] = c;
        }
    }
    return dp[full];
}
static double linPen(const int* adj) {
    // 制約を満たす並べ方の数 L。点は WE × log2(C! / L)（L が多いほど並べ替えが少なくて済む）
    static double f[1 << 8];
    int full = (1 << C) - 1, pred[8] = {0};
    for (int x = 0; x < C; x++) for (int y = 0; y < C; y++) if (adj[x] >> y & 1) pred[y] |= 1 << x;
    for (int m = 0; m <= full; m++) f[m] = 0;
    f[0] = 1;
    for (int m = 0; m < full; m++) {
        if (f[m] == 0) continue;
        for (int v = 0; v < C; v++) if (!(m >> v & 1) && (pred[v] & ~m) == 0) f[m | 1 << v] += f[m];
    }
    double tot = 1; for (int i = 2; i <= C; i++) tot *= i;
    return f[full] > 0 ? log2(tot / f[full]) : 0;
}
static int pairFAS(int a, int b) { int adj[8]; consFor(a, b, adj); return minFAS(adj); }
static bool groupOK(const int* m, int n) {
    u64 d = 0;
    for (int i = 1; i < n; i++) d |= A[m[0]] ^ A[m[i]];
    int adj[8];
    for (int i = 0; i < n; i++) { consMask(m[i], d, adj); if (!acyc(adj)) return false; }
    return true;
}
static bool acyc(const int* adj) {
    int inc[8] = {0};
    for (int x = 0; x < C; x++)
        for (int y = 0; y < C; y++) if (adj[x] >> y & 1) inc[y] |= 1 << x;
    int rem = (1 << C) - 1;
    while (rem) {
        int pick = -1;
        for (int y = 0; y < C; y++) if ((rem >> y & 1) && (inc[y] & rem) == 0) { pick = y; break; }
        if (pick < 0) return false;
        rem &= ~(1 << pick);
    }
    return true;
}
static bool pairOK(int a, int b) {
    int adj[8];
    consFor(a, b, adj);
    return acyc(adj);
}
static int GRADED = 0, TARGETED = 1, ADAPTC = 1;
static double WE = 0;
static double pairLx(int a, int b) { if (WE == 0) return 0; int adj[8]; consFor(a, b, adj); if (!acyc(adj)) return 0; return WE * linPen(adj); }
static int pairPen(int a, int b) {
    int adj[8];
    consFor(a, b, adj);
    if (acyc(adj)) return 0;
    if (!GRADED) return 1;
    int c2 = 0;
    for (int x = 0; x < C; x++) for (int y = x + 1; y < C; y++) if ((adj[x] >> y & 1) && (adj[y] >> x & 1)) c2++;
    return 1 + c2;
}

// ---------------- 並びの表 ----------------
int NPERM;
vector<array<int, 8>> perms;       // 上から下の比べる紙
vector<array<int, 8>> belowM;      // belowM[p][c]: 並び p で c より下の比べる紙の集合
vector<int> codeToIdx;
vector<vector<array<int, 3>>> trans;  // (取り出す位置 x, 入れる位置 y, 行き先の並び)
static int codeOf(const array<int, 8>& a) { int c = 0; for (int i = C - 1; i >= 0; i--) c = c * C + a[i]; return c; }
static void buildPerms() {
    perms.clear();
    array<int, 8> a{};
    for (int i = 0; i < C; i++) a[i] = i;
    vector<int> v(C);
    iota(v.begin(), v.end(), 0);
    do { array<int, 8> b{}; for (int i = 0; i < C; i++) b[i] = v[i]; perms.push_back(b); } while (next_permutation(v.begin(), v.end()));
    NPERM = perms.size();
    int mx = 1; for (int i = 0; i < C; i++) mx *= C;
    codeToIdx.assign(mx, -1);
    for (int i = 0; i < NPERM; i++) codeToIdx[codeOf(perms[i])] = i;
    belowM.assign(NPERM, array<int, 8>{});
    for (int i = 0; i < NPERM; i++) {
        int m = 0;
        for (int z = C - 1; z >= 0; z--) { belowM[i][perms[i][z]] = m; m |= 1 << perms[i][z]; }
    }
    trans.assign(NPERM, {});
    for (int i = 0; i < NPERM; i++) {
        const auto& p = perms[i];
        for (int x = 0; x < C; x++) {
            if ((belowM[i][p[x]] & shareC[p[x]]) == 0) continue;  // 見えていない
            array<int, 8> rest{}; int n = 0;
            for (int z = 0; z < C; z++) if (z != x) rest[n++] = p[z];
            for (int y = 0; y < C; y++) {
                if (y == x) continue;
                array<int, 8> q{}; int m = 0;
                for (int z = 0; z < C; z++) { if (z == y) q[z] = p[x]; else q[z] = rest[m++]; }
                trans[i].push_back({x, y, codeToIdx[codeOf(q)]});
            }
        }
    }
}
static inline bool permValid(int pi, const int* adj) {
    for (int x = 0; x < C; x++) if (adj[x] & ~belowM[pi][x]) return false;
    return true;
}
int CMDP = 0; double CMDP_TL = 1.6;
vector<float> permE;  // 並び p から、次の組の注文の合う並びまでの平均の手数
vector<vector<int>> rtrans;
static void buildPermValue(const vector<int>& pairTargets, int (*tadjp)[8]) {
    rtrans.assign(NPERM, {});
    for (int i = 0; i < NPERM; i++) for (auto& e : trans[i]) rtrans[e[2]].push_back(i);
    permE.assign(NPERM, 0);
    vector<int> dist(NPERM);
    vector<int> q(NPERM);
    for (int t : pairTargets) {
        int h = 0, tl = 0;
        for (int i = 0; i < NPERM; i++) { if (permValid(i, tadjp[t])) { dist[i] = 0; q[tl++] = i; } else dist[i] = -1; }
        while (h < tl) { int x = q[h++]; for (int y : rtrans[x]) if (dist[y] < 0) { dist[y] = dist[x] + 1; q[tl++] = y; } }
        for (int i = 0; i < NPERM; i++) permE[i] += dist[i];
    }
    for (int i = 0; i < NPERM; i++) permE[i] /= max<size_t>(1, pairTargets.size());
    // 第 3 段: 比べる紙の並びの価値を値反復で（次の組の注文の「最短手数 + 着いた並びの価値」の平均）
    int iters = CMDP;
    if (iters <= 0 || pairTargets.empty()) return;
    vector<float> V(NPERM, 0), acc(NPERM), cost(NPERM);
    vector<int> src, q2(NPERM);
    vector<char> done(NPERM);
    for (int it = 0; it < iters; it++) {
        if (elapsed() > CMDP_TL) break;
        fill(acc.begin(), acc.end(), 0.f);
        for (int t : pairTargets) {
            src.clear();
            for (int i = 0; i < NPERM; i++) { done[i] = 0; cost[i] = 1e9f; if (permValid(i, tadjp[t])) { src.push_back(i); cost[i] = V[i]; } }
            sort(src.begin(), src.end(), [&](int a, int b) { return V[a] < V[b]; });
            size_t h1 = 0; int h2 = 0, t2 = 0;
            while (h1 < src.size() || h2 < t2) {
                int x;
                if (h2 >= t2 || (h1 < src.size() && cost[src[h1]] <= cost[q2[h2]])) x = src[h1++]; else x = q2[h2++];
                if (done[x]) continue;
                done[x] = 1;
                float cx = cost[x] + 1;
                for (int y : rtrans[x]) if (!done[y] && cx < cost[y]) { cost[y] = cx; q2[t2++] = y; }
            }
            for (int i = 0; i < NPERM; i++) acc[i] += cost[i];
        }
        float mn = 1e9f;
        for (int i = 0; i < NPERM; i++) { acc[i] /= pairTargets.size(); mn = min(mn, acc[i]); }
        for (int i = 0; i < NPERM; i++) V[i] = acc[i] - mn;
    }
    for (int i = 0; i < NPERM; i++) permE[i] = V[i];
}

// ---------------- 紙 ----------------
u64 pmask[K], pblack[K];
int home[K];      // 束の rank（比べる紙は -1）
int prio[K];      // 束の中の決まった順位（小さいほど上）
int isComp[K];
int compOf[8];    // 比べる紙 c の紙番号
int paperOf[P], partnerOf[P];
int tadj[P][8];   // 2 目標用の紙で出す目標の制約

// 設計用の紙
struct DPaper { int t1, t2, u; int t3; u64 dm; };
vector<array<int, 3>> triples;
u64 gdiff[P];
vector<DPaper> dp;
vector<int> bundleOf;  // dp の紙 → rank

double ALPHA, DIGW;
int DIGMODEL = 0;

static double bundleCost(const vector<int>& mem, int i) {
    double c = 0;
    int has[2] = {0, 0};
    for (int k : mem) {
        const DPaper& p = dp[k];
        int holes = pc(p.dm & rankBefore[i]);
        c += p.u * ALPHA * ((H - 1 - i) + holes);
        has[A[p.t1] >> hb[i] & 1] = 1;
        double e = 0;
        if (DIGMODEL == 1) { for (int l : mem) if (l != k) e += dp[l].u > p.u ? 1.0 : (dp[l].u == p.u ? 0.5 : 0.0); }
        else for (int l : mem) if (l != k) e += (double)dp[l].u / (p.u + dp[l].u);
        c += p.u * DIGW * e;
    }
    if (mem.size() > 0 && (!has[0] || !has[1])) c += 1000;
    if (mem.size() < 2) c += 1000;
    return c;
}
static bool feasible(int k, int i) {
    const DPaper& p = dp[k];
    return (p.dm >> hb[i] & 1) == 0;
}

static void design() {
    C = envi("A_C", 6);
    GRADED = envi("A_GRADED", 0); TARGETED = envi("A_TARGETED", 1); ADAPTC = envi("A_ADAPTC", 1);
    WE = envd("A_WE", 0.0);
    F = envi("A_F", 36);
    H = N - F;
    ALPHA = envd("A_ALPHA", 0.55);
    DIGW = envd("A_DIGW", 1.0);
    DIGMODEL = envi("A_DIGMODEL", 0);
    NP = P - (K - C);
    // 1. ビットの分け方（今は乱数）
    vector<int> bits(N);
    iota(bits.begin(), bits.end(), 0);
    for (int i = N - 1; i > 0; i--) swap(bits[i], bits[rng.rnd(i + 1)]);
    frontMask = handleMask = 0;
    for (int b = 0; b < N; b++) fidx[b] = rnk[b] = -1;
    for (int f = 0; f < F; f++) { fbit[f] = bits[f]; fidx[bits[f]] = f; frontMask |= 1ULL << bits[f]; }
    for (int i = 0; i < H; i++) { hb[i] = bits[F + i]; rnk[bits[F + i]] = i; handleMask |= 1ULL << bits[F + i]; }
    rankBefore[0] = 0;
    for (int i = 0; i < H; i++) rankBefore[i + 1] = rankBefore[i] | (1ULL << hb[i]);
    // 2. 比べる紙の割り当て: 前のビットを 2 枚の組に均等に配る（向きは乱数）
    vector<pair<int, int>> ups;
    for (int x = 0; x < C; x++) for (int y = x + 1; y < C; y++) ups.push_back({x, y});
    for (int f = 0; f < F; f++) {
        auto e = ups[f % ups.size()];
        if (rng.rnd(2)) swap(e.first, e.second);
        cu[f] = e.first; cv[f] = e.second;
    }
    // 3. 組の選び方と比べる紙の割り当てを一緒に焼きなます
    //    点 = Σ_組 (WH × 取っ手のビットの違い + WF × 前のビットの違い + BIG × 輪がある)
    double WH = envd("A_WH", 0.5), WF = envd("A_WF", 0.05), BIG = envd("A_BIG", 30.0);
    vector<int> mate(P, -1);
    auto pcost = [&](int a, int b) -> double {
        int dh = pc((A[a] ^ A[b]) & handleMask), df = pc((A[a] ^ A[b]) & frontMask);
        return dh * WH + df * WF;
    };
    // 初期の組: 輪を気にせず点の小さい順
    {
        struct Cand { double s; int a, b; };
        vector<Cand> cand;
        for (int a = 0; a < P; a++) for (int b = a + 1; b < P; b++) cand.push_back({pcost(a, b), a, b});
        sort(cand.begin(), cand.end(), [](const Cand& x, const Cand& y) { return x.s < y.s; });
        int got = 0;
        for (auto& c : cand) {
            if (got >= NP) break;
            if (mate[c.a] >= 0 || mate[c.b] >= 0) continue;
            mate[c.a] = c.b; mate[c.b] = c.a; got++;
        }
    }
    int got = 0;
    {
        vector<char> cyc(P, 0);
        vector<double> lx(P, 0);
        for (int t = 0; t < P; t++) if (mate[t] >= 0) { cyc[t] = pairPen(t, mate[t]); lx[t] = pairLx(t, mate[t]); }
        auto fullc = [&](int a, int b) -> double { return pcost(a, b) + cyc[a] * BIG + lx[a]; };
        double tl = envd("A_MTL", 0.9), t0 = elapsed();
        double T1 = envd("A_MT0", 3.0), T2 = envd("A_MT1", 0.02);
        long it = 0, itBase = 0;
        double itLen = envd("A_MIT", 1000000);
        int ITERMODE = envi("A_ITERMODE", 1);
        double MHARD = envd("A_MHARD", 1.4);
        double tnow = 0, temp = T1;
        int round = 0, switched = 0;
        int SWTH = envi("A_SWTH", 1);
        vector<int> singles;
        for (int t = 0; t < P; t++) if (mate[t] < 0) singles.push_back(t);
        vector<int> plist;  // 組の小さい方
        auto rebuild = [&]() { plist.clear(); for (int t = 0; t < P; t++) if (mate[t] > t) plist.push_back(t); };
        rebuild();
        while (true) {
            if ((it & 127) == 0) {
                // 回数で区切る（並列で測っても同じ結果になるように）。時間は安全のための上限だけ
                tnow = ITERMODE ? (double)(it - itBase) / itLen : (elapsed() - t0) / tl;
                if (tnow >= 1 || elapsed() > MHARD) {
                    int nb = 0;
                    for (int t = 0; t < P; t++) if (mate[t] > t && cyc[t]) nb++;
                    if (nb == 0 || elapsed() > MHARD || round >= 12) break;
                    if (!switched && ADAPTC && nb > SWTH && C < 7) {
                        // 輪が多く残った: 比べる紙を 1 枚足して（ビットはまだ持たない）、組を 1 つ足して続ける
                        switched = 1; C++; NP++;
                        double bc = 1e18; int ex = -1, ey = -1;
                        for (int e : singles) for (int g : singles) if (e < g) { double c = pcost(e, g); if (c < bc) { bc = c; ex = e; ey = g; } }
                        mate[ex] = ey; mate[ey] = ex;
                        cyc[ex] = cyc[ey] = pairPen(ex, ey); lx[ex] = lx[ey] = pairLx(ex, ey);
                        singles.erase(find(singles.begin(), singles.end(), ex));
                        singles.erase(find(singles.begin(), singles.end(), ey));
                        rebuild();
                        itBase = it; itLen = envd("A_SWIT", 400000); T1 = 1.0; tnow = 0;
                        if (getenv("A_DBG")) fprintf(stderr, "switch to C=%d (cyclic %d)\n", C, nb);
                        continue;
                    }
                    round++; t0 = elapsed(); tl = 0.15; T1 = 0.6;  // 輪が残ったので少し続ける
                    itBase = it; itLen = envd("A_MIT2", 120000);
                    tnow = 0;
                }
                temp = T1 * pow(T2 / T1, tnow);
            }
            it++;
            int mvk = rng.rnd(10);
            int tgtPair = -1;
            if (mvk < 2 && TARGETED) {
                // 輪の残る組を狙う
                static int cl[256]; int nc0 = 0;
                for (int a : plist) if (cyc[a]) cl[nc0++] = a;
                if (nc0 == 0) mvk = 2 + rng.rnd(8);
                else { tgtPair = cl[rng.rnd(nc0)]; mvk = rng.rnd(2) ? 0 : 5; }
            }
            if (mvk < 5) {
                // 前のビット f の黒の紙・白の紙を変える
                int f = rng.rnd(F);
                if (tgtPair >= 0) {
                    u64 d = (A[tgtPair] ^ A[mate[tgtPair]]) & frontMask;
                    int nd = pc(d), pick = rng.rnd(max(1, nd));
                    while (pick-- > 0) d &= d - 1;
                    if (d) f = fidx[__builtin_ctzll(d)];
                }
                int b = fbit[f];
                int ou = cu[f], ov = cv[f];
                int nu = rng.rnd(C), nv = rng.rnd(C - 1);
                if (nv >= nu) nv++;
                if (nu == ou && nv == ov) continue;
                double before = 0, after = 0;
                static int aff[256]; static char nc[256]; static double nl[256]; int na = 0;
                for (int a : plist) if (((A[a] ^ A[mate[a]]) >> b) & 1) { aff[na++] = a; before += cyc[a] * BIG + lx[a]; }
                cu[f] = nu; cv[f] = nv;
                for (int i = 0; i < na; i++) { nc[i] = pairPen(aff[i], mate[aff[i]]); nl[i] = pairLx(aff[i], mate[aff[i]]); after += nc[i] * BIG + nl[i]; }
                double dlt = after - before;
                if (!(dlt <= 0 || rng.uni() < exp(-dlt / temp))) { cu[f] = ou; cv[f] = ov; }
                else for (int i = 0; i < na; i++) { cyc[aff[i]] = nc[i]; cyc[mate[aff[i]]] = nc[i]; lx[aff[i]] = lx[mate[aff[i]]] = nl[i]; }
            } else if (mvk < 8) {
                // 2 組の相方を入れ替える
                if (plist.size() < 2) continue;
                int a = tgtPair >= 0 ? tgtPair : plist[rng.rnd(plist.size())], c = plist[rng.rnd(plist.size())];
                if (a == c) continue;
                int b = mate[a], d = mate[c];
                double cur = fullc(a, b) + fullc(c, d);
                bool alt = rng.rnd(2);
                int x1 = a, y1 = alt ? c : d, x2 = b, y2 = alt ? d : c;
                double p1 = pcost(x1, y1) + pcost(x2, y2);
                if (p1 - cur > temp * 8) continue;
                int c1 = pairPen(x1, y1), c2 = pairPen(x2, y2);
                double l1 = pairLx(x1, y1), l2 = pairLx(x2, y2);
                double nw = p1 + (c1 + c2) * BIG + l1 + l2;
                double dlt = nw - cur;
                if (dlt <= 0 || rng.uni() < exp(-dlt / temp)) {
                    mate[x1] = y1; mate[y1] = x1; mate[x2] = y2; mate[y2] = x2;
                    cyc[x1] = cyc[y1] = c1; cyc[x2] = cyc[y2] = c2;
                    lx[x1] = lx[y1] = l1; lx[x2] = lx[y2] = l2;
                    rebuild();
                }
            } else {
                // 組の片方を 1 人の目標と入れ替える
                if (plist.empty() || singles.empty()) continue;
                int a = plist[rng.rnd(plist.size())];
                if (rng.rnd(2)) a = mate[a];
                int b = mate[a];
                int si = rng.rnd(singles.size()), e = singles[si];
                double p1 = pcost(a, e);
                double cur = fullc(a, b);
                if (p1 - cur > temp * 8) continue;
                int c1 = pairPen(a, e);
                double l1 = pairLx(a, e);
                double dlt = p1 + c1 * BIG + l1 - cur;
                if (dlt <= 0 || rng.uni() < exp(-dlt / temp)) {
                    mate[b] = -1; mate[a] = e; mate[e] = a; singles[si] = b;
                    cyc[b] = 0; cyc[a] = cyc[e] = c1; lx[b] = 0; lx[a] = lx[e] = l1;
                    rebuild();
                }
            }
        }
        // 輪の残る組を総当たりで組み替える（1 人の目標と入れ替え、ほかの組と相方を入れ替え）
        for (int a0 = 0; a0 < P; a0++) {
            if (!(mate[a0] > a0 && !pairOK(a0, mate[a0]))) continue;
            int a = a0, b = mate[a0];
            double bestc = 1e18; int kind = -1, x = -1, y = -1;
            for (int e = 0; e < P; e++) {
                if (mate[e] != -1 || e == a || e == b) continue;
                double c1 = pcost(a, e);
                if (c1 < bestc && pairOK(a, e)) { bestc = c1; kind = 0; x = e; }
                double c2 = pcost(e, b);
                if (c2 < bestc && pairOK(e, b)) { bestc = c2; kind = 1; x = e; }
            }
            for (int c = 0; c < P; c++) {
                int d = mate[c];
                if (d <= c || c == a || c == b) continue;
                double base = pcost(c, d);
                double n1 = pcost(a, c) + pcost(b, d) - base;
                if (n1 < bestc && pairOK(a, c) && pairOK(b, d)) { bestc = n1; kind = 2; x = c; y = d; }
                double n2 = pcost(a, d) + pcost(b, c) - base;
                if (n2 < bestc && pairOK(a, d) && pairOK(b, c)) { bestc = n2; kind = 3; x = c; y = d; }
            }
            if (kind < 0) {
                // この組の違う前のビットの黒の紙・白の紙を 1 つ変えて、ほかの組を壊さずに輪を消す
                u64 d = (A[a] ^ A[b]) & frontMask;
                for (u64 dd = d; dd && kind < 0; dd &= dd - 1) {
                    int f = fidx[__builtin_ctzll(dd)], bb = fbit[f];
                    int ou = cu[f], ov = cv[f];
                    for (int nu = 0; nu < C && kind < 0; nu++) for (int nv = 0; nv < C && kind < 0; nv++) {
                        if (nu == nv || (nu == ou && nv == ov)) continue;
                        cu[f] = nu; cv[f] = nv;
                        bool ok = pairOK(a, b);
                        for (int t2 = 0; t2 < P && ok; t2++) if (mate[t2] > t2 && t2 != a && ((A[t2] ^ A[mate[t2]]) >> bb & 1)) ok = pairOK(t2, mate[t2]);
                        if (ok) kind = 5;
                        else { cu[f] = ou; cv[f] = ov; }
                    }
                }
            }
            if (kind < 0) {
                // 組を 2 人に分け、1 人用の目標どうしで輪のない組を新しく作る
                double bc = 1e18; int ex = -1, ey = -1;
                for (int e = 0; e < P; e++) {
                    if (mate[e] != -1 || e == a || e == b) continue;
                    for (int g = e + 1; g < P; g++) {
                        if (mate[g] != -1 || g == a || g == b) continue;
                        double c = pcost(e, g);
                        if (c < bc && pairOK(e, g)) { bc = c; ex = e; ey = g; }
                    }
                }
                if (ex >= 0) { kind = 4; mate[a] = mate[b] = -1; mate[ex] = ey; mate[ey] = ex; }
            }
            if (kind < 0) {
                // 組を 2 人に分け、ほかの組に 1 人用の目標を加えて 3 目標の紙にし、紙を 1 枚空ける
                mate[a] = mate[b] = -1;
                double bc = 1e18; int bc0 = -1, bd0 = -1, be0 = -1;
                for (int c = 0; c < P; c++) {
                    int d = mate[c];
                    if (d <= c) continue;
                    double base = pcost(c, d);
                    for (int e = 0; e < P; e++) {
                        if (mate[e] != -1) continue;
                        u64 dmk = (A[c] ^ A[d]) | (A[c] ^ A[e]);
                        double cst = pc(dmk & handleMask) * WH + pc(dmk & frontMask) * WF - base;
                        if (cst >= bc) continue;
                        int m3[3] = {c, d, e};
                        if (groupOK(m3, 3)) { bc = cst; bc0 = c; bd0 = d; be0 = e; }
                    }
                }
                if (bc0 >= 0) { kind = 7; triples.push_back({bc0, bd0, be0}); mate[bc0] = mate[bd0] = mate[be0] = -2; }
                else { mate[a] = b; mate[b] = a; }
            }
            if (kind == 0) { mate[b] = -1; mate[a] = x; mate[x] = a; }
            else if (kind == 1) { mate[a] = -1; mate[b] = x; mate[x] = b; }
            else if (kind == 2) { mate[a] = x; mate[x] = a; mate[b] = y; mate[y] = b; }
            else if (kind == 3) { mate[a] = y; mate[y] = a; mate[b] = x; mate[x] = b; }
            if (getenv("A_DBG")) fprintf(stderr, "repair pair (%d,%d): kind %d\n", a, b, kind);
        }
        // それでも輪が残り、比べる紙を足せるなら 7 枚目を加えて、輪の組の違うビットを 1 つ付け替える
        if (ADAPTC && C < 7) {
            int nbad = 0;
            for (int t = 0; t < P; t++) if (mate[t] > t && !pairOK(t, mate[t])) nbad++;
            if (nbad > 0) {
                int nc = C;  // 新しい比べる紙の番号
                C++; NP++;
                for (int a = 0; a < P; a++) {
                    if (!(mate[a] > a && !pairOK(a, mate[a]))) continue;
                    int b = mate[a];
                    bool fixed = false;
                    // 破られる制約の最小数が減る付け替えを、ほかの組を壊さない範囲で貪欲に続ける
                    for (int step = 0; step < 8 && !fixed; step++) {
                        int cur = pairFAS(a, b);
                        int bestv = cur, bf = -1, bu = -1, bv = -1;
                        for (u64 dd = (A[a] ^ A[b]) & frontMask; dd; dd &= dd - 1) {
                            int f = fidx[__builtin_ctzll(dd)], bb = fbit[f];
                            int ou = cu[f], ov = cv[f];
                            for (int x = 0; x < C; x++) for (int y = 0; y < C; y++) {
                                if (x == y || (x == ou && y == ov)) continue;
                                cu[f] = x; cv[f] = y;
                                int v = pairFAS(a, b);
                                if (v < bestv) {
                                    bool ok = true;
                                    for (int t2 = 0; t2 < P && ok; t2++) if (mate[t2] > t2 && t2 != a && ((A[t2] ^ A[mate[t2]]) >> bb & 1)) ok = pairOK(t2, mate[t2]);
                                    if (ok) { bestv = v; bf = f; bu = x; bv = y; }
                                }
                                cu[f] = ou; cv[f] = ov;
                            }
                        }
                        if (bf < 0) break;
                        cu[bf] = bu; cv[bf] = bv;
                        if (bestv == 0) fixed = true;
                    }
                    if (getenv("A_DBG")) fprintf(stderr, "adapt C: pair (%d,%d) %s\n", a, b, fixed ? "fixed" : "not fixed");
                }
                // 組が 1 つ多く要る: 1 人用どうしで輪のない組を作る
                double bc = 1e18; int ex = -1, ey = -1;
                for (int e = 0; e < P; e++) {
                    if (mate[e] != -1) continue;
                    for (int g = e + 1; g < P; g++) {
                        if (mate[g] != -1) continue;
                        double c = pcost(e, g);
                        if (c < bc && pairOK(e, g)) { bc = c; ex = e; ey = g; }
                    }
                }
                if (ex >= 0) { mate[ex] = ey; mate[ey] = ex; }
                if (getenv("A_DBG")) fprintf(stderr, "adapt C: C=%d extra pair %s\n", C, ex >= 0 ? "ok" : "none");
            }
        }
        // それでも輪の残る組は解く（1 人ずつにする）
        int bad = 0;
        double cost = 0;
        for (int t = 0; t < P; t++) if (mate[t] > t) {
            if (!pairOK(t, mate[t])) bad++;
            got++; cost += pcost(t, mate[t]);
        }
        got += 2 * (int)triples.size();  // 3 目標の紙 1 枚は組 2 つ分の紙を浮かせる
        if (getenv("A_DBG")) fprintf(stderr, "pair SA: it %ld  ok %d  cyclic %d  cost/pair %.2f\n", it, got, bad, got ? cost / got : 0.0);
    }
    if (got < NP) { fprintf(stderr, "pairs not enough: %d / %d\n", got, NP); }
    // 4. 設計用の紙の一覧
    dp.clear();
    for (int a = 0; a < P; a++) {
        if (mate[a] == -1) dp.push_back({a, -1, 1, -1, 0});
        else if (mate[a] >= 0 && a < mate[a]) dp.push_back({a, mate[a], 2, -1, A[a] ^ A[mate[a]]});
    }
    for (auto& tr : triples) dp.push_back({tr[0], tr[1], 3, tr[2], (A[tr[0]] ^ A[tr[1]]) | (A[tr[0]] ^ A[tr[2]])});
    int NM = dp.size();  // = K - C（組が足りないときは多くなる）
    // 5. 束の割り当て（焼きなまし）
    vector<vector<int>> mem(H);
    bundleOf.assign(NM, -1);
    {
        // 初期: 長さを 2..12 の傾きにして、使われやすい紙から後ろの束へ
        vector<int> cap(H);
        int tot = 0;
        for (int i = 0; i < H; i++) { cap[i] = max(2, (int)round(2 + 10.0 * i / max(1, H - 1))); tot += cap[i]; }
        while (tot > NM) { for (int i = H - 1; i >= 0 && tot > NM; i--) if (cap[i] > 2) { cap[i]--; tot--; } }
        while (tot < NM) { for (int i = H - 1; i >= 0 && tot < NM; i--) { cap[i]++; tot++; } }
        vector<int> ord(NM);
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [](int x, int y) { return dp[x].u > dp[y].u; });
        for (int k : ord) {
            int best = -1;
            for (int i = H - 1; i >= 0; i--) if ((int)mem[i].size() < cap[i] && feasible(k, i)) { best = i; break; }
            if (best < 0) for (int i = H - 1; i >= 0; i--) if (feasible(k, i)) { best = i; break; }
            if (best < 0) best = 0;
            mem[best].push_back(k); bundleOf[k] = best;
        }
        vector<double> bc(H);
        double total = 0;
        for (int i = 0; i < H; i++) { bc[i] = bundleCost(mem[i], i); total += bc[i]; }
        double tl = envd("A_STL", 0.25), t0 = elapsed();
        double T1 = envd("A_ST0", 2.0), T2 = envd("A_ST1", 0.02);
        long it = 0;
        double tnow = 0;
        while (true) {
            if ((it & 63) == 0) {
                tnow = envi("A_ITERMODE", 1) ? it / envd("A_SIT", 150000) : (elapsed() - t0) / tl;
                if (tnow >= 1 || elapsed() > envd("A_SHARD", 1.65)) break;
            }
            it++;
            double temp = T1 * pow(T2 / T1, tnow);
            int k = rng.rnd(NM), i = bundleOf[k];
            if (rng.rnd(2)) {
                int j = rng.rnd(H);
                if (j == i || !feasible(k, j)) continue;
                vector<int> mi = mem[i], mj = mem[j];
                mi.erase(find(mi.begin(), mi.end(), k));
                mj.push_back(k);
                double ci = bundleCost(mi, i), cj = bundleCost(mj, j);
                double dlt = ci + cj - bc[i] - bc[j];
                if (dlt <= 0 || rng.uni() < exp(-dlt / temp)) { mem[i] = mi; mem[j] = mj; bc[i] = ci; bc[j] = cj; bundleOf[k] = j; total += dlt; }
            } else {
                int l = rng.rnd(NM), j = bundleOf[l];
                if (j == i || !feasible(k, j) || !feasible(l, i)) continue;
                vector<int> mi = mem[i], mj = mem[j];
                *find(mi.begin(), mi.end(), k) = l;
                *find(mj.begin(), mj.end(), l) = k;
                double ci = bundleCost(mi, i), cj = bundleCost(mj, j);
                double dlt = ci + cj - bc[i] - bc[j];
                if (dlt <= 0 || rng.uni() < exp(-dlt / temp)) { mem[i] = mi; mem[j] = mj; bc[i] = ci; bc[j] = cj; bundleOf[k] = j; bundleOf[l] = i; total += dlt; }
            }
        }
        if (getenv("A_DBG")) {
            fprintf(stderr, "design: pairs %d/%d  bundle cost %.3f per order  bundle SA it %ld  t=%.2f  sizes:", got, NP, total / 256, it, elapsed());
            for (int i = 0; i < H; i++) fprintf(stderr, " %zu", mem[i].size());
            fprintf(stderr, "\n");
        }
    }
    // 6. 紙の模様と初期の重ね順（上から 比べる紙 → 束 0 → … → 束 H-1）
    int id = 0;
    for (int c = 0; c < C; c++) {
        u64 m = 0, bl = 0;
        for (int f = 0; f < F; f++) {
            if (cu[f] == c) { m |= 1ULL << fbit[f]; bl |= 1ULL << fbit[f]; }
            if (cv[f] == c) m |= 1ULL << fbit[f];
        }
        pmask[id] = m; pblack[id] = bl; home[id] = -1; isComp[id] = 1; compOf[c] = id; id++;
    }
    for (int c = 0; c < C; c++) {
        shareC[c] = 0;
        for (int f = 0; f < F; f++) {
            if (cu[f] == c) shareC[c] |= 1 << cv[f];
            if (cv[f] == c) shareC[c] |= 1 << cu[f];
        }
    }
    for (int i = 0; i < H; i++) {
        auto& m = mem[i];
        sort(m.begin(), m.end(), [](int x, int y) { return dp[x].u > dp[y].u; });
        for (int k : m) {
            const DPaper& p = dp[k];
            u64 msk = frontMask | rankBefore[i + 1];
            msk &= ~p.dm;
            if (id >= K) { fprintf(stderr, "too many papers\n"); exit(1); }
            pmask[id] = msk; pblack[id] = A[p.t1] & msk; home[id] = i; isComp[id] = 0; prio[id] = (int)(&k - &m[0]);
            paperOf[p.t1] = id; partnerOf[p.t1] = p.t2; gdiff[p.t1] = p.dm;
            if (p.t2 >= 0) { paperOf[p.t2] = id; partnerOf[p.t2] = p.t1; gdiff[p.t2] = p.dm; }
            if (p.t3 >= 0) { paperOf[p.t3] = id; partnerOf[p.t3] = p.t1; gdiff[p.t3] = p.dm; }
            id++;
        }
    }
    while (id < K) { pmask[id] = 0; pblack[id] = 0; home[id] = H; isComp[id] = 0; id++; }  // 余り（全部穴）
    for (int t = 0; t < P; t++) if (partnerOf[t] >= 0) consMask(t, gdiff[t], tadj[t]);
}

// ---------------- 実行 ----------------
vector<int> st;
vector<pair<int, int>> ops;
static int posOf(int k) { for (int i = 0; i < (int)st.size(); i++) if (st[i] == k) return i; return -1; }
static bool visibleAt(int idx) {
    u64 cov = 0;
    for (int i = 0; i < idx; i++) cov |= pmask[st[i]];
    return (pmask[st[idx]] & ~cov) != 0;
}
static const char* PHASE = "";
static int DBG_T = -1, DBG_MP = -1, DBG_KEEP = -1, DBG_D0 = -1;
int q0dbg = 0, DUMP = 0, DUMP0 = 100;
bool SOFT = false, SOFTFAIL = false;
static void mv(int k, int d) {
    int i = posOf(k);
    if (!visibleAt(i) && SOFT) { SOFTFAIL = true; }
    else if (!visibleAt(i)) {
        int fc = 0; while (fc < (int)st.size() && !isComp[st[fc]]) fc++;
        fprintf(stderr, "[order %d] invisible move k=%d pos=%d home=%d phase=%s firstComp=%d t=%d mp=%d(h%d) pair=%d keep=%d dec0=%d top:", q0dbg, k, i, home[k], PHASE, fc, DBG_T, DBG_MP, DBG_MP >= 0 ? home[DBG_MP] : -9, DBG_T >= 0 ? partnerOf[DBG_T] : -9, DBG_KEEP, DBG_D0);
        for (int z = 0; z < 6 && z < (int)st.size(); z++) fprintf(stderr, " %d(h%d)", st[z], isComp[st[z]] ? -1 : home[st[z]]);
        fprintf(stderr, "\n");
        exit(1);
    }
    st.erase(st.begin() + i);
    st.insert(st.begin() + d, k);
    ops.push_back({k, d});
    if (DUMP && q0dbg >= DUMP0 && q0dbg < DUMP0 + 8) fprintf(stderr, "  [%s] k=%d(%s%d) from %d to %d\n", PHASE, k, isComp[k] ? "c" : "h", isComp[k] ? 0 : home[k], i, d);
}
static u64 display() {
    u64 cov = 0, b = 0;
    for (int q : st) { u64 nb = pmask[q] & ~cov; b |= nb & pblack[q]; cov |= nb; if (cov == ~0ULL) break; }
    return b;
}
static int curPermIdx() {
    array<int, 8> a{};
    for (int i = 0; i < C; i++) { int k = st[i]; int c = -1; for (int z = 0; z < C; z++) if (compOf[z] == k) c = z; a[i] = c; }
    return codeToIdx[codeOf(a)];
}
// 比べる紙を目標 t の制約に合う並びへ（比べる紙が重ねの一番上 C 枚にあるとき）
static double LAMC;
static void arrangeComps(int t) {
    int cur = curPermIdx();
    const int* adj = tadj[t];
    static vector<int> dist, par, pmv, q;
    dist.assign(NPERM, -1); par.assign(NPERM, -1); pmv.assign(NPERM, -1); q.resize(NPERM);
    int h = 0, tl = 0;
    dist[cur] = 0; q[tl++] = cur;
    int goal = -1; double best = 1e18; int bestd = 1 << 30;
    while (h < tl) {
        int p = q[h++];
        if (goal >= 0 && dist[p] > bestd + 2) break;
        if (permValid(p, adj)) {
            double sc = dist[p] + LAMC * permE[p];
            if (sc < best) { best = sc; goal = p; bestd = min(bestd, dist[p]); }
        }
        for (int e = 0; e < (int)trans[p].size(); e++) {
            int nx = trans[p][e][2];
            if (dist[nx] < 0) { dist[nx] = dist[p] + 1; par[nx] = p; pmv[nx] = e; q[tl++] = nx; }
        }
    }
    if (goal < 0) {
        // 合う並びがない（輪の残った組）: 破る制約が最少で、近い並び
        int bv = 1 << 30;
        for (int p = 0; p < NPERM; p++) {
            if (dist[p] < 0) continue;
            int v = 0;
            for (int x = 0; x < C; x++) v += __builtin_popcount(adj[x] & ~belowM[p][x]);
            v = v * 100 + dist[p];
            if (v < bv) { bv = v; goal = p; }
        }
    }
    if (goal == cur) return;
    vector<int> path;
    for (int p = goal; p != cur; p = par[p]) path.push_back(pmv[p]);
    reverse(path.begin(), path.end());
    int p = cur;
    for (int e : path) {
        auto tr = trans[p][e];
        mv(st[tr[0]], tr[1]);
        p = tr[2];
    }
}
// 束 b の先頭の位置（その束の紙で、重ねでいちばん上にあるもの）
static int bundleTop(int b) {
    for (int i = 0; i < (int)st.size(); i++) if (!isComp[st[i]] && home[st[i]] == b) return i;
    return -1;
}
// ビット bit の色を want にする（束の先頭の反転）
int RETSCORE = 1, FLIPSC = 1, DIGSC = 0; double DIG_ALT = 1.0, FS_ALT = 1.0, FS_W = 0.15; double RS_COL = 1.0, RS_ALT = 1.0, RS_W = 0.15;
double pw[K];
char isOut[K];
static void fixBit(int bit, int want) {
    for (int guard = 0; guard < 400; guard++) {
        int idx = -1;
        for (int i = 0; i < (int)st.size(); i++) if (pmask[st[i]] >> bit & 1) { idx = i; break; }
        if (idx < 0) { if (want == 0) return; fprintf(stderr, "no paper at bit %d\n", bit); return; }
        if ((int)(pblack[st[idx]] >> bit & 1) == want) return;
        int widx = -1;
        for (int i = idx + 1; i < (int)st.size(); i++) {
            int q = st[i];
            if ((pmask[q] >> bit & 1) && (int)(pblack[q] >> bit & 1) == want) { widx = i; break; }
        }
        if (widx < 0) { fprintf(stderr, "no right color at bit %d\n", bit); return; }
        int q = st[idx], k = rnk[bit];
        if (FLIPSC && k >= 0 && !isComp[q] && home[q] == k && home[st[widx]] == k) {
            // 沈める先を点で選ぶ: w より下の束 k の位置ごとに、上 2 枚の色と使われやすさで点をつける
            static int R[K]; int L = 0, iw = -1;
            for (int i = 0; i < (int)st.size(); i++) {
                int z = st[i];
                if (i == idx || isComp[z] || home[z] != k || isOut[z]) continue;
                if (i == widx) iw = L;
                R[L++] = i;
            }
            if (iw >= 0) {
                static double sufW[K + 1];
                sufW[L] = 0;
                for (int i = L - 1; i >= 0; i--) sufW[i] = sufW[i + 1] + pw[st[R[i]]];
                double best = 1e18; int bm = iw + 1;
                for (int m = iw + 1; m <= L; m++) {
                    int topc = (int)(pblack[st[R[0]]] >> bit & 1);
                    int secc = (m == 1) ? (int)(pblack[q] >> bit & 1) : (L >= 2 ? (int)(pblack[st[R[1]]] >> bit & 1) : -1);
                    double sc = (secc >= 0 && secc == topc) ? FS_ALT : 0;
                    sc += FS_W * (pw[q] * m + sufW[m]) + 0.01 * m;
                    if (sc < best) { best = sc; bm = m; }
                }
                int at = bm < L ? R[bm] : R[L - 1] + 1;  // R の位置は q を抜く前の添字
                mv(q, at - (idx < at ? 1 : 0));
                continue;
            }
        }
        mv(st[idx], widx);  // w の直下へ
    }
}

vector<int> outs;
double PNU;
int RETSLOT;
int STAY = 1, PLAN2 = 1;
// 束 k の先頭から、ビット hb[k] で want 色の紙が出るまでに沈める枚数（出ている紙は数えない）
static int flipCost(int k, int want) {
    int bit = hb[k], c = 0;
    for (int i = 0; i < (int)st.size(); i++) {
        int q = st[i];
        if (isComp[q] || home[q] != k || isOut[q]) continue;
        if ((int)(pblack[q] >> bit & 1) == want) return c;
        c++;
    }
    return 1000;
}
static int bundleTopIn(int k) {
    for (int i = 0; i < (int)st.size(); i++) { int q = st[i]; if (!isComp[q] && home[q] == k && !isOut[q]) return i; }
    return -1;
}
static int bundleCount(int k) {
    int c = 0;
    for (int q : st) if (!isComp[q] && home[q] == k && !isOut[q]) c++;
    return c;
}
static void fixDP(int mp, int t) {
    u64 d = display();
    int bad[64], wrong[64], fc[64], tp[64], cnt[64];
    static int bl[64][8];  // 束 i の上から 8 枚（主の紙を除く）
    for (int i = 0; i < H; i++) {
        int bit = hb[i];
        bad[i] = !(pmask[mp] >> bit & 1);
        wrong[i] = bad[i] && (((d ^ A[t]) >> bit) & 1);
        fc[i] = wrong[i] ? flipCost(i, A[t] >> bit & 1) : 0;
        int ti = bundleTopIn(i);
        tp[i] = ti >= 0 ? st[ti] : -1;
        cnt[i] = bundleCount(i);
    }
    double f[65]; int ch[64];
    f[H] = 0;
    for (int i = H - 1; i >= 0; i--) {
        f[i] = f[i + 1] + fc[i]; ch[i] = -1;
        for (int j = i; j < H; j++) {
            if (!bad[j] || tp[j] < 0 || cnt[j] < 2) continue;
            int x = tp[j];
            double c = 1 + PNU;
            bool ok = true;
            for (int k = i; k <= j && ok; k++) {
                if (!bad[k]) continue;
                int bit = hb[k];
                if (pmask[x] >> bit & 1) { if ((int)(pblack[x] >> bit & 1) != (int)(A[t] >> bit & 1)) ok = false; }
                else c += fc[k];
            }
            if (!ok) continue;
            if (c + f[j + 1] < f[i] - 1e-9) { f[i] = c + f[j + 1]; ch[i] = j; }
        }
    }
    for (int i = 0; i < H;) {
        if (ch[i] < 0) { if (wrong[i]) fixBit(hb[i], A[t] >> hb[i] & 1); i++; continue; }
        int j = ch[i], x = tp[j];
        int xi = posOf(x);
        int ti = bundleTopIn(i);  // 束 i の先頭の位置
        int dd = ti - (xi < ti ? 1 : 0);
        mv(x, dd);
        isOut[x] = 1; outs.insert(outs.begin(), x);  // 主の紙より後に戻す
        for (int k = i; k <= j; k++) if (bad[k] && !(pmask[x] >> hb[k] & 1) && wrong[k]) fixBit(hb[k], A[t] >> hb[k] & 1);
        i = j + 1;
    }
}


// ================= 第 2 段: 計画つきの 1 注文 =================
// 外に出ている紙（前の主の紙・範囲塗りの紙）ごとに「戻す / 範囲塗りに置き直す / そのまま残す」を、
// 束の一番上の紙の範囲塗りと反転と一緒に DP で選ぶ。

static u64 displayOf(const vector<int>& S) {
    u64 cov = 0, b = 0;
    for (int q : S) { u64 nb = pmask[q] & ~cov; b |= nb & pblack[q]; cov |= nb; if (cov == ~0ULL) break; }
    return b;
}
static void simMove(vector<int>& S, int k, int d) {
    for (int i = 0; i < (int)S.size(); i++) if (S[i] == k) { S.erase(S.begin() + i); break; }
    S.insert(S.begin() + d, k);
}
// x を自分の束へ戻す深さ（束の先頭。色が合わず、今の先頭の色が合えば 2 枚目。新しい主の束なら主の直下）
static int returnDepthOn(const vector<int>& S, const char* of, int x, int t, int mp) {
    int j = home[x], bit = hb[j];
    int want = A[t] >> bit & 1;
    int pi = -1;
    for (int i = 0; i < (int)S.size(); i++) if (S[i] == x) { pi = i; break; }
    if (j == home[mp] && x != mp) {
        for (int i = 0; i < (int)S.size(); i++) if (S[i] == mp) { int d = i + 1 - (pi < i ? 1 : 0); return d; }
    }
    bool covered = (pmask[mp] >> bit & 1) && x != mp;
    if (RETSCORE) {
        // 08yp の homeNp2 と同じ考え: 束の中の位置ごとに点をつけて最小の所へ
        static int pos[K]; int L = 0;
        for (int i = 0; i < (int)S.size(); i++) { int q = S[i]; if (i == pi || isComp[q] || home[q] != j || of[q]) continue; pos[L++] = i; }
        if (L > 0) {
            double best = 1e18; int bi = 0;
            double suf = 0;
            static double sufW[K + 1];
            sufW[L] = 0;
            for (int i = L - 1; i >= 0; i--) sufW[i] = sufW[i + 1] + pw[S[pos[i]]];
            (void)suf;
            for (int i = 0; i <= L; i++) {
                int topc = i == 0 ? (int)(pblack[x] >> bit & 1) : (int)(pblack[S[pos[0]]] >> bit & 1);
                int secc = i == 0 ? (int)(pblack[S[pos[0]]] >> bit & 1) : (i == 1 ? (int)(pblack[x] >> bit & 1) : (L >= 2 ? (int)(pblack[S[pos[1]]] >> bit & 1) : -1));
                double sc = 0;
                if (!covered && topc != want) sc += RS_COL;
                if (secc >= 0 && secc == topc) sc += RS_ALT;
                sc += RS_W * (pw[x] * i + sufW[i]);
                sc += 0.01 * i;
                if (sc < best) { best = sc; bi = i; }
            }
            int at = bi < L ? pos[bi] : pos[L - 1] + 1;
            return at - (pi < at ? 1 : 0);
        }
    }
    int top = -1;
    for (int i = 0; i < (int)S.size(); i++) { int q = S[i]; if (i == pi || isComp[q] || home[q] != j || of[q]) continue; top = i; break; }
    if (top < 0) {  // 束が空: 次の束の先頭の上
        for (int i = 0; i < (int)S.size(); i++) { int q = S[i]; if (i == pi || isComp[q] || of[q]) continue; if (home[q] > j) { top = i; break; } }
        if (top < 0) top = S.size();
        return top - (pi < top ? 1 : 0);
    }
    int d = top - (pi < top ? 1 : 0);
    if (!covered && (int)(pblack[x] >> bit & 1) != want && (int)(pblack[S[top]] >> bit & 1) == want) d++;
    return d;
}
static int firstInPlace(const vector<int>& S, const char* of, int k) {
    for (int i = 0; i < (int)S.size(); i++) { int q = S[i]; if (!isComp[q] && !of[q] && home[q] == k) return i; }
    return -1;
}
int PRW = 1, PRW2 = 1, PRW3 = 0, PRWMAXIT = 4;
double cRwDel = 0, cRw21 = 0, cRwTry = 0, cStuck = 0, cSkipMp = 0; int SKIPMP = 1;
double cRet2 = 0, cStay = 0, cRepaint = 0, cTopPaint = 0, cFlip2 = 0, cPile = 0;
int PILE = 1, PILEMAX = 3, PKMAX = 3;
double cPaintDig = 0;
double sTailB = 0, sHoleB = 0, sTailW = 0, sHoleW = 0;
double sWrong = 0, sBad = 0, sFlipN = 0, sFc1 = 0, sFc2 = 0, sIvBits = 0, sIvN = 0;
static void processOrder(int t, double& cComp, double& cDig, double& cBring, double& cFix, double& cPairOrd) {
    int mp = paperOf[t], b = home[mp];
    // 比べる紙より上に積んだ紙（前の主の紙など）: 新しい主の紙が 1 人用で、全部をその下に隠せるなら残す
    int firstComp = 0;
    while (firstComp < (int)st.size() && !isComp[st[firstComp]]) firstComp++;
    bool keepPile = false;
    if (PILE && firstComp > 0 && partnerOf[t] < 0 && firstComp <= PILEMAX + 1) {
        keepPile = true;
        for (int i = 0; i < firstComp; i++) {
            int y = st[i];
            if (y == mp) { if (i != 0) { keepPile = false; break; } continue; }  // 主の紙が一番上なら、そのまま使う
            if (home[y] >= b) { keepPile = false; break; }
        }
        if (keepPile && st[0] != mp && firstComp > PILEMAX) keepPile = false;
    }
    static char inPile[K];
    memset(inPile, 0, K);
    if (keepPile) {
        for (int i = 0; i < firstComp; i++) inPile[st[i]] = 1;
        // 積んだ紙に隠れて見えない外の紙は、新しい主の紙の下でも隠れたまま: この注文は残す
        for (int i = firstComp; i < (int)st.size(); i++) if (isOut[st[i]] && !visibleAt(i)) inPile[st[i]] = 1;
    }
    vector<int> ol;
    {
        // 見えていない外の紙はこの注文では扱わない（書き換えのあとに埋もれた紙を動かそうとしないため）
        u64 cv = 0;
        for (int q : st) { bool vis = (pmask[q] & ~cv) != 0; cv |= pmask[q]; (void)vis; if (isOut[q] && !inPile[q]) ol.push_back(q); }
    }
    bool topIsOut = !keepPile && !isComp[st[0]] && isOut[st[0]];
    if (keepPile) cPile += firstComp;
    // 外の紙の今の区間（すぐ下の束の rank 〜 自分の rank）
    int oI0[K];
    for (int x : ol) {
        int pi = posOf(x), i0 = H;
        if (pi < firstComp) i0 = -1;  // 比べる紙より上: 残せない（前のビットを塞ぐ）
        else for (int i = pi + 1; i < (int)st.size(); i++) { int q = st[i]; if (!isComp[q] && !isOut[q]) { i0 = home[q]; break; } }
        oI0[x] = i0;
    }
    // S: すべて戻した重ね
    vector<int> S = st;
    static char of[K];
    memcpy(of, isOut, K);
    for (int x : ol) { int d = returnDepthOn(S, of, x, t, mp); simMove(S, x, d); of[x] = 0; }
    vector<int> S2 = S;
    simMove(S2, mp, 0);
    u64 disp = displayOf(S2);
    int bad[64], wrong[64], fc[64], tp[64], cnt[64];
    static int bl[64][8];  // 束 i の上から 8 枚（主の紙を除く）
    for (int i = 0; i < H; i++) {
        int bit = hb[i];
        bad[i] = !(pmask[mp] >> bit & 1);
        wrong[i] = bad[i] && (((disp ^ A[t]) >> bit) & 1);
        // 反転の手数: 束 i の先頭から、要る色の紙までの枚数（主の紙は数えない）
        int c = 0, want = A[t] >> bit & 1; fc[i] = 1000;
        tp[i] = -1; cnt[i] = 0;
        for (int q : S) {
            if (isComp[q] || home[q] != i || q == mp) continue;
            if (tp[i] < 0) tp[i] = q;
            if (cnt[i] < 8) bl[i][cnt[i]] = q;
            cnt[i]++;
            if (fc[i] == 1000) { if ((int)(pblack[q] >> bit & 1) == want) fc[i] = c; else c++; }
        }
        if (!wrong[i]) fc[i] = 0;
    }
    // 区間の点
    auto ivCost = [&](int x, int i, int j, double base) -> double {
        double c = base;
        for (int k = i; k <= j; k++) {
            if (!bad[k]) continue;
            int bit = hb[k];
            if (pmask[x] >> bit & 1) { if ((int)(pblack[x] >> bit & 1) != (int)(A[t] >> bit & 1)) return 1e18; }
            else c += fc[k];
        }
        return c;
    };
    auto overlapsOther = [&](int x, int i, int j) -> bool {
        for (int y : ol) {
            if (y == x) continue;
            int a = oI0[y] < 0 ? 0 : oI0[y], bb = home[y];
            if (!(j < a || bb < i)) return true;
        }
        return false;
    };
    double f[65];
    int chJ[64], chX[64], chKind[64], chK[64];  // kind 0: 束の上から chK 枚目 1: 置き直し 2: 残す
    f[H] = 0;
    for (int i = H - 1; i >= 0; i--) {
        f[i] = f[i + 1] + fc[i]; chJ[i] = -1;
        for (int j = i; j < H; j++) {
            if (i <= b && b <= j) continue;  // 主の取っ手のビットを塞がない
            // 束 j の上から k 枚目の紙（上の k 枚をその下へ沈めてから使う）
            if (bad[j]) for (int k = 0; k < PKMAX && k < 8 && k + 1 < cnt[j]; k++) {
                double c = ivCost(bl[j][k], i, j, 1 + k + PNU);
                if (c + f[j + 1] < f[i] - 1e-9) { f[i] = c + f[j + 1]; chJ[i] = j; chX[i] = bl[j][k]; chKind[i] = 0; chK[i] = k; }
            }
            for (int x : ol) {
                if (home[x] != j || x == mp) continue;
                if (!overlapsOther(x, i, j)) {
                    double c = ivCost(x, i, j, PNU);
                    if (c + f[j + 1] < f[i] - 1e-9) { f[i] = c + f[j + 1]; chJ[i] = j; chX[i] = x; chKind[i] = 1; }
                }
                if (STAY && oI0[x] == i) {
                    double c = ivCost(x, i, j, PNU - 1);
                    if (c + f[j + 1] < f[i] - 1e-9) { f[i] = c + f[j + 1]; chJ[i] = j; chX[i] = x; chKind[i] = 2; }
                }
            }
        }
    }
    for (int i = 0; i < H; i++) { sBad += bad[i]; sWrong += wrong[i]; if (bad[i]) { if (i > b) sTailB++; else sHoleB++; if (wrong[i]) { if (i > b) sTailW++; else sHoleW++; } } }
    // 決めた区間
    vector<array<int, 4>> ivs;  // (i, j, x, kind)
    static char decided[K];
    for (int x : ol) decided[x] = 0;
    for (int i = 0; i < H;) {
        if (chJ[i] < 0) { i++; continue; }
        ivs.push_back({i, chJ[i], chX[i], chKind[i]});
        { int nb = 0; for (int k = i; k <= chJ[i]; k++) if (wrong[k] && (pmask[chX[i]] >> hb[k] & 1)) nb++; sIvBits += nb; sIvN++; }
        if (chKind[i] >= 1) decided[chX[i]] = chKind[i];
        i = chJ[i] + 1;
    }
    PHASE = "outs";
    DBG_T = t; DBG_MP = mp; DBG_KEEP = keepPile; DBG_D0 = ol.empty() ? -9 : decided[ol[0]];
    // 実行 1: 外の紙（上から順に）
    size_t o0 = ops.size();
    for (int x : ol) {
        if (decided[x] == 2) { cStay++; continue; }
        if (decided[x] == 1) {
            if (PRW && !visibleAt(posOf(x))) { cStuck++; continue; }
            int i = -1;
            for (auto& v : ivs) if (v[2] == x) i = v[0];
            int xi = posOf(x);
            int ti = firstInPlace(st, isOut, i);
            if (ti < 0) ti = st.size();
            mv(x, ti - (xi < ti ? 1 : 0));
            cRepaint++;
            continue;
        }
        if (SKIPMP && x == mp && visibleAt(posOf(x))) {
            int fc2 = 0; while (fc2 < (int)st.size() && !isComp[st[fc2]]) fc2++;
            bool okc = partnerOf[t] < 0 || posOf(x) > fc2;  // 組の目標なら、比べる紙の並べ替えの邪魔にならない所（比べる紙より下）にあるときだけ
            bool okb = none_of(ol.begin(), ol.end(), [&](int y) { return y != mp && home[y] == b; });
            if (okc && okb) { cSkipMp++; continue; }
        }
        if (PRW && !visibleAt(posOf(x))) { cStuck++; continue; }  // 先に戻した紙に覆われた: この注文は残す
        int d = returnDepthOn(st, isOut, x, t, mp);
        mv(x, d);
        isOut[x] = 0;
        cRet2++;
    }
    size_t o1 = ops.size();
    PHASE = "comps";
    // 実行 2: 比べる紙
    if (partnerOf[t] >= 0) { arrangeComps(t); cPairOrd++; }
    size_t o2 = ops.size();
    PHASE = "dig";
    // 実行 3: 主の紙を掘り出して一番上へ
    if (!(st[0] == mp)) {
        int top = firstInPlace(st, isOut, b), pi = posOf(mp);
        int moved = 0;
        while (top >= 0 && top < pi) {
            int qk = st[top];
            if (DIGSC) {
                // 主の紙より下の束 b の位置ごとに、使われやすさで点をつける（主の紙は出ていく）
                static int R[K]; int L = 0, im = -1;
                for (int i = 0; i < (int)st.size(); i++) {
                    int z = st[i];
                    if (i == top || isComp[z] || home[z] != b || isOut[z]) continue;
                    if (z == mp) im = L;
                    R[L++] = i;
                }
                static double sufW[K + 1];
                sufW[L] = 0;
                for (int i = L - 1; i >= 0; i--) sufW[i] = sufW[i + 1] + (st[R[i]] == mp ? 0 : pw[st[R[i]]]);
                double best = 1e18; int bm = im + 1;
                int bitb = hb[b];
                for (int m = im + 1; m <= L; m++) {
                    double sc = RS_W * (pw[qk] * (m - 1) + sufW[m]) + 0.01 * m;
                    // 主の紙が出ていった後の束 b の上 2 枚（R から mp を除き、qk を m に入れた並び）
                    int c0 = -1, c1 = -1, got = 0;
                    for (int z = 0; z <= L && got < 2; z++) {
                        int pp = -1;
                        if (z == m) pp = qk;
                        if (pp < 0 && z < L) { int zz = st[R[z]]; if (zz != mp) pp = zz; }
                        if (z == m && z < L) {  // qk の後に R[z] も続く
                            int cc = (int)(pblack[qk] >> bitb & 1);
                            if (got == 0) c0 = cc; else c1 = cc;
                            got++;
                            int zz = st[R[z]];
                            if (zz != mp && got < 2) { c1 = (int)(pblack[zz] >> bitb & 1); got++; }
                            continue;
                        }
                        if (pp < 0) continue;
                        int cc = (int)(pblack[pp] >> bitb & 1);
                        if (got == 0) c0 = cc; else c1 = cc;
                        got++;
                    }
                    if (got == 2 && c0 == c1) sc += DIG_ALT;
                    if (sc < best) { best = sc; bm = m; }
                }
                int at = bm < L ? R[bm] : R[L - 1] + 1;
                mv(qk, at - (top < at ? 1 : 0));
            } else mv(qk, (pi - 1) + 1 + moved);
            moved++;
            top = firstInPlace(st, isOut, b); pi = posOf(mp);
        }
        size_t o3 = ops.size();
        mv(mp, 0);
        cDig += o3 - o2; cBring += 1;
    }
    isOut[mp] = 1;
    PHASE = "fix";
    // 実行 4: 束の先頭の範囲塗りと反転
    size_t o4 = ops.size();
    vector<char> inIv(H, 0);
    for (auto& v : ivs) for (int k = v[0]; k <= v[1]; k++) inIv[k] = 1;
    int vi = 0;
    for (int i = 0; i < H;) {
        if (vi < (int)ivs.size() && ivs[vi][0] == i) {
            auto v = ivs[vi++];
            int x = v[2];
            if (v[3] == 0) {
                // x より上にある束 j の紙を x の下へ沈める
                int j = v[1], moved = 0;
                for (int g = 0; g < 8; g++) {
                    int top = firstInPlace(st, isOut, j), xi0 = posOf(x);
                    if (top < 0 || top >= xi0) break;
                    mv(st[top], (xi0 - 1) + 1 + moved);
                    moved++;
                    cPaintDig++;
                }
                int xi = posOf(x);
                int ti = firstInPlace(st, isOut, i);
                if (ti < 0) ti = st.size();
                mv(x, ti - (xi < ti ? 1 : 0));
                isOut[x] = 1;
                cTopPaint++;
            }
            for (int k = v[0]; k <= v[1]; k++) if (bad[k] && !(pmask[x] >> hb[k] & 1)) fixBit(hb[k], A[t] >> hb[k] & 1);
            i = v[1] + 1;
            continue;
        }
        if (bad[i]) { size_t z = ops.size(); fixBit(hb[i], A[t] >> hb[i] & 1); cFlip2 += ops.size() - z; if (ops.size() > z) { sFlipN++; if (ops.size() - z == 1) sFc1++; else sFc2++; } }
        i++;
    }
    cComp += o2 - o1;
    cFix += ops.size() - o4;
    (void)o0;
    outs.clear();
    for (int q : st) if (isOut[q]) outs.push_back(q);
}

// ================= 第 3 段（計画の探索）: 手の列の書き換え =================
// 1 注文の手の列を、始めの重ね S0 から動かし直して、
//   (a) 1 手を消しても表示が目標になる → 消す
//   (b) 2 手を消して、最後に 1 手（見えている紙 k を深さ d へ）を足すと表示が目標になる → 2 手を 1 手に
// を試す。点は「手数 + PNU × 外の紙の数」。外の紙は、書き換えたあとの重ねから
// 「比べる紙より上の紙」と「比べる紙より下で、束の並び（home の広義単調増加の最長列）から外れた紙」として数え直す。
double PRW_TL = 1.78, RWPNU = 1.0;
int PVAR = 1;
//                 0    1    2    3    4    5    6    7
double VPNU[8] = {0.7, 0.7, 0.7, 0.7, 0.7, 0.5, 0.9, 0.7};
int VPK[8] = {3, 3, 3, 3, 3, 3, 3, 1}, VSTAY[8] = {1, 1, 1, 1, 1, 1, 1, 1}, VPILE[8] = {1, 1, 1, 1, 1, 1, 1, 0};
double VRSW[8] = {1, 2.5, 0.4, 1, 1, 1, 1, 1}, VFSW[8] = {1, 1, 1, 2.5, 0.4, 1, 1, 1}, VALT[8] = {1, 1, 1, 1, 1, 1, 1, 1};
double cVarPick[8];
// 手を順に動かす。見えない紙を動かす手があれば false
static bool simOps(const vector<int>& S0, const vector<pair<int, int>>& O, const vector<char>& skip, vector<int>& S) {
    S = S0;
    for (int e = 0; e < (int)O.size(); e++) {
        if (!skip.empty() && skip[e]) continue;
        int k = O[e].first, d = O[e].second;
        u64 cov = 0; int pi = -1;
        for (int i = 0; i < (int)S.size(); i++) { if (S[i] == k) { pi = i; break; } cov |= pmask[S[i]]; }
        if (pi < 0 || !(pmask[k] & ~cov)) return false;
        S.erase(S.begin() + pi);
        if (d > (int)S.size()) d = S.size();
        S.insert(S.begin() + d, k);
    }
    return true;
}
// 書き換え後の重ねの外の紙の印を数え直す。比べる紙が続いていなければ -1
static int outFlags(const vector<int>& S, char* of) {
    int n = S.size(), fcp = -1;
    for (int i = 0; i < n; i++) if (isComp[S[i]]) { fcp = i; break; }
    if (fcp < 0) return -1;
    for (int i = fcp; i < fcp + C; i++) if (i >= n || !isComp[S[i]]) return -1;
    int cnt = 0;
    for (int i = 0; i < fcp; i++) { of[S[i]] = 1; cnt++; }
    // 比べる紙より下: home の広義単調増加の最長列（忍耐ソート、同じ値は後ろへ）
    int m = n - fcp - C;
    static int tailIdx[K + 1], prevIdx[K], tailVal[K + 1];
    int L = 0;
    for (int z = 0; z < m; z++) {
        int i = fcp + C + z, v = home[S[i]];
        int lo = 0, hi = L;
        while (lo < hi) { int mid = (lo + hi) / 2; if (tailVal[mid] <= v) lo = mid + 1; else hi = mid; }
        prevIdx[z] = lo > 0 ? tailIdx[lo - 1] : -1;
        tailIdx[lo] = z; tailVal[lo] = v;
        if (lo == L) L++;
    }
    static char inL[K];
    for (int z = 0; z < m; z++) inL[z] = 0;
    for (int z = L > 0 ? tailIdx[L - 1] : -1; z >= 0; z = prevIdx[z]) inL[z] = 1;
    for (int z = 0; z < m; z++) { int q = S[fcp + C + z]; of[q] = (inL[z] || !pmask[q]) ? 0 : 1; if (of[q]) cnt++; }
    // 比べる紙より下の外の紙は見えていること（次の注文で戻せるように）
    u64 cv = 0;
    for (int i = 0; i < n; i++) {
        int q = S[i];
        if (i >= fcp + C && of[q] && !(pmask[q] & ~cv)) return -1;
        cv |= pmask[q];
    }
    return cnt;
}
// 重ね S（見えている紙 k を動かす）に 1 手足して表示を T にする (k, d) を探す。見つかれば true
static bool findFixMove(const vector<int>& S, u64 T, int& bk, int& bd, char* ofTmp, int& bestOut) {
    int n = S.size();
    u64 disp = displayOf(S);
    u64 M0 = disp ^ T;
    if (!M0) return false;
    bool found = false; bestOut = 1 << 30;
    static u64 pcv[K + 1];
    vector<int> S2; S2.reserve(n);
    u64 cov = 0;
    for (int idx = 0; idx < n; idx++) {
        int k = S[idx];
        u64 vis = pmask[k] & ~cov;
        cov |= pmask[k];
        if (!vis) continue;
        // k を抜いた重ね
        S2.assign(S.begin(), S.end()); S2.erase(S2.begin() + idx);
        u64 Dp = displayOf(S2);
        u64 need = Dp ^ T;
        if (need & ~pmask[k]) continue;
        u64 mism = (pblack[k] ^ T) & pmask[k];
        if (need & mism) continue;
        pcv[0] = 0;
        for (int i = 0; i < n - 1; i++) pcv[i + 1] = pcv[i] | pmask[S2[i]];
        for (int d = 0; d < n; d++) {
            u64 V = pmask[k] & ~pcv[d];
            if (need & ~V) break;
            if (mism & V) continue;
            // 候補 (k, d)
            vector<int> S3 = S2; S3.insert(S3.begin() + d, k);
            int oc = outFlags(S3, ofTmp);
            if (oc < 0) continue;
            if (oc < bestOut || (oc == bestOut && d > bd && bk == k)) { bestOut = oc; bk = k; bd = d; found = true; }
        }
    }
    return found;
}
static void processOrder(int t, double& cComp, double& cDig, double& cBring, double& cFix, double& cPairOrd);
int DRYN = 24; double cDryReject = 0, cFallback = 0;
static bool dryRunOK(int tcur) {
    vector<int> st0 = st; vector<pair<int, int>> ops0 = ops; vector<int> outs0 = outs;
    static char of0[K]; memcpy(of0, isOut, K);
    bool ok = true;
    double d0, d1, d2, d3, d4;
    unsigned h = 2166136261u ^ (unsigned)(tcur * 7919 + q0dbg * 104729);
    for (int z = 0; z < DRYN && ok; z++) {
        h = h * 1664525u + 1013904223u;
        int t2 = (int)((h >> 8) % P);
        st = st0; ops.clear(); outs = outs0; memcpy(isOut, of0, K);
        bool sv = SOFT; SOFT = true; SOFTFAIL = false;
        processOrder(t2, d0, d1, d2, d3, d4);
        if (SOFTFAIL || display() != A[t2]) ok = false;
        SOFT = sv; SOFTFAIL = false;
    }
    st = st0; ops = ops0; outs = outs0; memcpy(isOut, of0, K);
    return ok;
}
static void rewriteOrder(const vector<int>& S0, int t) {
    u64 T = A[t];
    static char of[K], ofb[K], ofT[K];
    vector<int> S;
    for (int it = 0; it < PRWMAXIT; it++) {
        if (elapsed() > PRW_TL) return;
        int n = ops.size();
        int baseOut = outFlags(st, ofb);
        if (baseOut < 0) return;
        double base = n + RWPNU * baseOut;
        double best = base - 1e-9; vector<pair<int, int>> bestOps; bool got = false;
        vector<char> skip(n, 0);
        // (a) 1 手を消す
        for (int e = 0; e < n; e++) {
            skip[e] = 1; cRwTry++;
            if (simOps(S0, ops, skip, S) && displayOf(S) == T) {
                int oc = outFlags(S, of);
                if (oc >= 0 && n - 1 + RWPNU * oc < best) {
                    best = n - 1 + RWPNU * oc; got = true;
                    bestOps.clear(); for (int f = 0; f < n; f++) if (!skip[f]) bestOps.push_back(ops[f]);
                }
            }
            skip[e] = 0;
        }
        // (b) 2 手を消して 1 手を足す（2 手を消すだけも）
        if (PRW2 && !got) {
            for (int e1 = 0; e1 < n && !got; e1++) {
                for (int e2 = e1 + 1; e2 < n; e2++) {
                    skip[e1] = skip[e2] = 1; cRwTry++;
                    bool ok = simOps(S0, ops, skip, S);
                    if (ok) {
                        u64 dsp = displayOf(S);
                        if (dsp == T) {
                            int oc = outFlags(S, of);
                            if (oc >= 0 && n - 2 + RWPNU * oc < best) {
                                best = n - 2 + RWPNU * oc; got = true;
                                bestOps.clear(); for (int f = 0; f < n; f++) if (!skip[f]) bestOps.push_back(ops[f]);
                            }
                        } else if (pc(dsp ^ T) <= 6) {
                            int bk = -1, bd = -1, bo = 0;
                            if (findFixMove(S, T, bk, bd, ofT, bo) && n - 1 + RWPNU * bo < best) {
                                best = n - 1 + RWPNU * bo; got = true;
                                bestOps.clear(); for (int f = 0; f < n; f++) if (!skip[f]) bestOps.push_back(ops[f]);
                                bestOps.push_back({bk, bd});
                            }
                        }
                    }
                    skip[e1] = skip[e2] = 0;
                }
            }
        }
        // (c) 3 手を消して 1 手を足す（3 手を消すだけも）
        if (PRW3 && !got && elapsed() < PRW_TL) {
            for (int e1 = 0; e1 < n && !got; e1++) for (int e2 = e1 + 1; e2 < n && !got; e2++) for (int e3 = e2 + 1; e3 < n; e3++) {
                skip[e1] = skip[e2] = skip[e3] = 1; cRwTry++;
                if (simOps(S0, ops, skip, S)) {
                    u64 dsp = displayOf(S);
                    if (dsp == T) {
                        int oc = outFlags(S, of);
                        if (oc >= 0 && n - 3 + RWPNU * oc < best) {
                            best = n - 3 + RWPNU * oc; got = true;
                            bestOps.clear(); for (int f = 0; f < n; f++) if (!skip[f]) bestOps.push_back(ops[f]);
                        }
                    } else if (pc(dsp ^ T) <= 6) {
                        int bk = -1, bd = -1, bo = 0;
                        if (findFixMove(S, T, bk, bd, ofT, bo) && n - 2 + RWPNU * bo < best) {
                            best = n - 2 + RWPNU * bo; got = true;
                            bestOps.clear(); for (int f = 0; f < n; f++) if (!skip[f]) bestOps.push_back(ops[f]);
                            bestOps.push_back({bk, bd});
                        }
                    }
                }
                skip[e1] = skip[e2] = skip[e3] = 0;
                if (got) break;
            }
        }
        if (!got) return;
        if (getenv("A_CHK")) { fprintf(stderr, "[order %d] rewrite %d -> %d ops:", q0dbg, n, (int)bestOps.size()); for (auto& o : ops) fprintf(stderr, " %d>%d", o.first, o.second); fprintf(stderr, " | new:"); for (auto& o : bestOps) fprintf(stderr, " %d>%d", o.first, o.second); fprintf(stderr, "\n"); }
        vector<pair<int, int>> keepOps = ops; vector<int> keepSt = st; vector<int> keepOuts = outs;
        static char keepOut[K]; memcpy(keepOut, isOut, K);
        ops = bestOps;
        simOps(S0, ops, vector<char>(), S);
        st = S;
        outFlags(st, isOut);
        outs.clear();
        for (int q : st) if (isOut[q]) outs.push_back(q);
        // 次の注文を何通りか試しに計画して、どれも正しく作れるかを確かめる（作れなければ書き換えを捨てる）
        if (DRYN > 0 && !dryRunOK(t)) {
            ops = keepOps; st = keepSt; outs = keepOuts; memcpy(isOut, keepOut, K);
            cDryReject++;
            return;
        }
        cRw21 += 1;
    }
}

// 次の状態の価値（小さいほどよい）: 外の紙 + 掘り出しの見込み + 束の上 2 枚が同じ色 + 比べる紙の並び
double SV_OUT = 1.0, SV_DIG = 1.0, SV_ALT = 0.3, SV_C = 0.5;
static double stateValue() {
    double v = 0;
    int oc = 0; for (int q : st) if (isOut[q] && pmask[q]) oc++;
    v += SV_OUT * oc;
    // 束ごと: 束の中の位置 × 使われやすさ（1 注文あたりの掘り出しの見込み）、上 2 枚の色
    static int seen[64], c0[64], c1[64];
    for (int i = 0; i < H; i++) { seen[i] = 0; c0[i] = c1[i] = -1; }
    double dig = 0;
    for (int q : st) {
        if (isComp[q] || isOut[q] || !pmask[q] || home[q] >= H) continue;
        int b = home[q], r = seen[b]++;
        dig += pw[q] * r;
        int c = (int)(pblack[q] >> hb[b] & 1);
        if (r == 0) c0[b] = c; else if (r == 1) c1[b] = c;
    }
    v += SV_DIG * dig / P;
    for (int i = 0; i < H; i++) if (c1[i] >= 0 && c0[i] == c1[i]) v += SV_ALT;
    // 比べる紙の並び
    {
        int fcp = 0; while (fcp < (int)st.size() && !isComp[st[fcp]]) fcp++;
        bool ok = fcp + C <= (int)st.size();
        array<int, 8> a{};
        for (int i = 0; i < C && ok; i++) { int k = st[fcp + i]; if (!isComp[k]) { ok = false; break; } int c = -1; for (int z = 0; z < C; z++) if (compOf[z] == k) c = z; a[i] = c; }
        if (ok) { int pi = codeToIdx[codeOf(a)]; if (pi >= 0) v += SV_C * permE[pi]; }
    }
    return v;
}

int main() {
    T0 = chrono::steady_clock::now();
    rng = RNG(envi("A_SEED", 1) * 0x9E3779B97F4A7C15ULL + 12345);
    int n, k, p, r;
    if (scanf("%d %d %d %d", &n, &k, &p, &r) != 4) return 0;
    for (int i = 0; i < P; i++) {
        char s[80];
        scanf("%s", s);
        u64 x = 0;
        for (int j = 0; j < N; j++) if (s[j] == '1') x |= 1ULL << j;
        A[i] = x;
    }
    design();
    buildPerms();
    PNU = envd("A_PNU", 0.7);
    LAMC = envd("A_LAMC", 0.5); CMDP = envi("A_CMDP", 0); CMDP_TL = envd("A_CMDPTL", 1.6);
    {
        vector<int> pt;
        for (int t = 0; t < P; t++) if (partnerOf[t] >= 0) pt.push_back(t);
        buildPermValue(pt, tadj);
    }
    RETSLOT = envi("A_RETSLOT", 0);
    SKIPMP = envi("A_SKIPMP", 1); DRYN = envi("A_DRYN", 24);
    DUMP = envi("A_DUMP", 0); DUMP0 = envi("A_DUMP0", 100);
    PRW = envi("A_PRW", 1); PRW2 = envi("A_PRW2", 1); PRW3 = envi("A_PRW3", 0); PRWMAXIT = envi("A_PRWIT", 4); PRW_TL = envd("A_PRWTL", 1.78); RWPNU = envd("A_RWPNU", 1.0); PVAR = envi("A_PVAR", 1); SV_OUT = envd("A_SVOUT", 1.0); SV_DIG = envd("A_SVDIG", 1.0); SV_ALT = envd("A_SVALT", 0.3); SV_C = envd("A_SVC", 0.5);
    STAY = envi("A_STAY", 1); PLAN2 = envi("A_PLAN2", 1);
    PILE = envi("A_PILE", 1); PILEMAX = envi("A_PILEMAX", 3); PKMAX = envi("A_PKMAX", 3);
    RETSCORE = envi("A_RETSCORE", 1); FLIPSC = envi("A_FLIPSC", 1); DIGSC = envi("A_DIGSC", 0); DIG_ALT = envd("A_DIGALT", 1.0); FS_ALT = envd("A_FSALT", 1.0); FS_W = envd("A_FSW", 0.15); RS_COL = envd("A_RSCOL", 1.0); RS_ALT = envd("A_RSALT", 1.0); RS_W = envd("A_RSW", 0.15);
    for (int k = 0; k < K; k++) pw[k] = 0;
    for (int t = 0; t < P; t++) pw[paperOf[t]] += 1;
    for (int i = 0; i < K; i++) {
        char s[N + 1];
        for (int j = 0; j < N; j++) s[j] = (pmask[i] >> j & 1) ? ((pblack[i] >> j & 1) ? '1' : '0') : '.';
        s[N] = 0;
        printf("%s\n", s);
    }
    fflush(stdout);
    st.resize(K);
    iota(st.begin(), st.end(), 0);
    long totalOps = 0;
    int errors = 0;
    double cHole = 0, cTail = 0, cDigBySize[20] = {0}, cDigN[20] = {0};
    double cRet = 0, cComp = 0, cDig = 0, cBring = 0, cFix = 0, cBad = 0, cWrong = 0, cPairOrd = 0;
    for (int q = 0; q < R; q++) {
        q0dbg = q;
        if (DUMP && q >= DUMP0 && q < DUMP0 + 8) { int tt0; (void)tt0; }
        int t;
        if (scanf("%d", &t) != 1) return 0;
        if (t < 0) return 0;
        ops.clear();
        int mp = paperOf[t];
        if (DUMP && q >= DUMP0 && q < DUMP0 + 8) { fprintf(stderr, "order %d: t=%d mp=%d(h%d) pair=%d  top:", q, t, mp, home[mp], partnerOf[t]); for (int z = 0; z < 10; z++) fprintf(stderr, " %d(%s%d%s)", st[z], isComp[st[z]] ? "c" : "h", isComp[st[z]] ? 0 : home[st[z]], isOut[st[z]] ? "*" : ""); fprintf(stderr, "\n"); }
        if (PLAN2) {
            vector<int> st0 = st;
            if (PVAR > 1) {
                // 計画の候補: つまみを変えた processOrder を何通りか実際に動かし、「手数 + RWPNU × 外の紙」で選ぶ
                static char of0[K], ofBest[K], ofTmp2[K];
                memcpy(of0, isOut, K);
                vector<int> outs0 = outs;
                double bestSc = 1e18; vector<int> bestSt; vector<pair<int, int>> bestOps; vector<int> bestOuts; int bestV = 0;
                double sPNU = PNU; int sPK = PKMAX, sSTAY = STAY, sPILE = PILE; double sRSW = RS_W, sFSW = FS_W, sRSA = RS_ALT, sFSA = FS_ALT; int sSKIP = SKIPMP;
                for (int v = 0; v < PVAR; v++) {
                    st = st0; ops.clear(); memcpy(isOut, of0, K); outs = outs0;
                    PNU = VPNU[v]; PKMAX = VPK[v]; STAY = VSTAY[v]; PILE = VPILE[v]; RS_W = sRSW * VRSW[v]; FS_W = sFSW * VFSW[v]; RS_ALT = sRSA * VALT[v]; FS_ALT = sFSA * VALT[v];
                    double d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0;
                    SOFT = true; SOFTFAIL = false;
                    if (v > 0) SKIPMP = 0;  // 主の紙を戻さずに使う工夫は候補 0 だけ
                    processOrder(t, d0, d1, d2, d3, d4);
                    SKIPMP = sSKIP;
                    double sc = ops.size() + stateValue() + 1e-6 * v;
                    if (display() != A[t] || SOFTFAIL) sc += 1e9;
                    SOFT = false; SOFTFAIL = false;
                    if (sc < bestSc) { bestSc = sc; bestSt = st; bestOps = ops; memcpy(ofBest, isOut, K); bestOuts = outs; bestV = v; }
                }
                PNU = sPNU; PKMAX = sPK; STAY = sSTAY; PILE = sPILE; RS_W = sRSW; FS_W = sFSW; RS_ALT = sRSA; FS_ALT = sFSA;
                st = bestSt; ops = bestOps; memcpy(isOut, ofBest, K); outs = bestOuts;
                cVarPick[bestV]++;
                (void)ofTmp2;
            } else {
                // 試しに計画して（見えない紙を動かす手があれば失敗）、だめなら主の紙を戻さずに使う工夫を切ってやり直す
                static char ofS[K]; memcpy(ofS, isOut, K); vector<int> outsS = outs;
                SOFT = true; SOFTFAIL = false;
                processOrder(t, cComp, cDig, cBring, cFix, cPairOrd);
                bool bad = SOFTFAIL || display() != A[t];
                SOFT = false; SOFTFAIL = false;
                if (bad) {
                    cFallback++;
                    st = st0; ops.clear(); memcpy(isOut, ofS, K); outs = outsS;
                    int sk = SKIPMP; SKIPMP = 0;
                    processOrder(t, cComp, cDig, cBring, cFix, cPairOrd);
                    SKIPMP = sk;
                }
            }
            if (PRW) { size_t n0 = ops.size(); rewriteOrder(st0, t); cRwDel += n0 - ops.size();
                if (getenv("A_CHK")) {
                    int fcp = 0; while (fcp < (int)st.size() && !isComp[st[fcp]]) fcp++;
                    u64 cv = 0;
                    for (int i = 0; i < (int)st.size(); i++) { int q = st[i]; if (i >= fcp + C && isOut[q] && pmask[q] && !(pmask[q] & ~cv)) fprintf(stderr, "order %d: hidden out paper %d (h%d) at %d, rewritten=%d\n", q0dbg, q, home[q], i, (int)(n0 != ops.size())); cv |= pmask[q]; }
                }
            }
            if (getenv("A_REPLAYCNT")) {
                static double canDel = 0;
                for (int e = 0; e < (int)ops.size(); e++) {
                    vector<int> S = st0;
                    bool ok = true;
                    for (int f2 = 0; f2 < (int)ops.size() && ok; f2++) {
                        if (f2 == e) continue;
                        int k2 = ops[f2].first, d2 = ops[f2].second;
                        u64 cov = 0; int pi = -1;
                        for (int i = 0; i < (int)S.size(); i++) { if (S[i] == k2) { pi = i; break; } cov |= pmask[S[i]]; }
                        if (!(pmask[k2] & ~cov)) { ok = false; break; }
                        S.erase(S.begin() + pi);
                        if (d2 > (int)S.size()) d2 = S.size();
                        S.insert(S.begin() + d2, k2);
                    }
                    if (ok && displayOf(S) == A[t]) canDel++;
                }
                if (q == R - 1) fprintf(stderr, "deletable single ops per order %.3f\n", canDel / R);
            }
        } else {
        // 1. 外に出ている紙（前の主の紙・範囲塗りの紙）を自分の束の先頭か 2 枚目へ戻す
        while (!outs.empty()) {
            int prev = outs.back(); outs.pop_back();
            int b = home[prev];
            int bit = hb[b];
            int want = A[t] >> bit & 1;
            bool covered = (pmask[mp] >> bit & 1) && prev != mp;
            int pi = posOf(prev);
            int top = -1, slot = -1, last = -1;
            for (int i = 0; i < (int)st.size(); i++) {
                int q = st[i];
                if (i == pi || isComp[q] || home[q] != b || isOut[q]) continue;
                if (top < 0) top = i;
                last = i;
                if (slot < 0 && RETSLOT && prio[q] > prio[prev]) slot = i;
            }
            if (!RETSLOT) slot = top;
            if (slot < 0) slot = last + 1;
            int d = slot - (pi < slot ? 1 : 0);
            if (slot == top && !covered && (int)(pblack[prev] >> bit & 1) != want && (int)(pblack[st[top]] >> bit & 1) == want) d++;  // 2 枚目へ
            mv(prev, d);
            isOut[prev] = 0;
        }
        size_t o1 = ops.size();
        // 2. 比べる紙を並べる
        if (partnerOf[t] >= 0) { arrangeComps(t); cPairOrd++; }
        size_t o2 = ops.size();
        // 3. 主の紙を掘り出して一番上へ
        if (st[0] == mp) { cBring += 0; }
        else {
            int b = home[mp];
            int top = bundleTop(b), pi = posOf(mp);
            int moved = 0;
            while (top < pi) {
                int qk = st[top];
                // qk を抜いた後の mp の位置の直下（先に動かした紙の後ろ）へ
                int d = (pi - 1) + 1 + moved;
                mv(qk, d);
                moved++;
                top = bundleTop(b); pi = posOf(mp);
            }
            size_t o3 = ops.size();
            mv(mp, 0);
            cRet += o1; cComp += o2 - o1; cDig += o3 - o2; cBring += 1;
            { int sz = bundleCount(b) + 1; if (sz > 19) sz = 19; cDigBySize[sz] += o3 - o2; cDigN[sz]++; }
        }
        isOut[mp] = 1; outs.push_back(mp);
        size_t o4 = ops.size();
        {
            u64 d = display();
            for (int i = 0; i < H; i++) { int bit = hb[i]; if (pmask[mp] >> bit & 1) continue; cBad++; if (((d ^ A[t]) >> bit) & 1) cWrong++; if (i > home[mp]) cTail++; else cHole++; }
        }
        // 4. 主の紙が覆わない取っ手のビットを直す: 範囲塗り（束 j の先頭の紙を束 i の上へ差し込み、
        //    rank i..j をその紙の色で塗る）と反転（束の先頭を、要る色の紙の下へ沈める）を DP で選ぶ
        fixDP(mp, t);
        cFix += ops.size() - o4;
        }
        if (display() != A[t]) {
            errors++;
            if (getenv("A_DBG")) {
                u64 x = display() ^ A[t];
                fprintf(stderr, "error at order %d: t=%d paper=%d pair=%d wrongbits:", q, t, mp, partnerOf[t]);
                for (int b = 0; b < N; b++) if (x >> b & 1) fprintf(stderr, " %d(%s r%d)", b, fidx[b] >= 0 ? "F" : "H", rnk[b]);
                fprintf(stderr, "\n");
            }
        }
        {
            static double dupN = 0; static int seen[K]; static int stamp = 0; stamp++;
            for (auto& o : ops) { if (seen[o.first] == stamp) dupN++; seen[o.first] = stamp; }
            if (q == R - 1 && getenv("A_DBG")) fprintf(stderr, "dup moves per order %.3f\n", dupN / R);
        }
        totalOps += ops.size();
        printf("%d\n", (int)ops.size());
        for (auto& o : ops) printf("%d %d\n", o.first, o.second);
        fflush(stdout);
    }
    if (getenv("A_DBG")) {
        fprintf(stderr, "ops/order %.3f errors %d time %.2f\n", totalOps / (double)R, errors, elapsed());
        fprintf(stderr, "breakdown: return %.3f comp %.3f (pair orders %.3f) dig %.3f bring %.3f fix %.3f | bad bits %.2f wrong %.2f\n",
                cRet / R, cComp / R, cPairOrd / R, cDig / R, cBring / R, cFix / R, cBad / R, cWrong / R);
        if (PLAN2) fprintf(stderr, "plan2: return %.3f stay %.3f repaint %.3f toppaint %.3f flips %.3f pile %.3f paintdig %.3f\n", cRet2 / R, cStay / R, cRepaint / R, cTopPaint / R, cFlip2 / R, cPile / R, cPaintDig / R);
        if (PVAR > 1) { fprintf(stderr, "variant picks:"); for (int v = 0; v < PVAR; v++) fprintf(stderr, " %.3f", cVarPick[v] / R); fprintf(stderr, "\n"); }
        fprintf(stderr, "bad: tail %.2f (wrong %.2f) hole %.2f (wrong %.2f)\n", sTailB / R, sTailW / R, sHoleB / R, sHoleW / R);
        if (PRW) fprintf(stderr, "rewrite: saved %.3f per order, applied %.3f, tries %.0f, stuck %.0f, skipmp %.3f, dryreject %.0f, fallback %.0f, time %.2f\n", cRwDel / R, cRw21 / R, cRwTry / R, cStuck, cSkipMp / R, cDryReject, cFallback, elapsed());
        if (PLAN2) fprintf(stderr, "fixstat: bad %.2f wrong %.2f | flips n %.2f (1手 %.2f, 2手以上 %.2f) | intervals %.2f fixing %.2f wrong bits each\n", sBad / R, sWrong / R, sFlipN / R, sFc1 / R, sFc2 / R, sIvN / R, sIvN ? sIvBits / sIvN : 0.0);
        fprintf(stderr, "bad = hole %.2f + tail %.2f ; dig by bundle size:", cHole / R, cTail / R);
        for (int z = 1; z < 20; z++) if (cDigN[z] > 0) fprintf(stderr, " %d:%.2f(%d)", z, cDigBySize[z] / cDigN[z], (int)cDigN[z]);
        fprintf(stderr, "\n");
    }
    return 0;
}

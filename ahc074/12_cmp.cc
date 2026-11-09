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
static int GRADED = 0, TARGETED = 1;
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
struct DPaper { int t1, t2, u; };
vector<DPaper> dp;
vector<int> bundleOf;  // dp の紙 → rank

double ALPHA, DIGW;

static double bundleCost(const vector<int>& mem, int i) {
    double c = 0;
    int has[2] = {0, 0};
    for (int k : mem) {
        const DPaper& p = dp[k];
        int holes = p.t2 >= 0 ? pc((A[p.t1] ^ A[p.t2]) & rankBefore[i]) : 0;
        c += p.u * ALPHA * ((H - 1 - i) + holes);
        has[A[p.t1] >> hb[i] & 1] = 1;
        double e = 0;
        for (int l : mem) if (l != k) e += (double)dp[l].u / (p.u + dp[l].u);
        c += p.u * DIGW * e;
    }
    if (mem.size() > 0 && (!has[0] || !has[1])) c += 1000;
    if (mem.size() < 2) c += 1000;
    return c;
}
static bool feasible(int k, int i) {
    const DPaper& p = dp[k];
    if (p.t2 < 0) return true;
    return ((A[p.t1] ^ A[p.t2]) >> hb[i] & 1) == 0;
}

static void design() {
    C = envi("A_C", 7);
    GRADED = envi("A_GRADED", 0); TARGETED = envi("A_TARGETED", 1);
    F = envi("A_F", 37);
    H = N - F;
    ALPHA = envd("A_ALPHA", 0.55);
    DIGW = envd("A_DIGW", 1.0);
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
        for (int t = 0; t < P; t++) if (mate[t] >= 0) cyc[t] = pairPen(t, mate[t]);
        auto fullc = [&](int a, int b) -> double { return pcost(a, b) + cyc[a] * BIG; };
        double tl = envd("A_MTL", 0.9), t0 = elapsed();
        double T1 = envd("A_MT0", 3.0), T2 = envd("A_MT1", 0.02);
        long it = 0;
        double tnow = 0, temp = T1;
        int round = 0;
        vector<int> singles;
        for (int t = 0; t < P; t++) if (mate[t] < 0) singles.push_back(t);
        vector<int> plist;  // 組の小さい方
        auto rebuild = [&]() { plist.clear(); for (int t = 0; t < P; t++) if (mate[t] > t) plist.push_back(t); };
        rebuild();
        while (true) {
            if ((it & 127) == 0) {
                tnow = (elapsed() - t0) / tl;
                if (tnow >= 1) {
                    int nb = 0;
                    for (int t = 0; t < P; t++) if (mate[t] > t && cyc[t]) nb++;
                    if (nb == 0 || elapsed() > envd("A_MCAP", 1.2) || round >= 12) break;
                    round++; t0 = elapsed(); tl = 0.15; T1 = 0.6;  // 輪が残ったので少し続ける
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
                static int aff[256]; static char nc[256]; int na = 0;
                for (int a : plist) if (((A[a] ^ A[mate[a]]) >> b) & 1) { aff[na++] = a; before += cyc[a] * BIG; }
                cu[f] = nu; cv[f] = nv;
                for (int i = 0; i < na; i++) { nc[i] = pairPen(aff[i], mate[aff[i]]); after += nc[i] * BIG; }
                double dlt = after - before;
                if (!(dlt <= 0 || rng.uni() < exp(-dlt / temp))) { cu[f] = ou; cv[f] = ov; }
                else for (int i = 0; i < na; i++) { cyc[aff[i]] = nc[i]; cyc[mate[aff[i]]] = nc[i]; }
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
                double nw = p1 + (c1 + c2) * BIG;
                double dlt = nw - cur;
                if (dlt <= 0 || rng.uni() < exp(-dlt / temp)) {
                    mate[x1] = y1; mate[y1] = x1; mate[x2] = y2; mate[y2] = x2;
                    cyc[x1] = cyc[y1] = c1; cyc[x2] = cyc[y2] = c2;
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
                double dlt = p1 + c1 * BIG - cur;
                if (dlt <= 0 || rng.uni() < exp(-dlt / temp)) {
                    mate[b] = -1; mate[a] = e; mate[e] = a; singles[si] = b;
                    cyc[b] = 0; cyc[a] = cyc[e] = c1;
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
                if (mate[e] >= 0 || e == a || e == b) continue;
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
                // 組を 2 人に分け、1 人用の目標どうしで輪のない組を新しく作る
                double bc = 1e18; int ex = -1, ey = -1;
                for (int e = 0; e < P; e++) {
                    if (mate[e] >= 0 || e == a || e == b) continue;
                    for (int g = e + 1; g < P; g++) {
                        if (mate[g] >= 0 || g == a || g == b) continue;
                        double c = pcost(e, g);
                        if (c < bc && pairOK(e, g)) { bc = c; ex = e; ey = g; }
                    }
                }
                if (ex >= 0) { kind = 4; mate[a] = mate[b] = -1; mate[ex] = ey; mate[ey] = ex; }
            }
            if (kind == 0) { mate[b] = -1; mate[a] = x; mate[x] = a; }
            else if (kind == 1) { mate[a] = -1; mate[b] = x; mate[x] = b; }
            else if (kind == 2) { mate[a] = x; mate[x] = a; mate[b] = y; mate[y] = b; }
            else if (kind == 3) { mate[a] = y; mate[y] = a; mate[b] = x; mate[x] = b; }
            if (getenv("A_DBG")) fprintf(stderr, "repair pair (%d,%d): kind %d\n", a, b, kind);
        }
        // それでも輪の残る組は解く（1 人ずつにする）
        int bad = 0;
        double cost = 0;
        for (int t = 0; t < P; t++) if (mate[t] > t) {
            if (!pairOK(t, mate[t])) { bad++; mate[mate[t]] = -1; mate[t] = -1; }
            else { got++; cost += pcost(t, mate[t]); }
        }
        if (getenv("A_DBG")) fprintf(stderr, "pair SA: it %ld  ok %d  cyclic %d  cost/pair %.2f\n", it, got, bad, got ? cost / got : 0.0);
    }
    if (got < NP) { fprintf(stderr, "pairs not enough: %d / %d\n", got, NP); }
    // 4. 設計用の紙の一覧
    dp.clear();
    for (int a = 0; a < P; a++) {
        if (mate[a] < 0) dp.push_back({a, -1, 1});
        else if (a < mate[a]) dp.push_back({a, mate[a], 2});
    }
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
            if ((it & 63) == 0) { tnow = (elapsed() - t0) / tl; if (tnow >= 1) break; }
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
            fprintf(stderr, "design: pairs %d/%d  bundle cost %.3f per order  sizes:", got, NP, total / 256);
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
            if (p.t2 >= 0) msk &= ~(A[p.t1] ^ A[p.t2]);
            if (id >= K) { fprintf(stderr, "too many papers\n"); exit(1); }
            pmask[id] = msk; pblack[id] = A[p.t1] & msk; home[id] = i; isComp[id] = 0; prio[id] = (int)(&k - &m[0]);
            paperOf[p.t1] = id; partnerOf[p.t1] = p.t2;
            if (p.t2 >= 0) { paperOf[p.t2] = id; partnerOf[p.t2] = p.t1; }
            id++;
        }
    }
    while (id < K) { pmask[id] = 0; pblack[id] = 0; home[id] = H; isComp[id] = 0; id++; }  // 余り（全部穴）
    for (int t = 0; t < P; t++) if (partnerOf[t] >= 0) consFor(t, partnerOf[t], tadj[t]);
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
static void mv(int k, int d) {
    int i = posOf(k);
    if (!visibleAt(i)) { fprintf(stderr, "invisible move k=%d\n", k); exit(1); }
    st.erase(st.begin() + i);
    st.insert(st.begin() + d, k);
    ops.push_back({k, d});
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
        if (dist[p] > bestd + 2) break;
        if (permValid(p, adj)) {
            double sc = dist[p] + LAMC * permE[p];
            if (sc < best) { best = sc; goal = p; bestd = min(bestd, dist[p]); }
        }
        for (int e = 0; e < (int)trans[p].size(); e++) {
            int nx = trans[p][e][2];
            if (dist[nx] < 0) { dist[nx] = dist[p] + 1; par[nx] = p; pmv[nx] = e; q[tl++] = nx; }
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
        mv(st[idx], widx);  // w の直下へ
    }
}

vector<int> outs;
char isOut[K];
double PNU;
int RETSLOT;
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
    LAMC = envd("A_LAMC", 0.5);
    {
        vector<int> pt;
        for (int t = 0; t < P; t++) if (partnerOf[t] >= 0) pt.push_back(t);
        buildPermValue(pt, tadj);
    }
    RETSLOT = envi("A_RETSLOT", 0);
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
        int t;
        if (scanf("%d", &t) != 1) return 0;
        if (t < 0) return 0;
        ops.clear();
        int mp = paperOf[t];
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
        if (display() != A[t]) {
            errors++;
            if (getenv("A_DBG")) {
                u64 x = display() ^ A[t];
                fprintf(stderr, "error at order %d: t=%d paper=%d pair=%d wrongbits:", q, t, mp, partnerOf[t]);
                for (int b = 0; b < N; b++) if (x >> b & 1) fprintf(stderr, " %d(%s r%d)", b, fidx[b] >= 0 ? "F" : "H", rnk[b]);
                fprintf(stderr, "\n");
            }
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
        fprintf(stderr, "bad = hole %.2f + tail %.2f ; dig by bundle size:", cHole / R, cTail / R);
        for (int z = 1; z < 20; z++) if (cDigN[z] > 0) fprintf(stderr, " %d:%.2f(%d)", z, cDigBySize[z] / cDigN[z], (int)cDigN[z]);
        fprintf(stderr, "\n");
    }
    return 0;
}

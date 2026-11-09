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
static double BSWP = 0; static long nBsw = 0, nRsw = 0, nBRsw = 0, nExt = 0, nSink = 0;
static int SINKFIX = 1;
static double BRSWP = 0; static int BRSWIN = 0;
static double RANKC_DEFAULT_WH() { return envi("A_RANKC", 2) == 2 ? 0.75 : 0.5; }  // 第 4 段: 0.6 → 0.75（WF 0.6 と組で）
static double WE = 0;
static double WR = 0;
static int ADJ = 0; static double ADJP = 0.5;  // 第 4 段（比べる紙）: 組の関係の数（向きつきの辺の数）の罰。linPen より軽い
static double WO = 0;  // 第 4 段: 組の関係が基準の並び（番号順）とほぼ同じ向き / ほぼ逆向きにそろうように
static double pairLx(int a, int b) {
    double ob = 0;
    if (WO > 0) {
        u64 d = (A[a] ^ A[b]) & frontMask;
        int k = 0, n = 0;
        for (u64 x = d; x; x &= x - 1) { int bb = __builtin_ctzll(x), f = fidx[bb]; n++; k += (int)(A[a] >> bb & 1) != (int)(cu[f] < cv[f]); }
        ob = WO * min(k, n - k);
        if (WR == 0 && WE == 0) return ob;
    }
    if (WR > 0) {
        int adj[8]; consFor(a, b, adj);
        int e = 0; for (int x = 0; x < C; x++) e += __builtin_popcount(adj[x]);
        double base = WR * e + ob;
        if (WE == 0) return base;
        if (!acyc(adj)) { double lf = 0; for (int i = 2; i <= C; i++) lf += log2((double)i); return base + WE * lf; }
        return base + WE * linPen(adj);
    }
    if (WE == 0) return ob;
    int adj[8]; consFor(a, b, adj);
    if (!acyc(adj)) { double lf = 0; for (int i = 2; i <= C; i++) lf += log2((double)i); return ob + WE * lf; }  // 輪のある組は合う並び 1 つと同じ最大の点（その上に輪の罰）
    return ob + WE * linPen(adj);
}
static int pairPen(int a, int b) {
    int adj[8];
    consFor(a, b, adj);
    if (acyc(adj)) return 0;
    if (!GRADED) return 1;
    int c2 = 0;
    for (int x = 0; x < C; x++) for (int y = x + 1; y < C; y++) if ((adj[x] >> y & 1) && (adj[y] >> x & 1)) c2++;
    return 1 + c2;
}

// ---- 第 4 段（設計の速さ）: 組の焼きなましの中だけで使う速い輪の判定 ----
// 比べる紙の関係を 64 ビットの表 M（行 x のバイトの y ビット = 「x が y より上」）で持つ。
// eB[b] / eW[b]: 前のビット b を黒 / 白で出すときの辺。焼きなましの中で cu/cv を変えたら setEdge で合わせる
static u64 eB[64], eW[64];
static inline void setEdge(int f) { int b = fbit[f]; eB[b] = 1ULL << (8 * cu[f] + cv[f]); eW[b] = 1ULL << (8 * cv[f] + cu[f]); }
static inline void syncEdges() { for (int f = 0; f < F; f++) setEdge(f); }
static inline u64 consM(int t, int s2) {
    u64 d = (A[t] ^ A[s2]) & frontMask, M = 0;
    for (u64 x = d & A[t]; x; x &= x - 1) M |= eB[__builtin_ctzll(x)];
    for (u64 x = d & ~A[t]; x; x &= x - 1) M |= eW[__builtin_ctzll(x)];
    return M;
}
static inline bool acycM(u64 M) {
    // 出る辺のない紙（下に何も要らない紙）をまとめて外していく。外せなくなったら輪がある
    const u64 L = 0x0101010101010101ULL, H7 = 0x7F7F7F7F7F7F7F7FULL;
    int rem = (1 << C) - 1;
    while (rem) {
        u64 R = M & (L * (u64)rem);
        u64 t = (R | ((R & H7) + H7)) & 0x8080808080808080ULL;  // 各バイトの最上位 = その行に辺が残る
        int nz = (int)((t * 0x0002040810204081ULL) >> 56);
        int sinks = rem & ~nz;
        if (!sinks) return false;
        rem &= ~sinks;
    }
    return true;
}
static int FASTPEN = 1;
static inline int pairPenF(int a, int b) {
    if (!FASTPEN || GRADED) return pairPen(a, b);
    return acycM(consM(a, b)) ? 0 : 1;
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
struct DPaper { int t1, t2, u; int t3; u64 dm; };
vector<array<int, 3>> triples;
u64 gdiff[P];
vector<DPaper> dp;
vector<int> bundleOf;  // dp の紙 → rank

double ALPHA, ALPHAH, DIGW;
int DIGMODEL = 0;

static double bundleCost(const vector<int>& mem, int i) {
    double c = 0;
    int has[2] = {0, 0};
    for (int k : mem) {
        const DPaper& p = dp[k];
        int holes = pc(p.dm & rankBefore[i]);
        // 第 5 段: 穴と後ろの取っ手のビットを別の重みに（A_ALPHAH。実測は 0.51 / 0.425 だが、合わせると悪化）。
        //   既定（同じ重み）は b と同じ式のまま（浮動小数の丸めが変わると設計が変わり、比べにくくなるため）
        if (ALPHAH == ALPHA) c += p.u * ALPHA * ((H - 1 - i) + holes);
        else c += p.u * (ALPHA * (H - 1 - i) + ALPHAH * holes);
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

// 第 4 段（設計の速さ）: 輪の残る組が出たら、前のビットを減らして設計をやり直す（時間に余裕があるときだけ、1 回だけ）
static int FOVR = 0, fbDepth = 0, FBK = 1, nFallback = 0, C6 = 1; static long nBundleRepair = 0;
// 第 6 段: 一般のグラフの最大の組み合わせ（Edmonds の花のアルゴリズム）。match を出発点に増える道を探す
static int blossomMax(int n, const vector<vector<int>>& g, vector<int>& match) {
    vector<int> par(n), base(n), qv; vector<char> used(n), blos(n), u2(n);
    auto lca = [&](int a, int b) {
        fill(u2.begin(), u2.end(), 0);
        while (true) { a = base[a]; u2[a] = 1; if (match[a] < 0) break; a = par[match[a]]; }
        while (true) { b = base[b]; if (u2[b]) return b; b = par[match[b]]; }
    };
    auto markPath = [&](int v, int b, int ch) {
        while (base[v] != b) { blos[base[v]] = blos[base[match[v]]] = 1; par[v] = ch; ch = match[v]; v = par[match[v]]; }
    };
    auto findPath = [&](int root) -> int {
        fill(used.begin(), used.end(), 0); fill(par.begin(), par.end(), -1);
        for (int i = 0; i < n; i++) base[i] = i;
        used[root] = 1; qv.clear(); qv.push_back(root); size_t qh = 0;
        while (qh < qv.size()) {
            int v = qv[qh++];
            for (int to : g[v]) {
                if (base[v] == base[to] || match[v] == to) continue;
                if (to == root || (match[to] >= 0 && par[match[to]] >= 0)) {
                    int cb2 = lca(v, to);
                    fill(blos.begin(), blos.end(), 0);
                    markPath(v, cb2, to); markPath(to, cb2, v);
                    for (int i = 0; i < n; i++) if (blos[base[i]]) { base[i] = cb2; if (!used[i]) { used[i] = 1; qv.push_back(i); } }
                } else if (par[to] < 0) {
                    par[to] = v;
                    if (match[to] < 0) return to;
                    used[match[to]] = 1; qv.push_back(match[to]);
                }
            }
        }
        return -1;
    };
    int cnt = 0;
    for (int i = 0; i < n; i++) if (match[i] > i) cnt++;
    for (int root = 0; root < n; root++) {
        if (match[root] >= 0 || g[root].empty()) continue;
        int v = findPath(root);
        if (v < 0) continue;
        while (v >= 0) { int pv = par[v], ppv = match[pv]; match[v] = pv; match[pv] = v; v = ppv; }
        cnt++;
    }
    return cnt;
}
static double P5W = 0;
static int Q6 = 1;  // 第 6 段: 1 で「5 枚の区画 + 6 枚目の補欠」（A_Q6=0 で 12_cmp_h と同じ動き）
static int FB7 = 1;
static int Q6OFF = 0; static long nQ6Fallback = 0;  // 補欠でも組がそろわなかったときの h の作りへのやり直し
static void design() {
    FBK = envi("A_FBK", 1);
    // 第 5 段: A_C6=1（既定）で比べる紙 6 枚・前のビット 38 個・輪のない組だけで選び直す（A_REMATCH / A_MDG）。A_C6=0 で第 4 段（7 枚・40 個）に戻る
    C6 = envi("A_C6", 1);
    Q6 = Q6OFF ? 0 : envi("A_Q6", 1);
    C = envi("A_C", Q6 ? 5 : (C6 ? 6 : 7));
    // 第 7 段: A_FB7=1（既定）で、補欠でも組がそろわないときのやり直しは比べる紙 7 枚にする（6 枚は回数が少ないと輪が残り、誤りが出ていた）
    FB7 = envi("A_FB7", 1);
    if (Q6OFF && FB7) C = envi("A_FB7C", 7);
    P5W = envd("A_P5W", 0.0);
    GRADED = envi("A_GRADED", 0); TARGETED = envi("A_TARGETED", 1); ADAPTC = envi("A_ADAPTC", C6 ? 0 : 1);
    WE = envd("A_WE", 0.0);
    WR = envd("A_WR", 0.0);
    WO = envd("A_WO", 0.0);
    BSWP = envd("A_BSWP", 0.0);
    SINKFIX = envi("A_SINKFIX", 1);
    BRSWP = envd("A_BRSWP", 0.0); BRSWIN = envi("A_BRSWIN", 0);
    F = FOVR > 0 ? FOVR : envi("A_F", C6 ? 38 : 40);  // 第 4 段: 速くした焼きなましで 38 → 40
    int badOut = 0;
    H = N - F;
    ALPHA = envd("A_ALPHA", 0.45);
    ALPHAH = envd("A_ALPHAH", ALPHA);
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
    ADJ = envi("A_ADJ", 0);
    ADJP = envd("A_ADJP", 0.5);
    if (ADJ == 1) { for (int x = 0; x + 1 < C; x++) ups.push_back({x, x + 1}); }  // 第 4 段: 比べる紙は隣どうし（j, j+1）の組だけ
    else for (int x = 0; x < C; x++) for (int y = x + 1; y < C; y++) ups.push_back({x, y});
    for (int f = 0; f < F; f++) {
        auto e = ups[f % ups.size()];
        if (rng.rnd(2)) swap(e.first, e.second);
        cu[f] = e.first; cv[f] = e.second;
    }
    // 3. 組の選び方と比べる紙の割り当てを一緒に焼きなます
    //    点 = Σ_組 (WH × 取っ手のビットの違い + WF × 前のビットの違い + BIG × 輪がある)
    double WH = envd("A_WH", RANKC_DEFAULT_WH()), WF = envd("A_WF", 0.6), BIG = envd("A_BIG", 30.0);  // 第 4 段: WF 0.05 → 0.6
    vector<int> mate(P, -1);
    // RANKC=1: 取っ手のビットの違いを rank つきで数える。組の紙を束 i に入れたときの覆えないビット
    //   = 後ろの取っ手のビット (H-1-i) + rank < i の違い（穴）。束 i の取っ手のビットに違いがあれば入れられない。
    //   その最小を組の点にする（束の大きさは見ない）
    int RANKC = envi("A_RANKC", 2);
    double WH2 = envd("A_WH2", 0.5), RKOFF = envd("A_RKOFF", 0.0);
    auto bestBad = [&](u64 d) -> int {
        int cnt = 0, best = 1 << 20;
        for (int r = 0; r < H; r++) {
            if (d >> hb[r] & 1) { cnt++; continue; }
            int v = (H - 1 - r) + cnt;
            if (v < best) best = v;
        }
        return best;
    };
    // RANKC=2: 取っ手のビットの違いを rank で重みづけ（rank が前ほど穴になりやすい）。重みの平均は 1
    double RKS = envd("A_RKS", 1.0);
    static double wr[64];
    for (int r = 0; r < H; r++) wr[r] = (1 - RKS) + RKS * 2.0 * (H - 1 - r) / max(1, H - 1);
    auto pcost = [&](int a, int b) -> double {
        u64 d = A[a] ^ A[b];
        int df = pc(d & frontMask);
        if (RANKC == 2) { double w = 0; for (u64 x = d & handleMask; x; x &= x - 1) w += wr[rnk[__builtin_ctzll(x)]]; return WH * w + df * WF; }
        if (RANKC) return WH2 * (bestBad(d & handleMask) - RKOFF) + df * WF;
        int dh = pc(d & handleMask);
        return dh * WH + df * WF;
    };
    double RSWP = envd("A_RSWP", 0.03);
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
        double itLen = envd("A_MIT", (Q6 && C == 5) ? 50000 : (Q6OFF ? envd("A_Q6FBIT", FB7 ? 300000 : 200000) : 1000000));
        int ITERMODE = envi("A_ITERMODE", 1);
        double MHARD = envd("A_MHARD", 1.05);  // 第 3 段まとめ: 1.4 → 1.05（10 並列でも 2 秒に収める）
        double MHARD2 = envd("A_MHARD2", 0.0), EXT_T1 = envd("A_EXTT1", 0.5), extT0 = 0;
        int ext = 0;
        double tnow = 0, temp = T1;
        int round = 0, switched = 0;
        int SWTH = envi("A_SWTH", 1);
        vector<int> singles;
        for (int t = 0; t < P; t++) if (mate[t] < 0) singles.push_back(t);
        vector<int> plist;  // 組の小さい方
        auto rebuild = [&]() { plist.clear(); for (int t = 0; t < P; t++) if (mate[t] > t) plist.push_back(t); };
        rebuild();
        FASTPEN = envi("A_FASTPEN", 1);
        syncEdges();
        while (true) {
            if ((it & 127) == 0 && ext) {
                // 延長: 時間の上限 MHARD で輪が残っていたら、MHARD2 まで続ける（輪が消えたらすぐやめる）
                tnow = (elapsed() - extT0) / max(1e-3, MHARD2 - extT0);
                if ((it & 2047) == 0 || tnow >= 1) {
                    int nb = 0;
                    for (int t = 0; t < P; t++) if (mate[t] > t && cyc[t]) nb++;
                    if (nb == 0 || tnow >= 1) break;
                }
                temp = EXT_T1 * pow(T2 / EXT_T1, min(1.0, tnow));
            } else if ((it & 127) == 0) {
                // 回数で区切る（並列で測っても同じ結果になるように）。時間は安全のための上限だけ
                tnow = ITERMODE ? (double)(it - itBase) / itLen : (elapsed() - t0) / tl;
                if (tnow >= 1 || elapsed() > MHARD) {
                    int nb = 0;
                    for (int t = 0; t < P; t++) if (mate[t] > t && cyc[t]) nb++;
                    if (nb > 0 && elapsed() > MHARD && MHARD2 > MHARD && !ext) {
                        ext = 1; extT0 = elapsed(); nExt++;
                        if (getenv("A_DBG")) fprintf(stderr, "pair SA extended at %.2f (cyclic %d)\n", extT0, nb);
                        continue;
                    }
                    if (nb == 0 || elapsed() > MHARD || round >= 12) break;
                    if (envi("A_RSA2", Q6) && C == 5) break;  // 第 6 段: 区画の作りでは組はあとで選び直すので、輪が残っても続けない
                    if (FBK && fbDepth == 0 && elapsed() > envd("A_FBEXT", 0.60)) break;  // 第 4 段: やり直しの時間を残す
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
            if (RSWP > 0 && rng.uni() < RSWP) {
                // 取っ手のビット 2 つの rank を入れ替える（RANKC のときだけ点が変わる）
                int r1 = rng.rnd(H), r2 = rng.rnd(H);
                if (r1 == r2) continue;
                int b1 = hb[r1], b2 = hb[r2];
                u64 sw = (1ULL << b1) | (1ULL << b2);
                static int aff2[256]; int na = 0;
                double before = 0, after = 0;
                for (int a : plist) if ((A[a] ^ A[mate[a]]) & sw) { aff2[na++] = a; before += pcost(a, mate[a]); }
                hb[r1] = b2; hb[r2] = b1; rnk[b2] = r1; rnk[b1] = r2;
                for (int i = 0; i < na; i++) after += pcost(aff2[i], mate[aff2[i]]);
                double dlt = after - before;
                if (dlt <= 0 || rng.uni() < exp(-dlt / temp)) nRsw++;
                else { hb[r1] = b1; hb[r2] = b2; rnk[b1] = r1; rnk[b2] = r2; }
                continue;
            }
            if (BSWP > 0 && rng.uni() < BSWP) {
                // 前のビット f と取っ手のビット（rank r）の役割を入れ替える。新しい前のビットは f の黒の紙・白の紙を引き継ぐ
                int f = rng.rnd(F), r = rng.rnd(H);
                int b1 = fbit[f], b2 = hb[r];
                u64 sw = (1ULL << b1) | (1ULL << b2);
                static int aff[256]; static char nc[256]; static double nl[256]; int na = 0;
                double before = 0, after = 0;
                for (int a : plist) if ((A[a] ^ A[mate[a]]) & sw) { aff[na++] = a; before += fullc(a, mate[a]); }
                frontMask ^= sw; handleMask ^= sw;
                fbit[f] = b2; fidx[b2] = f; fidx[b1] = -1; hb[r] = b1; rnk[b1] = r; rnk[b2] = -1;
                setEdge(f);
                for (int i = 0; i < na; i++) { int a = aff[i]; nc[i] = pairPenF(a, mate[a]); nl[i] = pairLx(a, mate[a]); after += pcost(a, mate[a]) + nc[i] * BIG + nl[i]; }
                double dlt = after - before;
                if (dlt <= 0 || rng.uni() < exp(-dlt / temp)) {
                    for (int i = 0; i < na; i++) { int a = aff[i]; cyc[a] = cyc[mate[a]] = nc[i]; lx[a] = lx[mate[a]] = nl[i]; }
                    nBsw++;
                } else {
                    frontMask ^= sw; handleMask ^= sw;
                    fbit[f] = b1; fidx[b1] = f; fidx[b2] = -1; hb[r] = b2; rnk[b2] = r; rnk[b1] = -1;
                    setEdge(f);
                }
                continue;
            }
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
                int nu, nv;
                if (ADJ == 1 || (ADJ == 2 && rng.uni() < ADJP)) { int j = rng.rnd(C - 1); nu = j; nv = j + 1; if (rng.rnd(2)) swap(nu, nv); }
                else { nu = rng.rnd(C); nv = rng.rnd(C - 1); if (nv >= nu) nv++; }
                if (nu == ou && nv == ov) continue;
                double before = 0, after = 0;
                static int aff[256]; static char nc[256]; static double nl[256]; int na = 0;
                for (int a : plist) if (((A[a] ^ A[mate[a]]) >> b) & 1) { aff[na++] = a; before += cyc[a] * BIG + lx[a]; }
                cu[f] = nu; cv[f] = nv; setEdge(f);
                for (int i = 0; i < na; i++) { nc[i] = pairPenF(aff[i], mate[aff[i]]); nl[i] = pairLx(aff[i], mate[aff[i]]); after += nc[i] * BIG + nl[i]; }
                if (P5W > 0) { before += P5W * (ou == C - 1 || ov == C - 1); after += P5W * (nu == C - 1 || nv == C - 1); }  // 第 6 段: 最後の比べる紙を使うビットを減らす
                double dlt = after - before;
                if (!(dlt <= 0 || rng.uni() < exp(-dlt / temp))) { cu[f] = ou; cv[f] = ov; setEdge(f); }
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
                int c1 = pairPenF(x1, y1), c2 = pairPenF(x2, y2);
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
                int c1 = pairPenF(a, e);
                double l1 = pairLx(a, e);
                double dlt = p1 + c1 * BIG + l1 - cur;
                if (dlt <= 0 || rng.uni() < exp(-dlt / temp)) {
                    mate[b] = -1; mate[a] = e; mate[e] = a; singles[si] = b;
                    cyc[b] = 0; cyc[a] = cyc[e] = c1; lx[b] = 0; lx[a] = lx[e] = l1;
                    rebuild();
                }
            }
        }
        // 第 5 段（区画）: 比べる紙の割り当てを決めたあと、輪のない組だけで組を選び直す（A_REMATCH=1）。
        //   候補 = 輪のない 2 目標すべて。点の小さい順に貪欲に NP 組を取り、そのあと輪のない組どうしの入れ替えだけで詰める。
        //   比べる紙が少ない（6 枚・5 枚）と焼きなましの中で輪が残るので、最後に「輪のない組の中から選ぶ」形にする
        if (envi("A_REMATCH", C6)) {
            syncEdges();
            struct Cd { double s; int a, b; };
            vector<Cd> cds;
            cds.reserve(P * (P - 1) / 2);
            for (int a = 0; a < P; a++) for (int b = a + 1; b < P; b++) {
                double s = pcost(a, b);
                cds.push_back({s, a, b});
            }
            sort(cds.begin(), cds.end(), [](const Cd& x, const Cd& y) { return x.s < y.s; });
            // 区画の焼きなまし・速い版（A_RSA=1、比べる紙 5 枚のときだけ）: 比べる紙 2 枚の対 e（10 通り）を区画とみなし、
            //   組の候補ごとに「区画 e で目標 a が x 上を求めるビットの数 / y 上を求めるビットの数」を持つ。
            //   区画ごとの状態（なし / x 上 / y 上 / 食い違い）の 3^10 の表で、輪がないかを O(1) で引く
            // 第 6 段（区画のやり直し）: A_RSA2=1、比べる紙 5 枚のときの速い区画の焼きなまし。
            //   候補 = 目標ごとに点の小さい相手 QK 人（重なりを除く）。目的 = Σ_目標 φ(組にできる相手の数)（φ(d) = 1 - 0.5^d、凹）+ QW × Σ 組にできる候補の重み。
            //   1 手の評価は書き込まずに差分だけ数え、受けたときだけ書く（前の A_RSA は書いてから戻していた）。
            //   半分の手は「区画 1 つだけが食い違う候補」を狙い、その区画の少ない側のビットを動かす
            if (envi("A_RSA2", Q6) && C == 5) {
                static char acyT2[59049];
                static int ex2[10], ey2[10], eid2[8][8];
                {
                    int e = 0;
                    for (int x = 0; x < 5; x++) for (int y = x + 1; y < 5; y++) { ex2[e] = x; ey2[e] = y; eid2[x][y] = eid2[y][x] = e; e++; }
                    for (int code = 0; code < 59049; code++) {
                        int adj[8] = {0}, c2 = code;
                        for (int e2 = 0; e2 < 10; e2++) { int tr = c2 % 3; c2 /= 3; if (tr == 1) adj[ex2[e2]] |= 1 << ey2[e2]; else if (tr == 2) adj[ey2[e2]] |= 1 << ex2[e2]; }
                        acyT2[code] = acyc(adj);
                    }
                }
                static const int P3[10] = {1, 3, 9, 27, 81, 243, 729, 2187, 6561, 19683};
                // 候補
                int QK = envi("A_QK", 10);
                vector<int> ca, cb; vector<double> cs;
                {
                    vector<vector<pair<double, int>>> nb(P);
                    for (int a = 0; a < P; a++) {
                        for (int b = 0; b < P; b++) if (b != a) nb[a].push_back({pcost(a, b), b});
                        partial_sort(nb[a].begin(), nb[a].begin() + QK, nb[a].end());
                        nb[a].resize(QK);
                    }
                    set<pair<int, int>> seen;
                    for (int a = 0; a < P; a++) for (auto& pr : nb[a]) {
                        int x = min(a, pr.second), y = max(a, pr.second);
                        if (seen.insert({x, y}).second) { ca.push_back(x); cb.push_back(y); cs.push_back(pr.first); }
                    }
                }
                int M = ca.size();
                double QW = envd("A_QW", 0.0), QTAU = envd("A_QTAU", 3.0);
                vector<double> wq(M);
                {
                    vector<double> best(P, 1e18);
                    for (int i = 0; i < M; i++) { best[ca[i]] = min(best[ca[i]], cs[i]); best[cb[i]] = min(best[cb[i]], cs[i]); }
                    for (int i = 0; i < M; i++) wq[i] = QW * exp(-(cs[i] - min(best[ca[i]], best[cb[i]])) / QTAU);
                }
                // 第 7 段: A_QQW=1 で、組になっていない目標の「組にできる相手の数」を、相手の組の質で重みづけて数える
                //   （重み = exp(-(その組の点 - 2 人のどちらかの一番よい相手の点) / QTAU2)。一番よい相手なら 1）。A_QQM=1 で組み合わせの中の組も同じ重みで数える
                int QQW = envi("A_QQW", 1), QQM = envi("A_QQM", 1);  // 第 7 段: 既定で入り（−0.04 手）
                double QTAU2 = envd("A_QTAU2", 3.0);
                vector<double> wv(M, 1.0);
                if (QQW || QQM) {
                    vector<double> best(P, 1e18);
                    for (int i = 0; i < M; i++) { best[ca[i]] = min(best[ca[i]], cs[i]); best[cb[i]] = min(best[cb[i]], cs[i]); }
                    for (int i = 0; i < M; i++) wv[i] = exp(-(cs[i] - min(best[ca[i]], best[cb[i]])) / QTAU2);
                }
                vector<array<array<unsigned char, 2>, 10>> cnt(M);
                vector<int> code(M); vector<unsigned char> conf(M); vector<char> fit(M);
                vector<vector<pair<int, int>>> inc(64);  // ビット → (候補, 候補の 1 人目のそのビットの色)
                auto trit = [](int p, int m) -> int { return (p > 0 && m > 0) ? 3 : (p > 0 ? 1 : (m > 0 ? 2 : 0)); };
                auto qOf = [&](int f) -> int { return cu[f] < cv[f] ? 1 : 0; };
                for (int i = 0; i < M; i++) {
                    for (auto& z : cnt[i]) z = {0, 0};
                    int a = ca[i];
                    u64 d = (A[a] ^ A[cb[i]]) & frontMask;
                    for (; d; d &= d - 1) {
                        int bb = __builtin_ctzll(d), f = fidx[bb];
                        int av = (int)(A[a] >> bb & 1);
                        inc[bb].push_back({i, av});
                        int e2 = eid2[cu[f]][cv[f]];
                        cnt[i][e2][av == qOf(f) ? 0 : 1]++;
                    }
                    int cd = 0, cf = 0;
                    for (int e2 = 0; e2 < 10; e2++) { int tr = trit(cnt[i][e2][0], cnt[i][e2][1]); if (tr == 3) cf++; else cd += tr * P3[e2]; }
                    code[i] = cd; conf[i] = cf; fit[i] = (cf == 0 && acyT2[cd]);
                }
                vector<int> degT(P, 0);
                static double phi2[1024];
                double PB = envd("A_QPB", 0.5);
                for (int z = 0; z < 1024; z++) phi2[z] = 1.0 - pow(PB, z);
                for (int i = 0; i < M; i++) if (fit[i]) { degT[ca[i]]++; degT[cb[i]]++; }
                // A_QMODE=1: 目的を「今の組み合わせの組のうち組にできるものの数 × QWM」+「組になっていない目標どうしの、組にできる相手の数の φ の和」にする。
                //   組み合わせは QREM 回ごとに花のアルゴリズムで最大に取り直す（相手が一部の目標に偏ると、組にできる対が多くても組み合わせは小さいため）
                int QMODE = envi("A_QMODE", 1), QGREEDY = envi("A_QGREEDY", 0);
                double QWM = envd("A_QWM", 1.0);
                long QREM = (long)envd("A_QREM", 2000);
                vector<char> inM(M, 0); vector<int> mIdx(P, -1); vector<double> degF(P, 0.0);
                const double lnPB = log(PB);
                auto phiF = [&](double x) -> double { if (!QQW) return phi2[min(1023, max(0, (int)(x + 0.5)))]; return 1.0 - exp(max(0.0, x) * lnPB); };
                auto wM = [&](int i) -> double { return QQM ? wv[i] : 1.0; };
                auto freeT = [&](int t) { return mIdx[t] < 0; };
                auto calcJ = [&]() -> double {
                    double j = 0;
                    if (!QMODE) { for (int t = 0; t < P; t++) j += phi2[min(1023, degT[t])]; for (int i = 0; i < M; i++) j += fit[i] * wq[i]; return j; }
                    fill(degF.begin(), degF.end(), 0.0);
                    for (int i = 0; i < M; i++) if (fit[i] && !inM[i] && freeT(ca[i]) && freeT(cb[i])) { double w = QQW ? wv[i] : 1.0; degF[ca[i]] += w; degF[cb[i]] += w; }
                    for (int i = 0; i < M; i++) if (inM[i]) j += QWM * fit[i] * wM(i);
                    for (int t = 0; t < P; t++) if (freeT(t)) j += phiF(degF[t]);
                    return j;
                };
                int lastMatch = 0;
                auto rematchQ = [&]() {
                    vector<vector<int>> g(P);
                    vector<int> match(P, -1);
                    if (QGREEDY) {
                        // 組にできる候補を点の小さい順に貪欲に取ってから増える道で最大にする（組の質を保つ）
                        vector<int> ord; for (int i = 0; i < M; i++) if (fit[i]) ord.push_back(i);
                        sort(ord.begin(), ord.end(), [&](int x, int y) { return cs[x] < cs[y]; });
                        for (int i : ord) if (match[ca[i]] < 0 && match[cb[i]] < 0) { match[ca[i]] = cb[i]; match[cb[i]] = ca[i]; }
                    } else
                    // 組にできる今の組は残す
                    for (int i = 0; i < M; i++) if (inM[i] && fit[i]) { match[ca[i]] = cb[i]; match[cb[i]] = ca[i]; }
                    map<pair<int, int>, int> eidx;
                    for (int i = 0; i < M; i++) if (fit[i]) { g[ca[i]].push_back(cb[i]); g[cb[i]].push_back(ca[i]); eidx[{ca[i], cb[i]}] = i; }
                    lastMatch = blossomMax(P, g, match);
                    fill(inM.begin(), inM.end(), 0); fill(mIdx.begin(), mIdx.end(), -1);
                    for (int t = 0; t < P; t++) if (match[t] > t) { int i = eidx[{t, match[t]}]; inM[i] = 1; mIdx[t] = mIdx[match[t]] = i; }
                };
                if (QMODE) rematchQ();
                double J = calcJ();
                double J0 = J;
                double hardQ = envd("A_QH", 0.85);
                double Q1 = envd("A_Q0", 2.0), Q2 = envd("A_Q1", 0.05);
                double qt0 = elapsed(), qlen = max(0.05, hardQ - qt0);
                long itDone = 0, acc = 0;
                double TARGP = envd("A_QTG", 0.5); int QCYC = envi("A_QCYC", 1);
                vector<int> chg; chg.reserve(M);
                vector<char> nfit(M);
                static int mark[256], stamp = 0;
                double tp = Q1;
                for (long it2 = 0;; it2++) {
                    if ((it2 & 63) == 0) {
                        double tn = (elapsed() - qt0) / qlen;
                        if (tn >= 1) break;
                        tp = Q1 * pow(Q2 / Q1, tn);
                    }
                    if (QMODE && it2 > 0 && it2 % QREM == 0) { rematchQ(); J = calcJ(); }
                    itDone++;
                    int f = -1, nu = -1, nv = -1;
                    if (rng.uni() < TARGP) {
                        // 狙う手: 区画 1 つだけが食い違う候補を探し、その区画の少ない側のビットを動かす
                        for (int tr = 0; tr < 60 && f < 0; tr++) {
                            int i = rng.rnd(M);
                            if (QMODE && (!freeT(ca[i]) || !freeT(cb[i]))) continue;  // 組になっていない 2 人の候補だけを狙う
                            if (conf[i] == 0 && !fit[i] && QCYC) {
                                // 食い違いはないが輪がある: 違うビットを 1 つ選んで動かす
                                u64 d = (A[ca[i]] ^ A[cb[i]]) & frontMask; int nd = pc(d), pick = rng.rnd(max(1, nd));
                                while (pick-- > 0) d &= d - 1;
                                if (d) f = fidx[__builtin_ctzll(d)];
                                continue;
                            }
                            if (conf[i] != 1) continue;
                            int ec = -1;
                            for (int e2 = 0; e2 < 10; e2++) if (cnt[i][e2][0] && cnt[i][e2][1]) { ec = e2; break; }
                            if (ec < 0) continue;
                            int minus = cnt[i][ec][1] <= cnt[i][ec][0];  // 少ない側（1 = 食い違う側が「下」）
                            // 少ない側のビットを 1 つ選ぶ
                            u64 d = (A[ca[i]] ^ A[cb[i]]) & frontMask; int cand2[64], nc2 = 0;
                            for (; d; d &= d - 1) {
                                int bb = __builtin_ctzll(d), ff = fidx[bb];
                                if (eid2[cu[ff]][cv[ff]] != ec) continue;
                                int av = (int)(A[ca[i]] >> bb & 1);
                                int sg = (av == qOf(ff)) ? 0 : 1;
                                if (sg == minus) cand2[nc2++] = ff;
                            }
                            if (!nc2) continue;
                            f = cand2[rng.rnd(nc2)];
                        }
                    }
                    if (f < 0) f = rng.rnd(F);
                    int bb = fbit[f], ou = cu[f], ov = cv[f];
                    if (rng.rnd(3) == 0) { nu = ov; nv = ou; }
                    else { nu = rng.rnd(C); nv = rng.rnd(C - 1); if (nv >= nu) nv++; }
                    if (nu == ou && nv == ov) continue;
                    int e1 = eid2[ou][ov], q1 = ou < ov ? 1 : 0, e2 = eid2[nu][nv], q2 = nu < nv ? 1 : 0;
                    chg.clear();
                    for (auto& pr : inc[bb]) {
                        int i = pr.first, av = pr.second;
                        if (conf[i] >= 2) continue;  // 食い違う区画が 2 つ以上なら、1 手では組にできるようにならない（組にできる候補は conf 0）
                        int so = (av == q1) ? 0 : 1, sn = (av == q2) ? 0 : 1;
                        const auto& c = cnt[i];
                        int cd = code[i], cf = conf[i];
                        if (e1 == e2) {
                            int p0 = c[e1][0], m0 = c[e1][1];
                            int p1 = p0 - (so == 0) + (sn == 0), m1 = m0 - (so == 1) + (sn == 1);
                            int to = trit(p0, m0), tn = trit(p1, m1);
                            if (to == tn) continue;
                            if (to == 3) cf--; else cd -= to * P3[e1];
                            if (tn == 3) cf++; else cd += tn * P3[e1];
                        } else {
                            int p0 = c[e1][0], m0 = c[e1][1], p1 = p0 - (so == 0), m1 = m0 - (so == 1);
                            int to = trit(p0, m0), tn = trit(p1, m1);
                            if (to != tn) { if (to == 3) cf--; else cd -= to * P3[e1]; if (tn == 3) cf++; else cd += tn * P3[e1]; }
                            int p2 = c[e2][0], m2 = c[e2][1], p3 = p2 + (sn == 0), m3 = m2 + (sn == 1);
                            int to2 = trit(p2, m2), tn2 = trit(p3, m3);
                            if (to2 != tn2) { if (to2 == 3) cf--; else cd -= to2 * P3[e2]; if (tn2 == 3) cf++; else cd += tn2 * P3[e2]; }
                        }
                        char nf = (cf == 0 && acyT2[cd]);
                        if (nf != fit[i]) { chg.push_back(i); nfit[i] = nf; }
                    }
                    double dJ = 0;
                    if (!chg.empty() && QMODE) {
                        stamp++;
                        static int tl2[512]; int nt = 0;
                        for (int i : chg) {
                            if (inM[i]) { dJ += QWM * (nfit[i] - fit[i]) * wM(i); continue; }
                            if (!freeT(ca[i]) || !freeT(cb[i])) continue;
                            for (int t : {ca[i], cb[i]}) if (mark[t] != stamp) { mark[t] = stamp; tl2[nt++] = t; }
                        }
                        for (int z = 0; z < nt; z++) dJ -= phiF(degF[tl2[z]]);
                        for (int i : chg) if (!inM[i] && freeT(ca[i]) && freeT(cb[i])) { double dd = (nfit[i] - fit[i]) * (QQW ? wv[i] : 1.0); degF[ca[i]] += dd; degF[cb[i]] += dd; }
                        for (int z = 0; z < nt; z++) dJ += phiF(degF[tl2[z]]);
                        for (int i : chg) if (!inM[i] && freeT(ca[i]) && freeT(cb[i])) { double dd = (nfit[i] - fit[i]) * (QQW ? wv[i] : 1.0); degF[ca[i]] -= dd; degF[cb[i]] -= dd; }
                    } else if (!chg.empty()) {
                        stamp++;
                        static int tl2[512]; int nt = 0;
                        for (int i : chg) {
                            dJ += (nfit[i] - fit[i]) * wq[i];
                            for (int t : {ca[i], cb[i]}) if (mark[t] != stamp) { mark[t] = stamp; tl2[nt++] = t; }
                        }
                        for (int z = 0; z < nt; z++) dJ -= phi2[min(1023, degT[tl2[z]])];
                        for (int i : chg) { int dd = nfit[i] - fit[i]; degT[ca[i]] += dd; degT[cb[i]] += dd; }
                        for (int z = 0; z < nt; z++) dJ += phi2[min(1023, max(0, degT[tl2[z]]))];
                        for (int i : chg) { int dd = nfit[i] - fit[i]; degT[ca[i]] -= dd; degT[cb[i]] -= dd; }
                    }
                    if (dJ >= 0 || rng.uni() < exp(dJ / tp)) {
                        acc++;
                        for (auto& pr : inc[bb]) {
                            int i = pr.first, av = pr.second;
                            int so = (av == q1) ? 0 : 1, sn = (av == q2) ? 0 : 1;
                            auto& c = cnt[i];
                            int t1 = trit(c[e1][0], c[e1][1]), t2 = trit(c[e2][0], c[e2][1]);
                            c[e1][so]--; c[e2][sn]++;
                            int n1 = trit(c[e1][0], c[e1][1]), n2 = trit(c[e2][0], c[e2][1]);
                            if (t1 != n1) { if (t1 == 3) conf[i]--; else code[i] -= t1 * P3[e1]; if (n1 == 3) conf[i]++; else code[i] += n1 * P3[e1]; }
                            if (e2 != e1 && t2 != n2) { if (t2 == 3) conf[i]--; else code[i] -= t2 * P3[e2]; if (n2 == 3) conf[i]++; else code[i] += n2 * P3[e2]; }
                        }
                        for (int i : chg) { int dd = nfit[i] - fit[i]; degT[ca[i]] += dd; degT[cb[i]] += dd; if (QMODE && !inM[i] && freeT(ca[i]) && freeT(cb[i])) { double w = QQW ? wv[i] : 1.0; degF[ca[i]] += dd * w; degF[cb[i]] += dd * w; } fit[i] = nfit[i]; }
                        cu[f] = nu; cv[f] = nv; setEdge(f);
                        J += dJ;
                    }
                }
                int nfitc = 0, ncov = 0, nchk = 0; for (int i = 0; i < M; i++) nfitc += fit[i];
                for (int t = 0; t < P; t++) ncov += degT[t] > 0;
                if (getenv("A_DBG")) { syncEdges(); for (int i = 0; i < M; i++) nchk += (acycM(consM(ca[i], cb[i])) == (bool)fit[i]); }
                if (QMODE) rematchQ();
                // A_HYB=1: 5 枚の区画で作ったあと、比べる紙を 6 枚目まで足し、組にできない組の食い違うビットだけを 6 枚目との対へ付け替える。
                //   6 枚目とだけ関係を持つ組は 6 枚目の位置が自由なので、ほとんどの組は 5 枚と同じ並べ替えで済む
                if (envi("A_HYB", Q6)) {
                    int m5 = lastMatch;
                    C = 6; NP = P - (K - C);
                    syncEdges();
                    double hybT = envd("A_HYBT", 0.98);  // ふつうは数ミリ秒で終わる。進まなくなったら打ち切り、下の h の作りへのやり直しの時間を残す
                    long lastImp = 0, HYBSTALL = (long)envd("A_HYBSTALL", 4000);
                    int HYBM = envi("A_HYBM", 1), HYBBEST = envi("A_HYBBEST", 0);
                    vector<char> fa(P * P, 0);
                    vector<vector<int>> incA(64);
                    for (int a = 0; a < P; a++) for (int b = a + 1; b < P; b++) {
                        u64 d = (A[a] ^ A[b]) & frontMask;
                        for (; d; d &= d - 1) incA[__builtin_ctzll(d)].push_back(a * P + b);
                        fa[a * P + b] = acycM(consM(a, b));
                    }
                    vector<int> match(P, -1);
                    auto buildMatch = [&]() -> int {
                        vector<vector<int>> g(P);
                        for (int t = 0; t < P; t++) if (match[t] > t && !fa[t * P + match[t]]) { match[match[t]] = -1; match[t] = -1; }
                        for (int a = 0; a < P; a++) for (int b = a + 1; b < P; b++) if (fa[a * P + b]) { g[a].push_back(b); g[b].push_back(a); }
                        return blossomMax(P, g, match);
                    };
                    int cur = buildMatch();
                    long tries = 0, accH = 0; int n6 = 0;
                    vector<vector<pair<double, int>>> nbs(P);
                    for (int a = 0; a < P; a++) {
                        for (int b = 0; b < P; b++) if (b != a) nbs[a].push_back({pcost(a, b), b});
                        partial_sort(nbs[a].begin(), nbs[a].begin() + 30, nbs[a].end());
                        nbs[a].resize(30);
                    }
                    double hybHard = envd("A_HYBHARD", 1.30);
                    while (cur < NP + HYBM && (elapsed() < hybT || (cur < NP && elapsed() < hybHard))) {  // 組が足りないうちは区切りを越えても続ける（設計が遅れたときに飛ばさない）
                        tries++;
                        if (cur < NP && tries - lastImp > HYBSTALL) break;
                        // 組になっていない目標 t と、組になっていない相手 b（点の小さい方から）
                        vector<int> fr; for (int t = 0; t < P; t++) if (match[t] < 0) fr.push_back(t);
                        if (fr.size() < 2) break;
                        int t = fr[rng.rnd(fr.size())];
                        int b = -1;
                        for (int z = 0; z < 30; z++) { int c = nbs[t][rng.rnd(min(30, 8 + (int)tries % 23))].second; if (match[c] < 0 && c != t) { b = c; break; } }
                        if (b < 0) continue;
                        int x = min(t, b), y = max(t, b);
                        if (fa[x * P + y]) continue;  // 組にできるのに組み合わせに入っていない（ふつうは起きない）
                        // 違うビットを 1 つ 6 枚目との対へ付け替えて、(x, y) が組にできるようになる手を探す
                        u64 d = (A[x] ^ A[y]) & frontMask;
                        int bestF = -1, bu = -1, bv = -1;
                        int bitsL[64], nbits = 0; for (u64 dd = d; dd; dd &= dd - 1) bitsL[nbits++] = fidx[__builtin_ctzll(dd)];
                        for (int k = nbits - 1; k > 0; k--) swap(bitsL[k], bitsL[rng.rnd(k + 1)]);
                        int bestBroke = 1 << 30;
                        for (int k = 0; k < nbits && (HYBBEST ? true : bestF < 0); k++) {
                            int f = bitsL[k], ou = cu[f], ov = cv[f];
                            if (ou == 5 || ov == 5) continue;
                            int opts[4][2] = {{ou, 5}, {5, ov}, {5, ou}, {ov, 5}};
                            for (int o = 0; o < 4 && (HYBBEST ? true : bestF < 0); o++) {
                                cu[f] = opts[o][0]; cv[f] = opts[o][1]; setEdge(f);
                                if (acycM(consM(x, y))) {
                                    int broke = 0;
                                    if (HYBBEST) for (int t2 = 0; t2 < P; t2++) if (match[t2] > t2 && ((A[t2] ^ A[match[t2]]) >> fbit[f] & 1) && !acycM(consM(t2, match[t2]))) broke++;
                                    if (broke < bestBroke) { bestBroke = broke; bestF = f; bu = cu[f]; bv = cv[f]; }
                                }
                                cu[f] = ou; cv[f] = ov; setEdge(f);
                            }
                        }
                        if (bestF < 0) continue;
                        // 付け替えて、影響する対の組にできるかを数え直し、組み合わせが減らなければ受ける
                        int f = bestF, ou = cu[f], ov = cv[f], bb = fbit[f];
                        cu[f] = bu; cv[f] = bv; setEdge(f);
                        vector<pair<int, char>> old; old.reserve(incA[bb].size());
                        for (int id : incA[bb]) { char nf = acycM(consM(id / P, id % P)); if (nf != fa[id]) { old.push_back({id, fa[id]}); fa[id] = nf; } }
                        vector<int> match0 = match;
                        int nw = buildMatch();
                        if (nw >= cur) { if (nw > cur) lastImp = tries; cur = nw; accH++; n6++; }
                        else { cu[f] = ou; cv[f] = ov; setEdge(f); for (auto& pr : old) fa[pr.first] = pr.second; match = match0; }
                    }
                    if (getenv("A_DBG")) fprintf(stderr, "hybrid: C=6  matching %d -> %d / %d  tries %ld  bits moved to paper 5: %d  t=%.3f\n", m5, cur, NP, tries, n6, elapsed());
                    if (cur < NP && !Q6OFF && elapsed() < envd("A_Q6FBT", 1.05)) {
                        // 補欠でも組がそろわない（ふつうは起きない）: h の作り（比べる紙 6 枚）で、回数を減らして設計をやり直す
                        if (getenv("A_DBG")) fprintf(stderr, "Q6 fallback at %.3f\n", elapsed());
                        Q6OFF = 1; nQ6Fallback++; fbDepth = 1; FOVR = 0; triples.clear();
                        design();
                        return;
                    }
                }
                if (getenv("A_DBG")) fprintf(stderr, "region SA2: M %d  J %.2f -> %.2f  fit %d  covered targets %d  match %d  (agree %d/%d)  it %ld acc %ld  t=%.3f\n", M, J0, J, nfitc, ncov, lastMatch, nchk, M, itDone, acc, elapsed());
            }
            if (envi("A_RSA", 0) && C == 5) {
                static char acyT[59049];
                static int ex_[10], ey_[10], eid[8][8];
                {
                    int e = 0;
                    for (int x = 0; x < 5; x++) for (int y = x + 1; y < 5; y++) { ex_[e] = x; ey_[e] = y; eid[x][y] = eid[y][x] = e; e++; }
                    for (int code = 0; code < 59049; code++) {
                        int adj[8] = {0}, c2 = code;
                        for (int e2 = 0; e2 < 10; e2++) { int tr = c2 % 3; c2 /= 3; if (tr == 1) adj[ex_[e2]] |= 1 << ey_[e2]; else if (tr == 2) adj[ey_[e2]] |= 1 << ex_[e2]; }
                        acyT[code] = acyc(adj);
                    }
                }
                static const int P3[10] = {1, 3, 9, 27, 81, 243, 729, 2187, 6561, 19683};
                int M = min((int)cds.size(), envi("A_RSAM", 8000));
                double tau = envd("A_RSAT", 4.0);
                vector<double> w(M);
                vector<array<unsigned char, 10>> cp(M), cm(M);
                vector<int> code(M), conf(M);
                vector<char> fit(M);
                vector<vector<int>> inc(64);
                auto tritOf = [&](int i, int e2) -> int { int p = cp[i][e2] > 0, m = cm[i][e2] > 0; return (p && m) ? 3 : (p ? 1 : (m ? 2 : 0)); };
                auto qOf = [&](int f) -> int { return cu[f] < cv[f] ? 1 : 0; };  // 対 (x<y) で x が黒なら 1
                double J = 0;
                for (int i = 0; i < M; i++) {
                    w[i] = exp(-(cds[i].s - cds[0].s) / tau);
                    cp[i].fill(0); cm[i].fill(0);
                    int a = cds[i].a;
                    u64 d = (A[a] ^ A[cds[i].b]) & frontMask;
                    for (; d; d &= d - 1) {
                        int bb = __builtin_ctzll(d), f = fidx[bb];
                        inc[bb].push_back(i);
                        int e2 = eid[cu[f]][cv[f]];
                        if ((int)(A[a] >> bb & 1) == qOf(f)) cp[i][e2]++; else cm[i][e2]++;
                    }
                    int cd = 0, cf = 0;
                    for (int e2 = 0; e2 < 10; e2++) { int tr = tritOf(i, e2); if (tr == 3) cf++; else cd += tr * P3[e2]; }
                    code[i] = cd; conf[i] = cf; fit[i] = (cf == 0 && acyT[cd]);
                    J += w[i] * fit[i];
                }
                // A_RSAPHI=1: 目的を「目標ごとの輪のない相手の数 d の凹な関数 Σ_t (1 - 0.5^d) の和」にする（組の数を広く確保する）
                int PHI = envi("A_RSAPHI", 0);
                vector<int> degT(P, 0);
                static double phiT[1024];
                for (int z = 0; z < 1024; z++) phiT[z] = 1.0 - pow(envd("A_RSAPB", 0.5), z);
                if (PHI) {
                    for (int i = 0; i < M; i++) if (fit[i]) { degT[cds[i].a]++; degT[cds[i].b]++; }
                    J = 0; for (int t = 0; t < P; t++) J += phiT[min(1023, degT[t])];
                }
                double J0 = J;
                double hardC = envd("A_RSAH", 0.95);
                double C1 = envd("A_RSA0", 0.05), C2 = envd("A_RSA1", 0.001);
                long itC = (long)envd("A_RSAIT", 200000), accC = 0, itDone = 0;
                vector<int> nfIdx; nfIdx.reserve(M);
                for (long it2 = 0; it2 < itC; it2++) {
                    if ((it2 & 31) == 0 && elapsed() > hardC) break;
                    itDone++;
                    double tp = C1 * pow(C2 / C1, (double)it2 / itC);
                    int f = rng.rnd(F), bb = fbit[f];
                    int ou = cu[f], ov = cv[f];
                    int nu, nv;
                    if (rng.rnd(3) == 0) { nu = ov; nv = ou; }
                    else { nu = rng.rnd(C); nv = rng.rnd(C - 1); if (nv >= nu) nv++; }
                    if (nu == ou && nv == ov) continue;
                    int e1 = eid[ou][ov], q1 = ou < ov ? 1 : 0, e2 = eid[nu][nv], q2 = nu < nv ? 1 : 0;
                    auto& L = inc[bb];
                    double dJ = 0;
                    // 動かしてみる（受けなければ戻す）
                    auto apply = [&](int i, int eFrom, int qFrom, int eTo, int qTo) {
                        int a = cds[i].a, av = (int)(A[a] >> bb & 1);
                        int t1 = tritOf(i, eFrom), t2 = (eTo == eFrom) ? -1 : tritOf(i, eTo);
                        if (av == qFrom) cp[i][eFrom]--; else cm[i][eFrom]--;
                        if (av == qTo) cp[i][eTo]++; else cm[i][eTo]++;
                        int n1 = tritOf(i, eFrom), n2 = (eTo == eFrom) ? -1 : tritOf(i, eTo);
                        auto upd = [&](int e3, int o, int n) {
                            if (o == n) return;
                            if (o == 3) conf[i]--; else code[i] -= o * P3[e3];
                            if (n == 3) conf[i]++; else code[i] += n * P3[e3];
                        };
                        upd(eFrom, t1, n1);
                        if (eTo != eFrom) upd(eTo, t2, n2);
                    };
                    nfIdx.clear();
                    for (int i : L) {
                        apply(i, e1, q1, e2, q2);
                        char nf = (conf[i] == 0 && acyT[code[i]]);
                        if (nf != fit[i]) { if (!PHI) dJ += w[i] * (nf - fit[i]); nfIdx.push_back(i); }
                    }
                    if (PHI) {
                        // 変わった目標の φ の差（同じ目標が何度も出てもよいように、いったん次数を動かしてから戻す）
                        static vector<int> touched; touched.clear();
                        for (int i : nfIdx) { touched.push_back(cds[i].a); touched.push_back(cds[i].b); }
                        int nt = touched.size();
                        double before = 0, after = 0;
                        // 重複を除いて before を数える
                        static int mark[256]; static int stamp = 0; stamp++;
                        for (int z = 0; z < nt; z++) { int t = touched[z]; if (mark[t] != stamp) { mark[t] = stamp; before += phiT[min(1023, degT[t])]; } }
                        for (int i : nfIdx) { int dd = fit[i] ? -1 : 1; degT[cds[i].a] += dd; degT[cds[i].b] += dd; }
                        stamp++;
                        for (int z = 0; z < nt; z++) { int t = touched[z]; if (mark[t] != stamp) { mark[t] = stamp; after += phiT[min(1023, max(0, degT[t]))]; } }
                        for (int i : nfIdx) { int dd = fit[i] ? -1 : 1; degT[cds[i].a] -= dd; degT[cds[i].b] -= dd; }
                        dJ = after - before;
                    }
                    if (dJ >= 0 || rng.uni() < exp(dJ / tp)) {
                        if (PHI) for (int i : nfIdx) { int dd = fit[i] ? -1 : 1; degT[cds[i].a] += dd; degT[cds[i].b] += dd; }
                        for (int i : nfIdx) fit[i] ^= 1;
                        cu[f] = nu; cv[f] = nv; setEdge(f);
                        J += dJ; accC++;
                    } else {
                        for (int i : L) apply(i, e2, q2, e1, q1);
                    }
                }
                int nfit = 0, nchk = 0; for (int i = 0; i < M; i++) nfit += fit[i];
                if (getenv("A_DBG")) { syncEdges(); for (int i = 0; i < M; i++) nchk += acycM(consM(cds[i].a, cds[i].b)); }
                if (getenv("A_DBG")) fprintf(stderr, "region SA: M %d  J %.2f -> %.2f  fit %d (check %d)  it %ld acc %ld  t=%.3f\n", M, J0, J, nfit, nchk, itDone, accC, elapsed());
            }
            // 区画の焼きなまし（A_CSA=1）: 点の小さい候補 M 組のうち、輪のない組の重みの和が大きくなるように
            //   比べる紙の割り当て（前のビットごとの黒の紙・白の紙）を変える。4 位の「組にできる対が増えるように区画を焼きなます」に当たる
            if (envi("A_CSA", 0)) {
                int M = min((int)cds.size(), envi("A_CSAM", 3000));
                double tau = envd("A_CSAT", 2.0);
                vector<double> w(M);
                vector<char> acy(M);
                vector<vector<int>> inc(64);
                double J = 0;
                for (int i = 0; i < M; i++) {
                    w[i] = exp(-(cds[i].s - cds[0].s) / tau);
                    acy[i] = acycM(consM(cds[i].a, cds[i].b));
                    J += w[i] * acy[i];
                    u64 d = (A[cds[i].a] ^ A[cds[i].b]) & frontMask;
                    for (; d; d &= d - 1) inc[__builtin_ctzll(d)].push_back(i);
                }
                double J0 = J;
                double hardC = envd("A_CSAH", 1.0);
                double C1 = envd("A_CSA0", 0.5), C2 = envd("A_CSA1", 0.005);
                long itC = (long)envd("A_CSAIT", 40000), accC = 0, itDone = 0;
                static char na[8192];
                for (long it2 = 0; it2 < itC; it2++) {
                    if ((it2 & 63) == 0 && elapsed() > hardC) break;
                    itDone++;
                    double tp = C1 * pow(C2 / C1, (double)it2 / itC);
                    int f = rng.rnd(F), b = fbit[f];
                    int ou = cu[f], ov = cv[f];
                    int nu, nv;
                    if (rng.rnd(3) == 0) { nu = ov; nv = ou; }
                    else { nu = rng.rnd(C); nv = rng.rnd(C - 1); if (nv >= nu) nv++; }
                    if (nu == ou && nv == ov) continue;
                    cu[f] = nu; cv[f] = nv; setEdge(f);
                    double dJ = 0;
                    auto& L = inc[b];
                    for (size_t z = 0; z < L.size(); z++) {
                        int i = L[z];
                        na[z] = acycM(consM(cds[i].a, cds[i].b));
                        dJ += w[i] * (na[z] - acy[i]);
                    }
                    if (dJ >= 0 || rng.uni() < exp(dJ / tp)) {
                        for (size_t z = 0; z < L.size(); z++) acy[L[z]] = na[z];
                        J += dJ; accC++;
                    } else { cu[f] = ou; cv[f] = ov; setEdge(f); }
                }
                if (getenv("A_DBG")) fprintf(stderr, "comp SA: M %d  J %.2f -> %.2f  it %ld acc %ld  t=%.3f\n", M, J0, J, itDone, accC, elapsed());
            }
            syncEdges();
            vector<int> m2(P, -1);
            int g2 = 0; long nAcy = 0, nChk = 0;
            if (envi("A_MDG", C6)) {
                // 最小次数の貪欲（輪のない組だけを辺にしたグラフで、つなぎ先の少ない目標から組む）。数を優先し、そのあと点で詰める
                double cap = envd("A_RMCAP", 1e18);
                vector<vector<int>> g(P);
                for (auto& c : cds) {
                    if (c.s > cap) break;
                    nChk++;
                    if (acycM(consM(c.a, c.b))) { g[c.a].push_back(c.b); g[c.b].push_back(c.a); nAcy++; }
                }
                vector<int> deg(P), alive(P, 1);
                for (int t = 0; t < P; t++) deg[t] = g[t].size();
                if (envi("A_RMG", Q6)) {
                    // 第 6 段: 点の小さい順の貪欲（輪のない組だけ）→ 花のアルゴリズムで最大に → 多すぎる分は下で点の大きい組から外す
                    for (auto& c : cds) { if (c.s > cap) break; if (m2[c.a] < 0 && m2[c.b] < 0 && acycM(consM(c.a, c.b))) { m2[c.a] = c.b; m2[c.b] = c.a; g2++; } }
                    fill(alive.begin(), alive.end(), 0);
                    if (g2 < NP + envi("A_RMGX", 0)) { g2 = blossomMax(P, g, m2); }
                }
                while (true) {
                    int v = -1;
                    for (int t = 0; t < P; t++) if (alive[t] && deg[t] > 0 && (v < 0 || deg[t] < deg[v])) v = t;
                    if (v < 0) break;
                    int u = -1;
                    for (int x : g[v]) if (alive[x] && (u < 0 || deg[x] < deg[u])) u = x;
                    if (u < 0) { alive[v] = 0; continue; }
                    m2[v] = u; m2[u] = v; g2++;
                    alive[v] = alive[u] = 0;
                    for (int x : g[v]) if (alive[x]) deg[x]--;
                    for (int x : g[u]) if (alive[x]) deg[x]--;
                }
                if (envi("A_BLOSSOM", Q6) && g2 < NP) {
                    // 第 6 段: 貪欲で足りないときは、花のアルゴリズム（Edmonds）で増える道を探して最大の組み合わせにする
                    vector<int> match(P, -1), par(P), base(P), qv; vector<char> used(P), blos(P);
                    for (int t = 0; t < P; t++) match[t] = m2[t];
                    auto lca = [&](int a, int b) {
                        vector<char> u2(P, 0);
                        while (true) { a = base[a]; u2[a] = 1; if (match[a] < 0) break; a = par[match[a]]; }
                        while (true) { b = base[b]; if (u2[b]) return b; b = par[match[b]]; }
                    };
                    auto markPath = [&](int v, int b, int ch) {
                        while (base[v] != b) { blos[base[v]] = blos[base[match[v]]] = 1; par[v] = ch; ch = match[v]; v = par[match[v]]; }
                    };
                    auto findPath = [&](int root) -> int {
                        fill(used.begin(), used.end(), 0); fill(par.begin(), par.end(), -1);
                        for (int i = 0; i < P; i++) base[i] = i;
                        used[root] = 1; qv.clear(); qv.push_back(root); size_t qh = 0;
                        while (qh < qv.size()) {
                            int v = qv[qh++];
                            for (int to : g[v]) {
                                if (base[v] == base[to] || match[v] == to) continue;
                                if (to == root || (match[to] >= 0 && par[match[to]] >= 0)) {
                                    int cb2 = lca(v, to);
                                    fill(blos.begin(), blos.end(), 0);
                                    markPath(v, cb2, to); markPath(to, cb2, v);
                                    for (int i = 0; i < P; i++) if (blos[base[i]]) { base[i] = cb2; if (!used[i]) { used[i] = 1; qv.push_back(i); } }
                                } else if (par[to] < 0) {
                                    par[to] = v;
                                    if (match[to] < 0) return to;
                                    used[match[to]] = 1; qv.push_back(match[to]);
                                }
                            }
                        }
                        return -1;
                    };
                    for (int root = 0; root < P && g2 < NP + 4; root++) {
                        if (match[root] >= 0 || g[root].empty()) continue;
                        int v = findPath(root);
                        if (v < 0) continue;
                        while (v >= 0) { int pv = par[v], ppv = match[pv]; match[v] = pv; match[pv] = v; v = ppv; }
                        g2++;
                    }
                    m2 = match;
                    if (getenv("A_DBG")) fprintf(stderr, "blossom: matching %d\n", g2);
                }
                if (g2 > NP) {
                    // 多すぎる分は点の大きい組から外す
                    vector<pair<double, int>> pl2;
                    for (int t = 0; t < P; t++) if (m2[t] > t) pl2.push_back({pcost(t, m2[t]), t});
                    sort(pl2.rbegin(), pl2.rend());
                    for (int z = 0; z < g2 - NP; z++) { int t = pl2[z].second; m2[m2[t]] = -1; m2[t] = -1; }
                    g2 = NP;
                }
            } else
            for (auto& c : cds) {
                if (g2 >= NP) break;
                if (m2[c.a] >= 0 || m2[c.b] >= 0) continue;
                nChk++;
                if (!acycM(consM(c.a, c.b))) continue;
                nAcy++;
                m2[c.a] = c.b; m2[c.b] = c.a; g2++;
            }
            if (g2 >= NP) {
                mate = m2;
                singles.clear(); for (int t = 0; t < P; t++) if (mate[t] < 0) singles.push_back(t);
                rebuild();
                for (int t = 0; t < P; t++) { cyc[t] = 0; lx[t] = 0; }
                // 輪のない組どうしの入れ替えだけで詰める（相方の入れ替え・1 人の目標との入れ替え）
                long itN = (long)envd("A_RMIT", 300000);
                // A_RMWE > 0: 組の点に「合う並びの少なさ」 RMWE × log2(C!/L) を足す（並べ替えの手を減らす組を選ぶ）
                double RMWE = envd("A_RMWE", 0.0);
                auto lpen = [&](int a, int b) -> double { if (RMWE <= 0) return 0; int adj[8]; consFor(a, b, adj); return RMWE * linPen(adj); };
                double R1 = envd("A_RMT0", 1.0), R2 = envd("A_RMT1", 0.02);
                double hard = envd("A_RMHARD", 1.15);
                for (long it2 = 0; it2 < itN; it2++) {
                    if ((it2 & 1023) == 0 && elapsed() > hard) break;
                    double tp = R1 * pow(R2 / R1, (double)it2 / itN);
                    if (rng.rnd(2) && plist.size() >= 2) {
                        int a = plist[rng.rnd(plist.size())], c = plist[rng.rnd(plist.size())];
                        if (a == c) continue;
                        int b = mate[a], d = mate[c];
                        bool alt = rng.rnd(2);
                        int x1 = a, y1 = alt ? c : d, x2 = b, y2 = alt ? d : c;
                        double dlt = pcost(x1, y1) + pcost(x2, y2) - pcost(a, b) - pcost(c, d);
                        if (RMWE <= 0 && !(dlt <= 0 || rng.uni() < exp(-dlt / tp))) continue;
                        if (RMWE > 0 && dlt - 6 * RMWE > tp * 8) continue;
                        if (!acycM(consM(x1, y1)) || !acycM(consM(x2, y2))) continue;
                        if (RMWE > 0) { dlt += lpen(x1, y1) + lpen(x2, y2) - lpen(a, b) - lpen(c, d); if (!(dlt <= 0 || rng.uni() < exp(-dlt / tp))) continue; }
                        mate[x1] = y1; mate[y1] = x1; mate[x2] = y2; mate[y2] = x2;
                        rebuild();
                    } else if (!plist.empty() && !singles.empty()) {
                        int a = plist[rng.rnd(plist.size())];
                        if (rng.rnd(2)) a = mate[a];
                        int b = mate[a];
                        int si = rng.rnd(singles.size()), e = singles[si];
                        double dlt = pcost(a, e) - pcost(a, b);
                        if (RMWE <= 0 && !(dlt <= 0 || rng.uni() < exp(-dlt / tp))) continue;
                        if (RMWE > 0 && dlt - 6 * RMWE > tp * 8) continue;
                        if (!acycM(consM(a, e))) continue;
                        if (RMWE > 0) { dlt += lpen(a, e) - lpen(a, b); if (!(dlt <= 0 || rng.uni() < exp(-dlt / tp))) continue; }
                        mate[b] = -1; mate[a] = e; mate[e] = a; singles[si] = b;
                        rebuild();
                    }
                }
            }
            if (getenv("A_DBG")) fprintf(stderr, "rematch: got %d/%d  checked %ld acyclic %ld  t=%.3f\n", g2, NP, nChk, nAcy, elapsed());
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
                // 輪の組の「破る制約」を担う前のビットを、新しい比べる紙 nc へつなぎ替える。
                // nc はその組の目標 a で必ず下（a の制約は「X が nc より上」だけ）になる向きにつなぐので、
                // nc を通る輪はできず、残りは最適な並びに合うので輪が消える。ほかの組が輪にならないかは確かめる
                auto sinkFix = [&](int a, int b) -> bool {
                    int adj[8]; consFor(a, b, adj);
                    if (acyc(adj)) return true;
                    int full = (1 << C) - 1;
                    static int dpv[1 << 8], par[1 << 8];
                    for (int m = 0; m <= full; m++) dpv[m] = 1 << 20;
                    dpv[0] = 0;
                    for (int m = 0; m < full; m++) {
                        if (dpv[m] >= (1 << 20)) continue;
                        for (int v = 0; v < C; v++) if (!(m >> v & 1) && v != nc) {
                            int c = dpv[m] + __builtin_popcount(adj[v] & m);
                            if (c < dpv[m | 1 << v]) { dpv[m | 1 << v] = c; par[m | 1 << v] = v; }
                        }
                    }
                    int goalm = full & ~(1 << nc);
                    int pos[8], m = goalm, k = __builtin_popcount(goalm);
                    while (m) { int v = par[m]; pos[v] = --k; m &= ~(1 << v); }
                    pos[nc] = 99;
                    vector<int> fb;
                    for (u64 dd = (A[a] ^ A[b]) & frontMask; dd; dd &= dd - 1) {
                        int b0 = __builtin_ctzll(dd), f = fidx[b0];
                        int s = (A[a] >> b0 & 1) ? cu[f] : cv[f], t = (A[a] >> b0 & 1) ? cv[f] : cu[f];  // a は s が t より上を求める
                        if (s != nc && t != nc && pos[s] > pos[t]) fb.push_back(f);
                    }
                    if (fb.empty()) return false;
                    vector<int> ou(fb.size()), ov(fb.size());
                    for (size_t i = 0; i < fb.size(); i++) { ou[i] = cu[fb[i]]; ov[i] = cv[fb[i]]; }
                    auto checkAll = [&]() -> bool {
                        u64 bm = 0; for (int f : fb) bm |= 1ULL << fbit[f];
                        for (int t2 = 0; t2 < P; t2++) if (mate[t2] > t2 && ((A[t2] ^ A[mate[t2]]) & bm)) if (!pairOK(t2, mate[t2])) return false;
                        for (auto& tr : triples) { u64 d = (A[tr[0]] ^ A[tr[1]]) | (A[tr[0]] ^ A[tr[2]]); if (d & bm) { int m3[3] = {tr[0], tr[1], tr[2]}; if (!groupOK(m3, 3)) return false; } }
                        return true;
                    };
                    // X の選び方（cu 側か cv 側か）を数通り試す
                    int nf = fb.size();
                    for (int trial = 0; trial < 24; trial++) {
                        for (int i = 0; i < nf; i++) {
                            int f = fb[i], b0 = fbit[f];
                            int X = (trial == 0) ? ou[i] : (trial == 1 ? ov[i] : (rng.rnd(2) ? ou[i] : ov[i]));
                            if (A[a] >> b0 & 1) { cu[f] = X; cv[f] = nc; } else { cu[f] = nc; cv[f] = X; }
                        }
                        if (pairOK(a, b) && checkAll()) return true;
                    }
                    for (int i = 0; i < nf; i++) { cu[fb[i]] = ou[i]; cv[fb[i]] = ov[i]; }
                    return false;
                };
                for (int a = 0; a < P; a++) {
                    if (!(mate[a] > a && !pairOK(a, mate[a]))) continue;
                    int b = mate[a];
                    bool fixed = false;
                    if (SINKFIX && sinkFix(a, b)) { fixed = true; nSink++; if (getenv("A_DBG")) fprintf(stderr, "sink fix: pair (%d,%d) fixed\n", a, b); continue; }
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
                if (ex < 0 && SINKFIX) {
                    // 輪のない組が 1 人用どうしにない: 点の小さい順に、sinkFix で直せる組を探す
                    struct Cd { double c; int e, g; };
                    vector<Cd> cds;
                    for (int e = 0; e < P; e++) { if (mate[e] != -1) continue; for (int g = e + 1; g < P; g++) if (mate[g] == -1) cds.push_back({pcost(e, g), e, g}); }
                    sort(cds.begin(), cds.end(), [](const Cd& x, const Cd& y) { return x.c < y.c; });
                    for (size_t i = 0; i < cds.size() && i < 200 && ex < 0; i++) {
                        int e = cds[i].e, g = cds[i].g;
                        mate[e] = g; mate[g] = e;
                        if (sinkFix(e, g)) { ex = e; ey = g; }
                        else { mate[e] = mate[g] = -1; }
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
        badOut = bad;
        if (getenv("A_DBG")) fprintf(stderr, "pair SA: it %ld  ok %d  cyclic %d  cost/pair %.2f  t=%.3f\n", it, got, bad, got ? cost / got : 0.0, elapsed());
    }
    if ((badOut > 0 || got < NP) && FBK && fbDepth == 0 && elapsed() < envd("A_FBT", 0.80)) {
        if (getenv("A_DBG")) fprintf(stderr, "fallback: cyclic %d got %d/%d at t=%.3f -> F=%d\n", badOut, got, NP, elapsed(), F - envi("A_FBD", 2));
        fbDepth = 1; nFallback++; FOVR = max(30, F - envi("A_FBD", 2)); triples.clear();
        design();
        return;
    }
    if (got < NP) { fprintf(stderr, "pairs not enough: %d / %d\n", got, NP); }
    rankBefore[0] = 0;
    for (int i = 0; i < H; i++) rankBefore[i + 1] = rankBefore[i] | (1ULL << hb[i]);
    if (getenv("A_DBG") && (BSWP > 0 || RSWP > 0)) fprintf(stderr, "bit swaps accepted %ld  rank swaps %ld\n", nBsw, nRsw);
    // 3b. 組を固定したまま、比べる紙の割り当て（前のビットの黒の紙・白の紙）だけを詰め直す（第 3 段・設計）
    //     点 = Σ_組 log2(C! / 合う並びの数)。輪ができる変更は受けない（組の質は変わらない）
    if (envi("A_CREF", 0)) {
        vector<int> pl;
        for (int t = 0; t < P; t++) if (mate[t] > t) pl.push_back(t);
        vector<vector<int>> affP(F), affT(F);
        for (int a : pl) { u64 d = (A[a] ^ A[mate[a]]) & frontMask; while (d) { int b = __builtin_ctzll(d); d &= d - 1; affP[fidx[b]].push_back(a); } }
        for (int ti = 0; ti < (int)triples.size(); ti++) {
            auto& tr = triples[ti];
            u64 d = ((A[tr[0]] ^ A[tr[1]]) | (A[tr[0]] ^ A[tr[2]])) & frontMask;
            while (d) { int b = __builtin_ctzll(d); d &= d - 1; affT[fidx[b]].push_back(ti); }
        }
        vector<double> lp(P, 0);
        auto evalPair = [&](int a) -> double { int adj[8]; consFor(a, mate[a], adj); if (!acyc(adj)) return -1; return linPen(adj); };
        double tot = 0; int badStart = 0;
        for (int a : pl) { double v = evalPair(a); if (v < 0) { badStart++; v = 50; } lp[a] = v; tot += v; }
        double T1 = envd("A_CRT0", 0.5), T2 = envd("A_CRT1", 0.01);
        long itN = (long)envd("A_CRIT", 60000);
        double hard = envd("A_CRHARD", 1.55);
        long acc = 0;
        double tot0 = tot;
        static double nl[256];
        for (long it = 0; it < itN; it++) {
            if ((it & 255) == 0 && elapsed() > hard) break;
            double temp = T1 * pow(T2 / T1, (double)it / itN);
            int f = rng.rnd(F);
            if (affP[f].empty()) continue;
            int ou = cu[f], ov = cv[f];
            int nu, nv;
            if (rng.rnd(3) == 0) { nu = ov; nv = ou; }
            else { nu = rng.rnd(C); nv = rng.rnd(C - 1); if (nv >= nu) nv++; }
            if (nu == ou && nv == ov) continue;
            cu[f] = nu; cv[f] = nv;
            double dlt = 0; bool ok = true;
            auto& ap = affP[f];
            for (int i = 0; i < (int)ap.size(); i++) {
                double v = evalPair(ap[i]);
                if (v < 0) { if (lp[ap[i]] < 50) { ok = false; break; } v = 50; }
                nl[i] = v; dlt += v - lp[ap[i]];
            }
            if (ok) for (int ti : affT[f]) { int m3[3] = {triples[ti][0], triples[ti][1], triples[ti][2]}; if (!groupOK(m3, 3)) { ok = false; break; } }
            if (ok && (dlt <= 0 || rng.uni() < exp(-dlt / temp))) {
                for (int i = 0; i < (int)ap.size(); i++) lp[ap[i]] = nl[i];
                tot += dlt; acc++;
            } else { cu[f] = ou; cv[f] = ov; }
        }
        if (getenv("A_DBG")) fprintf(stderr, "comp refine: pairs %zu  log2(C!/L) per pair %.3f -> %.3f  accepted %ld  cyclic at start %d  t=%.2f\n",
                                     pl.size(), tot0 / max<size_t>(1, pl.size()), tot / max<size_t>(1, pl.size()), acc, badStart, elapsed());
    }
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
        double CAP0 = envd("A_CAP0", 2), CAP1 = envd("A_CAP1", 12);  // 第 5 段: 初めの束の大きさの傾き（2..12）
        for (int i = 0; i < H; i++) { cap[i] = max(2, (int)round(CAP0 + (CAP1 - CAP0) * i / max(1, H - 1))); tot += cap[i]; }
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
                if (tnow >= 1 || elapsed() > envd("A_SHARD", 1.25)) break;  // 第 3 段まとめ: 1.65 → 1.25
            }
            it++;
            double temp = T1 * pow(T2 / T1, tnow);
            if (BRSWP > 0 && rng.uni() < BRSWP) {
                // 取っ手のビット 2 つの rank を入れ替える（束 r1・r2 の取っ手のビットが入れ替わり、間の束の穴が変わる）
                int r1 = rng.rnd(H), r2 = rng.rnd(H);
                if (r1 == r2) continue;
                if (r1 > r2) swap(r1, r2);
                if (BRSWIN > 0 && r2 - r1 > BRSWIN) continue;
                int b1 = hb[r1], b2 = hb[r2];
                hb[r1] = b2; hb[r2] = b1; rnk[b2] = r1; rnk[b1] = r2;
                bool ok = true;
                for (int k2 : mem[r1]) if (!feasible(k2, r1)) { ok = false; break; }
                if (ok) for (int k2 : mem[r2]) if (!feasible(k2, r2)) { ok = false; break; }
                if (!ok) { hb[r1] = b1; hb[r2] = b2; rnk[b1] = r1; rnk[b2] = r2; continue; }
                for (int z = r1; z < H; z++) rankBefore[z + 1] = rankBefore[z] | (1ULL << hb[z]);
                static double nbc[64];
                double dlt = 0;
                for (int z = r1; z <= r2; z++) { nbc[z] = bundleCost(mem[z], z); dlt += nbc[z] - bc[z]; }
                if (dlt <= 0 || rng.uni() < exp(-dlt / temp)) { for (int z = r1; z <= r2; z++) bc[z] = nbc[z]; total += dlt; nBRsw++; }
                else {
                    hb[r1] = b1; hb[r2] = b2; rnk[b1] = r1; rnk[b2] = r2;
                    for (int z = r1; z < H; z++) rankBefore[z + 1] = rankBefore[z] | (1ULL << hb[z]);
                }
                continue;
            }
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
        // 第 5 段（束の作り）: 束の焼きなましは、空の束・1 枚の束・片方の色しかない束を残したまま終わることがある
        //   （1 枚動かしても罰 1000 が減らないので抜け出せない）。そうなると取っ手のビットの階段が崩れて誤りが出る
        //   （external_tools 0045 で 528 件）。足りない色の紙を、ほかの束を崩さない範囲で点の増えの小さい順に移して直す
        {
            auto colOf = [&](int k, int i) { return (int)(A[dp[k].t1] >> hb[i] & 1); };
            auto validB = [&](const vector<int>& m, int i) {
                if (m.size() < 2) return false;
                int has[2] = {0, 0};
                for (int k : m) has[colOf(k, i)] = 1;
                return has[0] && has[1];
            };
            int nrep = 0;
            for (int guard = 0; guard < 4 * H; guard++) {
                int bi = -1;
                for (int i = 0; i < H; i++) if (!validB(mem[i], i)) { bi = i; break; }
                if (bi < 0) break;
                int has[2] = {0, 0};
                for (int k : mem[bi]) has[colOf(k, bi)] = 1;
                int need = !has[0] ? 0 : (!has[1] ? 1 : -1);  // -1: 色はそろっているが枚数が足りない
                double bestd = 1e18; int bk = -1, bj = -1;
                for (int j = 0; j < H; j++) {
                    if (j == bi) continue;
                    for (int k : mem[j]) {
                        if (!feasible(k, bi)) continue;
                        if (need >= 0 && colOf(k, bi) != need) continue;
                        vector<int> mj = mem[j]; mj.erase(find(mj.begin(), mj.end(), k));
                        if (validB(mem[j], j) && !validB(mj, j)) continue;  // ほかの束を崩さない
                        vector<int> mi = mem[bi]; mi.push_back(k);
                        double dlt = bundleCost(mi, bi) + bundleCost(mj, j) - bc[bi] - bc[j];
                        if (dlt < bestd) { bestd = dlt; bk = k; bj = j; }
                    }
                }
                if (bk < 0) break;
                mem[bj].erase(find(mem[bj].begin(), mem[bj].end(), bk));
                mem[bi].push_back(bk); bundleOf[bk] = bi;
                total += bundleCost(mem[bi], bi) + bundleCost(mem[bj], bj) - bc[bi] - bc[bj];
                bc[bi] = bundleCost(mem[bi], bi); bc[bj] = bundleCost(mem[bj], bj);
                nrep++;
            }
            nBundleRepair += nrep;
            if (getenv("A_DBG") && nrep) fprintf(stderr, "bundle repair: %d moves\n", nrep);
        }
        if (getenv("A_DBG")) {
            fprintf(stderr, "design: pairs %d/%d  bundle cost %.3f per order  bundle SA it %ld  rank swaps %ld  t=%.2f  sizes:", got, NP, total / 256, it, nBRsw, elapsed());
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
        for (int ki = 0; ki < (int)m.size(); ki++) {
            int k = m[ki];
            const DPaper& p = dp[k];
            u64 msk = frontMask | rankBefore[i + 1];
            msk &= ~p.dm;
            if (id >= K) { fprintf(stderr, "too many papers\n"); exit(1); }
            pmask[id] = msk; pblack[id] = A[p.t1] & msk; home[id] = i; isComp[id] = 0; prio[id] = ki;  // 第 5 段: 範囲 for の写しの番地から数えていた不具合を直す（12_cmp_r.cc と同じ）
            paperOf[p.t1] = id; partnerOf[p.t1] = p.t2; gdiff[p.t1] = p.dm;
            if (p.t2 >= 0) { paperOf[p.t2] = id; partnerOf[p.t2] = p.t1; gdiff[p.t2] = p.dm; }
            if (p.t3 >= 0) { paperOf[p.t3] = id; partnerOf[p.t3] = p.t1; gdiff[p.t3] = p.dm; }
            id++;
        }
    }
    while (id < K) { pmask[id] = 0; pblack[id] = 0; home[id] = H; isComp[id] = 0; id++; }  // 余り（全部穴）
    for (int t = 0; t < P; t++) if (partnerOf[t] >= 0) consMask(t, gdiff[t], tadj[t]);
    if (getenv("A_DBG")) {
        double sdh = 0, sdf = 0, shole = 0, stail = 0, srel = 0, slin = 0; int np = 0;
        for (int t = 0; t < P; t++) {
            int k = paperOf[t], i = home[k];
            stail += H - 1 - i;
            shole += pc(gdiff[t] & rankBefore[i + 1] & handleMask);
            if (partnerOf[t] >= 0) {
                np++;
                sdh += pc(gdiff[t] & handleMask); sdf += pc(gdiff[t] & frontMask);
                int nr = 0; for (int x = 0; x < C; x++) nr += __builtin_popcount(tadj[t][x]); srel += nr;
                slin += linPen(tadj[t]);
            }
        }
        {
            int hp[64] = {0}, hs[64] = {0};
            for (int k = 0; k < K; k++) if (!isComp[k] && home[k] < H && pmask[k]) {
                bool pair = false; for (int t = 0; t < P; t++) if (paperOf[t] == k && partnerOf[t] >= 0) pair = true;
                (pair ? hp : hs)[home[k]]++;
            }
            fprintf(stderr, "bundle members (pair/single):");
            for (int i = 0; i < H; i++) fprintf(stderr, " %d/%d", hp[i], hs[i]);
            fprintf(stderr, "\n");
        }
        {
            // 第 5 段（束の作り）: 組の目標と 1 人の目標に分けた、覆えない取っ手のビットと束の中の位置
            double tl[2] = {0, 0}, hl[2] = {0, 0}, pos[2] = {0, 0}, bi[2] = {0, 0}; int n2[2] = {0, 0};
            for (int t = 0; t < P; t++) {
                int k = paperOf[t], i = home[k], ty = partnerOf[t] >= 0;
                n2[ty]++; tl[ty] += H - 1 - i; hl[ty] += pc(gdiff[t] & rankBefore[i + 1] & handleMask); pos[ty] += prio[k]; bi[ty] += i;
            }
            for (int ty = 0; ty < 2; ty++) fprintf(stderr, "  %s targets %d: bundle %.2f tail %.2f hole %.2f pos %.2f\n", ty ? "pair" : "single", n2[ty], bi[ty] / max(1, n2[ty]), tl[ty] / max(1, n2[ty]), hl[ty] / max(1, n2[ty]), pos[ty] / max(1, n2[ty]));
        }
        fprintf(stderr, "design stats: per target tail %.2f hole %.2f | pair targets %d: handle diff %.2f front diff %.2f relations %.2f log2(C!/L) %.2f\n",
                stail / P, shole / P, np, sdh / max(1, np), sdf / max(1, np), srel / max(1, np), slin / max(1, np));
    }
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
int q0dbg = 0;
bool SOFT = false, SOFTFAIL = false;  // 第 3 段まとめ（p から）: 試し走りでは見えない紙を動かしても止まらず印だけ立てる
bool SKIPINV = false; double cSkipInv = 0, cEmerg = 0;  // 第 3 段まとめ: 最後の手段では見えない紙を動かす手を出さない（誤りにはなりうるが落ちない）
static void mv(int k, int d) {
    int i = posOf(k);
    if (!visibleAt(i) && SKIPINV) { cSkipInv++; return; }
    if (!visibleAt(i) && SOFT) { SOFTFAIL = true; }
    else if (!visibleAt(i)) {
        int fc = 0; while (fc < (int)st.size() && !isComp[st[fc]]) fc++;
        fprintf(stderr, "invisible move k=%d pos=%d home=%d phase=%s firstComp=%d t=%d mp=%d(h%d) pair=%d keep=%d dec0=%d top:", k, i, home[k], PHASE, fc, DBG_T, DBG_MP, DBG_MP >= 0 ? home[DBG_MP] : -9, DBG_T >= 0 ? partnerOf[DBG_T] : -9, DBG_KEEP, DBG_D0);
        for (int z = 0; z < 6 && z < (int)st.size(); z++) fprintf(stderr, " %d(h%d)", st[z], isComp[st[z]] ? -1 : home[st[z]]);
        fprintf(stderr, "\n");
        exit(1);
    }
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
static long nArrSkip = 0;  // 第 5 段: 比べる紙が重ねの一番上 C 枚にそろっていない（残した紙が上にいる）ときは並べ替えを飛ばす（前は表の外を引いて落ちていた）
static void arrangeComps(int t) {
    int cur = curPermIdx();
    if (cur < 0) { nArrSkip++; return; }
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
double rsNest = 0, rsBlock = 0, rsHarm = 0, rsAbove = 0, rsDP = 0, rsHarmBits = 0;
double cRetMain = 0, cRetPaint = 0, cStayMain = 0, cStayPaint = 0, cRepMain = 0;
int lastMain = -1; char wasMain[K];
int PRW = 1, PRW2 = 1, PRW3 = 0, PRWMAXIT = 4;
double cRwDel = 0, cRw21 = 0, cRwTry = 0, cStuck = 0;
double cRet2 = 0, cStay = 0, cRepaint = 0, cTopPaint = 0, cFlip2 = 0, cPile = 0;
int PILE = 1, PILEMAX = 3, PKMAX = 3, K_PPILE = 0, K_PPILE_USED = 0, K_NEST = 0, K_PAINTB = 0;
int nestX[64], nestK[64];
double cMpOut = 0, cMpPile = 0, cMpTop = 0, cMpDirect = 0; int K_MPOUT = 1; double cRetry3 = 0, cRetry3Fail = 0, cRetry4 = 0;
double cNest = 0, cHidden = 0, cLateRep = 0, cNestO = 0; int K_LATEREP = 0, K_NESTO = 0; double K_LENW = 0; int K_EMPTYOK = 0; int nestI[K]; int K_DBGQ = -1, curQ = 0;
double cPaintDig = 0;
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
    // 部分的に残す（K_PPILE）: 新しい主の紙が 1 人用なら、主の紙に全部隠れる紙（home < b）だけ残し、塞ぐ紙だけ戻す
    if (!keepPile && K_PPILE && PILE && firstComp > 0 && partnerOf[t] < 0) {
        int nk = 0;
        bool mpInPile = false;
        for (int i = 0; i < firstComp; i++) if (st[i] == mp) mpInPile = true;
        if (!mpInPile) {
            for (int i = 0; i < firstComp; i++) { int y = st[i]; if (home[y] < b) { inPile[y] = 1; nk++; } }
            if (nk > 0) { keepPile = true; cPile += nk; }
        }
    } else if (keepPile) {
        for (int i = 0; i < firstComp; i++) inPile[st[i]] = 1;
    }
    if (keepPile) {
        // 積んだ紙に隠れて見えない外の紙は、新しい主の紙の下でも隠れたまま: この注文は残す（部分のときは見える紙で判定）
        if (!K_NEST) for (int i = firstComp; i < (int)st.size(); i++) if (isOut[st[i]] && !visibleAt(i)) {
            bool allPile = true;
            for (int z = 0; z < firstComp; z++) if (!inPile[st[z]]) allPile = false;
            if (allPile) inPile[st[i]] = 1;
        }
    }
    vector<int> ol;
    for (int q : st) if (isOut[q] && !inPile[q]) ol.push_back(q);
    if (isOut[mp]) { cMpOut++; if (inPile[mp]) cMpPile++; if (st[0] == mp) cMpTop++; }
    // 新しい主の紙が外に出ていて見えているなら、戻さずにそのまま一番上へ出す（K_MPOUT）
    bool mpDirect = false;
    if (K_MPOUT && isOut[mp] && !inPile[mp] && st[0] != mp && visibleAt(posOf(mp))) {
        mpDirect = true;
        ol.erase(find(ol.begin(), ol.end(), mp));
        cMpDirect++;
    }
    bool topIsOut = !keepPile && !isComp[st[0]] && isOut[st[0]];
    if (keepPile && !K_PPILE_USED) cPile += firstComp;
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
    int mpI0 = H;
    if (mpDirect) { int pi = posOf(mp); for (int i = pi + 1; i < (int)st.size(); i++) { int q = st[i]; if (!isComp[q] && !isOut[q]) { mpI0 = home[q]; break; } } }
    auto overlapsOther = [&](int x, int i, int j) -> bool {
        if (mpDirect && !(j < mpI0 || b < i)) return true;
        for (int y : ol) {
            if (y == x) continue;
            int a = oI0[y] < 0 ? 0 : oI0[y], bb = home[y];
            if (!(j < a || bb < i)) return true;
        }
        return false;
    };
    double f[65];
    int chJ[64], chX[64], chKind[64], chK[64], chX2[64];  // kind 0: 束の上から chK 枚目 1: 置き直し 2: 残す 3: 残した chX2 の上に chX を重ねる
    f[H] = 0;
    // 重ねて残す（K_NEST）: 残す紙 x（区間 i0..home[x]）の上に、束 jz の上から k 枚目の紙 z を区間 ip..jz で重ねる（ip <= i0）
    auto nestCost = [&](int x, int z, int ip, int jz, int k) -> double {
        int i0 = oI0[x], hx = home[x], E = max(jz, hx);
        double c = (1 + k + PNU) + (PNU - 1);
        for (int r = ip; r <= E; r++) {
            if (!bad[r]) continue;
            int bit = hb[r], want = (int)(A[t] >> bit & 1);
            if (r <= jz && (pmask[z] >> bit & 1)) { if ((int)(pblack[z] >> bit & 1) != want) return 1e18; continue; }
            if (r >= i0 && r <= hx && (pmask[x] >> bit & 1)) { if ((int)(pblack[x] >> bit & 1) != want) return 1e18; continue; }
            c += fc[r];
        }
        return c;
    };
    for (int i = H - 1; i >= 0; i--) {
        f[i] = f[i + 1] + fc[i]; chJ[i] = -1;
        if (K_NEST && STAY) for (int x : ol) {
            int i0 = oI0[x];
            if (i0 < i || x == mp) continue;
            if (i0 <= b && b <= home[x]) continue;  // 残す紙は主の取っ手のビットを塞げない
            if (K_NESTO) for (int z : ol) {
                if (z == x || z == mp) continue;
                int jz = home[z];
                if (jz <= home[x]) continue;
                if (i <= b && b <= jz) continue;
                if (!bad[jz] && false) continue;
                int E = max(jz, home[x]);
                double c = nestCost(x, z, i, jz, 0) - 1;  // z は戻すはずの 1 手を使うので、新しく出す 1 手はかからない
                if (c + f[E + 1] < f[i] - 1e-9) { f[i] = c + f[E + 1]; chJ[i] = E; chX[i] = z; chKind[i] = 5; chK[i] = 0; chX2[i] = x; }
            }
            for (int jz = max(i, home[x] + 1); jz < H; jz++) {  // z は取っ手のビット jz でしか見えないので、x の区間より後ろの束
                bool cbz = (i <= b && b <= jz);
                if (cbz && (!K_PAINTB || jz <= b)) continue;
                if (!bad[jz]) continue;
                int E = max(jz, home[x]);
                for (int k = 0; k < PKMAX && k < 8 && k + 1 - K_EMPTYOK < cnt[jz]; k++) {
                    int z = bl[jz][k];
                    double c = nestCost(x, z, i, jz, k);
                    if (c + f[E + 1] < f[i] - 1e-9) { f[i] = c + f[E + 1]; chJ[i] = E; chX[i] = z; chKind[i] = 3; chK[i] = k; chX2[i] = x; }
                }
            }
        }
        for (int j = i; j < H; j++) {
            bool cb = (i <= b && b <= j);
            if (cb && (!K_PAINTB || j <= b)) continue;  // 主の取っ手のビットを塞がない（主を出した後に置く新しい紙だけは、束 j > b なら塞いでよい）
            // 束 j の上から k 枚目の紙（上の k 枚をその下へ沈めてから使う）
            if (bad[j]) for (int k = 0; k < PKMAX && k < 8 && k + 1 - K_EMPTYOK < cnt[j]; k++) {
                double c = ivCost(bl[j][k], i, j, 1 + k + PNU + K_LENW * (j - i + 1));
                if (c + f[j + 1] < f[i] - 1e-9) { f[i] = c + f[j + 1]; chJ[i] = j; chX[i] = bl[j][k]; chKind[i] = 0; chK[i] = k; }
            }
            if (cb) {
                // 置き直しを主を出した後に回す（K_LATEREP）: 今は主の取っ手のビットより後ろ（oI0 > b）にいて、出した後も見えている紙だけ
                if (K_LATEREP && j > b) for (int x : ol) {
                    if (home[x] != j || x == mp || oI0[x] <= b) continue;
                    if (overlapsOther(x, i, j)) continue;
                    double c = ivCost(x, i, j, PNU);
                    if (c + f[j + 1] < f[i] - 1e-9) { f[i] = c + f[j + 1]; chJ[i] = j; chX[i] = x; chKind[i] = 4; }
                }
                continue;  // ここから先（置き直し・残す）は主を出す前に動かす / 動かさない紙なので塞げない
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
    for (int i = 0; i < H; i++) { sBad += bad[i]; sWrong += wrong[i]; }
    // 決めた区間
    vector<array<int, 4>> ivs;  // (i, j, x, kind)
    static char decided[K];
    for (int x : ol) decided[x] = 0;
    for (int i = 0; i < H;) {
        if (chJ[i] < 0) { i++; continue; }
        ivs.push_back({i, chJ[i], chX[i], chKind[i]});
        { int nb = 0; for (int k = i; k <= chJ[i]; k++) if (wrong[k] && (pmask[chX[i]] >> hb[k] & 1)) nb++; sIvBits += nb; sIvN++; }
        if (chKind[i] == 3) { decided[chX2[i]] = 2; nestX[i] = chX2[i]; nestK[i] = chK[i]; cNest++; }
        else if (chKind[i] == 5) { decided[chX2[i]] = 2; decided[chX[i]] = 5; nestX[i] = chX2[i]; nestI[chX[i]] = i; cNestO++; }
        else if (chKind[i] >= 1) decided[chX[i]] = chKind[i];
        i = chJ[i] + 1;
    }
    if (K_DBGQ >= 0 && curQ == K_DBGQ) {
        fprintf(stderr, "Q%d t=%d mp=%d b=%d pair=%d ol:", curQ, t, mp, b, partnerOf[t]);
        for (int x : ol) fprintf(stderr, " %d(h%d i0=%d dec=%d)", x, home[x], oI0[x], decided[x]);
        fprintf(stderr, "\n ivs:");
        for (auto& v : ivs) fprintf(stderr, " [%d..%d x=%d(h%d) kind %d%s]", v[0], v[1], v[2], home[v[2]], v[3], v[3] == 3 ? " nest" : "");
        fprintf(stderr, "\n bad/wrong:");
        for (int i = 0; i < H; i++) if (bad[i]) fprintf(stderr, " r%d%s", i, wrong[i] ? "*" : "");
        fprintf(stderr, "\n");
    }
    PHASE = "outs";
    DBG_T = t; DBG_MP = mp; DBG_KEEP = keepPile; DBG_D0 = ol.empty() ? -9 : decided[ol[0]];
    // 実行 1: 外の紙（上から順に）
    size_t o0 = ops.size();
    for (int x : ol) {
        if (decided[x] == 2) { cStay++; if (wasMain[x]) cStayMain++; else cStayPaint++; continue; }
        if (decided[x] == 4) continue;  // 主を出した後に置き直す
        if (decided[x] == 5) {  // 残す紙の上に重ねる
            int i = nestI[x], xs = nestX[i];
            int xi = posOf(x);
            int ti = (i == oI0[xs]) ? posOf(xs) : firstInPlace(st, isOut, i);
            if (ti < 0) ti = st.size();
            mv(x, ti - (xi < ti ? 1 : 0));
            cRepaint++; if (wasMain[x]) cRepMain++; wasMain[x] = 0;
            continue;
        }
        if (K_NEST && !visibleAt(posOf(x))) { cHidden++; continue; }  // 上の紙に完全に隠れている外の紙: 何も見せないので残す
        if (decided[x] == 1) {
            if (PRW && !visibleAt(posOf(x))) { cStuck++; continue; }
            int i = -1;
            for (auto& v : ivs) if (v[2] == x) i = v[0];
            int xi = posOf(x);
            int ti = firstInPlace(st, isOut, i);
            if (ti < 0) ti = st.size();
            mv(x, ti - (xi < ti ? 1 : 0));
            cRepaint++; if (wasMain[x]) cRepMain++; wasMain[x] = 0;
            continue;
        }
        {
            int i0 = oI0[x];
            if (i0 < 0) rsAbove++;
            else if (i0 <= b && b <= home[x]) rsBlock++;
            else if (ivCost(x, i0, home[x], 0) > 1e17) { rsHarm++;
                // 合わないビットを、束の一番上の紙 z 1 枚で x の上から覆えるか（z は区間 i'..home[z] を塗る。主の取っ手のビットを塞がない）
                int mlo = 99, mhi = -1;
                for (int k = i0; k <= home[x]; k++) if (bad[k] && (pmask[x] >> hb[k] & 1) && (int)(pblack[x] >> hb[k] & 1) != (int)(A[t] >> hb[k] & 1)) { mlo = min(mlo, k); mhi = max(mhi, k); }
                bool can = false;
                for (int j = mhi; j < H && !can; j++) {
                    if (cnt[j] < 2 || tp[j] < 0) continue;
                    int z = tp[j];
                    for (int ip = (b < mlo ? b + 1 : 0); ip <= mlo && !can; ip++) {
                        if (ip <= b && b <= j) continue;
                        if (ivCost(z, ip, j, 0) < 1e17) can = true;
                    }
                }
                if (can) rsNest++; for (int k = i0; k <= home[x]; k++) if (bad[k] && (pmask[x] >> hb[k] & 1) && (int)(pblack[x] >> hb[k] & 1) != (int)(A[t] >> hb[k] & 1)) rsHarmBits++; }
            else rsDP++;
        }
        if (PRW && !visibleAt(posOf(x))) { cStuck++; continue; }  // 先に戻した紙に覆われた: この注文は残す（p から）
        int d = returnDepthOn(st, isOut, x, t, mp);
        mv(x, d);
        isOut[x] = 0;
        cRet2++; if (wasMain[x]) cRetMain++; else cRetPaint++; wasMain[x] = 0;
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
        int digGuard = 0;  // 第 3 段まとめ: 最後の手段（手を出さない）でも止まるように
        while (top >= 0 && top < pi && digGuard++ < 2 * K) {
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
    isOut[mp] = 1; lastMain = mp; wasMain[mp] = 1;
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
            if (v[3] == 4) {
                int xi = posOf(x);
                int ti = firstInPlace(st, isOut, v[0]);
                if (ti < 0) ti = st.size();
                mv(x, ti - (xi < ti ? 1 : 0));
                cRepaint++; cLateRep++; if (wasMain[x]) cRepMain++; wasMain[x] = 0;
                for (int k = v[0]; k <= v[1]; k++) if (bad[k] && !(pmask[x] >> hb[k] & 1)) fixBit(hb[k], A[t] >> hb[k] & 1);
                i = v[1] + 1;
                continue;
            }
            if (v[3] == 5) {
                int xs = nestX[v[0]], jz = home[x], i0 = oI0[xs], hx = home[xs];
                for (int k = v[0]; k <= v[1]; k++) {
                    if (!bad[k]) continue;
                    if (k <= jz && (pmask[x] >> hb[k] & 1)) continue;
                    if (k >= i0 && k <= hx && (pmask[xs] >> hb[k] & 1)) continue;
                    fixBit(hb[k], A[t] >> hb[k] & 1);
                }
                i = v[1] + 1;
                continue;
            }
            if (v[3] == 3) {
                int xs = nestX[v[0]], jz = home[x], moved = 0;
                for (int g = 0; g < 8; g++) {
                    int top = firstInPlace(st, isOut, jz), xi0 = posOf(x);
                    if (top < 0 || top >= xi0) break;
                    mv(st[top], (xi0 - 1) + 1 + moved);
                    moved++;
                    cPaintDig++;
                }
                int xi = posOf(x);
                int ti = (v[0] == oI0[xs]) ? posOf(xs) : firstInPlace(st, isOut, v[0]);
                if (ti < 0) ti = st.size();
                mv(x, ti - (xi < ti ? 1 : 0));
                isOut[x] = 1;
                cTopPaint++;
                int i0 = oI0[xs], hx = home[xs];
                for (int k = v[0]; k <= v[1]; k++) {
                    if (!bad[k]) continue;
                    if (k <= jz && (pmask[x] >> hb[k] & 1)) continue;
                    if (k >= i0 && k <= hx && (pmask[xs] >> hb[k] & 1)) continue;
                    fixBit(hb[k], A[t] >> hb[k] & 1);
                }
                i = v[1] + 1;
                continue;
            }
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

// ---- 第 3 段まとめ: 12_cmp_p.cc の手の列の書き換え（rewriteOrder 一式）----
// ================= 第 3 段（計画の探索）: 手の列の書き換え =================
// 1 注文の手の列を、始めの重ね S0 から動かし直して、
//   (a) 1 手を消しても表示が目標になる → 消す
//   (b) 2 手を消して、最後に 1 手（見えている紙 k を深さ d へ）を足すと表示が目標になる → 2 手を 1 手に
// を試す。点は「手数 + PNU × 外の紙の数」。外の紙は、書き換えたあとの重ねから
// 「比べる紙より上の紙」と「比べる紙より下で、束の並び（home の広義単調増加の最長列）から外れた紙」として数え直す。
double PRW_TL = 1.78, RWPNU = 1.0;
double TL_TOTAL = 1.85, TL_MARGIN = 0.03, RW_DEADLINE = 1e9, tRwSpent = 0;  // 第 3 段まとめ: 全体の時間の目安と、書き換えの締め切り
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
    static char wm0[K]; memcpy(wm0, wasMain, K); int lm0 = lastMain;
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
    memcpy(wasMain, wm0, K); lastMain = lm0;
    return ok;
}
static void rewriteOrder(const vector<int>& S0, int t) {
    u64 T = A[t];
    static char of[K], ofb[K], ofT[K];
    vector<int> S;
    for (int it = 0; it < PRWMAXIT; it++) {
        if (elapsed() > min(PRW_TL, RW_DEADLINE)) return;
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


static int mem_size_of(int b) { int c = 0; for (int k = 0; k < K; k++) if (!isComp[k] && home[k] == b && pmask[k]) c++; return c; }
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
    if (getenv("A_DBG")) {
        int bad = 0;
        for (int t = 0; t < P; t++) if (partnerOf[t] >= 0) {
            bool ok = false;
            for (int p = 0; p < NPERM && !ok; p++) if (permValid(p, tadj[t])) ok = true;
            if (!ok) { bad++; fprintf(stderr, "infeasible target %d (partner %d, paper %d, triple? %d)\n", t, partnerOf[t], paperOf[t], paperOf[t] == paperOf[partnerOf[t]] ? 0 : 1); }
        }
        fprintf(stderr, "infeasible pair targets: %d  C=%d\n", bad, C);
    }
    RETSLOT = envi("A_RETSLOT", 0);
    STAY = envi("A_STAY", 1); PLAN2 = envi("A_PLAN2", 1);
    K_PPILE = envi("K_PPILE", 1); K_NEST = envi("K_NEST", 1); K_PAINTB = envi("K_PAINTB", 1); K_DBGQ = envi("K_DBGQ", -1); K_LATEREP = envi("K_LATEREP", 0); K_NESTO = envi("K_NESTO", 0); K_MPOUT = envi("K_MPOUT", 1); K_LENW = envd("K_LENW", 0); K_EMPTYOK = envi("K_EMPTYOK", 1);
    PILE = envi("A_PILE", 1); PILEMAX = envi("A_PILEMAX", 3); PKMAX = envi("A_PKMAX", 3);
    DRYN = envi("A_DRYN", 24);
    PRW = envi("A_PRW", 1); PRW2 = envi("A_PRW2", 1); PRW3 = envi("A_PRW3", 0); PRWMAXIT = envi("A_PRWIT", 4); PRW_TL = envd("A_PRWTL", 1.78); TL_TOTAL = envd("A_TLT", 1.85); TL_MARGIN = envd("A_TLM", 0.03); RWPNU = envd("A_RWPNU", 0.8);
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
    double tNoRw = 0;  // 書き換え以外にかかった時間（入出力の待ちを含む）の合計
    for (int q = 0; q < R; q++) {
        double tq0 = elapsed(), rw0 = tRwSpent;
        // 第 3 段まとめ: 残りの注文を書き換えなしで終えるのに要る時間を見込み、それを残せる所までだけ書き換える
        if (q > 0) RW_DEADLINE = TL_TOTAL - (R - q) * (tNoRw / q) - TL_MARGIN;
        int t;
        if (scanf("%d", &t) != 1) return 0;
        if (t < 0) return 0;
        ops.clear(); curQ = q; q0dbg = q;
        int mp = paperOf[t];
        if (PLAN2) {
            vector<int> st0 = st;
            bool emergNow = false;
            {
                // 試しに計画して（見えない紙を動かす手があれば失敗）、だめなら主の紙をそのまま出す工夫（K_MPOUT）を切ってやり直す（p の安全網）
                static char ofS[K], wmS[K]; memcpy(ofS, isOut, K); memcpy(wmS, wasMain, K); vector<int> outsS = outs; int lmS = lastMain;
                SOFT = true; SOFTFAIL = false;
                processOrder(t, cComp, cDig, cBring, cFix, cPairOrd);
                static int EMERGQ = envi("A_EMERGQ", -1);  // 確かめ用: この注文で最後の手段まで進める
                bool bad = SOFTFAIL || display() != A[t] || q == EMERGQ;
                SOFT = false; SOFTFAIL = false;
                if (bad) {
                    cFallback++;
                    st = st0; ops.clear(); memcpy(isOut, ofS, K); memcpy(wasMain, wmS, K); outs = outsS; lastMain = lmS;
                    int sk = K_MPOUT; K_MPOUT = 0;
                    SOFT = true; SOFTFAIL = false;
                    processOrder(t, cComp, cDig, cBring, cFix, cPairOrd);
                    bool bad2 = SOFTFAIL || q == EMERGQ;
                    SOFT = false; SOFTFAIL = false;
                    // 第 4 段: 2 回目が見えない紙を動かさなくても、表示が目標と違えば誤りになる。
                    // 持ち越しの工夫を順に切ってやり直し、表示の合う計画を探す（まれにしか通らない）
                    static int RETRY3 = envi("A_RETRY3", 1);
                    if (!bad2 && RETRY3 && display() != A[t]) {
                        vector<int> st2 = st; vector<pair<int, int>> ops2 = ops;
                        static char of2[K], wm2[K]; memcpy(of2, isOut, K); memcpy(wm2, wasMain, K); vector<int> outs2 = outs; int lm2 = lastMain;
                        int sv[5] = {K_NEST, K_PAINTB, K_PPILE, PILE, K_EMPTYOK};
                        bool okk = false;
                        for (int lv = 0; lv < 3 && !okk; lv++) {
                            st = st0; ops.clear(); memcpy(isOut, ofS, K); memcpy(wasMain, wmS, K); outs = outsS; lastMain = lmS;
                            K_NEST = 0; if (lv >= 1) { K_PAINTB = 0; K_EMPTYOK = 0; } if (lv >= 2) { K_PPILE = 0; PILE = 0; }
                            SOFT = true; SOFTFAIL = false;
                            processOrder(t, cComp, cDig, cBring, cFix, cPairOrd);
                            okk = !SOFTFAIL && display() == A[t];
                            SOFT = false; SOFTFAIL = false;
                            K_NEST = sv[0]; K_PAINTB = sv[1]; K_PPILE = sv[2]; PILE = sv[3]; K_EMPTYOK = sv[4];
                        }
                        // 第 4 段（設計の速さ）: それでも合わなければ、2 回目の結果から違うビットを 1 つずつ直す（反転と同じ手）。
                        // 動かした紙は束の外の印をつけ、次の注文で戻させる。見えない紙を動かす手が要るなら諦める
                        static int RETRY4 = envi("A_RETRY4", 1);
                        if (!okk && RETRY4) {
                            st = st2; ops = ops2; memcpy(isOut, of2, K); memcpy(wasMain, wm2, K); outs = outs2; lastMain = lm2;
                            SOFT = true; SOFTFAIL = false;
                            for (int rep = 0; rep < 6 && !SOFTFAIL; rep++) {
                                u64 w = display() ^ A[t];
                                if (!w) break;
                                for (u64 x = w; x && !SOFTFAIL; x &= x - 1) {
                                    int b = __builtin_ctzll(x);
                                    if (((display() ^ A[t]) >> b & 1) == 0) continue;
                                    fixBit(b, (int)(A[t] >> b & 1));
                                }
                            }
                            okk = !SOFTFAIL && display() == A[t] && (int)ops.size() <= 2 * K;
                            SOFT = false; SOFTFAIL = false;
                            if (okk) {
                                for (size_t i = ops2.size(); i < ops.size(); i++) { int k2 = ops[i].first; if (!isComp[k2] && k2 != mp) isOut[k2] = 1; }
                                outs.clear(); for (int q2 : st) if (isOut[q2]) outs.push_back(q2);
                                cRetry4++;
                            }
                        }
                        if (okk) cRetry3++;
                        else { st = st2; ops = ops2; memcpy(isOut, of2, K); memcpy(wasMain, wm2, K); outs = outs2; lastMain = lm2; cRetry3Fail++; }
                    }
                    if (bad2) {
                        // 最後の手段: 見えない紙を動かす手は出さずに進める（表示は合わないかもしれないが、落ちない）
                        cEmerg++; emergNow = true;
                        st = st0; ops.clear(); memcpy(isOut, ofS, K); memcpy(wasMain, wmS, K); outs = outsS; lastMain = lmS;
                        SKIPINV = true;
                        processOrder(t, cComp, cDig, cBring, cFix, cPairOrd);
                        SKIPINV = false;
                    }
                    K_MPOUT = sk;
                }
            }
            if (PRW && !emergNow) { double tr0 = elapsed(); size_t n0 = ops.size(); rewriteOrder(st0, t); cRwDel += n0 - ops.size(); tRwSpent += elapsed() - tr0; }
            {
                // 第 5 段（束の作り）: 設計の点を実測に合わせるための記録（A_CALIB=ファイル名）。tools/postA5h/calib.py で回帰する
                static FILE* cal = getenv("A_CALIB") ? fopen(getenv("A_CALIB"), "a") : nullptr;
                if (cal) {
                    int b0 = home[mp], pi0 = -1, dep = 0, outS = 0;
                    for (int i = 0; i < (int)st0.size(); i++) if (st0[i] == mp) { pi0 = i; break; }
                    int fc = 0; while (fc < (int)st0.size() && !isComp[st0[fc]]) fc++;
                    if (pi0 < fc) outS = 1;
                    else for (int i = fc; i < pi0; i++) if (!isComp[st0[i]] && home[st0[i]] == b0) dep++;
                    int tail = H - 1 - b0, hole = pc(gdiff[t] & rankBefore[b0 + 1] & handleMask) * (partnerOf[t] >= 0);
                    fprintf(cal, "%d %d %d %d %d %d %d %d %d %d\n", q, t, partnerOf[t] >= 0, b0, tail, hole, dep, outS, (int)ops.size(), mem_size_of(b0));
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
        tNoRw += (elapsed() - tq0) - (tRwSpent - rw0);
    }
    fprintf(stderr, "design-info: F=%d C=%d fallback %d q6fallback %ld retry4 %.0f retry3fail %.0f arrskip %ld bundlerepair %ld\n", F, C, nFallback, nQ6Fallback, cRetry4, cRetry3Fail, nArrSkip, nBundleRepair);  // 第 4 段: やり直しの回数（判定機の点には影響しない）
    if (getenv("A_DBG")) {
        fprintf(stderr, "ops/order %.3f errors %d time %.2f\n", totalOps / (double)R, errors, elapsed());
        fprintf(stderr, "retry3: ok %.0f fail %.0f\n", cRetry3, cRetry3Fail);
        fprintf(stderr, "time: no-rewrite %.3f rewrite %.3f | emergency %.0f skipped-invisible %.0f\n", tNoRw, tRwSpent, cEmerg, cSkipInv);
        fprintf(stderr, "breakdown: return %.3f comp %.3f (pair orders %.3f) dig %.3f bring %.3f fix %.3f | bad bits %.2f wrong %.2f\n",
                cRet / R, cComp / R, cPairOrd / R, cDig / R, cBring / R, cFix / R, cBad / R, cWrong / R);
        if (PLAN2) fprintf(stderr, "plan2: return %.3f stay %.3f repaint %.3f toppaint %.3f flips %.3f pile %.3f paintdig %.3f\n", cRet2 / R, cStay / R, cRepaint / R, cTopPaint / R, cFlip2 / R, cPile / R, cPaintDig / R);
        if (PLAN2) fprintf(stderr, "mpout %.4f (pile %.4f top %.4f direct %.4f) nest %.3f nesto %.3f hidden %.3f laterep %.3f | retwhy: above %.3f block %.3f harm %.3f (nestable %.3f, bits %.2f) dp %.3f\n", cMpOut / R, cMpPile / R, cMpTop / R, cMpDirect / R, cNest / R, cNestO / R, cHidden / R, cLateRep / R, rsAbove / R, rsBlock / R, rsHarm / R, rsNest / R, rsHarm ? rsHarmBits / rsHarm : 0.0, rsDP / R);
        if (PLAN2) fprintf(stderr, "retsplit: main ret %.3f stay %.3f repaint %.3f | paint ret %.3f stay %.3f\n", cRetMain / R, cStayMain / R, cRepMain / R, cRetPaint / R, cStayPaint / R);
        if (PRW) fprintf(stderr, "rewrite: saved %.3f per order, applied %.3f, tries %.0f, stuck %.0f, dryreject %.0f, fallback %.0f, time %.2f\n", cRwDel / R, cRw21 / R, cRwTry / R, cStuck, cDryReject, cFallback, elapsed());
        if (PLAN2) fprintf(stderr, "fixstat: bad %.2f wrong %.2f | flips n %.2f (1手 %.2f, 2手以上 %.2f) | intervals %.2f fixing %.2f wrong bits each\n", sBad / R, sWrong / R, sFlipN / R, sFc1 / R, sFc2 / R, sIvN / R, sIvN ? sIvBits / sIvN : 0.0);
        fprintf(stderr, "bad = hole %.2f + tail %.2f ; dig by bundle size:", cHole / R, cTail / R);
        for (int z = 1; z < 20; z++) if (cDigN[z] > 0) fprintf(stderr, " %d:%.2f(%d)", z, cDigBySize[z] / cDigN[z], (int)cDigN[z]);
        fprintf(stderr, "\n");
    }
    return 0;
}

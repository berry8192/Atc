// 10_free: 自由形状の紙 + 盤面全体でのビームサーチ（ブロックに縛られない汎用エンジン）
// local mode: ./a.out local < in/0000.txt  (入力末尾の注文列を使って自己シミュレーション)
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
static const int N = 64, K = 192, P = 256, R = 1024;
static const u64 ALL = ~0ULL;

static u64 tgt[P];
static u64 supp[K], colr[K];

static inline double now_sec() {
    using namespace std::chrono;
    static auto t0 = steady_clock::now();
    return duration<double>(steady_clock::now() - t0).count();
}

struct RNG {
    u64 s;
    RNG(u64 x = 88172645463325252ULL) : s(x) {}
    u64 next() { s ^= s << 7; s ^= s >> 9; return s; }
    int nextInt(int n) { return (int)(next() % (u64)n); }
    double nextD() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
} rng;

static int getenvi(const char* k, int d) { const char* v = getenv(k); return v ? atoi(v) : d; }
static double getenvd(const char* k, double d) { const char* v = getenv(k); return v ? atof(v) : d; }

// ---------------- design ----------------
static int DESIGN = 0;
static void design() {
    for (int k = 0; k < K; k++) supp[k] = colr[k] = 0;
    DESIGN = getenvi("DES", 0);
    if (DESIGN == 0) {
        // trivial
        for (int j = 0; j < N; j++) {
            supp[2 * j] = 1ULL << j; colr[2 * j] = 0;
            supp[2 * j + 1] = 1ULL << j; colr[2 * j + 1] = 1ULL << j;
        }
    } else if (DESIGN == 1) {
        // singles W/B for all windows (128) + 64 random target fragments of size S
        int S = getenvi("S", 8);
        for (int j = 0; j < N; j++) {
            supp[64 + 2 * j] = 1ULL << j; colr[64 + 2 * j] = 0;
            supp[64 + 2 * j + 1] = 1ULL << j; colr[64 + 2 * j + 1] = 1ULL << j;
        }
        for (int k = 0; k < 64; k++) {
            int t = rng.nextInt(P);
            u64 m = 0;
            while (__builtin_popcountll(m) < S) m |= 1ULL << rng.nextInt(N);
            supp[k] = m; colr[k] = tgt[t] & m;
        }
    } else if (DESIGN == 2) {
        // aligned blocks of size B: each block gets 3B pieces = most frequent full-block patterns
        int B = getenvi("B", 4);
        int nb = N / B;
        int k = 0;
        for (int b = 0; b < nb; b++) {
            u64 m = ((B == 64) ? ALL : ((1ULL << B) - 1)) << (b * B);
            map<u64, int> cnt;
            for (int t = 0; t < P; t++) cnt[tgt[t] & m]++;
            vector<pair<int, u64>> v;
            for (auto& e : cnt) v.push_back({-e.second, e.first});
            sort(v.begin(), v.end());
            int per = 3 * B;
            for (int q = 0; q < per && q < (int)v.size(); q++) { supp[k] = m; colr[k] = v[q].second; k++; }
            while (k < (b + 1) * per) { supp[k] = m; colr[k] = rng.next() & m; k++; }
        }
    } else if (DESIGN == 4) {
        // random staircase: support size grows with index, random colors (CM=0) or target-based (CM=1)
        double g = getenvd("G", 1.0);
        int CM = getenvi("CM", 0);
        for (int k = 0; k < K; k++) {
            int s = (int)round(1 + 63.0 * pow(k / 191.0, g));
            u64 m = 0;
            while (__builtin_popcountll(m) < s) m |= 1ULL << rng.nextInt(N);
            supp[k] = m;
            colr[k] = (CM ? tgt[rng.nextInt(P)] : rng.next()) & m;
        }
    } else if (DESIGN == 5) {
        // NC nested chains (supports = prefixes of random permutations), interleaved by size
        int NC = getenvi("NC", 3);
        int CM = getenvi("CM", 0);
        int per = K / NC;  // pieces per chain
        vector<vector<int>> perm(NC, vector<int>(N));
        for (int c = 0; c < NC; c++) {
            iota(perm[c].begin(), perm[c].end(), 0);
            for (int i = N - 1; i > 0; i--) swap(perm[c][i], perm[c][rng.nextInt(i + 1)]);
        }
        int k = 0;
        for (int i = 0; i < per; i++)
            for (int c = 0; c < NC; c++) {
                int len = (int)((long long)(i + 1) * N / per);
                if (len < 1) len = 1;
                u64 m = 0;
                for (int q = 0; q < len; q++) m |= 1ULL << perm[c][q];
                supp[k] = m;
                colr[k] = (CM ? tgt[rng.nextInt(P)] : rng.next()) & m;
                k++;
            }
    } else if (DESIGN == 6) {
        // aligned blocks of size B; per block 3B pieces: 2B singles (W/B) + B pieces of random sub-supports (size>=2)
        // colors of multi pieces: most frequent target pattern on that support (CM=1) or random (CM=0)
        int B = getenvi("B", 4);
        int CM = getenvi("CM", 1);
        int nb = N / B;
        vector<pair<int, pair<u64, u64>>> pcs;  // (size, (supp,col))
        for (int b = 0; b < nb; b++) {
            u64 bm = ((B == 64) ? ALL : ((1ULL << B) - 1)) << (b * B);
            for (int q = 0; q < B; q++) {
                int w = b * B + q;
                pcs.push_back({1, {1ULL << w, 0}});
                pcs.push_back({1, {1ULL << w, 1ULL << w}});
            }
            for (int q = 0; q < B; q++) {
                u64 m = 0;
                int s = 2 + rng.nextInt(B - 1);
                while (__builtin_popcountll(m) < s) m |= 1ULL << (b * B + rng.nextInt(B));
                u64 c;
                if (CM) {
                    map<u64, int> cnt;
                    for (int t = 0; t < P; t++) cnt[tgt[t] & m]++;
                    vector<pair<int, u64>> v;
                    for (auto& e : cnt) v.push_back({-e.second, e.first});
                    sort(v.begin(), v.end());
                    c = v[min((int)v.size() - 1, q / 2)].second;
                } else c = rng.next() & m;
                pcs.push_back({s, {m, c}});
            }
            (void)bm;
        }
        // order: multi pieces first? (MF=1) else singles first
        int MF = getenvi("MF", 0);
        stable_sort(pcs.begin(), pcs.end(), [&](const auto& a, const auto& b) { return MF ? a.first > b.first : a.first < b.first; });
        for (int k = 0; k < K; k++) { supp[k] = pcs[k].second.first; colr[k] = pcs[k].second.second; }
    } else if (DESIGN == 7) {
        // full staircase: P_j (j<64) support = {s(j)} + random subset (density RHO) of {s(0..j-1)}
        // reserve pieces (64..191): support random subset of all windows with density RHO2, both colors random
        double rho = getenvd("RHO", 0.5), rho2 = getenvd("RHO2", 0.5);
        vector<int> sg(N);
        iota(sg.begin(), sg.end(), 0);
        for (int i = N - 1; i > 0; i--) swap(sg[i], sg[rng.nextInt(i + 1)]);
        for (int j = 0; j < N; j++) {
            u64 m = 1ULL << sg[j];
            for (int q = 0; q < j; q++) if (rng.nextD() < rho) m |= 1ULL << sg[q];
            supp[j] = m; colr[j] = rng.next() & m;
        }
        for (int k = N; k < K; k++) {
            u64 m = 0;
            for (int q = 0; q < N; q++) if (rng.nextD() < rho2) m |= 1ULL << q;
            if (!m) m = 1ULL << rng.nextInt(N);
            supp[k] = m; colr[k] = rng.next() & m;
        }
    } else if (DESIGN == 8) {
        // staircase 64 (as DES 7) + W/B singles below
        double rho = getenvd("RHO", 0.5);
        vector<int> sg(N);
        iota(sg.begin(), sg.end(), 0);
        for (int i = N - 1; i > 0; i--) swap(sg[i], sg[rng.nextInt(i + 1)]);
        int NS = getenvi("NS", 64);
        for (int j = 0; j < NS; j++) {
            u64 m = 1ULL << sg[j % N];
            for (int q = 0; q < j % N; q++) if (rng.nextD() < rho) m |= 1ULL << sg[q];
            supp[j] = m; colr[j] = rng.next() & m;
        }
        for (int j = 0; j < N; j++) {
            supp[NS + 2 * j] = 1ULL << j; colr[NS + 2 * j] = 0;
            supp[NS + 2 * j + 1] = 1ULL << j; colr[NS + 2 * j + 1] = 1ULL << j;
        }
    } else if (DESIGN == 9) {
        // per block of B windows: nested staircase of B pieces (colors: frequent target patterns on the prefix) on top,
        // then W/B singles of the block below
        int B = getenvi("B", 8);
        int nb = N / B, k = 0;
        vector<pair<u64,u64>> top, bot;
        for (int b = 0; b < nb; b++) {
            vector<int> sg(B);
            for (int q = 0; q < B; q++) sg[q] = b * B + q;
            for (int i = B - 1; i > 0; i--) swap(sg[i], sg[rng.nextInt(i + 1)]);
            for (int j = 0; j < B; j++) {
                u64 m = 0;
                for (int q = 0; q <= j; q++) m |= 1ULL << sg[q];
                u64 c = tgt[rng.nextInt(P)] & m;
                top.push_back({m, c});
            }
            for (int q = 0; q < B; q++) { int w = b * B + q; bot.push_back({1ULL << w, 0}); bot.push_back({1ULL << w, 1ULL << w}); }
        }
        for (auto& e : top) { supp[k] = e.first; colr[k] = e.second; k++; }
        for (auto& e : bot) { supp[k] = e.first; colr[k] = e.second; k++; }
    } else if (DESIGN == 3) {
        // per window: W/B singles (128) + pairs (adjacent) complement pieces
        for (int j = 0; j < N; j++) {
            supp[64 + 2 * j] = 1ULL << j; colr[64 + 2 * j] = 0;
            supp[64 + 2 * j + 1] = 1ULL << j; colr[64 + 2 * j + 1] = 1ULL << j;
        }
        int S = getenvi("S", 2);
        for (int k = 0; k < 64; k++) {
            int st = (k * S) % N;
            u64 m = 0;
            for (int q = 0; q < S; q++) m |= 1ULL << ((st + q) % N);
            supp[k] = m; colr[k] = rng.next() & m;
        }
    }
}

// ---------------- search ----------------
static uint8_t cur[K];  // current order (top first)

static inline u64 display_of(const uint8_t* o) {
    u64 cov = 0, d = 0;
    for (int i = 0; i < K && cov != ALL; i++) {
        int p = o[i];
        u64 nw = supp[p] & ~cov;
        d |= colr[p] & nw;
        cov |= supp[p];
    }
    return d;
}

struct Node {
    uint8_t o[K];
    u64 disp;
    int parent;
    uint8_t p, d;
};
struct Cand {
    float key;
    int parent;
    uint8_t p, d;
    u64 disp;
};

static int BEAM = 40, MAXD = 30;
static int DEBUGCHK = 0, BOTTOM = 1, BOTHD = 0, H2 = 1, PRE = 3, OPPONLY = 0;
static int LIFTPOL = 1, BURYPOL = 0;  // 0: shallowest d in range, 1: deepest d
static vector<Node> levels[80];
static vector<Cand> cands;

static void apply_move(uint8_t* o, int p, int d) {
    int i = 0;
    while (o[i] != p) i++;
    // remove
    if (d >= i) {
        for (int t = i; t < d; t++) o[t] = o[t + 1];
    } else {
        for (int t = i; t > d; t--) o[t] = o[t - 1];
    }
    o[d] = (uint8_t)p;
}

static int visible_count(const uint8_t* o) {
    u64 cov = 0; int c = 0;
    for (int i = 0; i < K && cov != ALL; i++) {
        int p = o[i];
        if (supp[p] & ~cov) c++;
        cov |= supp[p];
    }
    return c;
}

static inline int depth_cost(const uint8_t* o, u64 T) {
    u64 searching = ALL; int sum = 0;
    for (int i = 0; i < K && searching; i++) {
        int p = o[i];
        u64 S = supp[p] & searching;
        if (!S) continue;
        u64 found = S & ~(colr[p] ^ T);
        searching &= ~found;
        sum += __builtin_popcountll(S & ~found);
    }
    // windows never satisfied: if T bit is 0 (white) background satisfies; else big penalty
    sum += 50 * __builtin_popcountll(searching & T);
    return sum;
}

static void expand(const Node& nd, int idx, u64 T) {
    const uint8_t* o = nd.o;
    static u64 C[K + 1];
    u64 cov = 0;
    int last = K;
    for (int i = 0; i < K; i++) {
        C[i] = cov;
        cov |= supp[o[i]];
    }
    C[K] = cov;
    u64 disp = nd.disp;
    for (int i = 0; i < K; i++) {
        if (C[i] == ALL) break;
        int p = o[i];
        u64 V = supp[p] & ~C[i];
        if (!V) continue;
        // display without p
        u64 rem = V, dn = disp & ~V;
        for (int j = i + 1; j < K && rem; j++) {
            u64 m = supp[o[j]] & rem;
            if (m) { dn |= colr[o[j]] & m; rem &= ~m; }
        }
        // chain
        u64 Rc = supp[p];
        int dlo = 0;
        auto emit1 = [&](u64 Rr, u64 cd, int d) {
            Cand c;
            if (DEBUGCHK) {
                static uint8_t tmp[K];
                memcpy(tmp, o, K);
                apply_move(tmp, p, d);
                u64 real = display_of(tmp);
                if (real != cd) { fprintf(stderr, "MISMATCH p=%d i=%d d=%d\n", p, i, d); exit(1); }
            }
            int h = __builtin_popcountll(cd ^ T);
            c.key = (float)h + (float)(rng.next() & 1023) * (1.0f / 4096.0f);
            c.parent = idx; c.p = (uint8_t)p; c.d = (uint8_t)d; c.disp = cd;
            cands.push_back(c);
            (void)Rr;
        };
        auto emit = [&](u64 Rr, int lo, int hi) {
            if (Rr == V) return;  // no-op (contains original pos)
            u64 cd = (dn & ~Rr) | (colr[p] & Rr);
            bool lift = (lo < i);  // R ⊇ V
            if (Rr == 0) {
                if (!OPPONLY) emit1(Rr, cd, lo);
                // d_opp: just below the first opposite-colored cover at every window of supp(p)
                u64 need = supp[p];
                int dop = -1;
                for (int t = 0; t < K - 1 && need; t++) {
                    int q = (t < i) ? o[t] : o[t + 1];
                    if (t < i) continue;  // only papers below p's old position
                    u64 m = supp[q] & need & (colr[q] ^ colr[p]);
                    need &= ~m;
                    if (!need) dop = t + 1;
                }
                if (dop < 0) dop = K - 1;
                if (dop != lo || OPPONLY) emit1(Rr, cd, dop);
                if (hi != lo && BOTTOM && dop != K - 1) emit1(Rr, cd, K - 1);
                return;
            }
            if (cd == disp) return;
            if (BOTHD && hi != lo) { emit1(Rr, cd, lo); emit1(Rr, cd, hi); return; }
            int d;
            if (lift) d = LIFTPOL ? hi : lo;
            else d = BURYPOL ? hi : lo;
            emit1(Rr, cd, d);
        };
        for (int t = 0; t < K - 1; t++) {
            int q = (t < i) ? o[t] : o[t + 1];
            u64 Rn = Rc & ~supp[q];
            if (Rn != Rc) {
                emit(Rc, dlo, t);
                Rc = Rn; dlo = t + 1;
                if (!Rc) { emit(0, dlo, K - 1); break; }
            }
        }
        if (Rc) emit(Rc, dlo, K - 1);
    }
    (void)last;
}

static long long total_moves = 0;
static double g_traj[16]; static int g_cnt = 0; static bool g_first = false;
static int errors = 0;

static vector<pair<int, int>> solve_once(u64 T, bool& ok) {
    vector<pair<int, int>> res;
    ok = false;
    u64 d0 = display_of(cur);
    if (d0 == T) { ok = true; return res; }
    levels[0].clear();
    Node root;
    memcpy(root.o, cur, K);
    root.disp = d0; root.parent = -1;
    levels[0].push_back(root);
    int found_lv = -1, found_idx = -1;
    unordered_set<u64> seen;
    int lv;
    for (lv = 0; lv < MAXD; lv++) {
        cands.clear();
        for (int x = 0; x < (int)levels[lv].size(); x++) expand(levels[lv][x], x, T);
        levels[lv + 1].clear();
        if (cands.empty()) break;
        int bestc = -1;
        for (int x = 0; x < (int)cands.size(); x++)
            if (cands[x].disp == T) { bestc = x; break; }
        if (bestc >= 0) {
            Node nn;
            const Node& par = levels[lv][cands[bestc].parent];
            memcpy(nn.o, par.o, K);
            apply_move(nn.o, cands[bestc].p, cands[bestc].d);
            nn.disp = cands[bestc].disp; nn.parent = cands[bestc].parent; nn.p = cands[bestc].p; nn.d = cands[bestc].d;
            levels[lv + 1].push_back(nn);
            found_lv = lv + 1; found_idx = 0;
            ok = true;
            break;
        }
        if (DEBUGCHK == 3 && g_first && lv < 12) { int mh = 99; for (auto&c:cands) mh = min(mh, __builtin_popcountll(c.disp ^ T)); g_traj[lv + 1] += mh; if (lv == 0) { g_traj[0] += __builtin_popcountll(d0 ^ T); g_cnt++; } }
        if (DEBUGCHK > 1 && DEBUGCHK != 3) { float mk=1e9; for (auto&c:cands) mk=min(mk,c.key); fprintf(stderr,"lv %d cands %zu minkey %.2f\n", lv, cands.size(), mk); }
        int W = min((int)cands.size(), BEAM * PRE);
        nth_element(cands.begin(), cands.begin() + (W - 1), cands.end(), [](const Cand& a, const Cand& b) { return a.key < b.key; });
        sort(cands.begin(), cands.begin() + W, [](const Cand& a, const Cand& b) { return a.key < b.key; });
        seen.clear();
        static vector<Node> tmpn; static vector<pair<float,int>> ord2;
        tmpn.clear(); ord2.clear();
        for (int x = 0; x < W; x++) {
            Node nn;
            const Node& par = levels[lv][cands[x].parent];
            memcpy(nn.o, par.o, K);
            apply_move(nn.o, cands[x].p, cands[x].d);
            u64 hh = cands[x].disp * 0x9E3779B97F4A7C15ULL;
            for (int t = 0; t < K; t++) hh = (hh ^ nn.o[t]) * 0x100000001B3ULL;
            if (!seen.insert(hh).second) continue;
            nn.disp = cands[x].disp; nn.parent = cands[x].parent; nn.p = cands[x].p; nn.d = cands[x].d;
            float k2 = H2 ? (float)depth_cost(nn.o, T) + 0.5f * cands[x].key : cands[x].key;
            ord2.push_back({k2, (int)tmpn.size()});
            tmpn.push_back(nn);
        }
        sort(ord2.begin(), ord2.end());
        for (int x = 0; x < (int)ord2.size() && x < BEAM; x++) levels[lv + 1].push_back(tmpn[ord2[x].second]);
    }
    if (found_lv < 0) {
        // take best node at deepest nonempty level
        int L = lv;
        while (L > 0 && levels[L].empty()) L--;
        if (L == 0) return res;
        int bi = 0, bh = 999;
        for (int x = 0; x < (int)levels[L].size(); x++) {
            int h = __builtin_popcountll(levels[L][x].disp ^ T);
            if (h < bh) { bh = h; bi = x; }
        }
        found_lv = L; found_idx = bi;
    }
    int l2 = found_lv, idx = found_idx;
    memcpy(cur, levels[l2][idx].o, K);
    while (l2 > 0) {
        const Node& n = levels[l2][idx];
        res.push_back({n.p, n.d});
        idx = n.parent; l2--;
    }
    reverse(res.begin(), res.end());
    return res;
}

static vector<pair<int, int>> solve(u64 T) {
    vector<pair<int, int>> res;
    for (int it = 0; it < 20; it++) {
        bool ok;
        g_first = (it == 0);
        auto r = solve_once(T, ok);
        res.insert(res.end(), r.begin(), r.end());
        if (ok) break;
        if (r.empty()) break;
        if ((int)res.size() > 2 * K - MAXD) break;
    }
    if (display_of(cur) != T) errors++;
    if ((int)res.size() > 2 * K) res.resize(2 * K);  // (should not happen)
    return res;
}

int main(int argc, char** argv) {
    now_sec();
    bool local = (argc > 1 && string(argv[1]) == "local");
    BEAM = getenvi("BEAM", 1);
    DEBUGCHK = getenvi("DBG", 0);
    BOTTOM = getenvi("BOT", 0);
    BOTHD = getenvi("BOTHD", 0);
    H2 = getenvi("H2", 1);
    PRE = getenvi("PRE", 3);
    OPPONLY = getenvi("OPP", 1);
    LIFTPOL = getenvi("LP", 1);
    BURYPOL = getenvi("BP", 0);
    rng = RNG(getenvi("RS", 12345) * 2654435761ULL + 1);
    int n, k, p, r;
    if (!(cin >> n >> k >> p >> r)) return 0;
    for (int i = 0; i < P; i++) {
        string s; cin >> s;
        u64 m = 0;
        for (int j = 0; j < N; j++) if (s[j] == '1') m |= 1ULL << j;
        tgt[i] = m;
    }
    design();
    if (!local) {
        string out;
        for (int i = 0; i < K; i++) {
            for (int j = 0; j < N; j++) out += (supp[i] >> j & 1) ? ((colr[i] >> j & 1) ? '1' : '0') : '.';
            out += '\n';
        }
        fputs(out.c_str(), stdout);
        fflush(stdout);
    }
    for (int i = 0; i < K; i++) cur[i] = (uint8_t)i;
    for (int q = 0; q < R; q++) {
        int a;
        if (!(cin >> a)) break;
        if (a < 0) return 0;
        auto mv = solve(tgt[a]);
        total_moves += mv.size();
        if (!local) {
            string out = to_string(mv.size()) + "\n";
            for (auto& e : mv) out += to_string(e.first) + " " + to_string(e.second) + "\n";
            fputs(out.c_str(), stdout);
            fflush(stdout);
        } else {
            // verify
            (void)0;
        }
    }
    if (DEBUGCHK == 3) { fprintf(stderr, "traj:"); for (int l = 0; l <= 12; l++) fprintf(stderr, " %.1f", g_traj[l] / max(1, g_cnt)); fprintf(stderr, " (n=%d)\n", g_cnt); }
    fprintf(stderr, "moves=%lld per=%.3f err=%d score=%lld time=%.2f\n", total_moves, total_moves / 1024.0, errors,
            total_moves + 384LL * errors, now_sec());
    return 0;
}

// 04_bigblock: 大ブロック（g=8〜16 窓）＋オンライン探索（N2f）の実験。考察は notes_04.md
//
// 既定（AHC_CB=1, AHC_G=4, AHC_CROSS=0）= 26.98 手/注文, E=0, 0.13s:
//   4 窓ブロック×16、各 8 枚の基本設計 "1.00 .100 0111 0100 ..01 ..1. 0000 ..10"（単セル紙なし）。
//   全 40320 状態から全 16 模様へ到達可能（最大 9 手、verify モードで検証済み）→ E=0 保証。
//   起動時に厳密距離表 dist[模様][順列] を BFS で作り、最短手順のうち「次の注文の期待距離」最小の状態を選ぶ
//
// 複合ブロック（AHC_CB=1, AHC_G=8/16, AHC_CROSS=c）: g 窓 = 4 窓サブブロック×(g/4) ＋ サブブロックをまたぐ交差紙 c 枚
//   A: 交差紙を固定してサブブロックごとに独立に最短解 / B: 交差紙を 1 手動かしてから解き直す /
//   C: 保証（見えている交差紙を一番下へ埋めて基本設計で解く）
// 単セル紙方式（AHC_CB=0）: 各ブロック m 枚 = 単セル紙 2g 枚 ＋ 多セル紙 m-2g 枚。
//   反復深化 DFS（AHC_DEPTH）→ ビーム（AHC_BEAMW）→ フォールバック（多セル紙を下へ、単セル反転）
//
// 環境変数（AHC_*）: G ブロックサイズ / M 紙数(CB=0) / CROSS 交差紙数(CB=1) / DEPTH / BEAMW / HMODE（1: 1手到達重み,
//   2: 次の期待距離）/ NOSINGLE（単セル紙なしの実験）/ DESIGN（多セル紙の模様、空白区切り）/ SATIME 焼きなまし秒
//   MODE: judge(default) / offline（入力末尾の注文列で自己採点）/ sa（1 ブロック設計の焼きなまし）/
//         compsa（交差紙の焼きなまし）/ verify（m<=9 の設計の完全性を全状態 BFS で検証）
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef unsigned int u32;

static chrono::steady_clock::time_point T0 = chrono::steady_clock::now();
static double elapsed() { return chrono::duration<double>(chrono::steady_clock::now() - T0).count(); }

struct RNG {
    u64 s;
    explicit RNG(u64 x = 88172645463325252ULL) : s(x) {}
    u64 next() { s ^= s << 7; s ^= s >> 9; return s; }
    int nextInt(int n) { return (int)(next() % (u64)n); }
    double nextD() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
};

static int envInt(const char* nm, int def) { const char* v = getenv(nm); return v ? atoi(v) : def; }
static double envD(const char* nm, double def) { const char* v = getenv(nm); return v ? atof(v) : def; }
static string envS(const char* nm, const string& def) { const char* v = getenv(nm); return v ? string(v) : def; }

const int MAXM = 64;
const int MAXDEP = 12;

int G, M, MAXD, SOLCAP, HMODE, HIDALL, BEAMW, BEAMD, NOSINGLE, SAMEOK, LAMW;
long long NODECAP;

struct Design {
    int g = 0, m = 0;
    u32 full = 0;
    u32 cov[MAXM], col[MAXM];
    u64 ovl[MAXM];
    u64 movable = ~0ULL;  // 動かしてよい紙（ローカル番号のビット）
    bool single[MAXM];
    vector<uint8_t> cvr[4];  // cvr[r][mask]: mask ⊆ （r 枚の紙の台の和）
    vector<int> w;           // 模様ごとの重み（256 種のうちこの模様になる数）

    void finalize() {
        full = (g >= 32) ? ~0u : ((1u << g) - 1);
        for (int a = 0; a < m; a++) {
            ovl[a] = 0;
            for (int b = 0; b < m; b++)
                if (a != b && (cov[a] & cov[b])) ovl[a] |= 1ULL << b;
        }
        int sz = 1 << g;
        auto closure = [&](vector<uint8_t>& t) {
            for (int b = 0; b < g; b++)
                for (int x = 0; x < sz; x++)
                    if ((x >> b & 1) && t[x]) t[x ^ (1 << b)] = 1;
        };
        cvr[0].assign(sz, 0);
        cvr[0][0] = 1;
        cvr[1].assign(sz, 0);
        for (int a = 0; a < m; a++) if (movable >> a & 1) cvr[1][cov[a]] = 1;
        closure(cvr[1]);
        for (int r = 2; r <= 3; r++) {
            cvr[r].assign(sz, 0);
            for (int x = 0; x < sz; x++)
                if (cvr[r - 1][x])
                    for (int a = 0; a < m; a++) if (movable >> a & 1) cvr[r][x | cov[a]] = 1;
            closure(cvr[r]);
        }
    }
    bool coverable(int r, u32 mask) const {
        if (r >= 4) return cvr[3][mask] || true;  // 4 枚以上は判定しない
        return cvr[r][mask];
    }
    string show(int a) const {
        string s(g, '.');
        for (int x = 0; x < g; x++)
            if (cov[a] >> x & 1) s[x] = (col[a] >> x & 1) ? '1' : '0';
        return s;
    }
};

static inline u32 dispOf(const Design& D, const uint8_t* ord) {
    u32 c = 0, d = 0;
    for (int i = 0; i < D.m; i++) {
        int k = ord[i];
        u32 nw = D.cov[k] & ~c;
        d |= D.col[k] & nw;
        c |= nw;
        if (c == D.full) break;
    }
    return d;
}

// 1手の列挙: f(i, t, newDisp)。i = 動かす紙の位置、t = 抜いた残り列での挿入位置（その前に入れる）
// need: 台が need を含む紙だけ動かす
// 重なりのない紙どうしの順序は表示・可視性に無関係なので、挿入位置は「重なる紙の直後」だけを列挙
template <class F>
static inline void forMoves(const Design& D, const uint8_t* ord, u32 disp, u32 need, F&& f) {
    const int m = D.m;
    u32 c = 0;
    for (int i = 0; i < m; i++) {
        int k = ord[i];
        u32 ck = D.cov[k];
        u32 nw = ck & ~c;
        c |= ck;
        if (nw && (ck & need) == need && (D.movable >> k & 1)) {
            u32 colk = D.col[k];
            u32 base = disp & ~ck;
            u64 ov = D.ovl[k];
            int cls0 = 0;
            for (int a = 0; a < i; a++) cls0 += (ov >> ord[a]) & 1;
            int ovc = __builtin_popcountll(ov);
            u32 pc = 0, pd = 0;
            int cls = 0;
            bool prevOv = true, hidDone = false;
            for (int t = 0; t < m; t++) {
                if (prevOv) {
                    if (cls != cls0) {
                        bool hidden = (pc & ck) == ck;
                        if (!hidden || !hidDone || cls == ovc || HIDALL) f(i, t, base | (pd & ck) | (colk & ~pc));
                        if (hidden) hidDone = true;
                    }
                    if (cls == ovc) break;
                }
                if (t == m - 1) break;
                int q = ord[t < i ? t : t + 1];
                prevOv = (ov >> q) & 1;
                if (prevOv) {
                    cls++;
                    u32 nq = D.cov[q] & ~pc;
                    pd |= D.col[q] & nq;
                    pc |= nq;
                }
            }
        }
        if (c == D.full) break;
    }
}

static inline void applyMove(const uint8_t* ord, uint8_t* out, int m, int i, int t) {
    int k = ord[i];
    int p = 0;
    for (int a = 0; a < m; a++) {
        if (a == i) continue;
        if (p == t) out[p++] = k;
        out[p++] = ord[a];
    }
    if (p == t) out[p++] = k;
}

struct Sol {
    int len;
    uint8_t mv[MAXDEP][2];
};

struct Stats {
    long long hist[64] = {0};
    long long fallbackCnt = 0, fallbackMoves = 0, cnt = 0, moves = 0, beamCnt = 0, beamMoves = 0;
};

// 8 枚設計の厳密距離表: dist[y][rank(順列)]（forMoves と同じ手集合で BFS）
struct DistTable {
    int m = 0;
    int fact[10];
    vector<uint8_t> dist;  // [y * S + rank]
    int S = 0;
    int rankP(const uint8_t* p) const {
        int r = 0;
        for (int i = 0; i < m; i++) {
            int c = 0;
            for (int j = i + 1; j < m; j++) c += p[j] < p[i];
            r += c * fact[m - 1 - i];
        }
        return r;
    }
    void build(const Design& D) {
        m = D.m;
        fact[0] = 1;
        for (int i = 1; i <= m; i++) fact[i] = fact[i - 1] * i;
        S = fact[m];
        vector<int> radjStart(S + 1, 0), radj;
        vector<pair<int, int>> edges;
        vector<uint8_t> disp(S);
        vector<uint8_t> perm(m);
        iota(perm.begin(), perm.end(), 0);
        edges.reserve(S * 24);
        do {
            int s0 = rankP(perm.data());
            disp[s0] = dispOf(D, perm.data());
            uint8_t nx[MAXM];
            forMoves(D, perm.data(), disp[s0], 0, [&](int i, int t, u32) {
                applyMove(perm.data(), nx, m, i, t);
                edges.push_back({rankP(nx), s0});
            });
        } while (next_permutation(perm.begin(), perm.end()));
        for (auto& e : edges) radjStart[e.first + 1]++;
        for (int i = 0; i < S; i++) radjStart[i + 1] += radjStart[i];
        radj.resize(edges.size());
        vector<int> fillp(radjStart.begin(), radjStart.end() - 1);
        for (auto& e : edges) radj[fillp[e.first]++] = e.second;
        int NY = 1 << D.g;
        dist.assign((size_t)NY * S, 255);
        vector<int> q(S);
        for (int y = 0; y < NY; y++) {
            uint8_t* d = &dist[(size_t)y * S];
            int qh = 0, qt = 0;
            for (int s0 = 0; s0 < S; s0++) if (disp[s0] == y) d[s0] = 0, q[qt++] = s0;
            while (qh < qt) {
                int u = q[qh++];
                for (int e = radjStart[u]; e < radjStart[u + 1]; e++) {
                    int v = radj[e];
                    if (d[v] == 255) d[v] = d[u] + 1, q[qt++] = v;
                }
            }
        }
    }
    int get(u32 y, const uint8_t* p) const { return dist[(size_t)y * S + rankP(p)]; }
};

struct Solver {
    const Design* D = nullptr;
    const DistTable* DT = nullptr;  // D が距離表の設計と同じときだけ使う
    vector<u32> stamp;
    u32 stampId = 0;
    vector<Sol> sols;
    int path[MAXDEP][2];
    u32 Y = 0;
    int curLen = 0;
    long long failCnt = 0;

    void setDesign(const Design* d) {
        D = d;
        if ((int)stamp.size() < (1 << d->g)) stamp.assign(1 << d->g, 0);
    }

    long long nodes = 0, nodeCap = LLONG_MAX;
    void dfs(const uint8_t* ord, u32 disp, int rem, int depth) {
        if ((int)sols.size() >= SOLCAP || ++nodes > nodeCap) return;
        u32 delta = disp ^ Y;
        if (rem == 1) {
            forMoves(*D, ord, disp, delta, [&](int i, int t, u32 nd) {
                if (nd == Y && (int)sols.size() < SOLCAP) {
                    Sol s;
                    s.len = depth + 1;
                    for (int a = 0; a < depth; a++) s.mv[a][0] = path[a][0], s.mv[a][1] = path[a][1];
                    s.mv[depth][0] = i, s.mv[depth][1] = t;
                    sols.push_back(s);
                }
            });
            return;
        }
        uint8_t nxt[MAXM];
        forMoves(*D, ord, disp, 0, [&](int i, int t, u32 nd) {
            if ((int)sols.size() >= SOLCAP) return;
            u32 d2 = nd ^ Y;
            if (d2 == 0) return;
            if (!D->coverable(rem - 1, d2)) return;
            applyMove(ord, nxt, D->m, i, t);
            if (DT && DT->get(Y, nxt) > rem - 1) return;
            path[depth][0] = i, path[depth][1] = t;
            dfs(nxt, nd, rem - 1, depth + 1);
        });
    }

    // 状態の良さ（大きいほど良い）: 次の注文に 0 手 / 1 手で届く模様の重み
    long long heur(const uint8_t* ord) {
        if (HMODE == 2 && DT) {
            // 次の注文の期待距離（小さいほど良い）を符号反転、同点は 1 手到達の重みで
            int r = DT->rankP(ord);
            long long e = 0;
            for (int y = 0; y < 16; y++) e += (long long)D->w[y] * DT->dist[(size_t)y * DT->S + r];
            return -e * 4096 + heur1(ord);
        }
        return heur1(ord);
    }
    long long heur1(const uint8_t* ord) {
        u32 disp = dispOf(*D, ord);
        stampId++;
        if (stampId == 0) { fill(stamp.begin(), stamp.end(), 0); stampId = 1; }
        long long h = 2LL * D->w[disp];
        stamp[disp] = stampId;
        forMoves(*D, ord, disp, 0, [&](int, int, u32 nd) {
            if (stamp[nd] != stampId) { stamp[nd] = stampId; h += D->w[nd]; }
        });
        return h;
    }

    // フォールバック: 見えている多セル紙を一番下へ → 単セル紙を反転。ブロック内 ≤ m 手
    void fallback(uint8_t* ord, vector<pair<int, int>>& moves) {
        const Design& d = *D;
        if (NOSINGLE) { failCnt++; return; }
        uint8_t tmp[MAXM];
        for (int iter = 0; iter < 4 * d.m; iter++) {
            u32 c = 0, disp = 0;
            int mi = -1;
            for (int i = 0; i < d.m; i++) {
                int k = ord[i];
                u32 nw = d.cov[k] & ~c;
                disp |= d.col[k] & nw;
                c |= nw;
                if (nw && !d.single[k] && mi < 0) mi = i;
                if (c == d.full) break;
            }
            int mvI = -1;
            if (mi >= 0) mvI = mi;
            else {
                u32 delta = disp ^ Y;
                if (!delta) return;
                int w = __builtin_ctz(delta);
                for (int i = 0; i < d.m; i++)
                    if (d.cov[ord[i]] >> w & 1) { mvI = i; break; }
            }
            moves.push_back({mvI, d.m - 1});
            applyMove(ord, tmp, d.m, mvI, d.m - 1);
            memcpy(ord, tmp, d.m);
        }
        assert(false);
    }

    // ビーム探索（評価 = 不一致窓数）。見つかれば ord を更新して true
    struct BNode {
        uint8_t ord[MAXM];
        u32 disp;
        int par;
        uint8_t i, t;
    };
    struct BCand {
        int score, par;
        uint8_t i, t;
        u32 nd;
    };
    vector<vector<BNode>> lv;
    vector<BCand> cands;
    RNG brng{987654321ULL};
    bool beam(uint8_t* ord, vector<pair<int, int>>& moves) {
        const int m = D->m;
        lv.assign(1, vector<BNode>(1));
        memcpy(lv[0][0].ord, ord, m);
        lv[0][0].disp = dispOf(*D, ord);
        lv[0][0].par = -1;
        unordered_set<u64> seen;
        for (int step = 1; step <= BEAMD; step++) {
            cands.clear();
            int fp = -1, fi = 0, ft = 0;
            auto& cur = lv.back();
            for (int pi = 0; pi < (int)cur.size() && fp < 0; pi++) {
                forMoves(*D, cur[pi].ord, cur[pi].disp, 0, [&](int i, int t, u32 nd) {
                    if (fp >= 0) return;
                    if (nd == Y) { fp = pi, fi = i, ft = t; return; }
                    cands.push_back({__builtin_popcount(nd ^ Y) * 4096 + (int)(brng.next() & 4095), pi, (uint8_t)i, (uint8_t)t, nd});
                });
            }
            if (fp >= 0) {
                // 経路復元
                vector<pair<int, int>> path;
                path.push_back({fi, ft});
                int l = lv.size() - 1, idx = fp;
                while (l > 0) {
                    path.push_back({lv[l][idx].i, lv[l][idx].t});
                    idx = lv[l][idx].par;
                    l--;
                }
                reverse(path.begin(), path.end());
                uint8_t b[MAXM];
                for (auto [i, t] : path) {
                    moves.push_back({i, t});
                    applyMove(ord, b, m, i, t);
                    memcpy(ord, b, m);
                }
                return true;
            }
            sort(cands.begin(), cands.end(), [](const BCand& a, const BCand& b) { return a.score < b.score; });
            vector<BNode> nx;
            for (auto& c : cands) {
                if ((int)nx.size() >= BEAMW) break;
                BNode nd;
                applyMove(cur[c.par].ord, nd.ord, m, c.i, c.t);
                u64 h = 1469598103934665603ULL;
                for (int x = 0; x < m; x++) h = (h ^ nd.ord[x]) * 1099511628211ULL;
                if (!seen.insert(h).second) continue;
                nd.disp = c.nd, nd.par = c.par, nd.i = c.i, nd.t = c.t;
                nx.push_back(nd);
            }
            if (nx.empty()) return false;
            lv.push_back(move(nx));
        }
        return false;
    }

    // 最短解（深さ maxd まで）を探し、同手数なら heur 最大を選ぶ。見つからなければ false
    bool search(const uint8_t* ord, u32 target, int maxd, Sol& out, long long& outH) {
        Y = target;
        u32 disp = dispOf(*D, ord);
        if (disp == Y) {
            out.len = 0;
            outH = HMODE > 0 ? heur(ord) : 0;
            return true;
        }
        sols.clear();
        nodes = 0;
        nodeCap = DT ? LLONG_MAX : NODECAP;
        int dmin = 1;
        if (DT) dmin = maxd = DT->get(Y, ord);
        for (int dep = dmin; dep <= maxd; dep++) {
            if (!D->coverable(dep, disp ^ Y)) continue;
            dfs(ord, disp, dep, 0);
            if (!sols.empty()) break;
        }
        if (sols.empty()) return false;
        int best = 0;
        long long bh = LLONG_MIN;
        if (HMODE == 3 && DT) {
            // 手数 d と d+1 の解を集め、(手数 + 次の注文の期待距離) 最小を選ぶ
            int d0 = sols[0].len;
            int n0 = sols.size();
            dfs(ord, disp, d0 + 1, 0);
            long long W = 0;
            for (int y = 0; y < 16; y++) W += D->w[y];
            uint8_t a[MAXM], b[MAXM];
            for (int s = 0; s < (int)sols.size(); s++) {
                memcpy(a, ord, D->m);
                for (int x = 0; x < sols[s].len; x++) {
                    applyMove(a, b, D->m, sols[s].mv[x][0], sols[s].mv[x][1]);
                    memcpy(a, b, D->m);
                }
                int r = DT->rankP(a);
                long long e = 0;
                for (int y = 0; y < 16; y++) e += (long long)D->w[y] * DT->dist[(size_t)y * DT->S + r];
                long long h = -(sols[s].len * W * LAMW / 100 + e) * 4096 + heur1(a);
                if (h > bh) { bh = h; best = s; }
            }
            (void)n0;
            out = sols[best];
            outH = bh;
            return true;
        }
        if (HMODE > 0) {
            uint8_t a[MAXM], b[MAXM];
            for (int s = 0; s < (int)sols.size(); s++) {
                memcpy(a, ord, D->m);
                for (int x = 0; x < sols[s].len; x++) {
                    applyMove(a, b, D->m, sols[s].mv[x][0], sols[s].mv[x][1]);
                    memcpy(a, b, D->m);
                }
                long long h = heur(a);
                if (h > bh) { bh = h; best = s; }
            }
        } else bh = 0;
        out = sols[best];
        outH = bh;
        return true;
    }

    // ord を Y を表示する状態へ。moves に (i,t) を追加。手数を返す
    int solve(uint8_t* ord, u32 target, vector<pair<int, int>>& moves, Stats* st) {
        Y = target;
        u32 disp = dispOf(*D, ord);
        int before = moves.size();
        if (disp != Y) {
            sols.clear();
            bool found = false;
            for (int dep = 1; dep <= MAXD && !found; dep++) {
                if (!D->coverable(dep, disp ^ Y)) continue;
                dfs(ord, disp, dep, 0);
                if (!sols.empty()) found = true;
            }
            if (found) {
                // 解の選択
                int best = 0;
                if (sols.size() > 1 && HMODE > 0) {
                    long long bh = LLONG_MIN;
                    uint8_t a[MAXM], b[MAXM];
                    for (int s = 0; s < (int)sols.size(); s++) {
                        memcpy(a, ord, D->m);
                        for (int x = 0; x < sols[s].len; x++) {
                            applyMove(a, b, D->m, sols[s].mv[x][0], sols[s].mv[x][1]);
                            memcpy(a, b, D->m);
                        }
                        long long h = heur(a);
                        if (h > bh) { bh = h; best = s; }
                    }
                }
                uint8_t b[MAXM];
                for (int x = 0; x < sols[best].len; x++) {
                    int i = sols[best].mv[x][0], t = sols[best].mv[x][1];
                    moves.push_back({i, t});
                    applyMove(ord, b, D->m, i, t);
                    memcpy(ord, b, D->m);
                }
            } else if (BEAMW > 0 && beam(ord, moves)) {
                if (st) { st->beamCnt++; st->beamMoves += moves.size() - before; }
            } else {
                fallback(ord, moves);
                if (st) { st->fallbackCnt++; st->fallbackMoves += moves.size() - before; }
            }
        }
        int c = moves.size() - before;
        if (st) { st->hist[min(c, 63)]++; st->cnt++; st->moves += c; }
        return c;
    }
};

// ---------------- 複合ブロック ----------------
// ブロック = h 個の 4 窓サブブロック（各 8 枚の検証済み基本設計）＋ サブブロックをまたぐ交差紙 c 枚
//   A: 交差紙を固定してサブブロックごとに独立に最短解
//   B: 交差紙を 1 手動かしてから、影響するサブブロックを解き直す
//   C: 保証: 見えている交差紙を一番下へ埋め、基本設計（完全性検証済み）で解く。手の途中で交差紙が見えたら埋め直す
struct CompStats {
    long long a = 0, b = 0, c = 0;
    long long byDelta[5][12] = {{0}};  // サブブロックの不一致窓数 × 手数（A のとき）
};
struct Comp {
    int h = 0, g = 0, m = 0, nBase = 0;
    Design D, Dx;
    Design SD[16], SD0[16];
    vector<int> subMap[16], subMap0[16];
    int inv[16][MAXM], inv0[16][MAXM];
    u32 subMask[16];
    u64 crossMask = 0;
    int DSUB = 5, D0 = 9;
    Solver sv;
    CompStats cst;
    const DistTable* DT = nullptr;
    bool allowB = true;
    void setSub(const Design* d) {
        sv.setDesign(d);
        sv.DT = (DT && d->m == 8) ? DT : nullptr;
    }

    void build(const Design& base, const vector<pair<u32, u32>>& cross, const vector<u32>& pats) {
        h = g / 4;
        nBase = 8 * h;
        m = nBase + cross.size();
        assert(m <= MAXM);
        D.g = g, D.m = m;
        for (int j = 0; j < h; j++)
            for (int a = 0; a < 8; a++) {
                D.cov[8 * j + a] = base.cov[a] << (4 * j);
                D.col[8 * j + a] = base.col[a] << (4 * j);
                D.single[8 * j + a] = false;
            }
        crossMask = 0;
        for (int c = 0; c < (int)cross.size(); c++) {
            D.cov[nBase + c] = cross[c].first, D.col[nBase + c] = cross[c].second & cross[c].first;
            D.single[nBase + c] = false;
            crossMask |= 1ULL << (nBase + c);
        }
        D.movable = ~0ULL;
        D.w.assign(1 << g, 0);
        for (u32 y : pats) D.w[y]++;
        D.finalize();
        Dx = D;
        Dx.movable = crossMask;
        for (int j = 0; j < h; j++) {
            subMask[j] = 15u << (4 * j);
            for (int pass = 0; pass < 2; pass++) {
                Design& S = pass ? SD0[j] : SD[j];
                vector<int>& mp = pass ? subMap0[j] : subMap[j];
                int* iv = pass ? inv0[j] : inv[j];
                mp.clear();
                for (int a = 0; a < m; a++) iv[a] = -1;
                S.g = 4;
                int q = 0;
                for (int a = 0; a < m; a++) {
                    bool isBase = a >= 8 * j && a < 8 * j + 8;
                    bool isCross = a >= nBase && (D.cov[a] & subMask[j]);
                    if (!(isBase || (isCross && !pass))) continue;
                    S.cov[q] = (D.cov[a] >> (4 * j)) & 15;
                    S.col[q] = (D.col[a] >> (4 * j)) & 15;
                    S.single[q] = false;
                    iv[a] = q;
                    mp.push_back(a);
                    q++;
                }
                S.m = q;
                S.movable = 0xFF;  // 基本紙（先頭 8 枚）だけ動かす
                S.w.assign(16, 0);
                for (u32 y : pats) S.w[(y >> (4 * j)) & 15]++;
                S.finalize();
            }
        }
        sv.setDesign(&SD[0]);
    }

    static void extract(const uint8_t* ord, int m, const int* iv, uint8_t* so) {
        int q = 0;
        for (int i = 0; i < m; i++)
            if (iv[ord[i]] >= 0) so[q++] = iv[ord[i]];
    }

    // サブブロックの解（サブ順序での手）をブロックの手に変換して ord に適用
    void applySub(uint8_t* ord, const vector<int>& mp, uint8_t* so, int ns, int i, int t, vector<pair<int, int>>& moves) {
        int kb = mp[so[i]];
        int ob;  // 基準となる紙（ブロック番号）
        bool before;
        {
            int others[MAXM], no = 0;
            for (int x = 0; x < ns; x++) if (x != i) others[no++] = so[x];
            if (t == 0) ob = mp[others[0]], before = true;
            else ob = mp[others[t - 1]], before = false;
        }
        int ib = 0;
        while (ord[ib] != kb) ib++;
        // ord から kb を抜いた列での位置
        int pos = 0, tb = -1;
        for (int x = 0; x < m; x++) {
            if (x == ib) continue;
            if (ord[x] == ob) { tb = before ? pos : pos + 1; break; }
            pos++;
        }
        assert(tb >= 0);
        moves.push_back({ib, tb});
        uint8_t tmp[MAXM];
        applyMove(ord, tmp, m, ib, tb);
        memcpy(ord, tmp, m);
        applyMove(so, tmp, ns, i, t);
        memcpy(so, tmp, ns);
    }

    int crossVisible(const uint8_t* ord) const {
        u32 c = 0;
        for (int i = 0; i < m; i++) {
            int k = ord[i];
            u32 nw = D.cov[k] & ~c;
            c |= D.cov[k];
            if (nw && (crossMask >> k & 1)) return i;
            if (c == D.full) break;
        }
        return -1;
    }

    // 保証付きの解法 C
    void solveC(uint8_t* ord, u32 Y, vector<pair<int, int>>& moves) {
        uint8_t tmp[MAXM], so[MAXM];
        for (int guard = 0; guard < 1000; guard++) {
            int ci = crossVisible(ord);
            if (ci >= 0) {
                moves.push_back({ci, m - 1});
                applyMove(ord, tmp, m, ci, m - 1);
                memcpy(ord, tmp, m);
                continue;
            }
            bool replan = false, allOk = true;
            for (int j = 0; j < h && !replan; j++) {
                setSub(&SD0[j]);
                extract(ord, m, inv0[j], so);
                u32 yj = (Y >> (4 * j)) & 15;
                if (dispOf(SD0[j], so) == yj) continue;
                allOk = false;
                Sol sol;
                long long hh;
                bool ok = sv.search(so, yj, D0, sol, hh);
                assert(ok);
                for (int x = 0; x < sol.len; x++) {
                    applySub(ord, subMap0[j], so, SD0[j].m, sol.mv[x][0], sol.mv[x][1], moves);
                    if (crossVisible(ord) >= 0) { replan = true; break; }
                }
            }
            if (!replan && allOk) return;
        }
        assert(false);
    }

    int solve(uint8_t* ord, u32 Y, vector<pair<int, int>>& moves, Stats* st) {
        int before = moves.size();
        if (dispOf(D, ord) != Y) {
            // A
            Sol solA[16];
            long long hA[16];
            bool okA[16];
            int costA = 0;
            long long HA = 0;
            bool allA = true;
            uint8_t so[MAXM];
            for (int j = 0; j < h; j++) {
                setSub(&SD[j]);
                extract(ord, m, inv[j], so);
                okA[j] = sv.search(so, (Y >> (4 * j)) & 15, DSUB, solA[j], hA[j]);
                if (okA[j]) cst.byDelta[__builtin_popcount(dispOf(SD[j], so) ^ ((Y >> (4 * j)) & 15))][min(11, solA[j].len)]++;
                if (okA[j]) costA += solA[j].len, HA += hA[j];
                else allA = false;
            }
            int bestCost = allA ? costA : INT_MAX;
            long long bestH = allA ? HA : LLONG_MIN;
            int bestType = allA ? 0 : -1;
            // B
            int bi = -1, bt = -1;
            Sol solB[16];
            if (crossMask && allowB) {
                uint8_t o2[MAXM];
                Sol tmpS[16];
                forMoves(Dx, ord, dispOf(D, ord), 0, [&](int i, int t, u32) {
                    applyMove(ord, o2, m, i, t);
                    int k = ord[i];
                    int cost = 1;
                    long long H = 0;
                    // 下界で枝刈り
                    for (int j = 0; j < h; j++) {
                        if (!(D.cov[k] & subMask[j])) {
                            if (!okA[j]) return;
                            cost += solA[j].len;
                        }
                    }
                    // 影響するサブブロックの下界（表示が違えば 1 手以上）。B は真に良いときだけ採用
                    for (int j = 0; j < h; j++)
                        if ((D.cov[k] & subMask[j])) {
                            extract(o2, m, inv[j], so);
                            if (dispOf(SD[j], so) != ((Y >> (4 * j)) & 15)) cost++;
                        }
                    if (cost >= bestCost) return;
                    cost = 1;
                    for (int j = 0; j < h; j++)
                        if (!(D.cov[k] & subMask[j])) cost += solA[j].len;
                    for (int j = 0; j < h; j++) {
                        if (D.cov[k] & subMask[j]) {
                            setSub(&SD[j]);
                            extract(o2, m, inv[j], so);
                            long long hh;
                            if (!sv.search(so, (Y >> (4 * j)) & 15, DSUB, tmpS[j], hh)) return;
                            cost += tmpS[j].len;
                            H += hh;
                            if (cost >= bestCost) return;
                        } else {
                            tmpS[j] = solA[j];
                            H += hA[j];
                        }
                    }
                    if (cost < bestCost) {
                        bestCost = cost, bestH = H, bestType = 1, bi = i, bt = t;
                        for (int j = 0; j < h; j++) solB[j] = tmpS[j];
                    }
                });
            }
            if (bestType == 0 || bestType == 1) {
                const Sol* sols = solA;
                if (bestType == 1) {
                    moves.push_back({bi, bt});
                    uint8_t tmp[MAXM];
                    applyMove(ord, tmp, m, bi, bt);
                    memcpy(ord, tmp, m);
                    sols = solB;
                    cst.b++;
                } else cst.a++;
                for (int j = 0; j < h; j++) {
                    extract(ord, m, inv[j], so);
                    for (int x = 0; x < sols[j].len; x++)
                        applySub(ord, subMap[j], so, SD[j].m, sols[j].mv[x][0], sols[j].mv[x][1], moves);
                }
            } else {
                solveC(ord, Y, moves);
                cst.c++;
                if (st) st->fallbackCnt++, st->fallbackMoves += moves.size() - before;
            }
            assert(dispOf(D, ord) == Y);
        }
        int c = moves.size() - before;
        if (st) { st->hist[min(c, 63)]++; st->cnt++; st->moves += c; }
        return c;
    }
};

static double simulateComp(Comp& C, const vector<u32>& seq, int warm, Stats* st = nullptr) {
    uint8_t ord[MAXM];
    for (int i = 0; i < C.m; i++) ord[i] = i;
    vector<pair<int, int>> mv;
    long long tot = 0;
    for (int r = 0; r < (int)seq.size(); r++) {
        mv.clear();
        int c = C.solve(ord, seq[r], mv, r >= warm ? st : nullptr);
        if (r >= warm) tot += c;
    }
    return (double)tot / max(1, (int)seq.size() - warm);
}

// ---------------- 設計 ----------------
// 単セル紙 2g 枚 + 多セル紙（ランダム）
static void initDesign(Design& D, int g, int m, const vector<u32>& pats, RNG& rng) {
    D.g = g;
    D.m = m;
    int p = 0;
    int nMulti = NOSINGLE ? m : m - 2 * g;
    assert(nMulti >= 0);
    // 多セル紙を上に（初期の重ね順 = ローカル番号順）
    for (int a = 0; a < nMulti; a++) {
        int sz = min(g, 2 + rng.nextInt(max(1, g - 1)));
        u32 cv = 0;
        while (__builtin_popcount(cv) < sz) cv |= 1u << rng.nextInt(g);
        u32 cl = pats[rng.nextInt(pats.size())] & cv;
        D.cov[p] = cv, D.col[p] = cl, D.single[p] = false;
        p++;
    }
    for (int x = 0; x < g && !NOSINGLE; x++) {
        D.cov[p] = 1u << x, D.col[p] = 0, D.single[p] = true, p++;
        D.cov[p] = 1u << x, D.col[p] = 1u << x, D.single[p] = true, p++;
    }
    D.w.assign(1 << g, 0);
    for (u32 y : pats) D.w[y]++;
    D.finalize();
}

// 注文列（バーコード番号）のシミュレーション: ブロック模様列 seq で平均手数
static double simulate(Solver& sv, const Design& D, const vector<u32>& seq, int warm, Stats* st = nullptr) {
    sv.setDesign(&D);
    uint8_t ord[MAXM];
    for (int i = 0; i < D.m; i++) ord[i] = i;
    vector<pair<int, int>> mv;
    long long tot = 0;
    for (int r = 0; r < (int)seq.size(); r++) {
        mv.clear();
        long long f0 = sv.failCnt;
        int c = sv.solve(ord, seq[r], mv, r >= warm ? st : nullptr);
        if (sv.failCnt != f0) {  // 表示できなかった（単セル紙なしの実験用）: 罰則を加えて状態を初期化
            c += 50;
            for (int i = 0; i < D.m; i++) ord[i] = i;
        }
        if (r >= warm) tot += c;
    }
    return (double)tot / max(1, (int)seq.size() - warm);
}

// 設計の近傍: 多セル紙の1セルを変える / 1枚を作り直す
static bool mutateDesign(Design& nd, const vector<u32>& pats, RNG& rng) {
    int nMulti = NOSINGLE ? nd.m : nd.m - 2 * nd.g;
    if (nMulti <= 0) return false;
    int a = rng.nextInt(nMulti);
    int typ = rng.nextInt(10);
    if (typ == 0) {
        int sz = min(nd.g, 2 + rng.nextInt(max(1, nd.g - 1)));
        u32 cv = 0;
        while (__builtin_popcount(cv) < sz) cv |= 1u << rng.nextInt(nd.g);
        nd.cov[a] = cv;
        nd.col[a] = (pats.empty() ? (u32)rng.next() : pats[rng.nextInt(pats.size())]) & cv;
    } else if (typ == 1 && nMulti >= 2) {
        // 2 枚の紙の1窓を入れ替え
        int b = rng.nextInt(nMulti);
        if (a == b) return false;
        int x = rng.nextInt(nd.g);
        u32 bit = 1u << x;
        u32 ca = nd.cov[a] & bit, la = nd.col[a] & bit;
        nd.cov[a] = (nd.cov[a] & ~bit) | (nd.cov[b] & bit);
        nd.col[a] = (nd.col[a] & ~bit) | (nd.col[b] & bit);
        nd.cov[b] = (nd.cov[b] & ~bit) | ca;
        nd.col[b] = (nd.col[b] & ~bit) | la;
        if (!nd.cov[b]) return false;
    } else {
        int x = rng.nextInt(nd.g);
        int v = (nd.cov[a] >> x & 1) ? 1 + ((nd.col[a] >> x) & 1) : 0;
        int nv = (v + 1 + rng.nextInt(2)) % 3;
        nd.cov[a] &= ~(1u << x);
        nd.col[a] &= ~(1u << x);
        if (nv) nd.cov[a] |= 1u << x;
        if (nv == 2) nd.col[a] |= 1u << x;
    }
    if (nd.cov[a] == 0) return false;
    nd.finalize();
    return true;
}

static Design annealDesign(Solver& sv, Design cur, const vector<u32>& pats, const vector<u32>& seq, int warm,
                           double tLimit, RNG& rng, bool verbose) {
    double cc = simulate(sv, cur, seq, warm);
    Design best = cur;
    double bc = cc;
    int it = 0, acc = 0;
    double T0s = envD("AHC_SAT0", 0.05), T1s = envD("AHC_SAT1", 0.002);
    double tS = elapsed(), tE = tS + tLimit, lastPrint = tS;
    while (true) {
        double now = elapsed();
        if (now >= tE) break;
        it++;
        Design nd = cur;
        if (!mutateDesign(nd, pats, rng)) continue;
        double c = simulate(sv, nd, seq, warm);
        double prog = (now - tS) / tLimit;
        double T = T0s * pow(T1s / T0s, prog);
        if (c <= cc || rng.nextD() < exp((cc - c) / T)) {
            cur = nd, cc = c, acc++;
            if (c < bc) bc = c, best = nd;
        }
        if (verbose && now - lastPrint > 10) {
            lastPrint = now;
            fprintf(stderr, "  t=%.0f it=%d acc=%d cur=%.4f best=%.4f\n", now - tS, it, acc, cc, bc);
        }
    }
    if (verbose) fprintf(stderr, "SA done it=%d acc=%d best=%.4f\n", it, acc, bc);
    return best;
}

struct Block {
    int start, g;
    Design D;
    vector<int> gid;
    uint8_t ord[MAXM];
    vector<u32> pats;  // バーコードごとのブロック模様
};

int N, K, P, R;
vector<string> A;

int main() {
    ios::sync_with_stdio(false);
    G = envInt("AHC_G", 4);
    int nb = 64 / G;
    M = envInt("AHC_M", min(MAXM, 192 / nb));
    MAXD = envInt("AHC_DEPTH", 3);
    SOLCAP = envInt("AHC_SOLCAP", 256);
    HMODE = envInt("AHC_HMODE", 2);
    HIDALL = envInt("AHC_HIDALL", 0);
    NOSINGLE = envInt("AHC_NOSINGLE", 0);
    LAMW = envInt("AHC_LAMW", 100);
    NODECAP = envInt("AHC_NODECAP", 3000);
    SAMEOK = envInt("AHC_SAMEOK", 0);
    BEAMW = envInt("AHC_BEAMW", 30);
    BEAMD = envInt("AHC_BEAMD", 3 * G);
    double saTime = envD("AHC_SATIME", 0.0);
    string mode = envS("AHC_MODE", "judge");
    bool offline = mode == "offline";
    u64 seed = envInt("AHC_SEED", 12345);
    RNG rng(seed * 2654435761ULL + 1);

    cin >> N >> K >> P >> R;
    A.resize(P);
    for (auto& a : A) cin >> a;
    vector<int> offOrders;
    if (offline) {
        offOrders.resize(R);
        for (auto& x : offOrders) cin >> x;
    }

    // ブロック構成
    vector<Block> blocks;
    for (int b = 0; b * G < N; b++) {
        Block bl;
        bl.start = b * G;
        bl.g = min(G, N - b * G);
        blocks.push_back(bl);
    }
    int used = 0;
    for (auto& bl : blocks) {
        bl.pats.resize(P);
        for (int v = 0; v < P; v++) {
            u32 y = 0;
            for (int x = 0; x < bl.g; x++) y |= (u32)(A[v][bl.start + x] - '0') << x;
            bl.pats[v] = y;
        }
        int m = min(M, K / (int)blocks.size());
        initDesign(bl.D, bl.g, m, bl.pats, rng);
        for (int i = 0; i < bl.D.m; i++) bl.gid.push_back(used + i), bl.ord[i] = i;
        used += bl.D.m;
    }
    assert(used <= K);

    Solver sv;
    // 設計の指定（多セル紙の模様をスペース区切り、全ブロック共通）
    string dstr = envS("AHC_DESIGN", "");
    auto applyDesignStr = [&](Design& D, const string& str) {
        stringstream ss(str);
        string t;
        int a = 0;
        while (ss >> t) {
            if (a >= (NOSINGLE ? D.m : D.m - 2 * D.g)) break;
            if ((int)t.size() != D.g) continue;
            D.cov[a] = D.col[a] = 0;
            for (int x = 0; x < D.g; x++) {
                if (t[x] != '.') D.cov[a] |= 1u << x;
                if (t[x] == '1') D.col[a] |= 1u << x;
            }
            if (!D.cov[a]) D.cov[a] = 1;  // 全穴は不可にしておく
            a++;
        }
        D.finalize();
    };
    if (!dstr.empty())
        for (auto& bl : blocks) applyDesignStr(bl.D, dstr);

    // 焼きなましの間だけ探索設定を差し替える
    auto withSASettings = [&](auto&& fn) {
        int sd = MAXD, sb = BEAMW, sh = HMODE;
        MAXD = envInt("AHC_SADEPTH", MAXD);
        BEAMW = envInt("AHC_SABEAMW", BEAMW);
        HMODE = envInt("AHC_SAHMODE", HMODE);
        fn();
        MAXD = sd, BEAMW = sb, HMODE = sh;
    };
    auto makeSeq = [&](const vector<u32>& pats, int L) {
        vector<u32> seq;
        int prev = -1;
        for (int r = 0; r < L; r++) {
            int v;
            do v = rng.nextInt(pats.size()); while (v == prev && pats.size() > 1 && !SAMEOK);
            prev = v;
            seq.push_back(pats[v]);
        }
        return seq;
    };

    if (mode == "verify") {
        // 完全性の検証（m <= 9）: 全状態から全模様へ到達可能か、最大距離
        Design D = blocks[0].D;
        int m = D.m;
        vector<int> fact(m + 1, 1);
        for (int i = 1; i <= m; i++) fact[i] = fact[i - 1] * i;
        int S = fact[m];
        auto rankP = [&](const uint8_t* p) {
            int r = 0;
            for (int i = 0; i < m; i++) {
                int c = 0;
                for (int j = i + 1; j < m; j++) c += p[j] < p[i];
                r += c * fact[m - 1 - i];
            }
            return r;
        };
        vector<uint8_t> perm(m);
        iota(perm.begin(), perm.end(), 0);
        vector<vector<int>> radj(S);
        vector<u32> disp(S);
        int cnt = 0;
        do {
            int s0 = rankP(perm.data());
            disp[s0] = dispOf(D, perm.data());
            uint8_t nx[MAXM];
            forMoves(D, perm.data(), disp[s0], 0, [&](int i, int t, u32) {
                applyMove(perm.data(), nx, m, i, t);
                radj[rankP(nx)].push_back(s0);
            });
            cnt++;
        } while (next_permutation(perm.begin(), perm.end()));
        int maxd = 0;
        long long unreach = 0;
        vector<int> dist(S);
        vector<int> hist(32, 0);
        for (u32 y = 0; y < (1u << D.g); y++) {
            fill(dist.begin(), dist.end(), -1);
            vector<int> q;
            for (int s0 = 0; s0 < S; s0++) if (disp[s0] == y) dist[s0] = 0, q.push_back(s0);
            for (size_t h = 0; h < q.size(); h++)
                for (int v : radj[q[h]]) if (dist[v] < 0) dist[v] = dist[q[h]] + 1, q.push_back(v);
            for (int s0 = 0; s0 < S; s0++) {
                if (dist[s0] < 0) unreach++;
                else maxd = max(maxd, dist[s0]), hist[min(31, dist[s0])]++;
            }
        }
        fprintf(stderr, "verify: states=%d unreachable(state,pattern)=%lld maxdist=%d\n", S, unreach, maxd);
        for (int d = 0; d <= maxd; d++) fprintf(stderr, "  dist %d: %d\n", d, hist[d]);
        return 0;
    }

    Design base;
    base.g = 4, base.m = 8;
    {
        // 4 窓・8 枚の基本設計（全 40320 状態から全 16 模様へ到達可能、最大距離 9 手を検証済み）
        string bs = envS("AHC_BASE", "1.00 .100 0111 0100 ..01 ..1. 0000 ..10");
        stringstream ss(bs);
        string t;
        int a = 0;
        while (ss >> t && a < 8) {
            base.cov[a] = base.col[a] = 0;
            for (int x = 0; x < 4; x++) {
                if (t[x] != '.') base.cov[a] |= 1u << x;
                if (t[x] == '1') base.col[a] |= 1u << x;
            }
            a++;
        }
    }
    if (mode == "compsa") {
        // 複合ブロック（g = 4h 窓、ブロック 0 の実際の模様）の交差紙を焼きなます
        Block& bl = blocks[0];
        int g = bl.g, nc = envInt("AHC_CROSS", 8);
        vector<u32> pats = bl.pats;
        vector<pair<u32, u32>> cross(nc);
        for (auto& c : cross) {
            int sz = envInt("AHC_CSZ", 4);
            u32 cv = 0;
            while (__builtin_popcount(cv) < sz) cv |= 1u << rng.nextInt(g);
            c = {cv, pats[rng.nextInt(P)] & cv};
        }
        Comp C;
        C.g = g;
        C.DSUB = envInt("AHC_DSUB", 5);
        int L = envInt("AHC_SAL", 1000), warm = envInt("AHC_SAWARM", 300);
        vector<u32> seq = makeSeq(pats, L + warm);
        C.build(base, cross, pats);
        double cc = simulateComp(C, seq, warm);
        {
            Comp C0;
            C0.g = g;
            C0.build(base, {}, pats);
            Stats s0;
            double c0 = simulateComp(C0, makeSeq(pats, 20000), 100, &s0);
            fprintf(stderr, "no-cross baseline (20000): %.4f per_window=%.4f\n", c0, c0 / g);
        }
        auto best = cross;
        double bc = cc;
        double T0s = envD("AHC_SAT0", 0.05), T1s = envD("AHC_SAT1", 0.002);
        double tS = elapsed(), lastP = tS;
        int it = 0, acc = 0;
        while (nc > 0 && elapsed() - tS < saTime) {
            it++;
            auto nx = cross;
            int a = rng.nextInt(nc);
            int typ = rng.nextInt(8);
            if (typ == 0) {
                int sz = 2 + rng.nextInt(g - 1);
                u32 cv = 0;
                while (__builtin_popcount(cv) < sz) cv |= 1u << rng.nextInt(g);
                nx[a] = {cv, pats[rng.nextInt(P)] & cv};
            } else {
                int x = rng.nextInt(g);
                int v = (nx[a].first >> x & 1) ? 1 + ((nx[a].second >> x) & 1) : 0;
                int nv = (v + 1 + rng.nextInt(2)) % 3;
                nx[a].first &= ~(1u << x), nx[a].second &= ~(1u << x);
                if (nv) nx[a].first |= 1u << x;
                if (nv == 2) nx[a].second |= 1u << x;
                if (!nx[a].first) continue;
            }
            C.build(base, nx, pats);
            double c = simulateComp(C, seq, warm);
            double prog = (elapsed() - tS) / saTime;
            double T = T0s * pow(T1s / T0s, prog);
            if (c <= cc || rng.nextD() < exp((cc - c) / T)) {
                cross = nx, cc = c, acc++;
                if (c < bc) bc = c, best = nx;
            }
            if (elapsed() - lastP > 20) {
                lastP = elapsed();
                fprintf(stderr, "  t=%.0f it=%d acc=%d cur=%.4f best=%.4f\n", elapsed() - tS, it, acc, cc, bc);
            }
        }
        C.build(base, best, pats);
        C.cst = CompStats();
        Stats st2;
        double c2 = simulateComp(C, makeSeq(pats, envInt("AHC_EVALL", 20000)), 100, &st2);
        string out;
        for (auto& c : best) {
            string t(g, '.');
            for (int x = 0; x < g; x++) if (c.first >> x & 1) t[x] = (c.second >> x & 1) ? '1' : '0';
            out += t + " ";
        }
        fprintf(stderr, "SA it=%d acc=%d train_best=%.4f eval=%.4f per_window=%.4f  A=%lld B=%lld C=%lld\nCROSS %s\n", it, acc,
                bc, c2, c2 / g, C.cst.a, C.cst.b, C.cst.c, out.c_str());
        fprintf(stderr, "hist:");
        for (int c = 0; c < 14; c++) fprintf(stderr, " %d:%.3f", c, (double)st2.hist[c] / max(1LL, st2.cnt));
        fprintf(stderr, "\n");
        return 0;
    }

    if (mode == "sa") {
        // オフライン: 一様ランダムな g ビット模様（AHC_SAPATS=input ならブロック 0 の実際の模様）で 1 ブロックの設計を焼きなます
        Block& bl = blocks[0];
        vector<u32> pats;
        if (envS("AHC_SAPATS", "uniform") == "input") pats = bl.pats;
        else for (u32 y = 0; y < (1u << bl.g); y++) pats.push_back(y);
        Design D = bl.D;
        D.w.assign(1 << D.g, 0);
        for (u32 y : pats) D.w[y]++;
        int L = envInt("AHC_SAL", 1000), warm = envInt("AHC_SAWARM", 300);
        Design best;
        withSASettings([&]() {
            vector<u32> seq = makeSeq(pats, L + warm);
            best = annealDesign(sv, D, pats, seq, warm, saTime, rng, true);
        });
        vector<u32> seq2 = makeSeq(pats, 20000);
        Stats st2;
        double c2 = simulate(sv, best, seq2, 100, &st2);
        string out;
        for (int a = 0; a < (NOSINGLE ? best.m : best.m - 2 * best.g); a++) out += best.show(a) + " ";
        fprintf(stderr, "eval(20000)=%.4f per_window=%.4f beam=%lld fb=%lld\nDESIGN %s\n", c2, c2 / best.g, st2.beamCnt,
                st2.fallbackCnt, out.c_str());
        fprintf(stderr, "hist:");
        for (int c = 0; c < 12; c++) fprintf(stderr, " %d:%.3f", c, (double)st2.hist[c] / max(1LL, st2.cnt));
        fprintf(stderr, "\n");
        return 0;
    }

    // 実行時の焼きなまし（ブロックごと、実際の 256 模様の注文列で評価）
    if (saTime > 0) {
        double tEnd = elapsed() + saTime;
        int L = envInt("AHC_SAL", 300), warm = 30;
        int nbk = blocks.size();
        withSASettings([&]() {
            for (int bi = 0; bi < nbk; bi++) {
                Block& bl = blocks[bi];
                double tB = (tEnd - elapsed()) / (nbk - bi);
                vector<u32> seq = makeSeq(bl.pats, L + warm);
                bl.D = annealDesign(sv, bl.D, bl.pats, seq, warm, tB, rng, false);
            }
        });
    }

    // 複合ブロック方式（AHC_CB=1）: 各ブロック = 4 窓サブブロック×(g/4) ＋ 交差紙
    bool CB = envInt("AHC_CB", 1);
    vector<Comp> comps;
    if (CB && mode != "sa" && mode != "compsa") {
        assert(G % 4 == 0);
        int nbk = blocks.size();
        int nc = envInt("AHC_CROSS", 0);
        comps.resize(nbk);
        int usedC = 0;
        static DistTable baseDT;
        {
            Design b2 = base;
            b2.movable = ~0ULL;
            for (int a = 0; a < 8; a++) b2.single[a] = false;
            b2.w.assign(16, 1);
            b2.finalize();
            baseDT.build(b2);
        }
        for (auto& C : comps) C.DT = &baseDT;
        double tEnd = elapsed() + saTime;
        for (int bi = 0; bi < nbk; bi++) {
            Block& bl = blocks[bi];
            Comp& C = comps[bi];
            C.g = bl.g;
            C.DSUB = envInt("AHC_DSUB", 5);
            vector<pair<u32, u32>> cross(nc);
            for (auto& c : cross) {
                int sz = envInt("AHC_CSZ", 4);
                u32 cv = 0;
                while (__builtin_popcount(cv) < min(sz, bl.g)) cv |= 1u << rng.nextInt(bl.g);
                c = {cv, bl.pats[rng.nextInt(P)] & cv};
            }
            C.build(base, cross, bl.pats);
            if (saTime > 0 && nc > 0) {
                // 実行時の焼きなまし（交差紙）
                double tB = (tEnd - elapsed()) / (nbk - bi);
                int L = envInt("AHC_SAL", 300), warm = envInt("AHC_SAWARM", 100);
                vector<u32> seq = makeSeq(bl.pats, L + warm);
                double cc = simulateComp(C, seq, warm), bc = cc;
                auto best = cross;
                double tS = elapsed();
                double T0s = envD("AHC_SAT0", 0.05), T1s = envD("AHC_SAT1", 0.002);
                while (elapsed() - tS < tB) {
                    auto nx = cross;
                    int a = rng.nextInt(nc);
                    int x = rng.nextInt(bl.g);
                    int v = (nx[a].first >> x & 1) ? 1 + ((nx[a].second >> x) & 1) : 0;
                    int nv = (v + 1 + rng.nextInt(2)) % 3;
                    nx[a].first &= ~(1u << x), nx[a].second &= ~(1u << x);
                    if (nv) nx[a].first |= 1u << x;
                    if (nv == 2) nx[a].second |= 1u << x;
                    if (!nx[a].first) continue;
                    C.build(base, nx, bl.pats);
                    double c = simulateComp(C, seq, warm);
                    double T = T0s * pow(T1s / T0s, (elapsed() - tS) / tB);
                    if (c <= cc || rng.nextD() < exp((cc - c) / T)) {
                        cross = nx, cc = c;
                        if (c < bc) bc = c, best = nx;
                    }
                }
                C.build(base, best, bl.pats);
            }
            C.cst = CompStats();
            bl.D = C.D;
            bl.gid.clear();
            for (int i = 0; i < C.m; i++) bl.gid.push_back(usedC + i), bl.ord[i] = i;
            usedC += C.m;
        }
        assert(usedC <= K);
    }

    // 紙の出力
    vector<string> S(K, string(N, '.'));
    for (auto& bl : blocks)
        for (int i = 0; i < bl.D.m; i++) {
            string s = bl.D.show(i);
            for (int x = 0; x < bl.g; x++) S[bl.gid[i]][bl.start + x] = s[x];
        }
    if (!offline) {
        for (auto& s : S) cout << s << '\n';
        cout.flush();
    }
    vector<int> stk(K);
    iota(stk.begin(), stk.end(), 0);
    auto display = [&]() {
        string res(N, '0');
        vector<bool> done(N, false);
        for (int k : stk)
            for (int j = 0; j < N; j++)
                if (!done[j] && S[k][j] != '.') { done[j] = true, res[j] = S[k][j]; }
        return res;
    };

    Stats st;
    long long T = 0;
    int E = 0;
    vector<pair<int, int>> ops, lm;
    vector<int> pos(K);
    double tOnline = elapsed();
    for (int r = 0; r < R; r++) {
        int a;
        if (offline) a = offOrders[r];
        else if (!(cin >> a) || a < 0) return 0;
        ops.clear();
        if (CB && elapsed() > 1.5)
            for (auto& C : comps) C.allowB = false;  // 時間切れ対策: 交差紙の手（B）を打ち切る
        for (auto& bl : blocks) {
            sv.setDesign(&bl.D);
            lm.clear();
            uint8_t cur[MAXM], nxt[MAXM];
            memcpy(cur, bl.ord, bl.D.m);
            if (CB) comps[&bl - &blocks[0]].solve(bl.ord, bl.pats[a], lm, &st);
            else sv.solve(bl.ord, bl.pats[a], lm, &st);
            int m = bl.D.m;
            for (auto& mv : lm) {
                int i = mv.first, t = mv.second;
                int k = bl.gid[cur[i]];
                // 抜いた残り列 others
                int others[MAXM], no = 0;
                for (int x = 0; x < m; x++) if (x != i) others[no++] = bl.gid[cur[x]];
                stk.erase(find(stk.begin(), stk.end(), k));
                int d;
                if (t == 0) d = find(stk.begin(), stk.end(), others[0]) - stk.begin();
                else d = find(stk.begin(), stk.end(), others[t - 1]) - stk.begin() + 1;
                stk.insert(stk.begin() + d, k);
                ops.push_back({k, d});
                applyMove(cur, nxt, m, i, t);
                memcpy(cur, nxt, m);
            }
            assert(memcmp(cur, bl.ord, m) == 0);
        }
        if (display() != A[a]) E++;
        if ((int)ops.size() > 2 * K) ops.resize(2 * K);  // 起きない想定
        T += ops.size();
        if (!offline) {
            cout << ops.size() << '\n';
            for (auto [k, d] : ops) cout << k << ' ' << d << '\n';
            cout.flush();
        }
    }
    double tEndAll = elapsed();
    {
        int nb2 = blocks.size();
        double lam = (double)st.moves / max(1LL, st.cnt);
        cerr << "g=" << G << " m=" << (CB ? comps[0].m : M) << " depth=" << MAXD << " blocks=" << nb2 << " lambda/block=" << lam
             << " per_order=" << (double)T / R << " beam=" << st.beamCnt << " (" << st.beamMoves << " moves) fallback=" << st.fallbackCnt << " (" << st.fallbackMoves
             << " moves) time_online=" << (tEndAll - tOnline) << " total=" << tEndAll << endl;
        if (CB) {
            long long a2 = 0, b2 = 0, c2 = 0;
            for (auto& C : comps) a2 += C.cst.a, b2 += C.cst.b, c2 += C.cst.c;
            cerr << "comp: A=" << a2 << " B=" << b2 << " C=" << c2 << endl;
            for (int dl = 0; dl <= 4; dl++) {
                long long n = 0, sm = 0;
                for (auto& C : comps)
                    for (int l = 0; l < 12; l++) n += C.cst.byDelta[dl][l], sm += C.cst.byDelta[dl][l] * l;
                cerr << "  |delta|=" << dl << ": n=" << n << " avg_moves=" << (n ? (double)sm / n : 0) << endl;
            }
        }
        cerr << "hist:";
        for (int c = 0; c < 16; c++) cerr << " " << c << ":" << fixed << setprecision(3) << (double)st.hist[c] / max(1LL, st.cnt);
        cerr << defaultfloat << endl;
    }
    cerr << "E=" << E << " T=" << T << endl;
    return 0;
}

// pg.inc: 08yi の計画の残り (plangap) を測る道具。08yi_plan.cc の写しに -DGAPTOOL で、main の直前に include する。
// tools/gapbeam.inc (gapBeam, gapVerify, gapDisplay, TAGBUF/BESTTAG) を使う。
//  PG_MODE=1: 標本の注文 (r>=PG_START, PG_STEP ごと) で、計画と同じ始まりからビーム (全手、計画の頭 j 手 + ビームの尾) の最短を探し、
//             短ければ両方の終わりから本当の次の注文を計画で PG_H 個進めた手数も比べる (正味)。軌跡は計画のまま
//  PG_MODE=2: 毎注文、ビームの候補と計画を規則 PG_RULE で比べ、勝った方で進める (全体のゲームの正味)
//  PG_MODE=3: 毎注文、計画のあとで帳簿を推定し直すだけ (推定の副作用の対照)
int PGMODE = 0, PGSTEP = 16, PGSTART = 64, PGH = 32, PGRULE = 0, PGS = 16, PGMAXSOL = 8, PGEQ = 0, PGPRINT = 0;
double PGC = 0.7;
vector<int> PGW;
long long pgRejInf = 0, pgRep = 0, pgRepGain = 0, pgOrders = 0, pgBeamShorter = 0, pgBeamSave = 0, pgFbReal = 0, pgCandTot = 0;
mt19937 pgRng(12345);

// ---- 帳簿の推定: 任意の重ね順から「区間にいる紙」の集合 H を最大にとる ----
// (1) H は重ね順 (上→下) で rank が単調非減少 (2) 各区間 r で H ∩ 区間 r は区間 r の紙の下の方 (H に入らない区間 r の紙は H の区間 r の紙より上)
// = consistentState の 2 条件。DP: rank の昇順に、区間 r から「下から何枚」を H に入れるかを選ぶ。状態 = H の最後 (一番下) の位置
static int pgInferOut(const State& s, bool* pt) {
    static vector<int> mem[N];
    for (int r = 0; r < N; r++) mem[r].clear();
    for (int i = 0; i < K; i++) { int x = s.ord[i]; if (supp[x] && anchorWin[x] >= 0) mem[rankOfWin[anchorWin[x]]].push_back(i); }
    // f[r][last+1]
    static int f[N + 1][K + 1];
    static short ch[N + 1][K + 1];  // 選んだ i* (0..m, m = 空)
    static short fromL[N + 1][K + 1];
    const int NEG = -1000000;
    for (int r = 0; r <= N; r++) for (int l = 0; l <= K; l++) f[r][l] = NEG;
    f[0][0] = 0;
    for (int r = 0; r < N; r++) {
        const vector<int>& M = mem[r];
        int m = (int)M.size();
        for (int l = 0; l <= K; l++) {
            if (f[r][l] == NEG) continue;
            // 空 (全部外) は区間に紙がない場合だけ (区間にいる紙が 1 枚もない区間があると計画が壊れる: 計画の状態では一度も起きない)
            if (m == 0) { if (f[r][l] > f[r + 1][l]) { f[r + 1][l] = f[r][l]; ch[r + 1][l] = 0; fromL[r + 1][l] = (short)l; } continue; }
            int last = l - 1;
            int i = (int)(upper_bound(M.begin(), M.end(), last) - M.begin());
            if (i >= m) continue;
            int nl = M[m - 1] + 1, v = f[r][l] + (m - i);
            if (v > f[r + 1][nl]) { f[r + 1][nl] = v; ch[r + 1][nl] = (short)i; fromL[r + 1][nl] = (short)l; }
        }
    }
    int bl = 0;
    for (int l = 0; l <= K; l++) if (f[N][l] > f[N][bl]) bl = l;
    if (f[N][bl] == NEG) { for (int x = 0; x < K; x++) pt[x] = false; return -1; }
    for (int x = 0; x < K; x++) pt[x] = false;
    int out = 0;
    int l = bl;
    for (int r = N; r >= 1; r--) {
        const vector<int>& M = mem[r - 1];
        int i = ch[r][l];
        for (int q = 0; q < (int)M.size(); q++) if (q < i) { pt[s.ord[M[q]]] = true; out++; }
        l = fromL[r][l];
    }
    return out;
}
// 帳簿の検査: 区間にいる紙が取っ手のビット以外で見えている数 (vis)、区間にいる紙が 1 枚もない区間の数 (empty)、
// 取っ手のビットで一番上が区間の紙でない区間 (top が外の紙) の数 (ovr)
static void pgCheck(const State& s, const bool* pt, int& vis, int& empty, int& ovr) {
    vis = 0; empty = 0; ovr = 0;
    static int nh[N];
    for (int r = 0; r < N; r++) nh[r] = 0;
    bool has[N]; for (int r = 0; r < N; r++) has[r] = false;
    for (int x = 0; x < K; x++) {
        if (!supp[x] || anchorWin[x] < 0) continue;
        int r = rankOfWin[anchorWin[x]]; has[r] = true;
        if (pt[x]) continue;
        nh[r]++;
        if (topMask(s, x) & ~(1ULL << anchorWin[x])) vis++;
    }
    static int sz[N]; for (int r = 0; r < N; r++) sz[r] = 0;
    for (int x = 0; x < K; x++) if (supp[x] && anchorWin[x] >= 0) sz[rankOfWin[anchorWin[x]]]++;
    for (int r = 0; r < N; r++) { if (has[r] && nh[r] == 0) empty++; if (sz[r] >= 2 && nh[r] == 1) ovr++; }
}
// 区間の中の並びの重さ: 区間にいる紙 x の 重さ × (同じ区間で x より上にいる区間の紙の数) の和 (掘り出しの手の見込み)
static int pgWpos(const State& s, const bool* pt) {
    static int cnt[N]; for (int r = 0; r < N; r++) cnt[r] = 0;
    int tot = 0;
    for (int i = 0; i < K; i++) { int x = s.ord[i]; if (!supp[x] || anchorWin[x] < 0 || pt[x]) continue; int r = rankOfWin[anchorWin[x]]; tot += SK::wP[x] * cnt[r]; cnt[r]++; }
    return tot;
}
static int pgOutExMain(const bool* pt, int b) {
    int c = 0;
    for (int x = 0; x < K; x++) if (pt[x] && supp[x] && anchorWin[x] >= 0) {
        bool m = false; for (int q : G7::mainList[b]) if (q == x) m = true;
        if (!m) c++;
    }
    return c;
}
static void pgApply(State& s, const vector<pair<int, int>>& ops, u64 T) {
    for (auto [k, d] : ops) applyMove(s, k, d <= s.pos[k] ? 2 * d - 1 : 2 * d + 1, T);
}

// ---- 全局の状態の保存 (計画を試しに回すため) ----
struct PgSnap {
    State c; bool pt[K]; long long st[NSTATP]; long long b0[5];
    long long planTried, fbTrig, fbFlag, fbNone, fbW1, fbW2, fbMoves, fbOrigLen, fbOrigBad, fbOrigOver, fbForced;
    long long pv[16];
    void save() {
        c = cur; memcpy(pt, painted, sizeof(pt)); for (int i = 0; i < NSTATP; i++) st[i] = *STATP[i]; memcpy(b0, statB0, sizeof(b0));
        planTried = statPlanTried; fbTrig = statFbTrig; fbFlag = statFbFlagOnly; fbNone = statFbNone; fbW1 = statFbWin1; fbW2 = statFbWin2; fbMoves = statFbMoves;
        fbOrigLen = statFbOrigLen; fbOrigBad = statFbOrigBad; fbOrigOver = statFbOrigOver; fbForced = statFbForced; memcpy(pv, statPlanVar, sizeof(pv));
    }
    void restore() {
        cur = c; memcpy(painted, pt, sizeof(pt)); for (int i = 0; i < NSTATP; i++) *STATP[i] = st[i]; memcpy(statB0, b0, sizeof(b0));
        statPlanTried = planTried; statFbTrig = fbTrig; statFbFlagOnly = fbFlag; statFbNone = fbNone; statFbWin1 = fbW1; statFbWin2 = fbW2; statFbMoves = fbMoves;
        statFbOrigLen = fbOrigLen; statFbOrigBad = fbOrigBad; statFbOrigOver = fbOrigOver; statFbForced = fbForced; memcpy(statPlanVar, pv, sizeof(pv));
    }
};
// 終わりの状態 (s, pt) から、目標の列 tl を計画で進めた手数の累積 (cum[h] = h 個目までの和)。誤りは bad に
static void pgRollout(const State& s, const bool* pt, const vector<int>& tl, vector<int>& cum, int& bad, int& fb) {
    static PgSnap sv; sv.save();
    cur = s; memcpy(painted, pt, sizeof(painted));
    cum.assign(tl.size() + 1, 0); bad = 0; fb = 0;
    long long fb0 = statFbTrig;
    for (size_t h = 0; h < tl.size(); h++) {
        int a2 = tl[h]; u64 T2 = tgt[a2];
        retarget(cur, T2);
        auto o2 = solveGroup(T2, a2);
        if (cur.disp != T2) bad++;
        cum[h + 1] = cum[h] + (int)o2.size();
    }
    fb = (int)(statFbTrig - fb0);
    sv.restore();
}

// ---- 全手のビーム (gapBeam の写し、最短の深さで見つかった解を PGMAXSOL 個まで集める) ----
struct PExp {
    u64 T;
    int minScore;
    vector<GCand>* out = nullptr;
    vector<GCand> sols; int maxSol = 8;
    uint64_t rs = 88172645463325252ULL;
    inline uint64_t rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
    u64 L1[K], L2[K];
    int Dsum = 0; bool needD = false;
    void run(const uint8_t* ord, int si) {
        minScore = INT_MAX;
        u64 s1 = 0, s2 = 0, s3 = 0, C1 = 0, C2 = 0, C3 = 0;
        for (int i = 0; i < K; i++) {
            int x = ord[i]; u64 m = supp[x];
            u64 l1 = m & ~s1, l2 = m & s1 & ~s2, l3 = m & s2 & ~s3;
            L1[x] = l1; L2[x] = l2;
            C1 |= l1 & colr[x]; C2 |= l2 & colr[x]; C3 |= l3 & colr[x];
            s3 |= m & s2; s2 |= m & s1; s1 |= m;
        }
        if (needD) {
            int cnt[N]; u64 found = 0; for (int j = 0; j < N; j++) cnt[j] = 0;
            for (int i = 0; i < K && found != ~0ULL; i++) {
                int x = ord[i]; u64 m = supp[x] & ~found;
                u64 ok = m & ~(colr[x] ^ T);
                u64 bad = m & ~ok;
                found |= ok;
                while (bad) { int j = __builtin_ctzll(bad); bad &= bad - 1; cnt[j]++; }
            }
            Dsum = 0;
            for (int j = 0; j < N; j++) Dsum += ((found >> j & 1) || !(T >> j & 1)) ? min(cnt[j], GDCAP) : GDCAP;
        }
        for (int i = 0; i < K; i++) {
            int k = ord[i];
            u64 tk = L1[k];
            if (!tk) continue;
            u64 sk = L2[k], ts = tk | sk;
            u64 A1 = (C1 & ~tk) | (C2 & tk);
            u64 B1 = (C2 & ~ts) | (C3 & ts);
            u64 sup = supp[k], kc = colr[k];
            u64 c1 = 0, c2 = 0, lastk1 = ~0ULL, lastk2 = ~0ULL;
            int lastStart = -1;
            u64 pc1 = 0, pc2 = 0;
            auto emit = [&](int d, u64 c1, u64 c2) {
                u64 S = sup & ~c1, S2 = sup & c1 & ~c2;
                u64 A = (A1 & ~S) | (kc & S);
                u64 B = (B1 & ~(S | S2)) | (A1 & S) | (kc & S2);
                int sc = gapScore(A, B, T);
                if (sc < minScore) minScore = sc;
                if (out) {
                    GCand c; c.score = sc + (int)(rnd() & 31); c.parent = si; c.k = k; c.d = d;
                    out->push_back(c);
                }
                if (A == T && (int)sols.size() < maxSol) { GCand c; c.parent = si; c.k = k; c.d = d; c.score = 0; sols.push_back(c); }
            };
            for (int j = 0; j <= K - 1; j++) {
                u64 a = c1 & sup, b = c2 & sup;
                if (j == 0 || a != lastk1 || b != lastk2) {
                    if (j > 0 && lastStart != j - 1) emit(j - 1, pc1, pc2);
                    emit(j, c1, c2); lastStart = j; lastk1 = a; lastk2 = b;
                }
                if (j == K - 1) break;
                int idx = j < i ? j : j + 1;
                u64 m = supp[ord[idx]];
                pc1 = c1; pc2 = c2;
                c2 |= c1 & m; c1 |= m;
            }
        }
    }
};
// 最短の深さ (maxDepth 以内) の解を集める。戻り値はその深さ (無ければ -1)。同じ解 (同じ終わりの重ね順) は 1 つに
long long pgBeamNodes = 0;
int pgBeam(const uint8_t* ord0, u64 T, int W, int maxDepth, vector<vector<pair<int, int>>>& sols, uint64_t seed, int maxSol) {
    sols.clear();
    if (gapDisplay(ord0) == T) { sols.push_back({}); return 0; }
    vector<vector<GNode>> nodes(maxDepth + 1);
    vector<uint8_t> cur2((size_t)K), nxt;
    memcpy(cur2.data(), ord0, K);
    nodes[0].push_back({-1, 0, 0});
    unordered_set<u64> seen;
    seen.insert(hashOrd(ord0));
    PExp ex; ex.T = T; ex.rs ^= seed * 0x9E3779B97F4A7C15ULL; ex.maxSol = maxSol;
    vector<GCand> cands;
    PExp look; look.T = T;
    auto cmp = [](const GCand& a, const GCand& b) { return a.score < b.score; };
    auto build = [&](const uint8_t* ord, const GCand& c, uint8_t* res) {
        uint8_t tmp[K]; int n = 0;
        for (int i = 0; i < K; i++) if (ord[i] != c.k) tmp[n++] = ord[i];
        memcpy(res, tmp, c.d); res[c.d] = c.k; memcpy(res + c.d + 1, tmp + c.d, K - 1 - c.d);
    };
    for (int dep = 1; dep <= maxDepth; dep++) {
        int ns = (int)cur2.size() / K;
        cands.clear();
        ex.out = &cands; ex.sols.clear();
        for (int si = 0; si < ns; si++) ex.run(&cur2[(size_t)si * K], si);
        pgBeamNodes += ns;
        if (!ex.sols.empty()) {
            unordered_set<u64> sh;
            for (auto& sl : ex.sols) {
                vector<pair<int, int>> rev;
                rev.push_back({sl.k, sl.d});
                int p = sl.parent;
                for (int lv = dep - 1; lv >= 1; lv--) { rev.push_back({nodes[lv][p].k, nodes[lv][p].d}); p = nodes[lv][p].parent; }
                reverse(rev.begin(), rev.end());
                uint8_t res[K]; build(&cur2[(size_t)sl.parent * K], sl, res);
                if (!sh.insert(hashOrd(res)).second) continue;
                sols.push_back(rev);
            }
            return dep;
        }
        if (dep == maxDepth) break;
        size_t take = min(cands.size(), (size_t)W * (GLOOK ? GPRE : 2));
        if (cands.size() > take) { nth_element(cands.begin(), cands.begin() + take, cands.end(), cmp); cands.resize(take); }
        if (GLOOK) {
            look.out = nullptr; look.needD = GDW > 0;
            vector<uint8_t> res(K);
            for (auto& c : cands) {
                build(&cur2[(size_t)c.parent * K], c, res.data());
                look.sols.clear(); look.maxSol = 0;
                look.run(res.data(), 0);
                c.score = look.minScore * 3 + (c.score & ~31) + GDW * look.Dsum + (int)(ex.rnd() & 31);
            }
        }
        sort(cands.begin(), cands.end(), cmp);
        nxt.clear(); nodes[dep].clear();
        uint8_t res[K];
        unordered_map<u64, int> cntA;
        for (auto& c : cands) {
            if ((int)nodes[dep].size() >= W) break;
            build(&cur2[(size_t)c.parent * K], c, res);
            if (GACAP > 0) { u64 key = gapDisplay(res); int& q = cntA[key]; if (q >= GACAP) continue; }
            u64 h = hashOrd(res);
            if (!seen.insert(h).second) continue;
            if (GACAP > 0) cntA[gapDisplay(res)]++;
            nxt.insert(nxt.end(), res, res + K);
            nodes[dep].push_back({c.parent, c.k, c.d});
        }
        if (nodes[dep].empty()) return -1;
        cur2.swap(nxt);
    }
    return -1;
}

// ---- 手の分類 (推定した帳簿で、手の前後の紙の扱いを見る) ----
// 0 main: 今の注文の主 / 1 ret: 外 → 区間 / 2 in: 区間 → 区間 (掘り出し・反転・直し役) / 3 out: 区間 → 外 (範囲塗り・被せ) / 4 mv: 外 → 外
static const char* PGCLS[5] = {"main", "ret", "in", "out", "mv"};
static void pgClassify(const State& s0, const vector<pair<int, int>>& ops, int b, u64 T, int from, int* cnt) {
    State s = s0;
    static bool p0[K], p1[K];
    for (size_t i = 0; i < ops.size(); i++) {
        auto [k, d] = ops[i];
        if ((int)i >= from) pgInferOut(s, p0);
        applyMove(s, k, d <= s.pos[k] ? 2 * d - 1 : 2 * d + 1, T);
        if ((int)i < from) continue;
        pgInferOut(s, p1);
        bool m = false; for (int q : G7::mainList[b]) if (q == k) m = true;
        int c = m ? 0 : (p0[k] && !p1[k]) ? 1 : (!p0[k] && !p1[k]) ? 2 : (!p0[k] && p1[k]) ? 3 : 4;
        cnt[c]++;
    }
}
vector<const char*> PGTAG;  // 本当の注文の計画の段の印 (pgHook の始めに BESTTAG を写す。試しの計画で上書きされるため)
static string pgTagOf(int i, int k, int b) {
    if (i >= (int)PGTAG.size()) return "?";
    string t = PGTAG[i] ? PGTAG[i] : "?";
    if (t == "") t = "pre";
    if (t == "main") { bool m = false; for (int q : G7::mainList[b]) if (q == k) m = true; if (!m) t = "dig"; }
    return t;
}

// ---- ビームの候補: 計画の頭 j 手 + ビームの尾。strict: 計画より短いものだけ (枝刈りあり)、そうでなければ同じ長さまで ----
struct PgCand { vector<pair<int, int>> ops; int cut; };
static void pgCands(const State& pre, const vector<pair<int, int>>& ops, u64 Tm, int W, bool strict, int r, vector<PgCand>& out, int& bestTot) {
    out.clear();
    int L = (int)ops.size();
    bestTot = L;
    State t = pre;
    for (int j = 0; j <= L - 1; j++) {
        if (j > 0) pgApply(t, {ops[j - 1]}, Tm);
        int lim = strict ? bestTot - j - 1 : L - j;
        if (lim < 1) { if (strict) break; else continue; }
        vector<vector<pair<int, int>>> sols;
        int f = pgBeam(t.ord, Tm, W, lim, sols, (uint64_t)r * 131 + j + 1, PGMAXSOL);
        if (f < 0) continue;
        for (auto& bo : sols) {
            vector<pair<int, int>> full(ops.begin(), ops.begin() + j); full.insert(full.end(), bo.begin(), bo.end());
            if (!gapVerify(pre.ord, Tm, full)) { cerr << "PG VERIFYFAIL" << endl; continue; }
            // 計画そのものと同じ手の列は除く
            if (full == ops) continue;
            // 帳簿を推定できない終わりの状態 (区間にいる紙が 1 枚もない区間ができる) は使わない
            { State sB = pre; pgApply(sB, full, Tm); static bool tp[K]; if (pgInferOut(sB, tp) < 0) { pgRejInf++; continue; } }
            out.push_back({full, j});
            bestTot = min(bestTot, (int)full.size());
        }
    }
}

static void pgInit() {
    PGMODE = (int)envd("PG_MODE", 0); PGSTEP = (int)envd("PG_STEP", 16); PGSTART = (int)envd("PG_START", 64); PGH = (int)envd("PG_H", 32);
    PGRULE = (int)envd("PG_RULE", 0); PGS = (int)envd("PG_S", 16); PGC = envd("PG_C", 0.7); PGMAXSOL = (int)envd("PG_MAXSOL", 8); PGEQ = (int)envd("PG_EQ", 0);
    PGPRINT = (int)envd("PG_PRINT", 0);
    string ws = getenv("PG_W") ? getenv("PG_W") : "200"; stringstream ss(ws); string tok; while (getline(ss, tok, ',')) PGW.push_back(atoi(tok.c_str()));
}

// 目標 b の注文の後の状態 (s, pt) の値: 次の注文 (b 以外の一様) を計画で解いた手数の平均を PGS 個の標本で
static double pgLook(const State& s, const bool* pt, const vector<int>& smp) {
    vector<int> cum; int bad, fb;
    double tot = 0;
    for (int t2 : smp) { pgRollout(s, pt, {t2}, cum, bad, fb); tot += cum[1] + 384 * bad; }
    return tot / smp.size();
}

static void pgCompactMeasure(const State& pre, const vector<pair<int, int>>& ops, u64 Tm);
extern long long pgCmpTry, pgCmpWin, pgCmpSave, pgCmpSame, pgCmpDisp, pgCmpTwice;
static void pg5Measure(const State& pre, const vector<pair<int, int>>& ops, const State& fin, u64 Tm);
extern long long pg5Ord, pg5L, pg5Lb, pg5Feas, pg5FeasSave;
static void pgHook(int r, int a, const State& pre, const bool* prePainted, vector<pair<int, int>>& ops, u64 Tm, const vector<int>& orders, long long fbBefore) {
    if (!PGMODE) return;
    PGTAG = BESTTAG;
    pgOrders++;
    if (statFbTrig > fbBefore) pgFbReal++;
    const int L = (int)ops.size();
    if (PGMODE == 4) { pgCompactMeasure(pre, ops, Tm); return; }
    if (PGMODE == 5) { pg5Measure(pre, ops, cur, Tm); return; }
    if (PGMODE == 3) {
        static bool pt[K];
        pgInferOut(cur, pt);
        int n0 = 0, n1 = 0; for (int x = 0; x < K; x++) { n0 += painted[x]; n1 += pt[x]; }
        if (PGPRINT) printf("M3 r=%d planner_painted=%d inferred=%d\n", r, n0, n1);
        memcpy(painted, pt, sizeof(painted));
        return;
    }
    if (PGMODE == 1) {
        if (!(r >= PGSTART && (r - PGSTART) % PGSTEP == 0)) return;
        static bool ptI[K];
        int outP = pgOutExMain(painted, a);
        pgInferOut(cur, ptI); int outPI = pgOutExMain(ptI, a);
        printf("S r=%d a=%d role=%d L=%d outP=%d outPI=%d", r, a, G7::roleOf[a], L, outP, outPI);
        // 計画の段の手数
        map<string, int> tg;
        for (int i = 0; i < L; i++) tg[pgTagOf(i, ops[i].first, a)]++;
        printf(" tags=");
        for (auto& [k, v] : tg) printf("%s:%d,", k.c_str(), v);
        vector<int> fut;
        for (int h = 1; h <= PGH && r + h < (int)orders.size(); h++) fut.push_back(orders[r + h]);
        vector<int> cumP; int badP, fbP;
        pgRollout(cur, painted, fut, cumP, badP, fbP);
        vector<int> cumPI; int badPI, fbPI;
        pgRollout(cur, ptI, fut, cumPI, badPI, fbPI);
        auto prCum = [&](const char* nm, const vector<int>& c) { printf(" %s=", nm); for (int h : {1, 2, 4, 8, 16, 32, 64}) if (h < (int)c.size()) printf("%d/", c[h]); };
        prCum("cP", cumP); prCum("cPI", cumPI);
        printf(" bP=%d fbP=%d", badP, fbP);
        { int v1, e1, o1; pgCheck(cur, painted, v1, e1, o1); printf(" chkP=%d,%d,%d", v1, e1, o1); }
        printf(" wpP=%d wpPI=%d wp0=%d", pgWpos(cur, painted), pgWpos(cur, ptI), pgWpos(pre, prePainted));
        for (int W : PGW) {
            vector<PgCand> cs; int bt;
            pgCands(pre, ops, Tm, W, true, r, cs, bt);
            printf(" | W%d tot=%d", W, bt);
            if (bt >= L) continue;
            // 最短の候補の中で、外の紙が一番少ないもの
            int bi = -1, bo = 1 << 20;
            static bool ptB[K];
            for (int i = 0; i < (int)cs.size(); i++) {
                if ((int)cs[i].ops.size() != bt) continue;
                State sB = pre; pgApply(sB, cs[i].ops, Tm);
                pgInferOut(sB, ptB);
                int o = pgOutExMain(ptB, a);
                if (o < bo) { bo = o; bi = i; }
            }
            const PgCand& c = cs[bi];
            State sB = pre; pgApply(sB, c.ops, Tm);
            pgInferOut(sB, ptB);
            vector<int> cumB; int badB, fbB;
            pgRollout(sB, ptB, fut, cumB, badB, fbB);
            printf(" cut=%d cuttag=%s outB=%d", c.cut, c.cut < L ? pgTagOf(c.cut, ops[c.cut].first, a).c_str() : "-", bo);
            prCum("cB", cumB);
            printf(" bB=%d fbB=%d", badB, fbB);
            { int v1, e1, o1; pgCheck(sB, ptB, v1, e1, o1); printf(" chkB=%d,%d,%d", v1, e1, o1); }
            printf(" wpB=%d", pgWpos(sB, ptB));
            // 段の内訳: 置き換えた計画の尾の段 / 分類、ビームの尾の分類
            map<string, int> tt;
            for (int i = c.cut; i < L; i++) tt[pgTagOf(i, ops[i].first, a)]++;
            printf(" ptail=");
            for (auto& [k, v] : tt) printf("%s:%d,", k.c_str(), v);
            int cp[5] = {0, 0, 0, 0, 0}, cb[5] = {0, 0, 0, 0, 0};
            pgClassify(pre, ops, a, Tm, c.cut, cp);
            pgClassify(pre, c.ops, a, Tm, c.cut, cb);
            printf(" pcls=%d,%d,%d,%d,%d bcls=%d,%d,%d,%d,%d", cp[0], cp[1], cp[2], cp[3], cp[4], cb[0], cb[1], cb[2], cb[3], cb[4]);
            if (PGPRINT) {
                printf("\n  PLAN:");
                State t = pre;
                for (int i = 0; i < L; i++) { auto [k, d] = ops[i]; int w0 = __builtin_popcountll(gapDisplay(t.ord) ^ Tm); pgApply(t, {ops[i]}, Tm); int w1 = __builtin_popcountll(gapDisplay(t.ord) ^ Tm); printf(" %s:S%d(r%d)d%d w%d>%d", pgTagOf(i, k, a).c_str(), k, rankOfWin[anchorWin[k]], d, w0, w1); }
                printf("\n  BEAM:");
                t = pre;
                for (int i = 0; i < (int)c.ops.size(); i++) { auto [k, d] = c.ops[i]; if (i == c.cut) printf(" ||"); int w0 = __builtin_popcountll(gapDisplay(t.ord) ^ Tm); pgApply(t, {c.ops[i]}, Tm); int w1 = __builtin_popcountll(gapDisplay(t.ord) ^ Tm); printf(" S%d(r%d)d%d w%d>%d", k, rankOfWin[anchorWin[k]], d, w0, w1); }
            }
        }
        printf("\n");
        fflush(stdout);
        return;
    }
    if (PGMODE == 2) {
        int W = PGW[0];
        vector<PgCand> cs; int bt;
        pgCands(pre, ops, Tm, W, PGRULE == 0, r, cs, bt);
        pgCandTot += cs.size();
        if (bt < L) { pgBeamShorter++; pgBeamSave += L - bt; }
        if (cs.empty()) return;
        int pick = -1;
        static bool ptB[K], ptPick[K];
        State sPick;
        if (PGRULE == 0) {
            // 最短。同じ長さなら外の紙が少ない方
            int bo = 1 << 20;
            for (int i = 0; i < (int)cs.size(); i++) {
                if ((int)cs[i].ops.size() != bt || bt >= L) continue;
                State sB = pre; pgApply(sB, cs[i].ops, Tm); pgInferOut(sB, ptB);
                int o = pgOutExMain(ptB, a);
                if (o < bo) { bo = o; pick = i; sPick = sB; memcpy(ptPick, ptB, sizeof(ptB)); }
            }
        } else if (PGRULE == 1) {
            // 手数 + PGC × 外の紙 (主を除く、推定の帳簿)。計画は推定の帳簿で数える
            static bool ptI[K];
            pgInferOut(cur, ptI);
            double best = L + PGC * pgOutExMain(ptI, a);
            for (int i = 0; i < (int)cs.size(); i++) {
                State sB = pre; pgApply(sB, cs[i].ops, Tm); pgInferOut(sB, ptB);
                double v = cs[i].ops.size() + PGC * pgOutExMain(ptB, a);
                if (v < best - 1e-9) { best = v; pick = i; sPick = sB; memcpy(ptPick, ptB, sizeof(ptB)); }
            }
        } else if (PGRULE == 2) {
            // 手数 + 次の注文の見込み (PGS 個の標本の平均)。候補は短い順に PGMAXSOL 個まで
            vector<int> smp;
            for (int i = 0; i < PGS; i++) { int t2; do { t2 = pgRng() % P_; } while (t2 == a); smp.push_back(t2); }
            double best = L + pgLook(cur, painted, smp);
            vector<int> idx(cs.size()); iota(idx.begin(), idx.end(), 0);
            sort(idx.begin(), idx.end(), [&](int x, int y) { return cs[x].ops.size() < cs[y].ops.size(); });
            int ne = 0;
            for (int i : idx) {
                if (ne++ >= PGMAXSOL) break;
                State sB = pre; pgApply(sB, cs[i].ops, Tm); pgInferOut(sB, ptB);
                double v = cs[i].ops.size() + pgLook(sB, ptB, smp);
                if (v < best - 1e-9) { best = v; pick = i; sPick = sB; memcpy(ptPick, ptB, sizeof(ptB)); }
            }
        }
        if (pick < 0) return;
        pgRep++; pgRepGain += L - (int)cs[pick].ops.size();
        ops = cs[pick].ops;
        cur = sPick;
        memcpy(painted, ptPick, sizeof(painted));
        if (!consistentState(cur)) cerr << "PG inconsistent after replace r=" << r << endl;
        return;
    }
}
static void pgFinal() {
    if (!PGMODE) return;
    if (PGMODE == 5) cerr << "PG5: orders=" << pg5Ord << " L/order=" << (double)pg5L / pg5Ord << " lb/order=" << (double)pg5Lb / pg5Ord << " feas=" << pg5Feas << " feasSave/order=" << (double)pg5FeasSave / pg5Ord << endl;
    if (PGMODE == 4) cerr << "PG4: try=" << pgCmpTry << " twice=" << pgCmpTwice << " win=" << pgCmpWin << " save=" << pgCmpSave << " sameOrd=" << pgCmpSame << " dispOK=" << pgCmpDisp << endl;
    cerr << "PG: mode=" << PGMODE << " rule=" << PGRULE << " orders=" << pgOrders << " rep=" << pgRep << " repGain=" << pgRepGain << " beamShorter=" << pgBeamShorter << " beamSave=" << pgBeamSave
         << " cands/order=" << (double)pgCandTot / max(1LL, pgOrders) << " fbReal=" << pgFbReal << " beamNodes=" << pgBeamNodes << " rejInfer=" << pgRejInf << endl;
}

// ---- 手の詰め (mode 4 の測定): 計画の手の列から 1 手を抜き、残りの手は「直上の紙」を基準に同じ場所へ差し込み直して、
//      終わりの重ね順が元と同じになり、どの手も見えている紙なら、1 手短い同じ結果 ----
// 基準: 手 (k,d) で、k を除いた並びの d-1 番目の紙 (d=0 なら一番上)。抜いた後も「その紙の直下」へ入れる
static bool pgReplayRel(const State& pre, const vector<pair<int, int>>& ops, int skip, const vector<int>& anc, vector<pair<int, int>>& outOps, State& outS, u64 Tm) {
    State s = pre; outOps.clear();
    for (int i = 0; i < (int)ops.size(); i++) {
        if (i == skip) continue;
        int k = ops[i].first;
        if (!topMask(s, k)) return false;
        int d;
        if (anc[i] < 0) d = 0;
        else { int pa = s.pos[anc[i]]; d = pa < s.pos[k] ? pa + 1 : pa; }
        if (d == s.pos[k]) { continue; }
        applyMove(s, k, d <= s.pos[k] ? 2 * d - 1 : 2 * d + 1, Tm);
        outOps.push_back({k, d});
    }
    outS = s;
    return true;
}
static void pgAnchors(const State& pre, const vector<pair<int, int>>& ops, vector<int>& anc, u64 Tm) {
    State s = pre; anc.assign(ops.size(), -1);
    for (int i = 0; i < (int)ops.size(); i++) {
        auto [k, d] = ops[i];
        // k を除いた並びで d-1 番目
        if (d > 0) { int idx = d - 1; int c = 0; for (int q = 0; q < K; q++) { int x = s.ord[q]; if (x == k) continue; if (c == idx) { anc[i] = x; break; } c++; } }
        applyMove(s, k, d <= s.pos[k] ? 2 * d - 1 : 2 * d + 1, Tm);
    }
}
long long pgCmpTry = 0, pgCmpWin = 0, pgCmpSave = 0, pgCmpSame = 0, pgCmpDisp = 0, pgCmpTwice = 0;
static void pgCompactMeasure(const State& pre, const vector<pair<int, int>>& ops, u64 Tm) {
    if (ops.empty()) return;
    vector<int> anc; pgAnchors(pre, ops, anc, Tm);
    State fin = pre; pgApply(fin, ops, Tm);
    bool tw = false;
    for (int i = 0; i < (int)ops.size(); i++) for (int j = i + 1; j < (int)ops.size(); j++) if (ops[i].first == ops[j].first) tw = true;
    if (tw) pgCmpTwice++;
    pgCmpTry++;
    int bestSave = 0; bool same = false;
    for (int i = 0; i < (int)ops.size(); i++) {
        vector<pair<int, int>> o2; State s2;
        if (!pgReplayRel(pre, ops, i, anc, o2, s2, Tm)) continue;
        if (s2.disp != Tm) continue;
        bool eq = memcmp(s2.ord, fin.ord, K) == 0;
        pgCmpDisp++;
        int sv = (int)ops.size() - (int)o2.size();
        if (eq && sv > bestSave) { bestSave = sv; same = true; }
    }
    if (bestSave > 0) { pgCmpWin++; pgCmpSave += bestSave; if (same) pgCmpSame++; }
}

// ---- mode 5: 同じ終わりの重ね順へ行く最短の手数の下限 (K − LCS(始まり, 終わり)) と、欲張りで実際に組めるか ----
long long pg5Ord = 0, pg5L = 0, pg5Lb = 0, pg5Feas = 0, pg5FeasSave = 0, pg5Cmp = 0;
static void pg5Measure(const State& pre, const vector<pair<int, int>>& ops, const State& fin, u64 Tm) {
    pg5Ord++;
    int L = (int)ops.size(); pg5L += L;
    // LCS of two permutations = LIS of positions
    static int posF[K];
    for (int i = 0; i < K; i++) posF[fin.ord[i]] = i;
    vector<int> seq(K); for (int i = 0; i < K; i++) seq[i] = posF[pre.ord[i]];
    vector<int> tails, tailIdx, prv(K, -1);
    for (int i = 0; i < K; i++) {
        int x = seq[i];
        int p = (int)(lower_bound(tails.begin(), tails.end(), x) - tails.begin());
        if (p == (int)tails.size()) { tails.push_back(x); tailIdx.push_back(i); } else { tails[p] = x; tailIdx[p] = i; }
        prv[i] = p > 0 ? tailIdx[p - 1] : -1;
    }
    int lis = (int)tails.size();
    int lb = K - lis;
    pg5Lb += lb;
    if (lb >= L) return;
    // 欲張り: LIS に入らない紙を動かす。見えている紙から、終わりの並びで直前の「置き済み」の紙の直下へ
    static bool inL[K], placed[K];
    for (int x = 0; x < K; x++) { inL[x] = false; placed[x] = false; }
    for (int i = tailIdx[lis - 1]; i >= 0; i = prv[i]) inL[pre.ord[i]] = true;
    for (int x = 0; x < K; x++) placed[x] = inL[x];
    vector<int> todo; for (int x = 0; x < K; x++) if (!inL[x]) todo.push_back(x);
    State s = pre; int moves = 0;
    while (!todo.empty()) {
        int pick = -1;
        for (int i = 0; i < (int)todo.size(); i++) if (topMask(s, todo[i])) { pick = i; break; }
        if (pick < 0) break;
        int x = todo[pick]; todo.erase(todo.begin() + pick);
        int pf = posF[x], p = -1;
        for (int q = pf - 1; q >= 0; q--) if (placed[fin.ord[q]]) { p = fin.ord[q]; break; }
        int d = 0;
        if (p >= 0) { int pa = s.pos[p]; d = pa < s.pos[x] ? pa + 1 : pa; }
        if (d != s.pos[x]) { applyMove(s, x, d <= s.pos[x] ? 2 * d - 1 : 2 * d + 1, Tm); moves++; }
        placed[x] = true;
    }
    if (todo.empty() && memcmp(s.ord, fin.ord, K) == 0 && moves < L) { pg5Feas++; pg5FeasSave += L - moves; }
}

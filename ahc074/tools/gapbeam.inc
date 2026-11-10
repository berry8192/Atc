// gap 測定用 (08p_plan.cc を -DGAPTOOL でビルドしたときだけ使う)。tools/gap10.cc のビーム本体の写し + 注釈つきの例の出力
// ================= gap08: 一般ビームサーチ (全合法手) =================
struct GNode { int parent; uint8_t k, d; };
struct GCand { int score; int parent; uint8_t k, d; };
static inline u64 hashOrd(const uint8_t* o) {
    u64 h = 1469598103934665603ULL;
    for (int i = 0; i < K; i++) { h ^= o[i] + 1; h *= 1099511628211ULL; h ^= h >> 29; }
    return h;
}
// 検証用の素朴シミュレータ: ops を適用して表示が T になるか
static bool gapVerify(const uint8_t* ord0, u64 T, const vector<pair<int,int>>& ops) {
    vector<int> st(ord0, ord0 + K);
    for (auto [k, d] : ops) {
        // k が見えているか
        u64 cov = 0; bool vis = false;
        for (int x : st) { if (x == k) { vis = (supp[k] & ~cov) != 0; break; } cov |= supp[x]; }
        if (!vis) return false;
        st.erase(find(st.begin(), st.end(), k));
        st.insert(st.begin() + d, k);
    }
    u64 cov = 0, disp = 0;
    for (int x : st) { u64 m = supp[x] & ~cov; disp |= m & colr[x]; cov |= supp[x]; }
    return disp == T;
}
static u64 gapDisplay(const uint8_t* ord) {
    u64 cov = 0, disp = 0;
    for (int i = 0; i < K; i++) { int x = ord[i]; u64 m = supp[x] & ~cov; disp |= m & colr[x]; cov |= supp[x]; }
    return disp;
}

static inline int gapScore(u64 A, u64 B, u64 T) {
    u64 wa = A ^ T;
    return 100 * __builtin_popcountll(wa) + 60 * __builtin_popcountll(wa & (B ^ T));
}
// ord の全子ノードを列挙。mode0: cands に積む (jitter あり)。mode1: 最小スコアのみ返す。w==0 の子があれば sol に入れる
int GLOOK = 1, GPRE = 4, GDCAP = 6, GDW = 10, GACAP = 2, GPW = 0, GCW = 0;
struct GExp {
    u64 T;
    bool foundSol = false; GCand sol{};
    int minScore, Dsum = 0; bool needD = false; int Pot = 0, Col = 0;
    vector<GCand>* out = nullptr;
    uint64_t rs = 88172645463325252ULL;
    inline uint64_t rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
    u64 L1[K], L2[K];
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
                u64 ok = m & ~(colr[x] ^ T);  // 色が一致する窓
                u64 bad = m & ~ok;
                found |= ok;
                while (bad) { int j = __builtin_ctzll(bad); bad &= bad - 1; cnt[j]++; }
            }
            Dsum = 0;
            {
                u64 cur0 = 0, cov = 0;
                for (int i = 0; i < K; i++) { int x = ord[i]; cur0 |= (supp[x] & ~cov) & colr[x]; cov |= supp[x]; }
                u64 wr = cur0 ^ T; int col = 0;
                for (int i = 0; i < K && wr; i++) { int x = ord[i]; if (L1[x] & wr) { if (L1[x] & ~wr) col += __builtin_popcountll(L1[x] & wr); wr &= ~L1[x]; } }
                Col = col;
            }
            if (GPW > 0) {
                u64 cur0 = 0, cov = 0;
                for (int i = 0; i < K; i++) { int x = ord[i]; cur0 |= (supp[x] & ~cov) & colr[x]; cov |= supp[x]; }
                u64 wr = cur0 ^ T;
                int best = 0;
                for (int i = 0; i < K; i++) {
                    int x = ord[i]; if (!supp[x]) continue;
                    u64 sp = supp[x];
                    int g = __builtin_popcountll(sp & wr & ~(colr[x] ^ T)) - __builtin_popcountll(sp & ~wr & (colr[x] ^ T));
                    if (g <= 1) continue;
                    int e = 0;
                    for (int j2 = 0; j2 < i && e < 8; j2++) if (supp[ord[j2]] & sp) e++;
                    int v = g * 10 - 12 * e - 10;
                    if (v > best) best = v;
                }
                Pot = best;
            }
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
                if (A == T && !foundSol) { foundSol = true; sol.parent = si; sol.k = k; sol.d = d; sol.score = 0; }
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
// 戻り値: 見つかった最短手数 (maxDepth 以内)、無ければ -1。ops に解。LOOK: 先読みの有無, PRE: 先読み対象の倍率

int gapBeam(const uint8_t* ord0, u64 T, int W, int maxDepth, vector<pair<int,int>>& ops, uint64_t seed) {
    ops.clear();
    if (gapDisplay(ord0) == T) return 0;
    vector<vector<GNode>> nodes(maxDepth + 1);
    vector<uint8_t> cur((size_t)K), nxt;
    memcpy(cur.data(), ord0, K);
    nodes[0].push_back({-1, 0, 0});
    unordered_set<u64> seen;
    seen.insert(hashOrd(ord0));
    GExp ex; ex.T = T; ex.rs ^= seed * 0x9E3779B97F4A7C15ULL;
    vector<GCand> cands;
    GExp look; look.T = T;
    auto cmp = [](const GCand& a, const GCand& b) { return a.score < b.score; };
    auto build = [&](const uint8_t* ord, const GCand& c, uint8_t* res) {
        uint8_t tmp[K]; int n = 0;
        for (int i = 0; i < K; i++) if (ord[i] != c.k) tmp[n++] = ord[i];
        memcpy(res, tmp, c.d); res[c.d] = c.k; memcpy(res + c.d + 1, tmp + c.d, K - 1 - c.d);
    };
    for (int dep = 1; dep <= maxDepth; dep++) {
        int ns = (int)cur.size() / K;
        cands.clear();
        ex.out = &cands; ex.foundSol = false;
        for (int si = 0; si < ns && !ex.foundSol; si++) ex.run(&cur[(size_t)si * K], si);
        if (ex.foundSol) {
            vector<pair<int,int>> rev;
            rev.push_back({ex.sol.k, ex.sol.d});
            int p = ex.sol.parent;
            for (int lv = dep - 1; lv >= 1; lv--) { rev.push_back({nodes[lv][p].k, nodes[lv][p].d}); p = nodes[lv][p].parent; }
            reverse(rev.begin(), rev.end());
            ops = rev;
            return dep;
        }
        if (getenv("GAP_DBG")) { int mn=INT_MAX; for (auto& c: cands) mn=min(mn,c.score); fprintf(stderr,"dep %d ns=%d cands=%zu minscore=%d\n",dep,ns,cands.size(),mn);}
        if (dep == maxDepth && getenv("GAP_DBG2")) {
            const uint8_t* o = &cur[0]; u64 d = gapDisplay(o); u64 wr = d ^ T;
            fprintf(stderr, "final best state wrong=%d\n", __builtin_popcountll(wr));
            for (int j = 0; j < N; j++) if (wr >> j & 1) {
                fprintf(stderr, " win %d target %d:", j, (int)(T >> j & 1));
                int n = 0;
                for (int i = 0; i < K && n < 6; i++) if (supp[o[i]] >> j & 1) { fprintf(stderr, " %c%d(c%d,pos%d,sz%d)", isS[o[i]] ? 's' : 'S', o[i], (int)(colr[o[i]] >> j & 1), i, __builtin_popcountll(supp[o[i]])); n++; }
                fprintf(stderr, "\n");
            }
        }
        if (dep == maxDepth) break;
        size_t take = min(cands.size(), (size_t)W * (GLOOK ? GPRE : 2));
        if (cands.size() > take) { nth_element(cands.begin(), cands.begin() + take, cands.end(), cmp); cands.resize(take); }
        if (GLOOK) {
            look.out = nullptr; look.needD = GDW > 0;
            vector<uint8_t> res(K);
            for (auto& c : cands) {
                build(&cur[(size_t)c.parent * K], c, res.data());
                look.foundSol = false;
                look.run(res.data(), 0);
                // 子の最良の次スコア。own スコアも少し足す
                c.score = look.minScore * 3 + (c.score & ~31) + GDW * look.Dsum + GCW * look.Col - (GPW * look.Pot) / 10 + (int)(ex.rnd() & 31);
            }
        }
        sort(cands.begin(), cands.end(), cmp);
        nxt.clear(); nodes[dep].clear();
        uint8_t res[K];
        unordered_map<u64,int> cntA;
        for (auto& c : cands) {
            if ((int)nodes[dep].size() >= W) break;
            build(&cur[(size_t)c.parent * K], c, res);
            if (GACAP > 0) { u64 key = gapDisplay(res); int& q = cntA[key]; if (q >= GACAP) continue; }
            u64 h = hashOrd(res);
            if (!seen.insert(h).second) continue;
            if (GACAP > 0) cntA[gapDisplay(res)]++;
            nxt.insert(nxt.end(), res, res + K);
            nodes[dep].push_back({c.parent, c.k, c.d});
        }
        if (nodes[dep].empty()) return -1;
        cur.swap(nxt);
    }
    return -1;
}
// 窓の順位を保った状態 ord に ops を適用
static void gapApply(State& s, const vector<pair<int,int>>& ops) {
    vector<int> st(s.ord, s.ord + K);
    for (auto [k, d] : ops) { st.erase(find(st.begin(), st.end(), k)); st.insert(st.begin() + d, k); }
    for (int i = 0; i < K; i++) { s.ord[i] = st[i]; s.pos[st[i]] = i; }
}

int GCUT = 1;
int GAPMODE = 0, GSTART = 64, GSTEP = 16; vector<int> GWIDTHS;
const char* TAGBUF[4096]; vector<const char*> BESTTAG; int BESTVAR = -1; int VARLENS[16]; int NVARL = 0;
static void gapInit() {
    GLOOK = (int)envd("GAP_LOOK", 1); GPRE = (int)envd("GAP_PRE", 4);
    GCUT = (int)envd("GAP_CUT", 1); GCW = (int)envd("GAP_CW", 0); GPW = (int)envd("GAP_PW", 0); GACAP = (int)envd("GAP_ACAP", 2); GDCAP = (int)envd("GAP_DCAP", 6); GDW = (int)envd("GAP_DW", 10);
    GAPMODE = (int)envd("GAP_MODE", 0); GSTART = (int)envd("GAP_START", 64); GSTEP = (int)envd("GAP_STEP", 16);
    string ws = getenv("GAP_WIDTHS") ? getenv("GAP_WIDTHS") : "1000"; stringstream ss(ws); string tok; while (getline(ss, tok, ',')) GWIDTHS.push_back(atoi(tok.c_str()));
}
// 注釈: M=今の注文の主, P=塗り済み (区間の外), H=区間 (rank)
static void gapPrintMove(const State& t, int k, int d, const bool* pp, int a, u64 Tm, int w0, int w1, const char* tag) {
    bool isM = false; for (int q : G7::mainList[a]) if (q == k) isM = true;
    char st = isM ? 'M' : (pp[k] ? 'P' : 'H');
    printf(" [S%d p%d %c%d r%d f%d d%d w%d>%d%s%s]", k, __builtin_popcountll(supp[k]), st, rankOfWin[anchorWin[k]], SK::wP[k], (int)t.pos[k], d, w0, w1, tag ? " " : "", tag ? tag : "");
}
static void gapHook(int r, int a, const State& pre, const bool* prePainted, const vector<pair<int,int>>& ops, u64 Tm) {
    if (!(GAPMODE && r >= GSTART && (r - GSTART) % GSTEP == 0)) return;
    int L06 = (int)ops.size();
    printf("S seed=%s r=%d a=%d role=%d L08=%d wrong0=%d var=%d lens=", getenv("GSEED") ? getenv("GSEED") : "?", r, a, G7::roleOf[a], L06, __builtin_popcountll(gapDisplay(pre.ord) ^ Tm), BESTVAR);
    for (int v = 0; v < NVARL; v++) printf("%d%s", VARLENS[v], v + 1 < NVARL ? "/" : "");
    vector<pair<int,int>> bestOps; int bestTot = L06, bestCut = -1, bestW = 0;
    for (int w : GWIDTHS) {
        int tot = L06, cutj = -1, scr = -1;
        vector<pair<int,int>> sol;
        State t = pre;
        for (int j = 0; j <= L06 - 2; j++) {
            if (j > 0) { vector<pair<int,int>> one = {ops[j - 1]}; gapApply(t, one); }
            if (j > 0 && !GCUT) break;
            int lim = min(L06 - j - 1, tot - j - 1);
            if (lim < 1) break;
            vector<pair<int,int>> bo;
            int f = gapBeam(t.ord, Tm, w, lim, bo, r + 1 + j);
            if (j == 0) scr = f;
            if (f >= 0) {
                vector<pair<int,int>> full(ops.begin(), ops.begin() + j); full.insert(full.end(), bo.begin(), bo.end());
                if (!gapVerify(pre.ord, Tm, full)) { printf(" VERIFYFAIL"); continue; }
                if (j + f < tot) { tot = j + f; cutj = j; sol = full; }
            }
        }
        printf(" W%d: tot=%d cut=%d scr=%d", w, tot, cutj, scr);
        if (tot < bestTot) { bestTot = tot; bestOps = sol; bestCut = cutj; bestW = w; }
    }
    printf("\n");
    // 主の情報
    printf("  ML:");
    for (int q : G7::mainList[a]) printf(" S%d(p%d %s r%d pos%d vis%d)", q, __builtin_popcountll(supp[q]), prePainted[q] ? "P" : "H", rankOfWin[anchorWin[q]], (int)pre.pos[q], __builtin_popcountll(topMask(pre, q)));
    printf("  painted:");
    for (int i = 0; i < K; i++) { int x = pre.ord[i]; if (!prePainted[x]) continue; u64 tm = topMask(pre, x); printf(" S%d@%d(v%d,b%d,r%d)", x, i, __builtin_popcountll(tm), __builtin_popcountll(tm & (gapDisplay(pre.ord) ^ Tm)), rankOfWin[anchorWin[x]]); }
    printf("\n");
    if (!bestOps.empty()) {
        State t = pre;
        printf("  BEAM cut=%d W=%d:", bestCut, bestW);
        for (size_t i = 0; i < bestOps.size(); i++) {
            auto [k, d] = bestOps[i];
            int w0 = __builtin_popcountll(gapDisplay(t.ord) ^ Tm);
            State t2 = t; vector<pair<int,int>> one = {{k, d}}; gapApply(t2, one);
            int w1 = __builtin_popcountll(gapDisplay(t2.ord) ^ Tm);
            if ((int)i == bestCut) printf(" ||");
            gapPrintMove(t, k, d, prePainted, a, Tm, w0, w1, nullptr);
            t = t2;
        }
        printf("\n");
        t = pre;
        printf("  08:");
        for (size_t i = 0; i < ops.size(); i++) {
            auto [k, d] = ops[i];
            int w0 = __builtin_popcountll(gapDisplay(t.ord) ^ Tm);
            State t2 = t; vector<pair<int,int>> one = {{k, d}}; gapApply(t2, one);
            int w1 = __builtin_popcountll(gapDisplay(t2.ord) ^ Tm);
            gapPrintMove(t, k, d, prePainted, a, Tm, w0, w1, i < BESTTAG.size() ? BESTTAG[i] : "?");
            t = t2;
        }
        printf("\n");
    }
    fflush(stdout);
}

// 06_range_paint: 03_paint_search v3 の方策を「範囲塗りの計画」(solvePlan, AHC_PLAN=1 既定) に置き換えたもの。
//  - Phase A: 主ステンシル M を塗る前に、他のステンシルを「ランク θ の区間の直上」へ差し込む (範囲塗り)。
//    M が後で上に来るので supp(M) の窓は不一致でよい → 駐車窓が M に覆われるステンシルも使え、駐車窓で一致しなくてよい。
//  - 範囲塗りの θ は窓ごとの「入る θ の上限」でバケットに分けて深い側から走査 (区間の DP)。不一致の純単セル窓は
//    正しい色の単セルを差し込み位置の上へ浮かせて守る (−MISW)。正味 = 値 − 露出 − 1 − REM > L2TH を貪欲 (+1 手先読み LA)。
//  - 塗り済みの紙は M に覆われない窓で誤るときだけ外す (LAZY)。外すときは区間へ戻すか範囲塗りの位置へ移す (REPOS)。
//  - 設計の焼きなまし: 8M 反復 (xorshift)、浅い窓 (ランク < 30) の被覆を 1.5 倍に数える (WA)。
//  詳細と結果は notes_06.md。以下は 03 の説明 (MODE=0/1 と旧 MODE=2 方策 solveAnchor は AHC_PLAN=0 で残っている)。
// 03_paint_search: 塗りモデル (多セル紙を一番上へ移して一度に塗る)
// AHC_MODE で方式を切り替える (既定 2)。AHC_LOCAL=1 で tester なしの自己シミュレーション (入力ファイルを stdin)。
//  MODE=0: 単セル 128 枚 + 小ステンシル 64 枚 (サイズ AHC_SZ) + 注文ごとのビームサーチ。
//          → ステンシルは一度使うと埋もれて二度と見えなくなり、32.0 手から改善しない (失敗例として残す)
//  MODE=1: 単セル 128 枚 + 「目標ペアの一致集合」ステンシル 64 枚 + マクロ方策 (外す→露出して塗る→単セル反転)。
//          AHC_D>0 で駐車窓 (深い窓) に置き支持を接頭辞に制限、AHC_HALF=1 で単セルの間に半駐車。24.1 手
//  MODE=2 (既定): アンカー区間方式。窓を深さ順に並べ、各窓の紙 (単セル / その窓に駐車するステンシル) を
//          重ね順の連続区間に置く。目標を 128 ペアに分け、各ペアの一致集合 ∩ {浅い窓} をステンシルにして
//          駐車窓の区間に置く → 駐車窓以外では必ず隠れる。ステンシルが両色をまかなう窓は単セルを省き 192 枚に収める。
//          設計 (ペア・窓順・駐車窓・可変容量) は差分評価の焼きなまし (反復回数固定 AHC_SAIT=4M で決定的)。
//          注文ごとに: 誤り窓を出している塗り済みステンシルを区間へ戻す → 目標のステンシルを駐車窓で露出して一番上へ →
//          (L2) 他のステンシルを「ランク θ 以上の区間の直上」へ差し込み、見える窓が目標と一致するものを第2層として使う →
//          残りの誤り窓をアンカー反転。E=0 は各窓が両色のアンカーを持つことで保証。
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;

static const int N = 64, K = 192;
int P_, R_;
vector<u64> tgt;

static double envd(const char* name, double def) {
    const char* s = getenv(name);
    return s ? atof(s) : def;
}

// ---- 設定 ----
int NS;          // ステンシル枚数
int SSZ;         // ステンシルサイズ
int INIT;        // 0: ステンシルを上, 1: 下, 2: 単セルの間 (W_j の下, B_j の上)
int BEAMW;       // ビーム幅
double LAMBDA;   // ビーム中のペナルティ係数 (ステンシルが最上位の窓数)
double MU;       // 解選択時のペナルティ係数 (見えているステンシル数)
double MUW;      // 解選択時のペナルティ係数 (ステンシルが最上位の窓数)
int SLACK;       // 最短解から何手先まで探すか
int CBLK;        // ブロック窓のコスト
double BETA;     // 設計: 窓使用回数のペナルティ
int LOCAL;
int SINGLE_ALL;  // 単セル候補を全窓で出すか
int MODE;        // 0: ビームサーチ (小ステンシル), 1: マクロ方策 (目標グループの一致集合ステンシル)
int GROUPM;      // MODE=1: 1 枚のステンシルが担当する目標数
int SZMAX;       // MODE=1: ステンシルサイズの上限
double REM;      // MODE=1: 使用判定での「後で外す」コスト
double NETTH;    // MODE=1: 使用判定のしきい値

// ---- 紙 ----
u64 supp[K], colr[K];
bool isS[K];  // 単セルか
int partner_[K];
vector<uint8_t> column_[N];
u64 Z0[N][256], Z1[N][256];

static inline int colorAt(int k, int j) { return (int)((colr[k] >> j) & 1ULL); }

struct State {
    uint8_t ord[K], pos[K];
    uint8_t c0[N], c1[N], c2[N];
    uint8_t cost[N];
    u64 disp;
    int h;
    int pen;  // ステンシルが最上位の窓数
    u64 hash;
};

static inline int costOf(int t, int u, int j, int tj) {
    if (colorAt(t, j) == tj) return 0;
    if (u != 255 && colorAt(u, j) == tj) return 1;
    return CBLK;
}

void calcWindow(State& s, int j, int tj) {
    int b0 = 255, b1 = 255, b2 = 255, p0 = 999, p1 = 999, p2 = 999;
    for (uint8_t x : column_[j]) {
        int p = s.pos[x];
        if (p < p0) { b2 = b1; p2 = p1; b1 = b0; p1 = p0; b0 = x; p0 = p; }
        else if (p < p1) { b2 = b1; p2 = p1; b1 = x; p1 = p; }
        else if (p < p2) { b2 = x; p2 = p; }
    }
    s.c0[j] = b0; s.c1[j] = b1; s.c2[j] = b2;
    int dc = colorAt(b0, j);
    s.disp = (s.disp & ~(1ULL << j)) | ((u64)dc << j);
    s.cost[j] = costOf(b0, b1, j, tj);
}

void fullCalc(State& s, u64 T) {
    s.disp = 0; s.h = 0; s.pen = 0; s.hash = 0;
    for (int j = 0; j < N; j++) {
        calcWindow(s, j, (T >> j) & 1);
        s.h += s.cost[j];
        s.pen += !isS[s.c0[j]];
        s.hash ^= Z0[j][s.c0[j]] ^ Z1[j][s.c1[j]];
    }
}

// k を np2 (親の番号付けで 2倍した位置。x は 2pos[x] < np2 なら上) へ。d を返す
int applyMove(State& s, int k, int np2, u64 T) {
    int d = (np2 + 1) / 2 - (2 * s.pos[k] < np2 ? 1 : 0);
    int pk = s.pos[k];
    if (d > pk) {
        memmove(s.ord + pk, s.ord + pk + 1, d - pk);
    } else if (d < pk) {
        memmove(s.ord + d + 1, s.ord + d, pk - d);
    }
    s.ord[d] = k;
    int lo = min(d, pk), hi = max(d, pk);
    for (int i = lo; i <= hi; i++) s.pos[s.ord[i]] = i;
    u64 m = supp[k];
    while (m) {
        int j = __builtin_ctzll(m); m &= m - 1;
        s.h -= s.cost[j];
        s.pen -= !isS[s.c0[j]];
        s.hash ^= Z0[j][s.c0[j]] ^ Z1[j][s.c1[j]];
        calcWindow(s, j, (T >> j) & 1);
        s.h += s.cost[j];
        s.pen += !isS[s.c0[j]];
        s.hash ^= Z0[j][s.c0[j]] ^ Z1[j][s.c1[j]];
    }
    return d;
}

struct Cand {
    float score;
    int parent;
    uint8_t k;
    int16_t np2;
    int h, pen;
    u64 hash;
};

// 候補評価
static inline void evalMove(const State& s, int k, int np2, u64 T, int& dh, int& dpen, u64& dhash) {
    dh = 0; dpen = 0; dhash = 0;
    u64 m = supp[k];
    while (m) {
        int j = __builtin_ctzll(m); m &= m - 1;
        int a0, a1;
        if (s.c0[j] == k) { a0 = s.c1[j]; a1 = s.c2[j]; }
        else if (s.c1[j] == k) { a0 = s.c0[j]; a1 = s.c2[j]; }
        else { a0 = s.c0[j]; a1 = s.c1[j]; }
        int t, u;
        if (a0 != 255 && 2 * s.pos[a0] < np2) { t = a0; u = (a1 != 255 && 2 * s.pos[a1] < np2) ? a1 : k; }
        else { t = k; u = a0; }
        int tj = (T >> j) & 1;
        dh += costOf(t, u, j, tj) - s.cost[j];
        dpen += (int)!isS[t] - (int)!isS[s.c0[j]];
        dhash ^= Z0[j][s.c0[j]] ^ Z0[j][t] ^ Z1[j][s.c1[j]] ^ Z1[j][u];
    }
}

// 状態 s から生成する候補手 (k, np2) を列挙
void genMoves(const State& s, vector<pair<int, int>>& out) {
    out.clear();
    static bool seen[K];
    static int stamp[2 * K + 2];
    static int stampId = 0;
    memset(seen, 0, sizeof(seen));
    for (int j = 0; j < N; j++) {
        int k = s.c0[j];
        if (seen[k]) continue;
        seen[k] = true;
        if (isS[k]) {
            if (SINGLE_ALL || s.cost[j] > 0 || !isS[s.c1[j]]) {
                out.push_back({k, 2 * s.pos[partner_[k]] + 1});
            }
            continue;
        }
        // ステンシル
        stampId++;
        int pk = s.pos[k];
        u64 m = supp[k];
        while (m) {
            int jj = __builtin_ctzll(m); m &= m - 1;
            if (s.c0[jj] == k) {
                // 下げる: c1, c2 の直下
                int q1 = s.c1[jj], q2 = s.c2[jj];
                if (q1 != 255) { int np = 2 * s.pos[q1] + 1; if (stamp[np] != stampId) { stamp[np] = stampId; out.push_back({k, np}); } }
                if (q2 != 255) { int np = 2 * s.pos[q2] + 1; if (stamp[np] != stampId) { stamp[np] = stampId; out.push_back({k, np}); } }
            } else {
                // 上げる: その窓の最上位の直上
                int t = s.c0[jj];
                int np = 2 * s.pos[t] - 1;
                if (stamp[np + 1] != stampId) { stamp[np + 1] = stampId; out.push_back({k, np}); }
            }
        }
        if (pk != K - 1) {
            int np = 2 * (K - 1) + 1;
            if (stamp[np] != stampId) { stamp[np] = stampId; out.push_back({k, np}); }
        }
    }
}

int visibleStencils(const State& s) {
    static bool seen[K];
    memset(seen, 0, sizeof(seen));
    int c = 0;
    for (int j = 0; j < N; j++) {
        int k = s.c0[j];
        if (!seen[k]) { seen[k] = true; if (!isS[k]) c++; }
    }
    return c;
}

// 貪欲補完 (必ず完成する)
void greedyComplete(State& s, u64 T, vector<pair<int, int>>& ops) {
    while (true) {
        u64 bad = s.disp ^ T;
        if (!bad) break;
        int j = __builtin_ctzll(bad);
        int k = s.c0[j];
        int np2;
        if (isS[k]) np2 = 2 * s.pos[partner_[k]] + 1;
        else np2 = 2 * (K - 1) + 1;
        int d = applyMove(s, k, np2, T);
        ops.push_back({k, d});
    }
}

double finalPen(const State& s) {
    return MU * visibleStencils(s) + MUW * s.pen;
}

mt19937_64 rng(12345);
State cur;

// 統計
long long statStencilMoves = 0, statFallback = 0, statSearchOps = 0;
long long statVisSum = 0, statPenSum = 0, statMaxOps = 0;

vector<pair<int, int>> solve(u64 T, int W) {
    // ビームサーチ
    vector<State> beam(1, cur), nbeam;
    beam[0].h = 0;
    fullCalc(beam[0], T);
    struct Rec { int parent; uint8_t k; int16_t np2; int d; };
    vector<vector<Rec>> hist;
    vector<pair<int, int>> moves;
    vector<Cand> cands;
    double bestVal = 1e18;
    int bestLevel = -1, bestIdx = -1;
    State bestState;
    if (beam[0].h == 0) {
        bestVal = finalPen(beam[0]);
        bestLevel = 0; bestIdx = 0; bestState = beam[0];
    }
    const int MAXD = 120;
    unordered_set<u64> used;
    for (int level = 1; level <= MAXD; level++) {
        if (bestLevel >= 0 && level > bestLevel + SLACK) break;
        cands.clear();
        for (int bi = 0; bi < (int)beam.size(); bi++) {
            const State& s = beam[bi];
            genMoves(s, moves);
            for (auto [k, np2] : moves) {
                int dh, dp; u64 dhs;
                evalMove(s, k, np2, T, dh, dp, dhs);
                Cand c;
                c.h = s.h + dh;
                c.pen = s.pen + dp;
                c.score = (float)(c.h + LAMBDA * c.pen + (rng() & 1023) * 1e-5);
                c.parent = bi; c.k = k; c.np2 = np2; c.hash = s.hash ^ dhs;
                cands.push_back(c);
            }
        }
        if (cands.empty()) break;
        int keep = min((int)cands.size(), W * 4);
        nth_element(cands.begin(), cands.begin() + keep - 1, cands.end(), [](const Cand& a, const Cand& b) { return a.score < b.score; });
        sort(cands.begin(), cands.begin() + keep, [](const Cand& a, const Cand& b) { return a.score < b.score; });
        used.clear();
        nbeam.clear();
        vector<Rec> rec;
        for (int i = 0; i < keep && (int)nbeam.size() < W; i++) {
            if (!used.insert(cands[i].hash).second) continue;
            State ns = beam[cands[i].parent];
            int d = applyMove(ns, cands[i].k, cands[i].np2, T);
            rec.push_back({cands[i].parent, cands[i].k, cands[i].np2, d});
            nbeam.push_back(ns);
            if (ns.h == 0) {
                double v = level + finalPen(ns);
                if (v < bestVal) { bestVal = v; bestLevel = level; bestIdx = (int)nbeam.size() - 1; bestState = ns; }
            }
        }
        hist.push_back(rec);
        swap(beam, nbeam);
        if (bestLevel == level) {
            // 記録した解の状態を保持しておく
        }
    }
    vector<pair<int, int>> ops;
    if (bestLevel < 0) {
        // 失敗: 最良状態から貪欲補完
        statFallback++;
        // beam[0] は最終レベルの最良
        int idx = 0;
        int L = (int)hist.size();
        vector<pair<int, int>> path;
        for (int lv = L - 1; lv >= 0; lv--) {
            path.push_back({hist[lv][idx].k, hist[lv][idx].d});
            idx = hist[lv][idx].parent;
        }
        reverse(path.begin(), path.end());
        State s = beam[0];
        ops = path;
        greedyComplete(s, T, ops);
        cur = s;
        return ops;
    }
    if (bestLevel == 0) { cur = bestState; return ops; }
    // 経路復元: bestLevel のレベルの bestIdx から
    int idx = bestIdx;
    vector<pair<int, int>> path;
    for (int lv = bestLevel - 1; lv >= 0; lv--) {
        path.push_back({hist[lv][idx].k, hist[lv][idx].d});
        idx = hist[lv][idx].parent;
    }
    reverse(path.begin(), path.end());
    ops = path;
    cur = bestState;
    return ops;
}


// ---- MODE=1: マクロ方策 ----
vector<vector<int>> matchList;  // 目標ごとに完全一致するステンシル (物理番号)
long long statUses = 0, statExpose = 0, statRemove = 0, statGain = 0;
int PARK;  // MODE=1: 外すとき 0=一番下 / 1=支持窓のうち最も深い単セルの直下 (駐車)
int singleOf[N][2];
const int BOTTOM2 = 2 * (K - 1) + 1;

int BPARK;  // MODE=1: 露出時の邪魔なステンシルも駐車するか
static inline int parkNp2(const State& s, int k) {
    int dp = -1;
    u64 m = supp[k];
    while (m) {
        int j = __builtin_ctzll(m); m &= m - 1;
        dp = max(dp, max((int)s.pos[singleOf[j][0]], (int)s.pos[singleOf[j][1]]));
    }
    return dp > s.pos[k] ? 2 * dp + 1 : BOTTOM2;
}

vector<pair<int, int>> solveMacro(u64 T, int b) {
    State s = cur;
    fullCalc(s, T);
    vector<pair<int, int>> ops;
    auto mv = [&](int k, int np2) { int d = applyMove(s, k, np2, T); ops.push_back({k, d}); };
    // 1. 見えているステンシルのうち誤り窓で最上位のものを一番下へ
    while (true) {
        u64 bad = s.disp ^ T;
        int found = -1;
        while (bad) {
            int j = __builtin_ctzll(bad); bad &= bad - 1;
            if (!isS[s.c0[j]]) { found = s.c0[j]; break; }
        }
        if (found < 0) break;
        mv(found, PARK ? parkNp2(s, found) : BOTTOM2);
        statRemove++;
    }
    // 2. 一致ステンシルを露出して一番上へ
    const vector<int>& cand = matchList[b];
    while (true) {
        double bestNet = NETTH;
        int bk = -1, bj = -1;
        for (int k : cand) {
            u64 Tk = 0;
            u64 m = supp[k];
            while (m) { int j = __builtin_ctzll(m); m &= m - 1; if (s.c0[j] == k) Tk |= 1ULL << j; }
            if (Tk == supp[k]) continue;
            int gain = __builtin_popcountll((s.disp ^ T) & supp[k]);
            int e = 1000, ej = -1;
            if (Tk) e = 0;
            else {
                m = supp[k];
                int pk = s.pos[k];
                while (m) {
                    int j = __builtin_ctzll(m); m &= m - 1;
                    if (!isS[s.c0[j]]) continue;  // 最上位が他のステンシルの窓は使わない
                    int c = 0;
                    for (uint8_t x : column_[j]) c += s.pos[x] < pk;
                    if (c < e || (c == e && ((s.disp ^ T) >> j & 1))) { e = c; ej = j; }
                }
            }
            double net = gain - e - 1 - REM;
            if (net > bestNet) { bestNet = net; bk = k; bj = ej; }
        }
        if (bk < 0) break;
        if (bj >= 0) {
            while (s.c0[bj] != bk) {
                int t = s.c0[bj];
                if (isS[t]) mv(t, 2 * s.pos[bk] + 1);
                else {
                    int np2 = BPARK ? parkNp2(s, t) : BOTTOM2;
                    if (np2 < 2 * s.pos[bk]) np2 = BOTTOM2;  // k より下へ行かないなら一番下
                    mv(t, np2);
                }
                statExpose++;
            }
        }
        statGain += (long long)__builtin_popcountll((s.disp ^ T) & supp[bk]);
        mv(bk, -1);
        statUses++;
    }
    // 3. 残りを単セルで (誤ったステンシルが出たら一番下へ)
    greedyComplete(s, T, ops);
    cur = s;
    return ops;
}


// ---- MODE=1 / HALF=1: 半駐車つきマクロ方策 ----
// painted[k]: 一番上へ塗ったステンシル (次に外すまで)。駐車中のステンシルは高々その駐車窓でだけ見える
bool painted[K];
int HALF;
long long statFlipExtra = 0;

static inline u64 topMask(const State& s, int k) {
    u64 Tk = 0, m = supp[k];
    while (m) { int j = __builtin_ctzll(m); m &= m - 1; if (s.c0[j] == k) Tk |= 1ULL << j; }
    return Tk;
}

// 窓 j で k を np2 へ動かした後の (top, sec)
static inline void afterMoveAt(const State& s, int k, int np2, int j, int& t, int& u) {
    int a0, a1;
    if (s.c0[j] == k) { a0 = s.c1[j]; a1 = s.c2[j]; }
    else if (s.c1[j] == k) { a0 = s.c0[j]; a1 = s.c2[j]; }
    else { a0 = s.c0[j]; a1 = s.c1[j]; }
    if (a0 != 255 && 2 * s.pos[a0] < np2) { t = a0; u = (a1 != 255 && 2 * s.pos[a1] < np2) ? a1 : k; }
    else { t = k; u = a0; }
}

// 塗ったステンシル k を外す位置: 支持窓のうち単セルが最も深い窓 p で、p の単セルの上/間/下のうち良いもの
int removeNp2(const State& s, int k, u64 T) {
    int p = -1, lop = -1, L2 = -1;
    u64 m = supp[k];
    while (m) {
        int j = __builtin_ctzll(m); m &= m - 1;
        int lo = max((int)s.pos[singleOf[j][0]], (int)s.pos[singleOf[j][1]]);
        if (lo > lop) { L2 = lop; lop = lo; p = j; }
        else if (lo > L2) L2 = lo;
    }
    int hi = min((int)s.pos[singleOf[p][0]], (int)s.pos[singleOf[p][1]]);
    int cands[3] = {2 * hi - 1, 2 * hi + 1, 2 * lop + 1};
    int best = 2 * lop + 1;
    double bs = 1e9;
    int tp = (T >> p) & 1;
    for (int i = (HALF ? 0 : 2); i < 3; i++) {
        int np2 = cands[i];
        if (np2 <= 2 * L2 + 1) continue;      // 他の支持窓の単セルより下でなければならない
        if (np2 <= 2 * s.pos[k]) continue;    // 下げる方向のみ
        int t, u;
        afterMoveAt(s, k, np2, p, t, u);
        double sc = (colorAt(t, p) != tp ? 1.0 : 0.0) + (u != 255 && colorAt(u, p) == colorAt(t, p) ? 0.6 : 0.0) + i * 0.01;
        if (sc < bs) { bs = sc; best = np2; }
    }
    return best;
}

vector<pair<int, int>> solveMacro2(u64 T, int b) {
    State s = cur;
    fullCalc(s, T);
    vector<pair<int, int>> ops;
    auto mv = [&](int k, int np2) { int d = applyMove(s, k, np2, T); ops.push_back({k, d}); };
    auto removeK = [&](int k) { mv(k, removeNp2(s, k, T)); painted[k] = false; statRemove++; };
    // 1. 塗ったステンシルで誤り窓があるものを外す
    while (true) {
        int found = -1;
        u64 bad = s.disp ^ T;
        while (bad) {
            int j = __builtin_ctzll(bad); bad &= bad - 1;
            if (painted[s.c0[j]]) { found = s.c0[j]; break; }
        }
        if (found < 0) break;
        removeK(found);
    }
    // 2. 一致ステンシルを露出して一番上へ
    const vector<int>& cand = matchList[b];
    while (true) {
        double bestNet = NETTH;
        int bk = -1, bj = -1;
        u64 badNow = s.disp ^ T;
        for (int k : cand) {
            if (painted[k]) continue;
            u64 Tk = topMask(s, k);
            int gain = __builtin_popcountll(badNow & supp[k]);
            int e = 1000, ej = -1;
            if (Tk) { e = 0; ej = -1; }
            else {
                u64 m = supp[k];
                int pk = s.pos[k];
                while (m) {
                    int j = __builtin_ctzll(m); m &= m - 1;
                    if (painted[s.c0[j]]) continue;
                    int c = 0;
                    for (uint8_t x : column_[j]) c += s.pos[x] < pk;
                    // 誤り窓なら最初の1手は必要な反転を兼ねる
                    int ce = c - (int)((badNow >> j) & 1);
                    if (ce < e) { e = ce; ej = j; }
                }
            }
            double net = gain - e - 1 - REM;
            if (net > bestNet) { bestNet = net; bk = k; bj = ej; }
        }
        if (bk < 0) break;
        if (bj >= 0) {
            // 邪魔な紙を上から順に、相対順を保って k の直下へ
            int last = bk;
            while (s.c0[bj] != bk) {
                int t = s.c0[bj];
                mv(t, 2 * s.pos[last] + 1);
                last = t;
                statExpose++;
            }
        }
        statGain += (long long)__builtin_popcountll((s.disp ^ T) & supp[bk]);
        mv(bk, -1);
        painted[bk] = true;
        statUses++;
    }
    // 3. 反転: 誤り窓の最上位を、正しい色の最初の紙の直下へ (c1 が正しければ c1 の直下)
    int guard = 0;
    while (guard++ < 300) {
        u64 bad = s.disp ^ T;
        if (!bad) break;
        int j = __builtin_ctzll(bad);
        int t = s.c0[j];
        if (painted[t]) { removeK(t); continue; }
        int tj = (T >> j) & 1;
        // 列 j で t より下の、正しい色の最初の紙
        int q = -1, pq = 1000;
        for (uint8_t x : column_[j]) {
            int px = s.pos[x];
            if (px > s.pos[t] && px < pq && colorAt(x, j) == tj) { pq = px; q = x; }
        }
        if (q < 0) break;  // 起きないはず
        if (q != s.c1[j]) statFlipExtra++;
        mv(t, 2 * pq + 1);
    }
    if (s.disp != T) {
        // 保険
        for (int k = 0; k < K; k++) painted[k] = false;
        greedyComplete(s, T, ops);
    }
    cur = s;
    return ops;
}


// ---- MODE=2: アンカー方策 ----
// 窓を深さ順 (rank) に並べ、各窓の「アンカー」(その窓に属する紙: 単セル / その窓に駐車するステンシル) を
// 重ね順の連続区間に置く。ステンシル k は深い窓 p_k に駐車し、支持は A_k ∩ {rank ≤ rank(p_k)}。
// → k は p_k 以外の支持窓では必ず (浅い窓の区間に) 隠れる。深い窓はステンシルだけで両色をまかない単セルを省く。
int anchorWin[K];
int rankOfWin[N];
long long statReinsert = 0;
long long statL2 = 0, statL2Gain = 0, statL2Exp = 0;
double REINS;      // 戻す位置の好み (+: 区間の上, -: 下)
int PREM; double PREMTH; long long statPrem = 0;
int L2;            // 第2層 (目標のステンシルの下に、他のステンシルを部分的に差し込む)
double L2TH;       // 第2層の採用しきい値

struct PaperDef { u64 supp, colr; bool single; int win; };

vector<PaperDef> designAnchor(int D, int NP, double saTime, double t0sec) {
    // 1. ペア (一致集合が大きい順に貪欲)
    vector<tuple<int, int, int>> pr;
    for (int a = 0; a < P_; a++)
        for (int b = a + 1; b < P_; b++) pr.push_back({64 - __builtin_popcountll(tgt[a] ^ tgt[b]), a, b});
    sort(pr.rbegin(), pr.rend());
    vector<bool> used(P_, false);
    vector<u64> A, C;
    vector<int> PA, PB;
    for (auto [ag, a, b] : pr) {
        if ((int)A.size() >= NP) break;
        if (used[a] || used[b]) continue;
        used[a] = used[b] = true;
        u64 S = ~(tgt[a] ^ tgt[b]);
        A.push_back(S); C.push_back(tgt[a] & S);
        PA.push_back(a); PB.push_back(b);
    }
    NP = (int)A.size();
    // 2. 窓の並び win[r] と ステンシル→深いスロット r_k (64-D..63)
    vector<int> win(N);
    iota(win.begin(), win.end(), 0);
    // 焼きなまし用の高速な乱数 (xorshift64)。AHC_SARNG=0 で mt19937
    struct XRng {
        u64 x; bool mt; mt19937 m;
        explicit XRng(unsigned sd, bool useMt) : x(0x9E3779B97F4A7C15ULL ^ ((u64)sd * 0xBF58476D1CE4E5B9ULL)), mt(useMt), m(sd) {}
        typedef unsigned result_type;
        static constexpr unsigned min() { return 0; }
        static constexpr unsigned max() { return 0xffffffffu; }
        unsigned operator()() {
            if (mt) return m();
            x ^= x << 13; x ^= x >> 7; x ^= x << 17;
            return (unsigned)(x >> 32);
        }
    };
    XRng rg((unsigned)envd("AHC_SASEED", 2024), envd("AHC_SARNG", 1) == 0);
    int base = N - D;
    int cap = (NP + D - 1) / D;
    vector<int> slot(NP, -1);
    vector<int> cnt(N, 0);
    // 貪欲: 深いスロットから
    {
        vector<bool> asg(NP, false);
        for (int r = N - 1; r >= base; r--) {
            int p = win[r];
            u64 pre = 0;
            for (int q = 0; q <= r; q++) pre |= 1ULL << win[q];
            vector<pair<int, int>> cs;
            for (int k = 0; k < NP; k++) if (!asg[k] && (A[k] >> p & 1)) cs.push_back({-__builtin_popcountll(A[k] & pre), k});
            sort(cs.begin(), cs.end());
            for (int i = 0; i < (int)cs.size() && cnt[r] < cap; i++) { asg[cs[i].second] = true; slot[cs[i].second] = r; cnt[r]++; }
        }
        for (int k = 0; k < NP; k++) if (!asg[k]) {
            // 空きのあるスロットへ (制約違反は SA で直す)
            for (int r = N - 1; r >= base; r--) if (cnt[r] < cap) { slot[k] = r; cnt[r]++; asg[k] = true; break; }
        }
    }
    // 評価: 目的 = Σ|S_k| - κ Σ_r c_r(c_r-1) (露出コスト) - 違反ペナルティ
    double KAPPA = envd("AHC_KAPPA", 1.0);
    int LOCSW = (int)envd("AHC_LOCSW", 15);  // 窓入れ替えのうち近傍入れ替えの割合 (/16)
    int SAMODE = (int)envd("AHC_SAMODE", 2);  // 0: 旧 (固定容量), 1: 可変容量 + ペア組み替え, 2: 1 の差分評価版
    auto evalAll = [&](const vector<int>& w, const vector<int>& sl) {
        u64 pre[N];
        u64 m = 0;
        for (int r = 0; r < N; r++) { m |= 1ULL << w[r]; pre[r] = m; }
        double v = 0;
        int viol = 0;
        int has[N][2], cntR[N];
        memset(has, 0, sizeof(has));
        memset(cntR, 0, sizeof(cntR));
        for (int k = 0; k < NP; k++) {
            int r = sl[k], p = w[r];
            if (!(A[k] >> p & 1)) { viol++; continue; }
            v += __builtin_popcountll(A[k] & pre[r]);
            has[r][(C[k] >> p) & 1] = 1;
            cntR[r]++;
        }
        if (SAMODE == 0) {
            for (int r = base; r < N; r++) if (!(has[r][0] && has[r][1])) viol++;
        } else {
            int papers = NP;
            for (int r = 0; r < N; r++) {
                papers += (!has[r][0]) + (!has[r][1]);
                v -= KAPPA * cntR[r] * (cntR[r] - 1);
            }
            if (papers > K) viol += papers - K;
        }
        return v - 1000.0 * viol;
    };
    double curv = evalAll(win, slot);
    double bestv = curv;
    vector<int> bw = win, bs = slot;
    vector<int> bPA = PA, bPB = PB;
    auto tstart = chrono::steady_clock::now();
    long long it = 0;
    double T0 = envd("AHC_T0", 1.0), T1 = envd("AHC_T1", 0.05);
    double temp = T0;
    auto setPair = [&](int k, int a, int b2) { PA[k] = a; PB[k] = b2; A[k] = ~(tgt[a] ^ tgt[b2]); C[k] = tgt[a] & A[k]; };
    // 反復回数固定で決定的に (AHC_SAIT)。saTime は暴走防止の安全弁 (通常は届かない)
    long long SAIT = (long long)envd("AHC_SAIT", 8000000);
    if (SAMODE == 2) {
        // 差分評価版 (SAMODE=1 と同じ目的関数)
        u64 pre[N];
        auto rebuildPre = [&](int lo, int hi) {
            u64 m = lo > 0 ? pre[lo - 1] : 0;
            for (int r = lo; r <= hi; r++) { m |= 1ULL << win[r]; pre[r] = m; }
        };
        rebuildPre(0, N - 1);
        vector<vector<int>> mem(N);
        for (int k = 0; k < NP; k++) mem[slot[k]].push_back(k);
        int cnt[N], hc[N][2];
        memset(cnt, 0, sizeof(cnt)); memset(hc, 0, sizeof(hc));
        long long sumF = 0; double pen = 0; int missing = 2 * N, vio = 0;
        // 浅い窓の重み (06): ランク < WR0 の窓を 1+WA 倍に数える
        double WA = envd("AHC_WA", 0.5); int WR0 = (int)envd("AHC_WR0", 30);
        double sumW = 0;
        auto contrib = [&](int k, int sg) {
            int r = slot[k], p = win[r];
            if (A[k] >> p & 1) {
                sumF += sg * __builtin_popcountll(A[k] & pre[r]);
                if (WA != 0) sumW += sg * WA * __builtin_popcountll(A[k] & pre[min(r, WR0 - 1)]);
                int c = (C[k] >> p) & 1;
                int b0 = (hc[r][c] == 0);
                hc[r][c] += sg;
                missing += (hc[r][c] == 0) - b0;
                pen -= KAPPA * cnt[r] * (cnt[r] - 1);
                cnt[r] += sg;
                pen += KAPPA * cnt[r] * (cnt[r] - 1);
            } else vio += sg;
        };
        for (int k = 0; k < NP; k++) contrib(k, +1);
        auto objv = [&]() { return (double)sumF + sumW - pen - 1000.0 * (vio + max(0, NP + missing - K)); };
        curv = objv();
        bestv = curv;
        auto replaceIn = [&](vector<int>& v, int from, int to) { for (auto& x : v) if (x == from) { x = to; return; } };
        auto eraseIn = [&](vector<int>& v, int x) { for (size_t i = 0; i < v.size(); i++) if (v[i] == x) { v[i] = v.back(); v.pop_back(); return; } };
        vector<int> aff;
        static float logT[65536];
        for (int i = 0; i < 65536; i++) logT[i] = (float)log((i + 0.5) / 65536.0);
        while (it < SAIT) {
            if ((it & 1023) == 0) {
                double el = chrono::duration<double>(chrono::steady_clock::now() - tstart).count();
                if (el > saTime) break;
                temp = T0 * pow(T1 / T0, (double)it / SAIT);
            }
            it++;
            unsigned rr = rg();
            int typ = rr & 3;
            auto accept = [&](double nv) { return nv >= curv || nv - curv > temp * logT[rg() & 65535]; };
            if (typ == 0) {
                int a = rg() % NP, b2 = rg() % NP;
                if (slot[a] == slot[b2]) continue;
                auto doit = [&]() {
                    contrib(a, -1); contrib(b2, -1);
                    replaceIn(mem[slot[a]], a, b2); replaceIn(mem[slot[b2]], b2, a);
                    swap(slot[a], slot[b2]);
                    contrib(a, +1); contrib(b2, +1);
                };
                doit();
                double nv = objv();
                if (accept(nv)) curv = nv; else doit();
            } else if (typ == 1) {
                int a = rg() % N, b2;
                if ((int)(rg() % 16) < LOCSW) { b2 = a + 1 + rg() % 6; if (b2 >= N) continue; }
                else { b2 = rg() % N; if (b2 == a) continue; }
                int lo = min(a, b2), hi = max(a, b2);
                // 端のスロット (lo, hi) のステンシルだけ contrib で入れ替え、間のスロットは
                // 接頭辞から x=win[lo] が抜けて y=win[hi] が入るだけなので差分 [y∈A]−[x∈A] で足す
                aff.clear();
                for (int k : mem[lo]) aff.push_back(k);
                for (int k : mem[hi]) aff.push_back(k);
                int x = win[lo], y = win[hi];
                long long midF = 0; double extraW = 0;
                bool crossW = (WA != 0 && lo <= WR0 - 1 && WR0 - 1 < hi);
                for (int r = lo + 1; r < hi; r++) {
                    int pr = win[r];
                    for (int k : mem[r]) if (A[k] >> pr & 1) {
                        int dd = (int)((A[k] >> y) & 1) - (int)((A[k] >> x) & 1);
                        midF += dd;
                        if (WA != 0 && (r <= WR0 - 1 || crossW)) extraW += WA * dd;
                    }
                }
                if (crossW) {
                    int ex = 0;
                    for (int r = hi + 1; r < N; r++) for (int k : mem[r]) if (A[k] >> win[r] & 1) ex += (int)((A[k] >> y) & 1) - (int)((A[k] >> x) & 1);
                    extraW += WA * ex;
                }
                int dirW = 1;
                auto doit = [&]() {
                    for (int k : aff) contrib(k, -1);
                    swap(win[lo], win[hi]);
                    rebuildPre(lo, hi);
                    for (int k : aff) contrib(k, +1);
                    sumF += dirW * midF;
                    sumW += dirW * extraW; dirW = -dirW;
                };
                doit();
                double nv = objv();
                if (accept(nv)) curv = nv; else doit();
            } else if (typ == 2) {
                int k = rg() % NP;
                int r = rg() % N;
                if (r == slot[k] || !(A[k] >> win[r] & 1)) continue;
                int old = slot[k];
                auto mvk = [&](int to) {
                    contrib(k, -1);
                    eraseIn(mem[slot[k]], k); mem[to].push_back(k);
                    slot[k] = to;
                    contrib(k, +1);
                };
                mvk(r);
                double nv = objv();
                if (accept(nv)) curv = nv; else mvk(old);
            } else {
                int k1 = rg() % NP, k2 = rg() % NP;
                if (k1 == k2) continue;
                int a1 = PA[k1], b1 = PB[k1], a2 = PA[k2], b2 = PB[k2];
                contrib(k1, -1); contrib(k2, -1);
                if (rg() & 1) { setPair(k1, a1, a2); setPair(k2, b1, b2); }
                else { setPair(k1, a1, b2); setPair(k2, b1, a2); }
                contrib(k1, +1); contrib(k2, +1);
                double nv = objv();
                if (accept(nv)) curv = nv;
                else {
                    contrib(k1, -1); contrib(k2, -1);
                    setPair(k1, a1, b1); setPair(k2, a2, b2);
                    contrib(k1, +1); contrib(k2, +1);
                }
            }
            if (curv > bestv) { bestv = curv; bw = win; bs = slot; bPA = PA; bPB = PB; }
        }
        // 検算
        if (getenv("AHC_DBG")) {
            double fw = 0; long long ff = 0;
            for (int k = 0; k < NP; k++) {
                int r = slot[k], p = win[r];
                if (!(A[k] >> p & 1)) continue;
                ff += __builtin_popcountll(A[k] & pre[r]);
                fw += WA * __builtin_popcountll(A[k] & pre[min(r, WR0 - 1)]);
            }
            cerr << "SA incr sumF=" << sumF << " full=" << ff << " sumW=" << sumW << " full=" << fw << endl;
            vector<int> tPA = PA, tPB = PB;
            for (int k = 0; k < NP; k++) setPair(k, bPA[k], bPB[k]);
            cerr << "SA best=" << bestv << " recheck=" << evalAll(bw, bs) << endl;
            for (int k = 0; k < NP; k++) setPair(k, tPA[k], tPB[k]);
        }
    } else {
    // 反復回数固定で決定的に (AHC_SAIT)。saTime は暴走防止の安全弁 (通常は届かない)
    long long SAIT = (long long)envd("AHC_SAIT", 4000000);
    while (it < SAIT) {
        if ((it & 255) == 0) {
            double el = chrono::duration<double>(chrono::steady_clock::now() - tstart).count();
            if (el > saTime) break;
            temp = T0 * pow(T1 / T0, (double)it / SAIT);
        }
        it++;
        int typ = rg() % (SAMODE == 0 ? 3 : 4);
        auto accept = [&](double nv) { return nv >= curv || exp((nv - curv) / temp) > (rg() % 100000) / 100000.0; };
        if (typ == 0) {
            int a = rg() % NP, b2 = rg() % NP;
            if (slot[a] == slot[b2]) continue;
            swap(slot[a], slot[b2]);
            double nv = evalAll(win, slot);
            if (accept(nv)) curv = nv; else swap(slot[a], slot[b2]);
        } else if (typ == 1 || (SAMODE == 0 && typ == 2)) {
            int a = rg() % N, b2 = (SAMODE == 0 && typ == 1) ? base + rg() % D : rg() % N;
            if (a == b2) continue;
            swap(win[a], win[b2]);
            double nv = evalAll(win, slot);
            if (accept(nv)) curv = nv; else swap(win[a], win[b2]);
        } else if (typ == 2) {
            // 可変容量: ステンシルを別のスロットへ (その窓を覆うものに限る)
            int k = rg() % NP;
            int r = rg() % N;
            if (r == slot[k] || !(A[k] >> win[r] & 1)) continue;
            int old = slot[k];
            slot[k] = r;
            double nv = evalAll(win, slot);
            if (accept(nv)) curv = nv; else slot[k] = old;
        } else {
            // ペア組み替え
            int k1 = rg() % NP, k2 = rg() % NP;
            if (k1 == k2) continue;
            int a1 = PA[k1], b1 = PB[k1], a2 = PA[k2], b2 = PB[k2];
            if (rg() & 1) { setPair(k1, a1, a2); setPair(k2, b1, b2); }
            else { setPair(k1, a1, b2); setPair(k2, b1, a2); }
            double nv = evalAll(win, slot);
            if (accept(nv)) curv = nv; else { setPair(k1, a1, b1); setPair(k2, a2, b2); }
        }
        if (curv > bestv) { bestv = curv; bw = win; bs = slot; bPA = PA; bPB = PB; }
    }
    }
    for (int k = 0; k < NP; k++) setPair(k, bPA[k], bPB[k]);
    win = bw; slot = bs;
    // 3. 実行可能化: 駐車窓を覆わないステンシルは捨てる → 紙が K 枚を超えるなら冗長なステンシルを捨てる
    vector<bool> keep(NP, true);
    for (int k = 0; k < NP; k++) if (!(A[k] >> win[slot[k]] & 1)) keep[k] = false;
    auto prefOf = [&](int r) { u64 m = 0; for (int q = 0; q <= r; q++) m |= 1ULL << win[q]; return m; };
    auto countPapers = [&]() {
        int c = 0;
        for (int r = 0; r < N; r++) {
            int has[2] = {0, 0};
            for (int k = 0; k < NP; k++) if (keep[k] && slot[k] == r) { c++; has[(C[k] >> win[r]) & 1]++; }
            c += (!has[0]) + (!has[1]);
        }
        return c;
    };
    for (int guard = 0; guard < 300 && countPapers() > K; guard++) {
        int bk = -1, bsz = 1000;
        for (int k = 0; k < NP; k++) {
            if (!keep[k]) continue;
            int r = slot[k], j = win[r], c = (C[k] >> j) & 1;
            int same = 0, tot = 0;
            for (int q = 0; q < NP; q++) if (keep[q] && slot[q] == r) { tot++; if ((int)((C[q] >> j) & 1) == c) same++; }
            int sz = __builtin_popcountll(A[k] & prefOf(r)) + (same < 2 ? 100 : 0);  // その色の唯一の提供者は後回し
            if (sz < bsz) { bsz = sz; bk = k; }
        }
        if (bk < 0) break;
        keep[bk] = false;  // 枚数は単調非増加。全部捨てれば単セル 128 枚になるので必ず K 以下に収まる
    }
    for (int r = 0; r < N; r++) rankOfWin[win[r]] = r;
    // 4. 紙の生成 (初期の重ね順)
    vector<PaperDef> papers;
    u64 pre = 0;
    double sumS = 0, sumA = 0; int nk = 0;
    for (int r = 0; r < N; r++) {
        int j = win[r];
        pre |= 1ULL << j;
        vector<PaperDef> col[2];
        for (int k = 0; k < NP; k++) {
            if (!keep[k] || slot[k] != r) continue;
            u64 S = A[k] & pre;
            sumS += __builtin_popcountll(S); sumA += __builtin_popcountll(A[k]); nk++;
            col[(C[k] >> j) & 1].push_back(PaperDef{S, C[k] & S, false, j});
        }
        for (int c = 0; c < 2; c++) if (col[c].empty()) col[c].push_back(PaperDef{1ULL << j, c ? (1ULL << j) : 0ULL, true, j});
        // 区間内の並び: 色を交互に (上 2 枚が異色になるように)
        size_t i0 = 0, i1 = 0;
        int turn = (col[0].size() >= col[1].size()) ? 0 : 1;
        while (i0 < col[0].size() || i1 < col[1].size()) {
            if (turn == 0 && i0 < col[0].size()) papers.push_back(col[0][i0++]);
            else if (turn == 1 && i1 < col[1].size()) papers.push_back(col[1][i1++]);
            else if (i0 < col[0].size()) papers.push_back(col[0][i0++]);
            else papers.push_back(col[1][i1++]);
            turn ^= 1;
        }
    }
    {
        int hist[20] = {0};
        string rk;
        for (int r = 0; r < N; r++) { int c = 0; for (int k = 0; k < NP; k++) if (keep[k] && slot[k] == r) c++; hist[min(c, 19)]++; rk += to_string(c) + (r % 8 == 7 ? "|" : ""); }
        cerr << "design: stencils=" << nk << " avgS=" << sumS / max(1, nk) << " avgA=" << sumA / max(1, nk) << " SAit=" << it << " capByRank=" << rk << endl;
    }
    return papers;
}

vector<pair<int, int>> solveAnchor(u64 T, int b) {
    State s = cur;
    fullCalc(s, T);
    vector<pair<int, int>> ops;
    auto mv = [&](int k, int np2) { int d = applyMove(s, k, np2, T); ops.push_back({k, d}); };
    // p の (塗られていない) アンカーを上から
    auto anchorsAt = [&](int p, vector<int>& out) {
        out.clear();
        for (uint8_t x : column_[p]) if (anchorWin[x] == p && !painted[x]) out.push_back(x);
        sort(out.begin(), out.end(), [&](int a, int c) { return s.pos[a] < s.pos[c]; });
    };
    vector<int> anc;
    auto reinsert = [&](int k) {
        int p = anchorWin[k];
        anchorsAt(p, anc);
        if (anc.empty()) { mv(k, BOTTOM2); painted[k] = false; return; }  // 起きないはず
        int tp = (T >> p) & 1;
        int best = -1; double bsc = 1e9;
        int L = (int)anc.size();
        for (int i = 0; i <= L; i++) {
            int np2 = (i == 0) ? 2 * s.pos[anc[0]] - 1 : 2 * s.pos[anc[i - 1]] + 1;
            if (np2 <= 2 * s.pos[k]) continue;
            int t, u;
            afterMoveAt(s, k, np2, p, t, u);
            double sc = (colorAt(t, p) != tp ? 1.0 : 0.0) + (u != 255 && colorAt(u, p) == colorAt(t, p) ? 0.6 : 0.0) + i * REINS;
            if (sc < bsc) { bsc = sc; best = np2; }
        }
        if (best < 0) best = 2 * s.pos[anc.back()] + 1;
        mv(k, best);
        painted[k] = false;
        statRemove++;
    };
    // 1. 誤り窓で最上位の塗ったステンシルを戻す
    //    PREM=1: 区間へ戻す代わりに「ランク θ 以上の区間の直上」へ下げ、深い側の見えている窓 (今回の目標と一致) を残す
    u64 newMain = 0; int newP = -1;
    for (int k : matchList[b]) if (!painted[k]) { newMain |= supp[k]; newP = anchorWin[k]; }
    for (int guard = 0; guard < 200; guard++) {
        int found = -1;
        u64 bad = s.disp ^ T;
        while (bad) {
            int j = __builtin_ctzll(bad); bad &= bad - 1;
            if (painted[s.c0[j]]) { found = s.c0[j]; break; }
        }
        if (found < 0) break;
        bool done = false;
        if (PREM && anchorWin[found] >= 0) {
            int k = found;
            int regTop[N + 1];
            for (int r = 0; r <= N; r++) regTop[r] = 1000;
            for (int x = 0; x < K; x++) {
                if (anchorWin[x] < 0 || painted[x] || !supp[x]) continue;
                int r = rankOfWin[anchorWin[x]];
                regTop[r] = min(regTop[r], (int)s.pos[x]);
            }
            for (int r = N - 1; r >= 0; r--) regTop[r] = min(regTop[r], regTop[r + 1]);
            int rp = rankOfWin[anchorWin[k]];
            int th = 1, ip = -1;
            u64 V = 0;
            bool ok = false;
            for (int it2 = 0; it2 < 10 && th <= rp; it2++) {
                ip = regTop[th];
                if (ip >= 1000 || ip <= s.pos[k]) break;
                V = 0;
                int mb = -1;
                u64 m = supp[k];
                while (m) {
                    int j = __builtin_ctzll(m); m &= m - 1;
                    if (rankOfWin[j] < th) continue;
                    int t0 = s.c0[j];
                    if (t0 == k || s.pos[t0] >= ip) {
                        V |= 1ULL << j;
                        bool need = !(newMain >> j & 1) || j == newP;
                        if (need && (colorAt(k, j) != (int)((T >> j) & 1) || j == newP)) mb = max(mb, rankOfWin[j]);
                    }
                }
                if (mb < 0) { ok = true; break; }
                th = mb + 1;
            }
            if (ok && V) {
                // 区間へ戻した場合に V ∖ newMain で誤りになる窓 (直下の紙の色) と比べる
                int gain = 0;
                u64 m = V & ~newMain;
                while (m) {
                    int j = __builtin_ctzll(m); m &= m - 1;
                    if (s.c0[j] == k && colorAt(s.c1[j], j) != (int)((T >> j) & 1)) gain++;
                }
                if (gain > REM + PREMTH) {
                    int q = s.ord[ip];
                    mv(k, 2 * s.pos[q] - 1);
                    statPrem++;
                    done = true;
                }
            }
        }
        if (!done) reinsert(found);
    }
    // 2. 一致ステンシルを駐車窓で露出して一番上へ
    const vector<int>& cand = matchList[b];
    for (int guard = 0; guard < 20; guard++) {
        double bestNet = NETTH;
        int bk = -1;
        u64 badNow = s.disp ^ T;
        for (int k : cand) {
            if (painted[k]) {
                // 前の注文から残っている (第2層などで部分的に塗られた) 一致ステンシル: 見えていればそのまま一番上へ
                if (s.c0[0] == k && s.pos[k] == 0) continue;
                if (!topMask(s, k)) continue;
                int gain = __builtin_popcountll(badNow & supp[k]);
                double net = gain - 1;
                if (gain > 0 && net > bestNet) { bestNet = net; bk = k; }
                continue;
            }
            int p = anchorWin[k];
            if (p < 0 || !(supp[k] >> p & 1)) continue;
            if (painted[s.c0[p]]) continue;
            anchorsAt(p, anc);
            if ((int)anc.size() <= 1) continue;  // 最後のアンカーは塗らない
            int blockers = 0;
            for (int x : anc) { if (x == k) break; blockers++; }
            int gain = __builtin_popcountll(badNow & supp[k]);
            int e = blockers - (blockers > 0 ? (int)((badNow >> p) & 1) : 0);
            double net = gain - e - 1 - REM;
            if (net > bestNet) { bestNet = net; bk = k; }
        }
        if (bk < 0) {
            if (guard == 0 && getenv("AHC_DBG2")) {
                for (int k : cand) {
                    int p = anchorWin[k];
                    int why = 0;
                    if (painted[k]) why = 1;
                    else if (p < 0 || !(supp[k] >> p & 1)) why = 2;
                    else if (painted[s.c0[p]]) why = 3;
                    else { anchorsAt(p, anc); if ((int)anc.size() <= 1) why = 4; else why = 5; }
                    cerr << "skip k=" << k << " why=" << why << " gain=" << __builtin_popcountll(badNow & supp[k]) << endl;
                }
                if (cand.empty()) cerr << "skip nocand" << endl;
            }
            break;
        }
        if (painted[bk]) {
            statGain += (long long)__builtin_popcountll((s.disp ^ T) & supp[bk]);
            mv(bk, -1);
            statUses++;
            continue;
        }
        int p = anchorWin[bk];
        int last = bk;
        for (int g2 = 0; g2 < 64 && s.c0[p] != bk; g2++) {
            int t = s.c0[p];
            mv(t, 2 * s.pos[last] + 1);
            last = t;
            statExpose++;
        }
        statGain += (long long)__builtin_popcountll((s.disp ^ T) & supp[bk]);
        mv(bk, -1);
        painted[bk] = true;
        statUses++;
    }

    // 2b. 第2層: 他のステンシル k' を、塗った紙の下 (ランク θ 以上の区間の直上) へ差し込む。
    //     k' が最上位になる窓 V で目標と一致していること (一致しない窓が出ないよう θ を深くする)。
    if (L2) {
        for (int guard = 0; guard < 6; guard++) {
            // 区間ごとの最上位 (塗られていない紙)
            int regTop[N + 1];
            for (int r = 0; r <= N; r++) regTop[r] = 1000;
            for (int x = 0; x < K; x++) {
                if (anchorWin[x] < 0 || painted[x] || !supp[x]) continue;
                int r = rankOfWin[anchorWin[x]];
                regTop[r] = min(regTop[r], (int)s.pos[x]);
            }
            for (int r = N - 1; r >= 0; r--) regTop[r] = min(regTop[r], regTop[r + 1]);
            u64 badNow = s.disp ^ T;
            double bestNet = L2TH;
            int bk = -1, bip = -1;
            for (int k = 0; k < K; k++) {
                if (isS[k] || painted[k] || !supp[k] || anchorWin[k] < 0) continue;
                int p = anchorWin[k];
                if (painted[s.c0[p]]) continue;
                int rp = rankOfWin[p];
                int th = 0, ip = 0;
                u64 V = 0;
                bool ok = false;
                for (int it2 = 0; it2 < 8; it2++) {
                    if (th > rp) break;
                    ip = regTop[th];
                    if (ip >= 1000) break;
                    V = 0;
                    u64 m = supp[k];
                    int mb = -1;
                    while (m) {
                        int j = __builtin_ctzll(m); m &= m - 1;
                        int t0 = s.c0[j];
                        if (t0 == k || s.pos[t0] >= ip) {
                            if (rankOfWin[j] < th) continue;
                            V |= 1ULL << j;
                            if (colorAt(k, j) != (int)((T >> j) & 1)) mb = max(mb, rankOfWin[j]);
                        }
                    }
                    if (mb < 0) { ok = true; break; }
                    th = mb + 1;
                }
                if (!ok) continue;
                int gain = __builtin_popcountll(V & badNow);
                if (gain <= 0) continue;
                anchorsAt(p, anc);
                if ((int)anc.size() <= 1) continue;
                int blockers = 0;
                for (int x : anc) { if (x == k) break; blockers++; }
                int e = blockers - (blockers > 0 ? (int)((badNow >> p) & 1) : 0);
                double net = gain - e - 1 - REM;
                if (net > bestNet) { bestNet = net; bk = k; bip = ip; }
            }
            if (bk < 0) break;
            int p = anchorWin[bk];
            int last = bk;
            for (int g2 = 0; g2 < 64 && s.c0[p] != bk; g2++) {
                int t = s.c0[p];
                mv(t, 2 * s.pos[last] + 1);
                last = t;
                statL2Exp++;
            }
            // 露出で位置がずれるので差し込み位置 (区間 θ の最上位紙の直上) を取り直す: bip の紙を記録しておく
            // bip は露出前の位置。露出は p の区間内の並べ替えだけなので、区間の先頭紙は不変とみなせる
            int q = s.ord[bip];
            u64 before = s.disp ^ T;
            mv(bk, 2 * s.pos[q] - 1);
            painted[bk] = true;
            statL2++;
            statL2Gain += __builtin_popcountll(before & ~(s.disp ^ T));
        }
    }
    // 3. 反転: 誤り窓の最上位アンカーを、正しい色の最初のアンカーの直下へ
    int guard = 0;
    while (guard++ < 400) {
        u64 bad = s.disp ^ T;
        if (!bad) break;
        int j = __builtin_ctzll(bad);
        int t = s.c0[j];
        if (painted[t]) { reinsert(t); continue; }
        int tj = (T >> j) & 1;
        int q = -1, pq = 1000;
        for (uint8_t x : column_[j]) {
            if (anchorWin[x] != j || painted[x]) continue;
            int px = s.pos[x];
            if (px > s.pos[t] && px < pq && colorAt(x, j) == tj) { pq = px; q = x; }
        }
        if (q < 0) break;
        if (q != s.c1[j]) statFlipExtra++;
        mv(t, 2 * pq + 1);
    }
    if (s.disp != T) {
        cerr << "anchor policy failed" << endl;
    }
    cur = s;
    return ops;
}

// ---- MODE=2 / PLAN=1: 範囲塗りの計画 (06) ----
// 状態の分類: home = 区間にいるアンカー / painted = 区間から出したステンシル (主・範囲塗り) / floated = 区間より上へ浮かせた単セル
// 範囲塗り: ステンシル k を「ランク θ の区間の最上位の直上」へ差し込む → k は supp(k) ∩ rank[θ, rp] のうち、
//   差し込み位置より上の紙に覆われていない窓 V で見える。V の窓ごとの損益:
//   誤り&一致 +1 (反転 1 手の節約) / 一致しない窓は、最上位が単セル (純単セル窓) なら差し込む前に正しい色の単セルを
//   差し込み位置の上へ浮かせて守る (−MISW、誤り窓なら反転も要るが元々 1 手なので差 −1) / それ以外は不可。
//   各 k について θ を深い側から走査して最良を取り (区間の DP)、正味 = 値 − 露出 − 1 − REM が最大のものを貪欲に採用。
// PHASEA=1: 主ステンシル M を塗る前にも範囲塗りを行う (M に覆われる駐車窓のステンシルも使える。M の駐車窓は覆わない制約)
// LAZY=1: 塗り済みの紙は、M に覆われない窓で誤りを出すときだけ外す
static const double PLAN_DEFAULT_L2TH = -0.5;
int PLAN, PHASEA, L2MAX, LAZY, FLOATON, REPOS;
double MISW, REPTH, L2THB, LAW;
int REINSCOV; double REINSC, REINSU, REINSU2; double TBV, TBW; int PAIR, PAIRN; double PAIRTH; bool DBG_TRACE = false, DBG_3 = false;
long long statPair = 0, statFlipPure = 0, statFlipDeep = 0, statFixPure = 0, statFixDeep = 0;
int LA;
bool floated[K];
int winOfRank[N];
bool pureSingle[N];
int otherSingle[K];
long long statFloat = 0, statL2A = 0, statL2B = 0, statMainSkip = 0, statMainHidden = 0, statMainLast = 0, statFail = 0;
long long statRepos = 0, statReposGain = 0, statLbHit = 0, statLbLoss = 0; double statLbLossV = 0; int DBGLB = 0;

vector<pair<int, int>> solvePlan(u64 T, int b) {
    State s = cur;
    fullCalc(s, T);
    vector<pair<int, int>> ops;
    auto mv = [&](int k, int np2) {
        int d = (np2 + 1) / 2 - (2 * s.pos[k] < np2 ? 1 : 0);
        if (d == s.pos[k]) return;
        applyMove(s, k, np2, T);
        ops.push_back({k, d});
    };
    u64 covM = 0;
    int pM = -1;
    auto isHome = [&](int x) { return anchorWin[x] >= 0 && !painted[x] && !floated[x]; };
    vector<int> anc;
    auto anchorsAt = [&](int p, vector<int>& out) {
        out.clear();
        for (uint8_t x : column_[p]) if (anchorWin[x] == p && isHome(x)) out.push_back(x);
        sort(out.begin(), out.end(), [&](int a, int c) { return s.pos[a] < s.pos[c]; });
    };
    auto reinsert = [&](int k) {
        int p = anchorWin[k];
        anchorsAt(p, anc);
        if (anc.empty()) { mv(k, BOTTOM2); painted[k] = false; return; }  // 起きないはず
        int tp = (T >> p) & 1;
        int best = -1; double bsc = 1e9;
        int L = (int)anc.size();
        for (int i = 0; i <= L; i++) {
            int np2 = (i == 0) ? 2 * s.pos[anc[0]] - 1 : 2 * s.pos[anc[i - 1]] + 1;
            if (np2 <= 2 * s.pos[k]) continue;
            int t, u;
            afterMoveAt(s, k, np2, p, t, u);
            bool cvp = REINSCOV && (covM >> p & 1);
            double sc = (colorAt(t, p) != tp ? (cvp ? 0.0 : 1.0) : 0.0) + (u != 255 && colorAt(u, p) == colorAt(t, p) ? (cvp ? REINSU : REINSU2) : 0.0) + i * (cvp ? REINSC : REINS);
            if (sc < bsc) { bsc = sc; best = np2; }
        }
        if (best < 0) best = 2 * s.pos[anc.back()] + 1;
        mv(k, best);
        painted[k] = false;
        statRemove++;
    };
    // 0. 主ステンシル
    int M = -1; bool Mpainted = false;
    for (int k : matchList[b]) {
        if (painted[k]) {
            if (topMask(s, k)) { M = k; Mpainted = true; break; }
            statMainHidden++;
        } else if (M < 0 && anchorWin[k] >= 0 && (supp[k] >> anchorWin[k] & 1)) M = k;
    }
    covM = 0;
    pM = -1;
    if (M >= 0) {
        covM = supp[M];
        if (!Mpainted) pM = anchorWin[M];
    }
    bool Mexpose = (M >= 0 && !Mpainted);
    // 塗り済みの紙 f を外す代わりに、範囲塗りの位置 (ランク θ の区間の直上) へ移す。
    // 移した後に f が見える窓は (M に覆われる窓を除き) 全て一致、他の塗り済みの紙が誤りを出さない、M の駐車窓を覆わない。
    // 区間へ戻す場合と比べて、誤り窓の減少 − REM > REPTH なら採用
    auto evalMoveBad = [&](int f, int np2, int& nbad, bool& ok) {
        nbad = 0; ok = true;
        u64 m = supp[f];
        while (m) {
            int j = __builtin_ctzll(m); m &= m - 1;
            int t, u;
            afterMoveAt(s, f, np2, j, t, u);
            if (Mexpose && j == pM && t != M && !isHome(t)) { ok = false; return; }
            if (covM >> j & 1) continue;
            bool wrong = colorAt(t, j) != (int)((T >> j) & 1);
            if (wrong) {
                if (painted[t]) { ok = false; return; }
                nbad++;
            }
        }
    };
    auto tryRepos = [&](int f) -> bool {
        int p = anchorWin[f];
        if (p < 0) return false;
        // 区間へ戻す場合の位置 (reinsert と同じ規則) と誤り窓数
        anchorsAt(p, anc);
        if (anc.empty()) return false;
        int homeNp2 = -1;
        {
            int tp = (T >> p) & 1; double bsc = 1e9; int L = (int)anc.size();
            for (int i = 0; i <= L; i++) {
                int np2 = (i == 0) ? 2 * s.pos[anc[0]] - 1 : 2 * s.pos[anc[i - 1]] + 1;
                if (np2 <= 2 * s.pos[f]) continue;
                int t, u;
                afterMoveAt(s, f, np2, p, t, u);
                double sc = (colorAt(t, p) != tp ? 1.0 : 0.0) + (u != 255 && colorAt(u, p) == colorAt(t, p) ? 0.6 : 0.0) + i * REINS;
                if (sc < bsc) { bsc = sc; homeNp2 = np2; }
            }
            if (homeNp2 < 0) homeNp2 = 2 * s.pos[anc.back()] + 1;
        }
        int hb; bool hok;
        evalMoveBad(f, homeNp2, hb, hok);
        if (!hok) hb += 2;
        // 区間の最上位
        int regTop[N + 1];
        for (int r = 0; r <= N; r++) regTop[r] = 1000;
        for (int x = 0; x < K; x++) {
            if (!isHome(x) || !supp[x]) continue;
            int r = rankOfWin[anchorWin[x]];
            regTop[r] = min(regTop[r], (int)s.pos[x]);
        }
        for (int r = N - 1; r >= 0; r--) regTop[r] = min(regTop[r], regTop[r + 1]);
        int rp = rankOfWin[p];
        double best = REPTH; int bnp = -1;
        for (int th = rp - 1; th >= 0; th--) {
            if (regTop[th] >= 1000) continue;
            int q = s.ord[regTop[th]];
            if (q == f) continue;
            int np2 = 2 * regTop[th] - 1;
            int nb; bool ok;
            evalMoveBad(f, np2, nb, ok);
            if (!ok) continue;
            double v = (hb - nb) - REM;
            if (v > best) { best = v; bnp = np2; }
        }
        if (bnp < 0) return false;
        mv(f, bnp);
        statRepos++;
        statReposGain += (long long)(best + REM);
        return true;
    };
    // 1. 外す: M に覆われない窓で誤りを出している塗り済みの紙 / M の駐車窓を覆う紙
    for (int guard = 0; guard < 300; guard++) {
        int found = -1;
        u64 bad = (s.disp ^ T) & (LAZY ? ~covM : ~0ULL);
        while (bad) {
            int j = __builtin_ctzll(bad); bad &= bad - 1;
            int t = s.c0[j];
            if (painted[t] && t != M) { found = t; break; }
        }
        if (found < 0 && Mexpose) {
            int t = s.c0[pM];
            if (t != M && !isHome(t)) found = t;
        }
        if (found < 0) break;
        if (painted[found]) {
            if (REPOS && tryRepos(found)) continue;
            reinsert(found);
        }
        else { mv(found, 2 * s.pos[M] + 1); floated[found] = false; }  // M の駐車窓を覆う浮いた単セル: M の直下 (区間) へ
    }
    // 主ステンシルを使うか (外した後で判定)
    if (M >= 0) {
        bool use = true;
        if (Mpainted) {
            int gain = __builtin_popcountll((s.disp ^ T) & supp[M]);
            if (s.pos[M] == 0 || gain - 1 <= NETTH) use = false;
        } else {
            anchorsAt(pM, anc);
            if ((int)anc.size() <= 1) { statMainLast++; use = false; }
            else {
                int blockers = 0;
                for (int x : anc) { if (x == M) break; blockers++; }
                int gain = __builtin_popcountll((s.disp ^ T) & supp[M]);
                if (gain - blockers - 1 - REM <= NETTH) use = false;
            }
        }
        if (!use) { statMainSkip++; M = -1; pM = -1; covM = 0; Mexpose = false; }
    }
    // 範囲塗りの貪欲 (LA>0: 上位 LA 候補について 1 手先の最良を足して選ぶ)
    struct RCand { double net; int k, th; };
    int regTop[N + 1];
    static int tauOfPos[K];
    auto prepRegions = [&]() {
        for (int r = 0; r <= N; r++) regTop[r] = 1000;
        for (int x = 0; x < K; x++) {
            if (!isHome(x) || !supp[x]) continue;
            int r = rankOfWin[anchorWin[x]];
            regTop[r] = min(regTop[r], (int)s.pos[x]);
        }
        for (int r = N - 1; r >= 0; r--) regTop[r] = min(regTop[r], regTop[r + 1]);
        int th = -1;
        for (int ps = 0; ps < K; ps++) {
            while (th + 1 < N && regTop[th + 1] <= ps) th++;
            tauOfPos[ps] = th;
        }
    };
    // 窓 j (最上位 t0) を、差し込む紙より上へ単セルを浮かせて守れるか。good: 今一致している
    auto canFloat = [&](int j, int t0, bool good, int k) -> bool {
        if (anchorWin[t0] != j || painted[t0] || anchorWin[k] == j) return false;
        int r = good ? t0 : (int)s.c1[j];
        if (r == 255 || !isS[r] || anchorWin[r] != j || painted[r]) return false;
        if (!good && colorAt(r, j) != (int)((T >> j) & 1)) return false;
        if (FLOATON == 1) return pureSingle[j] && isHome(good ? otherSingle[t0] : r);
        // r を浮かせた後も home アンカーが残ること
        int nh = 0;
        for (uint8_t x : column_[j]) if (x != r && anchorWin[x] == j && (isHome(x) || (!good && x == t0 && !painted[x]))) nh++;
        return nh > 0;
    };
    // 候補 k 1 枚の評価。freeMask: 後で覆われるとみなす窓 (covM に加えて)、lb0: θ の下限、avoid2: 覆ってはいけない窓
    // 戻り値: 正味 (不可なら -1e18)、bth に最良の θ
    static double bval[N];
    static bool binf[N];
    u64 badNowE = 0;
    auto evalOne = [&](int k, bool phaseA, u64 freeMask, int lb0, int avoid2, double cut, int& bth) -> double {
        const double NG = -1e18;
        if (isS[k] || !supp[k] || anchorWin[k] < 0 || k == M) return NG;
        if (painted[k]) return NG;
        int p = anchorWin[k], rp = rankOfWin[p];
        if (phaseA && p == pM) return NG;
        int t0p = s.c0[p];
        if (t0p != k && !isHome(t0p)) return NG;
        u64 cov = covM | freeMask;
        int ub = __builtin_popcountll(badNowE & supp[k] & ~cov);
        if (ub - 1 - REM <= cut) return NG;
        anchorsAt(p, anc);
        if ((int)anc.size() <= 1) return NG;
        int blockers = 0;
        for (int x : anc) { if (x == k) break; blockers++; }
        if (ub - blockers - 1 - REM <= cut) return NG;
        int lb = lb0;
        if (phaseA && (supp[k] >> pM & 1)) lb = max(lb, rankOfWin[pM] + 1);
        if (avoid2 >= 0 && (supp[k] >> avoid2 & 1)) lb = max(lb, rankOfWin[avoid2] + 1);
        if (lb >= rp) return NG;
        for (int r = 0; r <= rp; r++) { bval[r] = 0; binf[r] = false; }
        u64 m = supp[k] & ~cov;
        while (m) {
            int j = __builtin_ctzll(m); m &= m - 1;
            int t0 = s.c0[j];
            int e = (t0 == k) ? rp : min(rankOfWin[j], tauOfPos[s.pos[t0]]);
            if (e < 0) continue;
            int tj = (T >> j) & 1, kc = colorAt(k, j), cc = colorAt(t0, j);
            if (kc == tj) bval[e] += (cc != tj);
            else if (FLOATON && t0 != k && canFloat(j, t0, cc == tj, k)) bval[e] -= MISW;
            else binf[e] = true;
        }
        double v = bval[rp];
        bool inf = binf[rp];
        double bestV = -1e9; int bestTh = -1;
        for (int th = rp - 1; th >= lb; th--) {
            v += bval[th]; inf = inf || binf[th];
            if (inf) break;
            if (v > bestV) { bestV = v; bestTh = th; }
        }
        if (bestTh < 0) return NG;
        bth = bestTh;
        return bestV - blockers - 1 - REM;
    };
    // 候補を評価し、正味が thr を超えるものを上位 topn 個まで out に (正味の降順)
    auto evalCands = [&](bool phaseA, double thr, int topn, vector<RCand>& out) {
        out.clear();
        prepRegions();
        badNowE = (s.disp ^ T) & ~covM;
        double cut = thr;  // out が topn 個そろったら、その最小値
        for (int k = 0; k < K; k++) {
            int th;
            double net = evalOne(k, phaseA, 0, 0, -1, cut, th);
            if (net <= cut) continue;
            out.push_back({net, k, th});
            sort(out.begin(), out.end(), [](const RCand& a, const RCand& c) { return a.net > c.net; });
            if ((int)out.size() > topn) out.pop_back();
            if ((int)out.size() == topn) cut = max(thr, out.back().net);
        }
    };
    auto applyCand = [&](int bk, int bth, bool phaseA, u64 freeMask = 0) -> bool {
        prepRegions();
        int p = anchorWin[bk];
        vector<int> fl;
        {
            u64 m = supp[bk] & ~covM & ~freeMask;
            while (m) {
                int j = __builtin_ctzll(m); m &= m - 1;
                int t0 = s.c0[j];
                int e = (t0 == bk) ? rankOfWin[p] : min(rankOfWin[j], tauOfPos[s.pos[t0]]);
                if (e < bth) continue;
                if (colorAt(bk, j) != (int)((T >> j) & 1)) fl.push_back(j);
            }
        }
        for (int j : fl) {
            int t0 = s.c0[j];
            if (colorAt(t0, j) != (int)((T >> j) & 1)) {
                int q = s.c1[j];
                mv(t0, 2 * s.pos[q] + 1);
                floated[t0] = floated[q];
            }
        }
        vector<int> U;
        for (int j : fl) U.push_back(s.c0[j]);
        int qins = -1, pq = 1000;
        for (int x = 0; x < K; x++) {
            if (!isHome(x) || !supp[x] || rankOfWin[anchorWin[x]] < bth) continue;
            if (find(U.begin(), U.end(), x) != U.end()) continue;
            if (s.pos[x] < pq) { pq = s.pos[x]; qins = x; }
        }
        if (qins < 0) return false;  // 起きないはず
        for (int u : U) { mv(u, 2 * s.pos[qins] - 1); floated[u] = true; statFloat++; }
        int last = bk;
        for (int g2 = 0; g2 < 64 && s.c0[p] != bk; g2++) {
            int t = s.c0[p];
            mv(t, 2 * s.pos[last] + 1);
            last = t;
            statL2Exp++;
        }
        u64 before = s.disp ^ T;
        mv(bk, 2 * s.pos[qins] - 1);
        painted[bk] = true;
        if (phaseA) statL2A++; else statL2B++;
        statL2++;
        statL2Gain += __builtin_popcountll(before & ~(s.disp ^ T) & ~covM);
        {
            u64 fx = before & ~(s.disp ^ T) & ~covM & ~freeMask;
            while (fx) { int j = __builtin_ctzll(fx); fx &= fx - 1; if (pureSingle[j]) statFixPure++; else statFixDeep++; }
        }
        return true;
    };
    vector<RCand> cands, cands2;
    double bestTotG = -1e18;
    auto rangeLoop = [&](bool phaseA) {
        double thr = phaseA ? L2TH : L2THB;
        for (int it = 0; it < L2MAX; it++) {
            evalCands(phaseA, thr, max(LA > 0 ? LA : 1, PAIR ? PAIRN : 1), cands);
            bestTotG = -1e18;
            if (cands.empty()) break;
            int pick = 0;
            if (LA > 1 && cands.size() > 1) {
                // 1 手先: 状態を退避して適用し、次の最良の正味 (thr 超のみ) を足す
                State s0 = s;
                static bool pt0[K], fl0[K];
                memcpy(pt0, painted, sizeof(painted)); memcpy(fl0, floated, sizeof(floated));
                size_t nops = ops.size();
                long long st[5] = {statFloat, statL2Exp, statL2A, statL2B, statL2Gain};
                long long st2 = statL2;
                double bestTot = -1e18;
                bestTotG = -1e18;
                for (int i = 0; i < (int)cands.size(); i++) {
                    applyCand(cands[i].k, cands[i].th, phaseA);
                    evalCands(phaseA, thr, 1, cands2);
                    double tot = cands[i].net + (cands2.empty() ? 0.0 : LAW * (cands2[0].net - thr));
                    if (tot > bestTot + 1e-9) { bestTot = tot; pick = i; }
                    bestTotG = bestTot;
                    s = s0; memcpy(painted, pt0, sizeof(painted)); memcpy(floated, fl0, sizeof(floated));
                    ops.resize(nops);
                    statFloat = st[0]; statL2Exp = st[1]; statL2A = st[2]; statL2B = st[3]; statL2Gain = st[4]; statL2 = st2;
                }
            }
            if (bestTotG < -1e17) bestTotG = cands[0].net;
            if (PAIR && phaseA && LA > 1) {
                // 連鎖: k1 を先に深く差し込み、その不一致窓と駐車窓を後から浅く差し込む k2 が覆う組
                prepRegions();
                badNowE = (s.disp ^ T) & ~covM;
                double bestPair = bestTotG + PAIRTH; int pk1 = -1, pth1 = -1, pk2 = -1, pth2 = -1;
                for (int i = 0; i < (int)cands.size() && i < PAIRN; i++) {
                    int k2 = cands[i].k, th2 = cands[i].th, p2 = anchorWin[k2], rp2 = rankOfWin[p2];
                    u64 fm = 0;
                    for (int r = th2; r <= rp2; r++) { int j = winOfRank[r]; if (supp[k2] >> j & 1) fm |= 1ULL << j; }
                    for (int k1 = 0; k1 < K; k1++) {
                        if (k1 == k2 || anchorWin[k1] == p2) continue;
                        int th1;
                        double n1 = evalOne(k1, phaseA, fm, th2 + 1, p2, thr, th1);
                        if (n1 <= thr) continue;
                        double tot = n1 + cands[i].net - thr;
                        if (tot > bestPair) { bestPair = tot; pk1 = k1; pth1 = th1; pk2 = k2; pth2 = th2; }
                    }
                }
                if (pk1 >= 0) {
                    u64 fm = 0;
                    int rp2 = rankOfWin[anchorWin[pk2]];
                    for (int r = pth2; r <= rp2; r++) { int j = winOfRank[r]; if (supp[pk2] >> j & 1) fm |= 1ULL << j; }
                    if (!applyCand(pk1, pth1, phaseA, fm)) break;
                    if (!applyCand(pk2, pth2, phaseA)) break;
                    statPair++;
                    it++;
                    continue;
                }
            }
            if (!applyCand(cands[pick].k, cands[pick].th, phaseA)) break;
        }
    };
    long long l2g0 = statL2Gain, l2n0 = statL2;
    size_t opsRem = ops.size();
    int badAfterRem = __builtin_popcountll((s.disp ^ T) & ~covM);
    if (PHASEA && Mexpose) rangeLoop(true);
    size_t opsA = ops.size();
    // 2. 主ステンシルを塗る
    if (M >= 0) {
        if (!Mpainted) {
            int last = M;
            for (int g2 = 0; g2 < 64 && s.c0[pM] != M; g2++) {
                int t = s.c0[pM];
                mv(t, 2 * s.pos[last] + 1);
                last = t;
                statExpose++;
            }
        }
        statGain += (long long)__builtin_popcountll((s.disp ^ T) & supp[M]);
        mv(M, -1);
        painted[M] = true;
        statUses++;
    }
    size_t opsMain = ops.size();
    rangeLoop(false);
    size_t opsB = ops.size();
    int badBeforeFlip = __builtin_popcountll(s.disp ^ T);
    // 3. 反転
    for (int guard = 0; guard < 400; guard++) {
        u64 bad = s.disp ^ T;
        if (!bad) break;
        int j = __builtin_ctzll(bad);
        int t = s.c0[j];
        if (painted[t]) { reinsert(t); continue; }
        int tj = (T >> j) & 1;
        int q = -1, pq = 1000;
        for (uint8_t x : column_[j]) {
            if (anchorWin[x] != j || painted[x]) continue;
            int px = s.pos[x];
            if (px > s.pos[t] && px < pq && colorAt(x, j) == tj) { pq = px; q = x; }
        }
        if (q < 0) break;
        if (q != s.c1[j]) statFlipExtra++;
        mv(t, 2 * pq + 1);
        floated[t] = floated[q];
        if (pureSingle[j]) statFlipPure++; else statFlipDeep++;
    }
    if (s.disp != T) {
        statFail++;
        cerr << "plan policy failed" << endl;
    }
    if (DBG_TRACE) {
        int nvisF = 0;
        for (int k = 0; k < K; k++) if (painted[k]) nvisF++;
        cerr << "TR rem=" << opsRem << " badAfterRem=" << badAfterRem << " A=" << (opsA - opsRem) << " main=" << (opsMain - opsA)
             << " B=" << (opsB - opsMain) << " badBeforeFlip=" << badBeforeFlip << " flips=" << (ops.size() - opsB)
             << " tot=" << ops.size() << " cov=" << __builtin_popcountll(covM) << " painted=" << nvisF << endl;
    }
    if (DBG_3 && M >= 0 && Mexpose) {
        int nfree = 0;
        for (int k = 0; k < K; k++) if (!isS[k] && supp[k] && anchorWin[k] >= 0 && k != M && (covM >> anchorWin[k] & 1)) nfree++;
        cerr << "DBG3 " << rankOfWin[pM] << " " << nfree << " " << (statL2Gain - l2g0) << " " << (statL2 - l2n0) << " " << ops.size() << " " << __builtin_popcountll(covM) << endl;
    }
    cur = s;
    return ops;
}

// 目標グループの一致集合をステンシルにする
vector<pair<u64, u64>> designGroups(int ns, int m, int szmax) {
    vector<bool> usedT(P_, false);
    vector<int> covW(N, 0);
    vector<pair<u64, u64>> res;
    mt19937 rg(4242);
    for (int t = 0; t < ns; t++) {
        int bestSz = -1; u64 bestS = 0; int bestA = -1; vector<int> bestG;
        for (int a = 0; a < P_; a++) {
            if (usedT[a]) continue;
            u64 S = ~0ULL;
            vector<int> g = {a};
            for (int i = 1; i < m; i++) {
                int bb = -1, bs = -1;
                for (int c = 0; c < P_; c++) {
                    if (usedT[c] || find(g.begin(), g.end(), c) != g.end()) continue;
                    int sz = __builtin_popcountll(S & ~(tgt[a] ^ tgt[c]));
                    if (sz > bs) { bs = sz; bb = c; }
                }
                if (bb < 0) break;
                g.push_back(bb);
                S &= ~(tgt[a] ^ tgt[bb]);
            }
            int sz = __builtin_popcountll(S);
            if (sz > bestSz) { bestSz = sz; bestS = S; bestA = a; bestG = g; }
        }
        if (bestA < 0) break;
        for (int c : bestG) usedT[c] = true;
        u64 S = bestS;
        if (__builtin_popcountll(S) > szmax) {
            // 被覆の少ない窓を残す
            vector<pair<double, int>> w;
            for (int j = 0; j < N; j++) if (S >> j & 1) w.push_back({covW[j] + (rg() % 1000) * 1e-4, j});
            sort(w.begin(), w.end());
            S = 0;
            for (int i = 0; i < szmax; i++) S |= 1ULL << w[i].second;
        }
        for (int j = 0; j < N; j++) if (S >> j & 1) covW[j]++;
        res.push_back({S, tgt[bestA] & S});
    }
    return res;
}

// ---- ステンシル設計 ----
vector<pair<u64, u64>> designStencils(int ns, int sz) {
    // bitset: V[j][v] = v を窓 j に持つ目標集合 (256bit = 4 words)
    int PW = (P_ + 63) / 64;
    vector<vector<array<u64, 4>>> V(N, vector<array<u64, 4>>(2));
    for (int j = 0; j < N; j++)
        for (int v = 0; v < 2; v++) {
            V[j][v].fill(0);
            for (int a = 0; a < P_; a++)
                if ((int)((tgt[a] >> j) & 1) == v) V[j][v][a >> 6] |= 1ULL << (a & 63);
        }
    vector<double> usage(N, 0), cov(P_, 0);
    vector<pair<u64, u64>> res;
    mt19937 rg(777);
    for (int t = 0; t < ns; t++) {
        double bestScore = -1e18;
        u64 bestS = 0, bestC = 0;
        for (int a = 0; a < P_; a++) {
            array<u64, 4> B;
            B.fill(0);
            for (int b = 0; b < P_; b++) B[b >> 6] |= 1ULL << (b & 63);
            u64 S = 0;
            for (int step = 0; step < sz; step++) {
                double bs = -1e18; int bj = -1;
                for (int j = 0; j < N; j++) {
                    if (S >> j & 1) continue;
                    int v = (tgt[a] >> j) & 1;
                    int c = 0;
                    for (int w = 0; w < PW; w++) c += __builtin_popcountll(B[w] & V[j][v][w]);
                    double sc = c - BETA * usage[j] + (rg() % 1000) * 1e-4;
                    if (sc > bs) { bs = sc; bj = j; }
                }
                S |= 1ULL << bj;
                int v = (tgt[a] >> bj) & 1;
                for (int w = 0; w < 4; w++) B[w] &= V[bj][v][w];
            }
            double sc = 0;
            for (int b = 0; b < P_; b++) if (B[b >> 6] >> (b & 63) & 1) sc += 1.0 / (1.0 + cov[b]);
            double us = 0;
            for (int j = 0; j < N; j++) if (S >> j & 1) us += usage[j];
            sc -= BETA * us / sz;
            if (sc > bestScore) { bestScore = sc; bestS = S; bestC = tgt[a] & S; }
        }
        res.push_back({bestS, bestC});
        for (int j = 0; j < N; j++) if (bestS >> j & 1) usage[j] += 1;
        for (int b = 0; b < P_; b++) if (((tgt[b] ^ bestC) & bestS) == 0) cov[b] += 1;
    }
    return res;
}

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
int GAPMODE, GSTART, GSTEP, GREPW; vector<int> GWIDTHS; long long gapRepTried=0, gapRepDone=0, gapRepSave=0;
int main() {
    auto t0 = chrono::steady_clock::now();
    auto elapsed = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); };
    NS = (int)envd("AHC_NS", 64);
    SSZ = (int)envd("AHC_SZ", 6);
    INIT = (int)envd("AHC_INIT", 0);
    BEAMW = (int)envd("AHC_W", 8);
    LAMBDA = envd("AHC_LAMBDA", 0.0);
    MU = envd("AHC_MU", 0.0);
    MUW = envd("AHC_MUW", 0.0);
    SLACK = (int)envd("AHC_SLACK", 2);
    CBLK = (int)envd("AHC_CBLK", 2);
    BETA = envd("AHC_BETA", 0.5);
    LOCAL = (int)envd("AHC_LOCAL", 0);
    SINGLE_ALL = (int)envd("AHC_SALL", 0);
    double TLIM = envd("AHC_TL", 1.75);
    MODE = (int)envd("AHC_MODE", 2);
    GROUPM = (int)envd("AHC_M", 2);
    SZMAX = (int)envd("AHC_SZMAX", 64);
    REM = envd("AHC_REM", 1.0);
    NETTH = envd("AHC_NETTH", 0.0);
    PARK = (int)envd("AHC_PARK", 1);
    L2 = (int)envd("AHC_L2", 1);
    REINS = envd("AHC_REINS", 0.01);
    PREM = (int)envd("AHC_PREM", 0);
    PREMTH = envd("AHC_PREMTH", 0.0);
    L2TH = envd("AHC_L2TH", PLAN_DEFAULT_L2TH);
    PLAN = (int)envd("AHC_PLAN", 1);
    PHASEA = (int)envd("AHC_PHASEA", 1);
    L2MAX = (int)envd("AHC_L2MAX", 6);
    LAZY = (int)envd("AHC_LAZY", 1);
    FLOATON = (int)envd("AHC_FLOAT", 1);
    MISW = envd("AHC_MISW", 1.5);
    REPOS = (int)envd("AHC_REPOS", 1);
    REPTH = envd("AHC_REPTH", 0.0);
    L2THB = envd("AHC_L2THB", L2TH);
    LA = (int)envd("AHC_LA", 4);
    LAW = envd("AHC_LAW", 1.0);
    REINSCOV = (int)envd("AHC_REINSCOV", 1);
    REINSC = envd("AHC_REINSC", -0.01);
    REINSU = envd("AHC_REINSU", 0.6);
    REINSU2 = envd("AHC_REINSU2", 0.6);
    DBGLB = (int)envd("AHC_DBGLB", 0);
    DBG_TRACE = getenv("AHC_TRACE") != nullptr;
    DBG_3 = getenv("AHC_DBG3") != nullptr;
    TBV = envd("AHC_TBV", 0.0);
    PAIR = (int)envd("AHC_PAIR", 0);
    PAIRN = (int)envd("AHC_PAIRN", 4);
    PAIRTH = envd("AHC_PAIRTH", 0.0);
    TBW = envd("AHC_TBW", 0.0);
    BPARK = (int)envd("AHC_BPARK", 1);
    HALF = (int)envd("AHC_HALF", 1);  // -1: 旧マクロ方策, 0: 新方策 (半駐車なし), 1: 半駐車あり

    GLOOK = (int)envd("GAP_LOOK", 1); GPRE = (int)envd("GAP_PRE", 4);
    GCUT = (int)envd("GAP_CUT", 1); GCW = (int)envd("GAP_CW", 0); GPW = (int)envd("GAP_PW", 0); GACAP = (int)envd("GAP_ACAP", 2); GDCAP = (int)envd("GAP_DCAP", 6); GDW = (int)envd("GAP_DW", 10);
    GAPMODE = (int)envd("GAP_MODE", 1); GSTART = (int)envd("GAP_START", 64); GSTEP = (int)envd("GAP_STEP", 8); GREPW = (int)envd("GAP_REPW", 200);
    { string ws = getenv("GAP_WIDTHS") ? getenv("GAP_WIDTHS") : "200,1000"; stringstream ss(ws); string tok; while (getline(ss, tok, ',')) GWIDTHS.push_back(atoi(tok.c_str())); }
    int n_, k_;
    cin >> n_ >> k_ >> P_ >> R_;
    tgt.resize(P_);
    for (int a = 0; a < P_; a++) {
        string s; cin >> s;
        u64 m = 0;
        for (int j = 0; j < N; j++) if (s[j] == '1') m |= 1ULL << j;
        tgt[a] = m;
    }
    // ---- 紙の設計 ----
    if (MODE == 2) {
        int D = (int)envd("AHC_D", 32);
        int NP = (int)envd("AHC_NP", 128);
        auto papers = designAnchor(D, NP, envd("AHC_SA", 1.2), 0);
        if ((int)papers.size() > K) { cerr << "too many papers " << papers.size() << endl; papers.resize(K); }
        for (int p = 0; p < K; p++) {
            if (p < (int)papers.size()) {
                supp[p] = papers[p].supp; colr[p] = papers[p].colr; isS[p] = papers[p].single; anchorWin[p] = papers[p].win;
            } else { supp[p] = 0; colr[p] = 0; isS[p] = false; anchorWin[p] = -1; }
        }
        cerr << "papers=" << papers.size() << endl;
    } else {
    int nsingle = 2 * N;
    NS = min(NS, K - nsingle);
    auto st = MODE == 1 ? designGroups(NS, GROUPM, SZMAX) : designStencils(NS, SSZ);
    NS = (int)st.size();
    // 駐車窓の割り当て (AHC_D>0): 深い D 窓 (番号の大きい窓) に容量 ceil(NS/D) ずつ。
    // ステンシル k の支持は A_k ∩ [0, p_k] に制限 → 初期順で p_k の単セルの直下に置けば他の支持窓では必ず隠れる
    int DEEP = (int)envd("AHC_D", 0);
    vector<int> parkW(NS, -1);
    if (DEEP > 0) {
        int cap = (NS + DEEP - 1) / DEEP;
        vector<bool> asg(NS, false);
        for (int p = N - 1; p >= N - DEEP; p--) {
            vector<pair<int, int>> cs;
            u64 pre = (p == 63) ? ~0ULL : ((1ULL << (p + 1)) - 1);
            for (int k = 0; k < NS; k++)
                if (!asg[k] && (st[k].first >> p & 1)) cs.push_back({-__builtin_popcountll(st[k].first & pre), k});
            sort(cs.begin(), cs.end());
            for (int i = 0; i < (int)cs.size() && i < cap; i++) { asg[cs[i].second] = true; parkW[cs[i].second] = p; }
        }
        for (int k = 0; k < NS; k++) {
            if (parkW[k] < 0) {
                // 残り: 支持の中で最も深い未満杯でない窓… 簡単のため支持の最大窓
                parkW[k] = 63 - __builtin_clzll(st[k].first);
            }
            int p = parkW[k];
            u64 pre = (p == 63) ? ~0ULL : ((1ULL << (p + 1)) - 1);
            st[k].first &= pre;
            st[k].second &= pre;
        }
        INIT = 3;
    }
    // 紙番号の割り当て (初期の重ね順 = 番号順)
    vector<int> order;  // order[i] = 論理紙 id (0..2N-1 単セル: 2j=W_j, 2j+1=B_j; 2N.. ステンシル)
    vector<u64> lsupp(K, 0), lcol(K, 0);
    vector<bool> lsingle(K, false);
    vector<int> lpartner(K, -1);
    for (int j = 0; j < N; j++) {
        lsupp[2 * j] = 1ULL << j; lcol[2 * j] = 0; lsingle[2 * j] = true; lpartner[2 * j] = 2 * j + 1;
        lsupp[2 * j + 1] = 1ULL << j; lcol[2 * j + 1] = 1ULL << j; lsingle[2 * j + 1] = true; lpartner[2 * j + 1] = 2 * j;
    }
    for (int t = 0; t < NS; t++) { lsupp[2 * N + t] = st[t].first; lcol[2 * N + t] = st[t].second; }
    int nused = 2 * N + NS;
    // 残りは全面穴 (一番下)
    if (INIT == 0) {
        for (int t = 0; t < NS; t++) order.push_back(2 * N + t);
        for (int i = 0; i < 2 * N; i++) order.push_back(i);
    } else if (INIT == 1) {
        for (int i = 0; i < 2 * N; i++) order.push_back(i);
        for (int t = 0; t < NS; t++) order.push_back(2 * N + t);
    } else if (INIT == 3) {
        for (int j = 0; j < N; j++) {
            order.push_back(2 * j); order.push_back(2 * j + 1);
            for (int t = 0; t < NS; t++) if (parkW[t] == j) order.push_back(2 * N + t);
        }
    } else {
        // W_j 全部, ステンシル, B_j 全部
        for (int j = 0; j < N; j++) order.push_back(2 * j);
        for (int t = 0; t < NS; t++) order.push_back(2 * N + t);
        for (int j = 0; j < N; j++) order.push_back(2 * j + 1);
    }
    for (int i = nused; i < K; i++) order.push_back(i);
    // 物理番号 p = order の index
    vector<int> phys(K);
    for (int p = 0; p < K; p++) phys[order[p]] = p;
    for (int p = 0; p < K; p++) {
        int l = order[p];
        supp[p] = lsupp[l]; colr[p] = lcol[l]; isS[p] = lsingle[l];
        partner_[p] = lsingle[l] ? phys[lpartner[l]] : -1;
    }
    for (int j = 0; j < N; j++) { singleOf[j][0] = phys[2 * j]; singleOf[j][1] = phys[2 * j + 1]; }
    }
    // 全面穴の紙は isS=false 扱いだが supp=0 なので出てこない
    for (int p = 0; p < K; p++)
        for (int j = 0; j < N; j++)
            if (supp[p] >> j & 1) column_[j].push_back(p);
    mt19937_64 zr(99);
    for (int j = 0; j < N; j++)
        for (int k = 0; k < 256; k++) { Z0[j][k] = zr(); Z1[j][k] = zr(); }
    // Z の index 255 用
    // (c1 が 255 になることは単セル2枚があるので無い)
    if (!LOCAL) {
        string out;
        for (int p = 0; p < K; p++) {
            string s(N, '.');
            for (int j = 0; j < N; j++) if (supp[p] >> j & 1) s[j] = (colr[p] >> j & 1) ? '1' : '0';
            out += s; out += '\n';
        }
        cout << out;
        cout.flush();
    }
    if (MODE == 2) {
        for (int j = 0; j < N; j++) winOfRank[rankOfWin[j]] = j;
        for (int p = 0; p < K; p++) otherSingle[p] = -1;
        for (int j = 0; j < N; j++) {
            vector<int> sg; int nst = 0;
            for (int p = 0; p < K; p++) if (anchorWin[p] == j && supp[p]) { if (isS[p]) sg.push_back(p); else nst++; }
            pureSingle[j] = (nst == 0 && sg.size() == 2 && colorAt(sg[0], j) != colorAt(sg[1], j));
            if (sg.size() == 2) { otherSingle[sg[0]] = sg[1]; otherSingle[sg[1]] = sg[0]; }
        }
    }
    matchList.assign(P_, {});
    for (int a = 0; a < P_; a++)
        for (int p = 0; p < K; p++)
            if (!isS[p] && supp[p] && ((tgt[a] ^ colr[p]) & supp[p]) == 0) matchList[a].push_back(p);
    for (int p = 0; p < K; p++) { cur.ord[p] = p; cur.pos[p] = p; }
    fullCalc(cur, 0);

    long long T = 0;
    int E = 0;
    vector<int> orders;
    if (LOCAL) {
        orders.resize(R_);
        for (auto& a : orders) cin >> a;
        if (getenv("AHC_ORDSEED")) {
            mt19937 og((unsigned)envd("AHC_ORDSEED", 1));
            for (int r = 0; r < R_; r++) {
                int a;
                do { a = og() % P_; } while (r > 0 && a == orders[r - 1]);
                orders[r] = a;
            }
        }
    }
    double tsearch = 0;
    int W = BEAMW;
    for (int r = 0; r < R_; r++) {
        int a;
        if (LOCAL) a = orders[r];
        else {
            if (!(cin >> a) || a < 0) return 0;
        }
        u64 Tm = tgt[a];
        fullCalc(cur, Tm);
        double ts = elapsed();
        // 時間に応じてビーム幅を調整
        double remain = TLIM - ts;
        double per = remain / (R_ - r);
        int Wc = W;
        if (r > 0) {
            double avgPer = tsearch / r;
            if (avgPer > per * 1.05) Wc = max(1, (int)(W * per / avgPer));
        }
        if (remain < 0.05) Wc = 1;
        State pre = cur;
        bool pPainted[K], pFloated[K];
        memcpy(pPainted, painted, sizeof painted); memcpy(pFloated, floated, sizeof floated);
        auto ops = MODE == 2 ? (PLAN ? solvePlan(Tm, a) : solveAnchor(Tm, a)) : MODE == 1 ? (HALF >= 0 ? solveMacro2(Tm, a) : solveMacro(Tm, a)) : solve(Tm, Wc);
        if (GAPMODE && r >= GSTART && (r - GSTART) % GSTEP == 0) {
            int L06 = (int)ops.size();
            if (GAPMODE == 1) {
                printf("S seed=%s r=%d a=%d L06=%d wrong0=%d lb=%d", getenv("GSEED") ? getenv("GSEED") : "?", r, a, L06, __builtin_popcountll(gapDisplay(pre.ord) ^ Tm),
                       (__builtin_popcountll(gapDisplay(pre.ord) ^ Tm) + 63) / 64);
                // 各幅 w: 06 の計画を j 手目で切り (j=0 は scratch)、残りを L06-j-1 手以内でビームサーチ
                vector<pair<int,int>> bestOps; int bestTot = L06, bestCut = -1, bestW = 0;
                for (int w : GWIDTHS) {
                    int tot = L06, cutj = -1, scr = -1;
                    vector<pair<int,int>> sol;
                    State t = pre;
                    auto tb = chrono::steady_clock::now();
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
                    double sec = chrono::duration<double>(chrono::steady_clock::now() - tb).count();
                    printf(" W%d: tot=%d cut=%d scr=%d t=%.2f", w, tot, cutj, scr, sec);
                    if (tot < bestTot) { bestTot = tot; bestOps = sol; bestCut = cutj; bestW = w; }
                }
                printf("\n");
                if (!bestOps.empty()) {
                    State t = pre;
                    printf("EX cut=%d W=%d", bestCut, bestW);
                    for (size_t i = 0; i < bestOps.size(); i++) {
                        auto [k, d] = bestOps[i];
                        int w0 = __builtin_popcountll(gapDisplay(t.ord) ^ Tm);
                        vector<pair<int,int>> one = {{k, d}};
                        gapApply(t, one);
                        int w1 = __builtin_popcountll(gapDisplay(t.ord) ^ Tm);
                        printf("%s[%c%d p%d d%d w%d>%d]", (int)i == bestCut ? " || " : " ", isS[k] ? 's' : 'S', k, __builtin_popcountll(supp[k]), d, w0, w1);
                    }
                    printf(" | 06:");
                    for (auto [k, d] : ops) printf(" [%c%d d%d]", isS[k] ? 's' : 'S', k, d);
                    printf("\n");
                }
            } else if (GAPMODE == 2) {
                vector<pair<int,int>> bo;
                int f = -1;
                { // 切り位置 j ごとにビーム
                    State t = pre; int tot = L06;
                    for (int j = 0; j <= L06 - 2; j++) {
                        if (j > 0) { vector<pair<int,int>> one = {ops[j - 1]}; gapApply(t, one); }
                        if (j > 0 && !GCUT) break;
                        int lim = tot - j - 1; if (lim < 1) break;
                        vector<pair<int,int>> tb;
                        int g = gapBeam(t.ord, Tm, GREPW, lim, tb, r + 1 + j);
                        if (g >= 0 && j + g < tot) {
                            vector<pair<int,int>> full(ops.begin(), ops.begin() + j); full.insert(full.end(), tb.begin(), tb.end());
                            if (gapVerify(pre.ord, Tm, full)) { tot = j + g; bo = full; f = tot; }
                        }
                    }
                }
                gapRepTried++;
                if (f >= 0 && f < L06 && gapVerify(pre.ord, Tm, bo)) {
                    gapRepDone++; gapRepSave += L06 - f;
                    // 06 の結果を捨てて beam の解を適用
                    cur = pre;
                    memcpy(painted, pPainted, sizeof painted); memcpy(floated, pFloated, sizeof floated);
                    gapApply(cur, bo);
                    // フラグの再導出
                    set<int> moved; for (auto [k, d] : bo) moved.insert(k);
                    for (int p = 0; p < N; p++) {
                        int lo = 999, hi = -1;
                        for (int x : column_[p]) if (anchorWin[x] == p && !moved.count(x) && !painted[x] && !floated[x]) { lo = min(lo, (int)cur.pos[x]); hi = max(hi, (int)cur.pos[x]); }
                        for (int x : moved) if (anchorWin[x] == p) {
                            bool inside = (hi >= 0 && cur.pos[x] >= lo && cur.pos[x] <= hi);
                            painted[x] = !inside && !isS[x]; floated[x] = !inside && isS[x];
                        }
                    }
                    fullCalc(cur, Tm);
                    ops = bo;
                }
            }
        }
        tsearch += elapsed() - ts;
        // 検証
        if (cur.disp != Tm) E++;
        for (auto [k, d] : ops) if (!isS[k]) statStencilMoves++;
        statVisSum += visibleStencils(cur);
        statPenSum += cur.pen;
        T += ops.size();
        statMaxOps = max(statMaxOps, (long long)ops.size());
        if ((int)ops.size() > 2 * K) { cerr << "too many ops" << endl; }
        if (!LOCAL) {
            string out = to_string(ops.size()) + "\n";
            for (auto [k, d] : ops) { out += to_string(k); out += ' '; out += to_string(d); out += '\n'; }
            cout << out;
            cout.flush();
        }
    }
    cerr << "stencilMoves/order=" << (double)statStencilMoves / R_ << " fallback=" << statFallback
         << " visStencil=" << (double)statVisSum / R_ << " stencilTopWin=" << (double)statPenSum / R_
         << " uses/order=" << (double)statUses / R_ << " expose/order=" << (double)statExpose / R_
         << " remove/order=" << (double)statRemove / R_ << " gain/use=" << (double)statGain / max(1LL, statUses)
         << " flipExtra/order=" << (double)statFlipExtra / R_ << " maxOps=" << statMaxOps
         << " prem/order=" << (double)statPrem / R_ << " L2/order=" << (double)statL2 / R_ << " L2gain/use=" << (double)statL2Gain / max(1LL, statL2) << " L2exp/order=" << (double)statL2Exp / R_
         << " L2A/order=" << (double)statL2A / R_ << " L2B/order=" << (double)statL2B / R_ << " float/order=" << (double)statFloat / R_
         << " repos/order=" << (double)statRepos / R_ << " reposGain/use=" << (double)statReposGain / max(1LL, statRepos)
         << " fixPure/order=" << (double)statFixPure / R_ << " fixDeep/order=" << (double)statFixDeep / R_ << " flipPure/order=" << (double)statFlipPure / R_ << " flipDeep/order=" << (double)statFlipDeep / R_ << " pair/order=" << (double)statPair / R_ << " lbHit=" << statLbHit << " lbLoss=" << statLbLoss << " lbLossV=" << statLbLossV
         << " mainSkip=" << statMainSkip << " mainHidden=" << statMainHidden << " mainLast=" << statMainLast << " fail=" << statFail
         << " time=" << elapsed() << endl;
    cerr << "GAP rep tried=" << gapRepTried << " done=" << gapRepDone << " saved=" << gapRepSave << endl;
    cerr << "E=" << E << " T=" << T << endl;
    return 0;
}

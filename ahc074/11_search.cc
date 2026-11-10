// 11_search.cc : 汎用設計 + 注文ごとのオンライン探索(貪欲 + 先読み)
// 設計は環境変数 AHC_DESIGN で切り替える(test.sh の meta に記録される)。
//   0: 黒1マス64 + 白1マス64 + 全穴64 (自明解, 32手の基準)
//   1: 1マス紙128 + 2マス紙(目標パターン断片)64
//   2: 1マス紙128 + 4マス紙(目標パターン断片)64
//   3: 1マス紙128 + 8マス紙 64
//   4: 1マス紙128 + 16マス紙 64
//   5: 1マス紙128 + 32マス紙(目標の半分) 64
//   6: 1マス紙128 + 64マス(穴なし目標) 64
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;

static const int N = 64, K = 192, P = 256, R = 1024;
u64 A[P];            // 目標 (bit j = 窓 j が黒)
u64 cov[K], col[K];  // 紙 k の非穴マスク, 黒マスク (col ⊆ cov)
int stk[K];          // 上から順の紙番号
int pos_[K];         // 紙 -> 添字
int firstP[N], secondP[N];  // 各窓の列の 1 番目 / 2 番目 (なければ -1)
u64 disp;            // 現在の表示
u64 visMask;         // 見えている紙の集合 (bit k, 192 bit なので 3 ワード)
u64 visW[3];

static inline int popc(u64 x) { return __builtin_popcountll(x); }

void rebuild() {
    u64 once = 0, twice = 0;
    disp = 0;
    visW[0] = visW[1] = visW[2] = 0;
    for (int j = 0; j < N; j++) firstP[j] = secondP[j] = -1;
    for (int i = 0; i < K; i++) {
        int k = stk[i];
        pos_[k] = i;
        u64 nf = cov[k] & ~once;
        u64 ns = cov[k] & once & ~twice;
        if (nf) {
            visW[k >> 6] |= 1ULL << (k & 63);
            disp |= col[k] & nf;
            u64 t = nf;
            while (t) { int j = __builtin_ctzll(t); t &= t - 1; firstP[j] = k; }
        }
        u64 t = ns;
        while (t) { int j = __builtin_ctzll(t); t &= t - 1; secondP[j] = k; }
        twice |= cov[k] & once;
        once |= cov[k];
    }
}

// 紙 k を取り出し、残りの上から d 枚の下へ差し込む
void applyMove(int k, int d) {
    int i = pos_[k];
    if (i < d) { for (int t = i; t < d; t++) stk[t] = stk[t + 1]; }
    else { for (int t = i; t > d; t--) stk[t] = stk[t - 1]; }
    stk[d] = k;
    rebuild();
}

// 紙 X (見えている) を深さ d へ動かした後の表示を O(|cov X|) で求める
static inline int adjIdx(int p, int xi) { int q = pos_[p]; return q > xi ? q - 1 : q; }
u64 dispAfter(int X, int d) {
    u64 r = disp;
    int xi = pos_[X];
    u64 t = cov[X];
    while (t) {
        int j = __builtin_ctzll(t); t &= t - 1;
        u64 bit = 1ULL << j;
        if (firstP[j] == X) {
            int s = secondP[j];
            if (s >= 0 && adjIdx(s, xi) < d) {
                r = (r & ~bit) | (col[s] & bit);
            }  // else X のまま
        } else {
            int f = firstP[j];
            if (d <= adjIdx(f, xi)) r = (r & ~bit) | (col[X] & bit);
        }
    }
    return r;
}

// ---------- 設計 ----------
mt19937_64 rng(12345);
int DESIGN = 0;
int CELLS = 2;    // 設計 7 の 1 枚あたりマス数
int THIRD = 1;    // 設計 7 の 3 枚目の層: 0=なし(全穴) 1=ランダム色の k マス紙 2=1 マス紙(黒白半々)
// 設計 7「二枚被覆」: 各窓をちょうど黒 1 枚・白 1 枚(+3 枚目)で覆う。黒紙の層は窓のランダム分割、白紙の層は別の分割。
void design7() {
    int g = N / CELLS;  // 層あたりの紙数
    for (int layer = 0; layer < 3; layer++) {
        vector<int> perm(N); iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        for (int i = 0; i < g; i++) {
            int k = layer * g + i;
            u64 m = 0;
            for (int c = 0; c < CELLS; c++) m |= 1ULL << perm[i * CELLS + c];
            cov[k] = m;
            if (layer == 0) col[k] = m; else if (layer == 1) col[k] = 0; else col[k] = m & rng();
            if (layer == 2 && THIRD == 0) cov[k] = col[k] = 0;
            if (layer == 2 && THIRD == 2) { int j = perm[i]; cov[k] = 1ULL << j; col[k] = (i & 1) ? cov[k] : 0; }
        }
    }
    // 使わない紙は全穴 (3 層 × g 枚以外)
    for (int k = 3 * g; k < K; k++) cov[k] = col[k] = 0;
    if (THIRD == 2) { // 1 マス紙は 64 枚: 残りの紙にも割り当てる
        for (int j = 0; j < N; j++) { int k = 2 * g + j; if (k < K) { cov[k] = 1ULL << j; col[k] = (j & 1) ? cov[k] : 0; } }
    }
}
void design() {
    for (int k = 0; k < K; k++) cov[k] = col[k] = 0;
    // 64..127 黒1マス, 128..191 白1マス (0..63 は複数マス紙: 初期配置で上に来る)
    for (int j = 0; j < N; j++) { cov[64 + j] = 1ULL << j; col[64 + j] = 1ULL << j; cov[128 + j] = 1ULL << j; col[128 + j] = 0; }
    int cells = 0;
    if (DESIGN == 1) cells = 2; else if (DESIGN == 2) cells = 4; else if (DESIGN == 3) cells = 8;
    else if (DESIGN == 4) cells = 16; else if (DESIGN == 5) cells = 32; else if (DESIGN == 6) cells = 64;
    if (DESIGN == 7) { design7(); return; }
    for (int k = 0; k < 64; k++) {
        if (cells == 0) { cov[k] = col[k] = 0; continue; }
        int a = k;  // 目標 a の断片
        u64 m = 0;
        if (cells == 64) m = ~0ULL;
        else {
            int st = (a * cells) % N;  // 連続 cells 窓
            for (int c = 0; c < cells; c++) m |= 1ULL << ((st + c) % N);
        }
        cov[k] = m; col[k] = A[a] & m;
    }
}

// ---------- 候補手の列挙 ----------
struct Cand { int k, d; u64 r; };
// 見えている紙 X について、表示が変わりうる深さだけを列挙 (しきい値)
void enumMoves(vector<Cand>& out) {
    out.clear();
    for (int w = 0; w < 3; w++) {
        u64 v = visW[w];
        while (v) {
            int X = (w << 6) + __builtin_ctzll(v); v &= v - 1;
            int xi = pos_[X];
            // しきい値: cov が重なる紙の(除去後)添字 q → d=q (その紙の上) と d=q+1 (その紙の下)
            static int ds[2 * K + 2]; int nd = 0;
            ds[nd++] = 0;
            for (int i = 0; i < K; i++) {
                int p = stk[i];
                if (p == X || !(cov[p] & cov[X])) continue;
                int q = i > xi ? i - 1 : i;
                ds[nd++] = q; ds[nd++] = q + 1;
            }
            ds[nd++] = K - 1;
            sort(ds, ds + nd); nd = unique(ds, ds + nd) - ds;
            u64 prev = ~0ULL; bool has = false;
            for (int t = 0; t < nd; t++) {
                int d = ds[t]; if (d < 0 || d > K - 1) continue;
                u64 r = dispAfter(X, d);
                if (has && r == prev) continue;
                prev = r; has = true;
                out.push_back({X, d, r});
            }
        }
    }
}

// ---------- 探索 ----------
u64 target;
int stkSave[K];
long long totalMoves = 0;
int LOOK2_LIMIT = 40;  // 2 手先読みで試す 1 手目の候補数

// 1 手目候補 c を仮に適用して、2 手目の最良ハミング距離を返す
int best2(const Cand& c) {
    memcpy(stkSave, stk, sizeof(stk));
    applyMove(c.k, c.d);
    static vector<Cand> cs; enumMoves(cs);
    int best = popc(disp ^ target);
    for (auto& e : cs) best = min(best, popc(e.r ^ target));
    memcpy(stk, stkSave, sizeof(stk));
    rebuild();
    return best;
}

int TABU = 4;
void solveOrder(int a, vector<pair<int,int>>& moves) {
    target = A[a];
    moves.clear();
    static vector<Cand> cs;
    static int lastMoved[K]; for (int i = 0; i < K; i++) lastMoved[i] = -1000;
    int guard = 0;
    while (disp != target && guard < 120) {
        guard++;
        enumMoves(cs);
        int cur = popc(disp ^ target);
        u64 wrong = disp ^ target;
        // 1 手貪欲(タブー: 直近に動かした紙は動かさない)
        int bi = -1, bh = 1e9;
        for (int i = 0; i < (int)cs.size(); i++) {
            if (guard - lastMoved[cs[i].k] <= TABU) continue;
            int h = popc(cs[i].r ^ target);
            if (h < bh) { bh = h; bi = i; }
        }
        if (bi >= 0 && bh < cur) {
            vector<int> idx;
            for (int i = 0; i < (int)cs.size(); i++) if (guard - lastMoved[cs[i].k] > TABU && popc(cs[i].r ^ target) == bh) idx.push_back(i);
            if (idx.size() > 1) {
                int lim = min((int)idx.size(), LOOK2_LIMIT);
                int bb = 1e9, bj = idx[0];
                for (int t = 0; t < lim; t++) { int h2 = best2(cs[idx[t]]); if (h2 < bb) { bb = h2; bj = idx[t]; } }
                bi = bj;
            }
        } else {
            // 行き詰まり: 間違い窓を 1 つ以上直す手(差し引き 0 以下でもよい)の中から 2 手先の最良を選ぶ
            vector<int> idx;
            for (int i = 0; i < (int)cs.size(); i++) {
                if (guard - lastMoved[cs[i].k] <= TABU) continue;
                if ((wrong & ~(cs[i].r ^ target)) == 0) continue;  // 直る窓がない
                idx.push_back(i);
            }
            if (idx.empty()) { for (int i = 0; i < (int)cs.size(); i++) idx.push_back(i); }
            shuffle(idx.begin(), idx.end(), rng);
            sort(idx.begin(), idx.end(), [&](int x, int y) { return popc(cs[x].r ^ target) < popc(cs[y].r ^ target); });
            int lim = min((int)idx.size(), LOOK2_LIMIT);
            int bb = 1e9; bi = idx[0];
            for (int t = 0; t < lim; t++) { int h2 = best2(cs[idx[t]]); if (h2 < bb) { bb = h2; bi = idx[t]; } }
        }
        Cand c = cs[bi];
        lastMoved[c.k] = guard;
        applyMove(c.k, c.d);
        moves.push_back({c.k, c.d});
    }
}

int main() {
    if (getenv("AHC_DESIGN")) DESIGN = atoi(getenv("AHC_DESIGN"));
    if (getenv("AHC_LOOK2")) LOOK2_LIMIT = atoi(getenv("AHC_LOOK2"));
    if (getenv("AHC_CELLS")) CELLS = atoi(getenv("AHC_CELLS"));
    if (getenv("AHC_TABU")) TABU = atoi(getenv("AHC_TABU"));
    if (getenv("AHC_THIRD")) THIRD = atoi(getenv("AHC_THIRD"));
    int n, k, p, r;
    if (scanf("%d %d %d %d", &n, &k, &p, &r) != 4) return 0;
    static char buf[128];
    for (int i = 0; i < P; i++) { scanf("%s", buf); A[i] = 0; for (int j = 0; j < N; j++) if (buf[j] == '1') A[i] |= 1ULL << j; }
    design();
    for (int i = 0; i < K; i++) {
        for (int j = 0; j < N; j++) { u64 b = 1ULL << j; buf[j] = !(cov[i] & b) ? '.' : (col[i] & b) ? '1' : '0'; }
        buf[N] = 0; puts(buf);
    }
    fflush(stdout);
    for (int i = 0; i < K; i++) stk[i] = i;
    rebuild();
    vector<pair<int,int>> mv;
    for (int q = 0; q < R; q++) {
        int a; if (scanf("%d", &a) != 1) return 0; if (a < 0) return 0;
        solveOrder(a, mv);
        printf("%d\n", (int)mv.size());
        for (auto& m : mv) printf("%d %d\n", m.first, m.second);
        fflush(stdout);
        totalMoves += mv.size();
    }
    fprintf(stderr, "design=%d moves=%lld (%.2f/order)\n", DESIGN, totalMoves, totalMoves / (double)R);
    return 0;
}

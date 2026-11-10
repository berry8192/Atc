// sim5: "mono economy" solver/simulator.
// Design: nb black multi-cell papers + nw white multi-cell papers (s cells each), no singles.
// Policy per order: greedy over clean moves (no damage), scored by fixes with penalties; 2-step lookahead; fallback peel.
// Usage: sim5 <infile> s seed [RR] ; env: PEN_RED (redundant cover penalty), PEN_TOP (penalty per extra top window), LOOK (0/1)
#include <bits/stdc++.h>
using namespace std;
static const int N = 64, K = 192, P = 256, R = 1024;

struct Design { vector<vector<int>> cells; vector<int> color; };
Design D;
int ord_[K], pos_[K];
vector<int> chain_[N];
int disp_[N];
array<int, N> tgt_;
double PEN_RED = 0.3, PEN_TOP = 0.0, PEN_DAM = 1.5; int LOOK = 1;
mt19937_64 rng(1);
long long stat_moves = 0, stat_fix = 0, stat_fallback = 0, stat_look = 0, stat_dam = 0;

void rebuild() {
    for (int i = 0; i < K; i++) pos_[ord_[i]] = i;
    for (int j = 0; j < N; j++) chain_[j].clear();
    for (int i = 0; i < K; i++) for (int c : D.cells[ord_[i]]) chain_[c].push_back(ord_[i]);
    for (int j = 0; j < N; j++) disp_[j] = chain_[j].empty() ? 0 : D.color[chain_[j][0]];
}
void applyMove(int k, int d) {
    int p = pos_[k];
    if (d < p) { for (int i = p; i > d; i--) ord_[i] = ord_[i - 1]; ord_[d] = k; }
    else { for (int i = p; i < d; i++) ord_[i] = ord_[i + 1]; ord_[d] = k; }
    rebuild();
}
int wrongCount() { int w = 0; for (int j = 0; j < N; j++) w += disp_[j] != tgt_[j]; return w; }

struct Cand { int k, d; int fix, dam, red; double score; };

void enumerate(vector<Cand>& out) {
    out.clear();
    for (int k = 0; k < K; k++) {
        auto& cells = D.cells[k]; if (cells.empty()) continue;
        bool vis = false; for (int c : cells) if (chain_[c][0] == k) { vis = true; break; }
        if (!vis) continue;
        int kap = D.color[k]; int pk = pos_[k];
        int m = cells.size();
        // for each cell: next paper (excluding k) post-removal position and colour
        vector<int> nxt(m), col2(m);
        vector<int> bps; bps.push_back(0); bps.push_back(K - 1);
        for (int i = 0; i < m; i++) {
            int c = cells[i]; int t = -1;
            for (int x : chain_[c]) if (x != k) { t = x; break; }
            if (t < 0) { nxt[i] = K; col2[i] = 0; }
            else { nxt[i] = pos_[t] - (pos_[t] > pk); col2[i] = D.color[t]; bps.push_back(nxt[i]); bps.push_back(nxt[i] + 1); }
        }
        sort(bps.begin(), bps.end()); bps.erase(unique(bps.begin(), bps.end()), bps.end());
        for (int d : bps) {
            if (d < 0 || d > K - 1 || d == pk) continue;
            int fix = 0, dam = 0, red = 0, tops = 0;
            for (int i = 0; i < m; i++) {
                int c = cells[i]; bool cov = d <= nxt[i];
                int newc = cov ? kap : col2[i]; int oldc = disp_[c];
                if (newc != oldc) { if (newc == tgt_[c]) fix++; else dam++; }
                if (cov) { tops++; if (col2[i] == kap) red++; }
            }
            Cand cd; cd.k = k; cd.d = d; cd.fix = fix; cd.dam = dam; cd.red = red;
            cd.score = fix - PEN_DAM * dam - PEN_RED * red - PEN_TOP * max(0, tops - 1);
            out.push_back(cd);
        }
    }
}

int processOrder() {
    int moves = 0;
    vector<Cand> cands, c2;
    while (true) {
        int w = wrongCount(); if (w == 0) break;
        if (moves > 2 * K - 2) return -1;
        enumerate(cands);
        // best clean move with fix>0
        const Cand* best = nullptr;
        for (auto& c : cands) if (c.dam == 0 && c.fix > 0) { if (!best || c.score > best->score + 1e-9 || (fabs(c.score - best->score) < 1e-9 && (rng() & 1))) best = &c; }
        if (best) { stat_fix += best->fix; stat_moves++; applyMove(best->k, best->d); moves++; continue; }
        // allow damage if net positive
        for (auto& c : cands) if (c.fix - c.dam > 0) { if (!best || c.score > best->score + 1e-9) best = &c; }
        if (best) { stat_fix += best->fix - best->dam; stat_dam += best->dam; stat_moves++; applyMove(best->k, best->d); moves++; continue; }
        if (LOOK) {
            stat_look++;
            // 2-step: try candidates with fix-dam >= -1, then best follow-up
            int saved[K]; memcpy(saved, ord_, sizeof(saved));
            double bestS = -1e18; Cand first{}; bool found = false;
            for (auto& c : cands) {
                if (c.fix - c.dam < -1) continue;
                applyMove(c.k, c.d);
                enumerate(c2);
                for (auto& e : c2) { int net = (c.fix - c.dam) + (e.fix - e.dam); if (net > 0) { double s = net - 0.3 * (c.red + e.red); if (s > bestS) { bestS = s; first = c; found = true; } } }
                memcpy(ord_, saved, sizeof(saved)); rebuild();
            }
            if (found) { stat_fix += first.fix - first.dam; stat_dam += first.dam; stat_moves++; applyMove(first.k, first.d); moves++; continue; }
        }
        // fallback: peel top of a wrong window to bottom
        stat_fallback++; stat_moves++;
        int jw = -1; for (int j = 0; j < N; j++) if (disp_[j] != tgt_[j]) { jw = j; break; }
        int k = chain_[jw][0]; applyMove(k, K - 1); moves++;
    }
    return moves;
}

Design makeMono(int s, int seed, int nb, int nw) {
    mt19937 rg(seed); Design d; d.cells.assign(K, {}); d.color.assign(K, 0);
    for (int k = 0; k < nb + nw; k++) {
        vector<int> w(N); iota(w.begin(), w.end(), 0); shuffle(w.begin(), w.end(), rg);
        d.cells[k].assign(w.begin(), w.begin() + s); sort(d.cells[k].begin(), d.cells[k].end());
        d.color[k] = k < nb ? 1 : 0;
    }
    // repair: every window needs both colours
    for (int j = 0; j < N; j++) for (int col = 0; col < 2; col++) {
        bool ok = false; for (int k = 0; k < nb + nw; k++) if (d.color[k] == col) for (int c : d.cells[k]) if (c == j) ok = true;
        if (!ok) for (int k = 0; k < nb + nw; k++) if (d.color[k] == col && !count(d.cells[k].begin(), d.cells[k].end(), j)) { d.cells[k].push_back(j); sort(d.cells[k].begin(), d.cells[k].end()); break; }
    }
    return d;
}


// product-aware cell assignment: local search maximising sum over papers of #products uniformly coloured (paper colour) on its cells,
// with a balance penalty keeping each window covered by ~equal numbers of papers per colour.
vector<unsigned long long> PM; // product masks (bit j = 1 iff black at window j)
double awareObjective(const Design& d, int nb, int nw, int s) {
    double obj = 0;
    for (int k = 0; k < nb + nw; k++) {
        unsigned long long S = 0; for (int c : d.cells[k]) S |= 1ULL << c;
        int cnt = 0, cnt1 = 0;
        for (auto m : PM) { unsigned long long a = d.color[k] ? (m & S) : (~m & S); int ag = __builtin_popcountll(a); if (ag == (int)d.cells[k].size()) cnt++; else if (ag == (int)d.cells[k].size() - 1) cnt1++; }
        obj += cnt + 0.25 * cnt1;
    }
    // balance penalty
    int cov[2][N] = {}; for (int k = 0; k < nb + nw; k++) for (int c : d.cells[k]) cov[d.color[k]][c]++;
    double target1 = nb * (double)s / N, target0 = nw * (double)s / N;
    for (int j = 0; j < N; j++) { obj -= 2.0 * fabs(cov[1][j] - target1); obj -= 2.0 * fabs(cov[0][j] - target0); if (cov[1][j] == 0 || cov[0][j] == 0) obj -= 1000; }
    return obj;
}
void optimizeAware(Design& d, int nb, int nw, int s, int iters, int seed) {
    mt19937 rg(seed + 777);
    double cur = awareObjective(d, nb, nw, s);
    for (int it = 0; it < iters; it++) {
        int k = rg() % (nb + nw); int i = rg() % d.cells[k].size(); int nc = rg() % N;
        if (count(d.cells[k].begin(), d.cells[k].end(), nc)) continue;
        int old = d.cells[k][i]; d.cells[k][i] = nc;
        double nv = awareObjective(d, nb, nw, s);
        if (nv >= cur) { cur = nv; } else { d.cells[k][i] = old; }
    }
    for (int k = 0; k < nb + nw; k++) sort(d.cells[k].begin(), d.cells[k].end());
    fprintf(stderr, "aware objective %.1f\n", cur);
}

int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "usage: sim5 <infile> s seed [RR]\n"); return 1; }
    ifstream in(argv[1]); int n, k, p, r; in >> n >> k >> p >> r;
    vector<string> A(P); for (auto& s : A) in >> s; vector<int> ordv(R); for (auto& x : ordv) in >> x;
    int s = atoi(argv[2]), seed = atoi(argv[3]); int RR = argc > 4 ? atoi(argv[4]) : R;
    if (getenv("PEN_RED")) PEN_RED = atof(getenv("PEN_RED"));
    if (getenv("PEN_TOP")) PEN_TOP = atof(getenv("PEN_TOP"));
    if (getenv("PEN_DAM")) PEN_DAM = atof(getenv("PEN_DAM"));
    if (getenv("LOOK")) LOOK = atoi(getenv("LOOK"));
    int nb = getenv("NB") ? atoi(getenv("NB")) : 96, nw = getenv("NW") ? atoi(getenv("NW")) : 96;
    D = makeMono(s, seed, nb, nw);
    if (getenv("ACC")) {
        int sa = atoi(getenv("ACC")); mt19937 rg(seed);
        D.cells.assign(K, {}); D.color.assign(K, 0);
        for (int j = 0; j < N; j++) { D.cells[j] = {j}; D.color[j] = 1; D.cells[64 + j] = {j}; D.color[64 + j] = 0; }
        for (int k = 128; k < 192; k++) { vector<int> w(N); iota(w.begin(), w.end(), 0); shuffle(w.begin(), w.end(), rg); D.cells[k].assign(w.begin(), w.begin() + sa); sort(D.cells[k].begin(), D.cells[k].end()); D.color[k] = (k < 160) ? 1 : 0; }
        nb = 96; nw = 96;
    }
    if (getenv("TRIV")) { D.cells.assign(K, {}); D.color.assign(K, 0); for (int j = 0; j < N; j++) { D.cells[j] = {j}; D.color[j] = 1; D.cells[64 + j] = {j}; D.color[64 + j] = 0; } nb = 64; nw = 64; }
    if (getenv("AWARE")) { PM.assign(P, 0); for (int v = 0; v < P; v++) for (int j = 0; j < N; j++) if (A[v][j] == '1') PM[v] |= 1ULL << j; optimizeAware(D, nb, nw, s, atoi(getenv("AWARE")), seed); }
    if (getenv("ACC")) { int idx = 0; for (int c = 0; c < N; c++) { ord_[idx++] = c; ord_[idx++] = 64 + c; for (int k = 128; k < 192; k++) if (D.cells[k][0] == c) ord_[idx++] = k; } rebuild(); }
    else { vector<int> bl, wh, rest; for (int i = 0; i < K; i++) { if (D.cells[i].empty()) rest.push_back(i); else if (D.color[i]) bl.push_back(i); else wh.push_back(i); }
      int idx = 0; size_t a = 0, b = 0; while (a < bl.size() || b < wh.size()) { if (a < bl.size()) ord_[idx++] = bl[a++]; if (b < wh.size()) ord_[idx++] = wh[b++]; } for (int x : rest) ord_[idx++] = x; }
    rebuild();
    long long tot = 0; int fail = 0;
    for (int t = 0; t < RR; t++) {
        for (int j = 0; j < N; j++) tgt_[j] = A[ordv[t]][j] - '0';
        long long fb0 = stat_fallback, dm0 = stat_dam;
        int m = processOrder(); if (m < 0) { fail++; m = 2 * K; } tot += m;
        if (getenv("DIAG")) { int vis = 0, tops = 0; int cnt[K] = {}; for (int j = 0; j < N; j++) cnt[chain_[j][0]]++; for (int q = 0; q < K; q++) if (cnt[q]) { vis++; tops += cnt[q]; }
            fprintf(stderr, "order %d moves %d fallbacks %lld dam %lld visible %d tops/vis %.2f\n", t, m, stat_fallback - fb0, stat_dam - dm0, vis, tops / (double)max(1, vis)); }
    }
    printf("mono s=%d seed=%d nb=%d nw=%d PEN_RED=%.2f PEN_TOP=%.2f moves/order=%.3f fails=%d fallbacks=%lld look=%lld dam=%lld fix/move=%.3f\n",
        s, seed, nb, nw, PEN_RED, PEN_TOP, tot / (double)RR, fail, stat_fallback, stat_look, stat_dam, stat_moves ? stat_fix / (double)stat_moves : 0.0);
}

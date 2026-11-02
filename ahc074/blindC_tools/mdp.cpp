// Exact average-cost MDP for a small channel: w windows, n papers (strings over {0,1,.}).
// State = stack order (permutation). Each order: uniform random target over 2^w patterns.
// Policy may make any sequence of legal moves (visible paper -> any depth), must end with display == target.
// Computes optimal long-run average moves per order via relative value iteration.
// Usage: mdp w paper1 paper2 ... ; or mdp -enum w n (enumerate all multisets of n papers, print best)
#include <bits/stdc++.h>
using namespace std;

int W; int NP;
vector<string> paper;
vector<vector<int>> perms; // all permutations
unordered_map<long long, int> permIndex;
long long encode(const vector<int>& p) { long long c = 0; for (int x : p) c = c * 16 + x; return c; }

int displayOf(const vector<int>& ord, int& visMask) {
    int disp = 0; visMask = 0;
    for (int j = 0; j < W; j++) {
        for (int k : ord) { char ch = paper[k][j]; if (ch != '.') { if (ch == '1') disp |= 1 << j; visMask |= 1 << k; break; } }
    }
    return disp;
}

struct Res { double avg; };
vector<vector<double>> Qstore; vector<int> dispStore; vector<vector<int>> succStore; vector<double> Vstore;
Res solve(bool verbose = false, bool keep = false) {
    int S = perms.size();
    vector<int> disp(S), vis(S);
    vector<vector<int>> succ(S); // successor states by one move
    for (int s = 0; s < S; s++) {
        disp[s] = displayOf(perms[s], vis[s]);
        auto& o = perms[s];
        set<int> out;
        for (int i = 0; i < NP; i++) {
            int k = o[i]; if (!(vis[s] >> k & 1)) continue;
            vector<int> rest = o; rest.erase(rest.begin() + i);
            for (int d = 0; d < NP; d++) {
                if (d == i) continue;
                vector<int> nw = rest; nw.insert(nw.begin() + d, k);
                out.insert(permIndex[encode(nw)]);
            }
        }
        succ[s].assign(out.begin(), out.end());
    }
    vector<vector<int>> pred(S);
    for (int s = 0; s < S; s++) for (int t : succ[s]) pred[t].push_back(s);
    int T = 1 << W;
    vector<double> V(S, 0.0), Vn(S);
    double g = 0;
    vector<double> Q(S);
    for (int it = 0; it < 500; it++) {
        fill(Vn.begin(), Vn.end(), 0.0);
        for (int t = 0; t < T; t++) {
            // Q(s) = min( V(s) if disp==t, 1 + min_succ Q ) : Dijkstra from terminals (edge cost 1), backward over pred
            fill(Q.begin(), Q.end(), 1e18);
            priority_queue<pair<double,int>, vector<pair<double,int>>, greater<>> pq;
            for (int s = 0; s < S; s++) if (disp[s] == t) { Q[s] = V[s]; pq.push({Q[s], s}); }
            while (!pq.empty()) {
                auto [q, s] = pq.top(); pq.pop(); if (q > Q[s]) continue;
                for (int p : pred[s]) if (Q[p] > q + 1) { Q[p] = q + 1; pq.push({Q[p], p}); }
            }
            for (int s = 0; s < S; s++) Vn[s] += Q[s] / T;
        }
        // relative value iteration: subtract Vn[0]
        g = Vn[0] - V[0];
        double maxd = 0, mind = 1e18;
        for (int s = 0; s < S; s++) { double d = Vn[s] - V[s]; maxd = max(maxd, d); mind = min(mind, d); }
        double ref = Vn[0];
        for (int s = 0; s < S; s++) V[s] = Vn[s] - ref;
        if (maxd - mind < 1e-7) { if (verbose) fprintf(stderr, "converged it=%d g=%.6f\n", it, g);
            if (keep) { Qstore.assign(T, vector<double>(S)); dispStore = disp; succStore = succ; Vstore = V;
                for (int t = 0; t < T; t++) { fill(Q.begin(), Q.end(), 1e18);
                    priority_queue<pair<double,int>, vector<pair<double,int>>, greater<>> pq;
                    for (int s2 = 0; s2 < S; s2++) if (disp[s2] == t) { Q[s2] = V[s2]; pq.push({Q[s2], s2}); }
                    while (!pq.empty()) { auto [q, s2] = pq.top(); pq.pop(); if (q > Q[s2]) continue; for (int p2 : pred[s2]) if (Q[p2] > q + 1) { Q[p2] = q + 1; pq.push({Q[p2], p2}); } }
                    Qstore[t] = Q; } }
            break; }
        if (it == 499 && verbose) fprintf(stderr, "not converged: span %.6f\n", maxd - mind);
        g = (maxd + mind) / 2;
    }
    return {g};
}

void buildPerms() {
    perms.clear(); permIndex.clear();
    vector<int> p(NP); iota(p.begin(), p.end(), 0);
    do { permIndex[encode(p)] = perms.size(); perms.push_back(p); } while (next_permutation(p.begin(), p.end()));
}

int main(int argc, char** argv) {
    if (argc >= 3 && string(argv[1]) == "-enum") {
        W = atoi(argv[2]); int n = atoi(argv[3]);
        // all nonempty papers over {0,1,.}^W
        vector<string> all;
        int tot = 1; for (int i = 0; i < W; i++) tot *= 3;
        for (int c = 1; c < tot; c++) { string s(W, '.'); int x = c; for (int i = 0; i < W; i++) { int d = x % 3; x /= 3; s[i] = d == 0 ? '.' : (d == 1 ? '0' : '1'); } all.push_back(s); }
        // enumerate multisets of size n (combinations with repetition)
        int m = all.size();
        vector<int> idx(n, 0);
        vector<pair<double, vector<string>>> results;
        NP = n; buildPerms();
        long long cnt = 0;
        function<void(int,int)> rec = [&](int pos, int start) {
            if (pos == n) {
                paper.clear(); for (int i : idx) paper.push_back(all[i]);
                // quick feasibility: every window must have both colors somewhere
                for (int j = 0; j < W; j++) { bool h0 = false, h1 = false; for (auto& s : paper) { if (s[j] == '0') h0 = true; if (s[j] == '1') h1 = true; } if (!h0 || !h1) return; }
                Res r = solve();
                results.push_back({r.avg, paper}); cnt++;
                return;
            }
            for (int i = start; i < m; i++) { idx[pos] = i; rec(pos + 1, i); }
        };
        rec(0, 0);
        sort(results.begin(), results.end(), [](auto& a, auto& b){ return a.first < b.first; });
        printf("evaluated %lld designs\n", cnt);
        for (int i = 0; i < min<int>(15, results.size()); i++) {
            printf("%.4f :", results[i].first); for (auto& s : results[i].second) printf(" %s", s.c_str()); printf("\n");
        }
        return 0;
    }
    if (argc >= 4 && string(argv[1]) == "-enumb") {
        // base = W black singles; extras = multisets of e full-support patterns over {0,1}^W (optionally with holes if argv[4]=="h")
        W = atoi(argv[2]); int e = atoi(argv[3]); bool holes = argc > 4 && string(argv[4]) == "h";
        vector<string> all;
        if (!holes) { for (int c = 0; c < (1 << W); c++) { string s(W, '0'); for (int i = 0; i < W; i++) if (c >> i & 1) s[i] = '1'; all.push_back(s); } }
        else { int tot = 1; for (int i = 0; i < W; i++) tot *= 3; for (int c = 1; c < tot; c++) { string s(W, '.'); int x = c; for (int i = 0; i < W; i++) { int d = x % 3; x /= 3; s[i] = d == 0 ? '.' : (d == 1 ? '0' : '1'); } all.push_back(s); } }
        vector<string> base; for (int i = 0; i < W; i++) { string s(W, '.'); s[i] = '1'; base.push_back(s); }
        NP = W + e; buildPerms();
        int m = all.size(); vector<int> idx(e, 0); vector<pair<double, vector<string>>> results;
        function<void(int,int)> rec = [&](int pos, int start) {
            if (pos == e) { paper = base; for (int i : idx) paper.push_back(all[i]);
                for (int j = 0; j < W; j++) { bool h0 = false; for (auto& s : paper) if (s[j] == '0') h0 = true; if (!h0) return; }
                Res r = solve(); results.push_back({r.avg, paper});
                printf("%.5f :", r.avg); for (int i : idx) printf(" %s", all[i].c_str()); printf("\n"); fflush(stdout); return; }
            for (int i = start; i < m; i++) { idx[pos] = i; rec(pos + 1, i); }
        };
        rec(0, 0);
        sort(results.begin(), results.end(), [](auto& a, auto& b){ return a.first < b.first; });
        printf("BEST:\n"); for (int i = 0; i < min<int>(10, results.size()); i++) { printf("%.5f :", results[i].first); for (auto& s : results[i].second) printf(" %s", s.c_str()); printf("\n"); }
        return 0;
    }
    if (argc >= 4 && string(argv[1]) == "-enumx") {
        // singles + e extras (multisets over all nonempty papers)
        W = atoi(argv[2]); int e = atoi(argv[3]);
        vector<string> all; int tot = 1; for (int i = 0; i < W; i++) tot *= 3;
        for (int c = 1; c < tot; c++) { string s(W, '.'); int x = c; for (int i = 0; i < W; i++) { int d = x % 3; x /= 3; s[i] = d == 0 ? '.' : (d == 1 ? '0' : '1'); } all.push_back(s); }
        vector<string> base; for (int i = 0; i < W; i++) { string s(W, '.'); s[i] = '1'; base.push_back(s); s[i] = '0'; base.push_back(s); }
        NP = 2 * W + e; buildPerms();
        int m = all.size(); vector<int> idx(e, 0); vector<pair<double, vector<string>>> results;
        function<void(int,int)> rec = [&](int pos, int start) {
            if (pos == e) { paper = base; for (int i : idx) paper.push_back(all[i]); Res r = solve(); results.push_back({r.avg, paper});
                printf("%.5f :", r.avg); for (int i : idx) printf(" %s", all[i].c_str()); printf("\n"); fflush(stdout); return; }
            for (int i = start; i < m; i++) { idx[pos] = i; rec(pos + 1, i); }
        };
        rec(0, 0);
        sort(results.begin(), results.end(), [](auto& a, auto& b){ return a.first < b.first; });
        printf("BEST:\n"); for (int i = 0; i < min<int>(10, results.size()); i++) { printf("%.5f :", results[i].first); for (auto& s : results[i].second) printf(" %s", s.c_str()); printf("\n"); }
        return 0;
    }
    bool simulate = false;
    int ai = 1; if (string(argv[1]) == "-sim") { simulate = true; ai = 2; }
    W = atoi(argv[ai]);
    for (int i = ai + 1; i < argc; i++) paper.push_back(argv[i]);
    NP = paper.size(); buildPerms();
    Res r = solve(true, simulate);
    printf("avg moves/order = %.5f  (per window %.5f)\n", r.avg, r.avg / W);
    if (simulate) {
        // follow optimal policy on random targets; log move statistics
        mt19937 rng(7); int T = 1 << W; int s = 0; long long moves = 0, orders = 200000;
        map<string, long long> stat; // key: paper pattern, "vis before -> vis after", dh
        auto visOf = [&](int st, int k) { int vm; displayOf(perms[st], vm); return (vm >> k) & 1; };
        auto visWins = [&](int st, int k) { string r; auto& o = perms[st]; for (int j = 0; j < W; j++) { for (int x : o) { if (paper[x][j] != '.') { r += (x == k ? '1' : '0'); break; } } } return r; };
        for (long long it = 0; it < orders; it++) {
            int t = rng() % T;
            while (true) {
                double cur = Qstore[t][s];
                if (dispStore[s] == t && fabs(cur - Vstore[s]) < 1e-9) break;
                // pick successor with 1 + Q == cur
                int best = -1;
                for (int s2 : succStore[s]) if (fabs(1 + Qstore[t][s2] - cur) < 1e-9) { best = s2; break; }
                if (best < 0) { fprintf(stderr, "policy error\n"); return 1; }
                // identify moved paper
                int k = -1; for (int i = 0; i < NP; i++) if (perms[s][i] != perms[best][i]) { // first differing position
                    // moved paper is the one whose relative order changed w.r.t. all others: find x such that removing x from both gives same sequence
                    for (int c = 0; c < NP; c++) { vector<int> a, b; for (int y : perms[s]) if (y != c) a.push_back(y); for (int y : perms[best]) if (y != c) b.push_back(y); if (a == b) { k = c; break; } }
                    break; }
                int hb = __builtin_popcount(dispStore[s] ^ t), ha = __builtin_popcount(dispStore[best] ^ t);
                string key = paper[k] + " vis " + visWins(s, k) + "->" + visWins(best, k) + " dh=" + to_string(ha - hb);
                stat[key]++; moves++; s = best;
            }
        }
        printf("sim avg moves/order = %.4f\n", moves / (double)orders);
        vector<pair<long long, string>> v; for (auto& [k2, c] : stat) v.push_back({c, k2}); sort(v.rbegin(), v.rend());
        for (int i = 0; i < min<int>(30, v.size()); i++) printf("%7lld  %s\n", v[i].first, v[i].second.c_str());
    }
}

// Prototype solver for AHC074: 16 independent blocks of 4 windows, each block uses 6 papers:
//   4 black singles + white full sheet (0000) + handle sheet (1000).
// Per block, the exact optimal (average-cost) policy is computed at runtime by relative value iteration
// over the 720 stack orders of the block's 6 papers. Blocks never interact (holes elsewhere).
#include <bits/stdc++.h>
using namespace std;

static const int N = 64, K = 192, P = 256, R = 1024;
static const int W = 4, NP = 6; // block width and papers per block
vector<string> lpaper = {"1...", ".1..", "..1.", "...1", "0000", "1000"};

vector<vector<int>> perms; map<vector<int>, int> permIndex;
vector<int> dispS, visS; vector<vector<pair<int,pair<int,int>>>> succ; // (state, (k,d))
vector<vector<int>> policyMove; // [t][s] -> index into succ[s] or -1 (stay)

int displayOf(const vector<int>& ord, int& visMask) {
    int disp = 0; visMask = 0;
    for (int j = 0; j < W; j++) for (int k : ord) { char ch = lpaper[k][j]; if (ch != '.') { if (ch == '1') disp |= 1 << j; visMask |= 1 << k; break; } }
    return disp;
}

void solveMDP() {
    vector<int> p(NP); iota(p.begin(), p.end(), 0);
    do { permIndex[p] = perms.size(); perms.push_back(p); } while (next_permutation(p.begin(), p.end()));
    int S = perms.size(); dispS.resize(S); visS.resize(S); succ.resize(S);
    for (int s = 0; s < S; s++) {
        dispS[s] = displayOf(perms[s], visS[s]);
        auto& o = perms[s];
        for (int i = 0; i < NP; i++) { int k = o[i]; if (!(visS[s] >> k & 1)) continue;
            vector<int> rest = o; rest.erase(rest.begin() + i);
            for (int d = 0; d < NP; d++) { if (d == i) continue; vector<int> nw = rest; nw.insert(nw.begin() + d, k); succ[s].push_back({permIndex[nw], {k, d}}); } }
    }
    vector<vector<int>> pred(S); for (int s = 0; s < S; s++) for (auto& e : succ[s]) pred[e.first].push_back(s);
    int T = 1 << W; vector<double> V(S, 0.0), Vn(S), Q(S);
    vector<vector<double>> Qall(T, vector<double>(S));
    for (int it = 0; it < 1000; it++) {
        fill(Vn.begin(), Vn.end(), 0.0);
        for (int t = 0; t < T; t++) {
            fill(Q.begin(), Q.end(), 1e18);
            priority_queue<pair<double,int>, vector<pair<double,int>>, greater<>> pq;
            for (int s = 0; s < S; s++) if (dispS[s] == t) { Q[s] = V[s]; pq.push({Q[s], s}); }
            while (!pq.empty()) { auto [q, s] = pq.top(); pq.pop(); if (q > Q[s]) continue; for (int pr : pred[s]) if (Q[pr] > q + 1) { Q[pr] = q + 1; pq.push({Q[pr], pr}); } }
            Qall[t] = Q; for (int s = 0; s < S; s++) Vn[s] += Q[s] / T;
        }
        double maxd = -1e18, mind = 1e18; for (int s = 0; s < S; s++) { double d = Vn[s] - V[s]; maxd = max(maxd, d); mind = min(mind, d); }
        double ref = Vn[0]; for (int s = 0; s < S; s++) V[s] = Vn[s] - ref;
        if (maxd - mind < 1e-9) break;
    }
    // extract policy: for (t, s): if disp==t and Q==V -> stay; else pick successor with 1+Q[succ]==Q[s]
    policyMove.assign(T, vector<int>(S, -1));
    for (int t = 0; t < T; t++) for (int s = 0; s < S; s++) {
        if (dispS[s] == t && fabs(Qall[t][s] - V[s]) < 1e-7) { policyMove[t][s] = -1; continue; }
        int bi = -1; for (int i = 0; i < (int)succ[s].size(); i++) if (fabs(1 + Qall[t][succ[s][i].first] - Qall[t][s]) < 1e-7) { bi = i; break; }
        policyMove[t][s] = bi; // -1 should not happen for reachable targets
    }
}

int main() {
    int n, k, p, r; if (scanf("%d %d %d %d", &n, &k, &p, &r) != 4) return 0;
    vector<string> A(P); char buf[80]; for (int i = 0; i < P; i++) { scanf("%s", buf); A[i] = buf; }
    // design
    vector<string> S(K, string(N, '.'));
    for (int b = 0; b < 16; b++) for (int i = 0; i < NP; i++) for (int j = 0; j < W; j++) S[b * NP + i][b * W + j] = lpaper[i][j];
    for (auto& s : S) puts(s.c_str()); fflush(stdout);
    solveMDP();
    vector<int> order(K); iota(order.begin(), order.end(), 0); // global stack, top first
    for (int t = 0; t < R; t++) {
        int a; if (scanf("%d", &a) != 1) return 0; if (a < 0) return 0;
        vector<pair<int,int>> moves;
        for (int b = 0; b < 16; b++) {
            int tgt = 0; for (int j = 0; j < W; j++) if (A[a][b * W + j] == '1') tgt |= 1 << j;
            while (true) {
                // local state
                vector<int> loc; for (int x : order) if (x / NP == b) loc.push_back(x % NP);
                int s = permIndex[loc]; int mi = policyMove[tgt][s];
                if (mi < 0) break;
                auto [ns, kd] = succ[s][mi]; int lk = kd.first, ld = kd.second; int gk = b * NP + lk;
                // apply globally: remove gk, insert so that it has exactly ld block papers above it
                order.erase(find(order.begin(), order.end(), gk));
                int cnt = 0, gd = order.size();
                for (int i = 0; i < (int)order.size(); i++) { if (order[i] / NP == b) { if (cnt == ld) { gd = i; break; } cnt++; } }
                order.insert(order.begin() + gd, gk);
                moves.push_back({gk, gd});
            }
        }
        printf("%d\n", (int)moves.size()); for (auto& m : moves) printf("%d %d\n", m.first, m.second); fflush(stdout);
    }
    return 0;
}

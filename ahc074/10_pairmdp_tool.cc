// オフライン道具（提出用ではない）: b窓・m枚の独立ブロックを全設計総当たりし、平均コストMDPを厳密に解く。使い方: ./a.out 2 6
// exact average-cost MDP for a tiny isolated block (b windows, m papers), all designs enumerated
#include <bits/stdc++.h>
using namespace std;
int B, M;
vector<pair<int,int>> types; // (supp, col)
int disp_of(const vector<int>& o, const vector<pair<int,int>>& pc) {
    int cov = 0, d = 0;
    for (int i : o) { int s = pc[i].first; int nw = s & ~cov; d |= pc[i].second & nw; cov |= s; }
    return d;
}
int main(int argc, char** argv) {
    B = atoi(argv[1]); M = atoi(argv[2]);
    int full = (1 << B) - 1;
    for (int s = 1; s <= full; s++) for (int c = 0; c <= full; c++) if ((c & ~s) == 0) types.push_back({s, c});
    int T = types.size();
    // enumerate multisets of size M
    vector<int> sel(M, 0);
    // all permutations of M items
    vector<vector<int>> perms; vector<int> p(M); iota(p.begin(), p.end(), 0);
    do perms.push_back(p); while (next_permutation(p.begin(), p.end()));
    int S = perms.size();
    map<vector<int>, int> pid;
    for (int i = 0; i < S; i++) pid[perms[i]] = i;
    double best = 1e9; vector<int> bestsel;
    vector<pair<double, vector<int>>> results;
    function<void(int,int)> rec = [&](int pos, int start) {
        if (pos == M) {
            vector<pair<int,int>> pc(M);
            for (int i = 0; i < M; i++) pc[i] = types[sel[i]];
            // each window must be able to show both colors: need some paper with black there (white via none? white shows if no cover - impossible if covered); just require both colors present
            for (int w = 0; w < B; w++) {
                bool hb = false, hw = false;
                for (auto& q : pc) if (q.first >> w & 1) { if (q.second >> w & 1) hb = true; else hw = true; }
                if (!hb || !hw) return;
            }
            // graph
            vector<int> dsp(S);
            for (int i = 0; i < S; i++) dsp[i] = disp_of(perms[i], pc);
            vector<vector<int>> adj(S);
            for (int i = 0; i < S; i++) {
                const auto& o = perms[i];
                int cov = 0;
                for (int x = 0; x < M; x++) {
                    int q = o[x];
                    bool vis = (pc[q].first & ~cov) != 0;
                    cov |= pc[q].first;
                    if (!vis) continue;
                    vector<int> rest; for (int y = 0; y < M; y++) if (y != x) rest.push_back(o[y]);
                    for (int d = 0; d < M; d++) {
                        if (d == x) continue;
                        vector<int> no = rest; no.insert(no.begin() + d, q);
                        adj[i].push_back(pid[no]);
                    }
                }
            }
            // all pairs BFS
            vector<vector<unsigned char>> dist(S, vector<unsigned char>(S, 255));
            for (int s = 0; s < S; s++) {
                auto& dd = dist[s]; deque<int> dq; dd[s] = 0; dq.push_back(s);
                while (!dq.empty()) { int u = dq.front(); dq.pop_front(); for (int v : adj[u]) if (dd[v] == 255) { dd[v] = dd[u] + 1; dq.push_back(v); } }
            }
            // check reachability of all patterns
            vector<double> h(S, 0), nh(S);
            vector<vector<int>> grp(full + 1);
            for (int t = 0; t < S; t++) grp[dsp[t]].push_back(t);
            double g = 0;
            for (int it = 0; it < 30; it++) {
                for (int s = 0; s < S; s++) {
                    double tot = 0;
                    for (int y = 0; y <= full; y++) {
                        double bb = 1e9;
                        for (int t : grp[y]) if (dist[s][t] != 255) bb = min(bb, dist[s][t] + h[t]);
                        tot += bb;
                    }
                    nh[s] = tot / (full + 1);
                }
                double mn = *min_element(nh.begin(), nh.end());
                // relative: g approx = nh[ref] - h[ref]
                g = nh[0] - h[0];
                for (int s = 0; s < S; s++) h[s] = nh[s] - mn;
            }
            if (g < 1e8) results.push_back({g, sel});
            if (g < best) { best = g; bestsel = sel; }
            return;
        }
        for (int t = start; t < T; t++) { sel[pos] = t; rec(pos + 1, t); }
    };
    rec(0, 0);
    sort(results.begin(), results.end());
    for (int r = 0; r < min(10, (int)results.size()); r++) {
        printf("g=%.4f per-window=%.4f :", results[r].first, results[r].first / B);
        for (int t : results[r].second) {
            printf(" ");
            for (int w = 0; w < B; w++) printf("%c", (types[t].first >> w & 1) ? ((types[t].second >> w & 1) ? '1' : '0') : '.');
        }
        printf("\n");
    }
}

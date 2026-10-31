// N2 ブロック分解の机上評価ツール（オフライン実験用、提出物ではない）
//
// g 窓のブロックに m 枚の紙（模様はブロック内のみ）を割り当てたとき、
// 次のブロック模様が 2^g 通りから一様ランダムに来る想定での「1注文あたりの平均操作数 λ」を
// 平均コスト MDP（相対価値反復）で厳密に求める。
//   状態 = m 枚の重ね順（順列）。操作 = 見えている紙を任意の位置へ移す（コスト1）
//   V(s) + λ = E_Y[ min_{s': disp(s')=Y} dist(s, s') + V(s') ]
//
// 使い方:
//   block_mdp eval g pat1 pat2 ...      設計を1つ評価（pat は "01." の長さ g 文字列）
//   block_mdp exhaust g m               全設計（紙の種類の多重集合）を総当たり（g=2 向け）
//   block_mdp search g m iters seed     局所探索（g=3,4 向け）
#include <bits/stdc++.h>
using namespace std;

struct Design {
    int g, m;
    vector<string> pat;
};

struct Result {
    double lambda;
    int states;
};

// 順列 <-> 番号（m <= 10）
struct PermIndex {
    int m;
    vector<int> fact;
    explicit PermIndex(int m) : m(m), fact(m + 1, 1) {
        for (int i = 1; i <= m; i++) fact[i] = fact[i - 1] * i;
    }
    int rank(const vector<int>& p) const {
        int r = 0;
        for (int i = 0; i < m; i++) {
            int c = 0;
            for (int j = i + 1; j < m; j++) if (p[j] < p[i]) c++;
            r += c * fact[m - 1 - i];
        }
        return r;
    }
    vector<int> unrank(int r) const {
        vector<int> avail(m), p(m);
        iota(avail.begin(), avail.end(), 0);
        for (int i = 0; i < m; i++) {
            int f = fact[m - 1 - i], c = r / f;
            r %= f;
            p[i] = avail[c];
            avail.erase(avail.begin() + c);
        }
        return p;
    }
};

Result evaluate(const Design& D, int maxIter = 400, double eps = 1e-9, bool verbose = false) {
    int g = D.g, m = D.m, P = 1 << g;
    PermIndex pi(m);
    int S = pi.fact[m];
    vector<int> disp(S);
    vector<vector<int>> radj(S);  // 逆辺
    for (int s = 0; s < S; s++) {
        auto p = pi.unrank(s);
        int d = 0;
        vector<int> top(g, -1);
        for (int w = 0; w < g; w++) {
            for (int i = 0; i < m; i++) {
                char c = D.pat[p[i]][w];
                if (c != '.') {
                    top[w] = i;
                    if (c == '1') d |= 1 << w;
                    break;
                }
            }
        }
        disp[s] = d;
        vector<bool> vis(m, false);
        for (int w = 0; w < g; w++) if (top[w] >= 0) vis[top[w]] = true;
        for (int i = 0; i < m; i++) {
            if (!vis[i]) continue;
            for (int q = 0; q < m; q++) {
                if (q == i) continue;
                auto np = p;
                int k = np[i];
                np.erase(np.begin() + i);
                np.insert(np.begin() + q, k);
                int t = pi.rank(np);
                radj[t].push_back(s);
            }
        }
    }
    for (auto& v : radj) {
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
    }
    // 各模様が表示可能か
    vector<int> cnt(P, 0);
    for (int s = 0; s < S; s++) cnt[disp[s]]++;
    for (int y = 0; y < P; y++) if (!cnt[y]) return {1e18, S};

    vector<double> V(S, 0.0), NV(S), DY(S);
    double lambda = 0;
    for (int it = 0; it < maxIter; it++) {
        fill(NV.begin(), NV.end(), 0.0);
        for (int y = 0; y < P; y++) {
            // 多始点 Dijkstra（単位辺、始点の初期値 V(s')）
            priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>> pq;
            fill(DY.begin(), DY.end(), 1e18);
            for (int s = 0; s < S; s++) if (disp[s] == y) { DY[s] = V[s]; pq.push({V[s], s}); }
            while (!pq.empty()) {
                auto [dv, u] = pq.top();
                pq.pop();
                if (dv > DY[u]) continue;
                for (int v : radj[u]) {
                    if (DY[v] > dv + 1) { DY[v] = dv + 1; pq.push({DY[v], v}); }
                }
            }
            for (int s = 0; s < S; s++) NV[s] += DY[s] / P;
        }
        double mn = 1e18, mx = -1e18;
        for (int s = 0; s < S; s++) { mn = min(mn, NV[s] - V[s]); mx = max(mx, NV[s] - V[s]); }
        lambda = (mn + mx) / 2;
        double base = NV[0];
        for (int s = 0; s < S; s++) V[s] = NV[s] - base;
        if (verbose) fprintf(stderr, "it %d: lambda in [%.6f, %.6f]\n", it, mn, mx);
        if (mx - mn < eps) break;
    }
    return {lambda, S};
}

string show(const Design& D) {
    string r;
    for (auto& p : D.pat) r += p + " ";
    return r;
}

vector<string> allTypes(int g) {
    vector<string> t;
    int n = 1;
    for (int i = 0; i < g; i++) n *= 3;
    for (int x = 0; x < n; x++) {
        string s;
        int y = x;
        for (int i = 0; i < g; i++) { s += ".01"[y % 3]; y /= 3; }
        if (s != string(g, '.')) t.push_back(s);
    }
    return t;
}

int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "see source header\n"); return 1; }
    string mode = argv[1];
    int g = atoi(argv[2]);
    if (mode == "eval") {
        Design D{g, argc - 3, {}};
        for (int i = 3; i < argc; i++) D.pat.push_back(argv[i]);
        auto r = evaluate(D, 1000, 1e-10, true);
        printf("g=%d m=%d lambda=%.6f per_window=%.6f total64=%.3f states=%d | %s\n", g, D.m, r.lambda,
               r.lambda / g, r.lambda * 64 / g, r.states, show(D).c_str());
        return 0;
    }
    int m = atoi(argv[3]);
    auto T = allTypes(g);
    if (mode == "exhaust") {
        // 種類の多重集合を総当たり（順序は MDP が扱うので多重集合で十分）
        vector<pair<double, string>> res;
        vector<int> idx(m, 0);
        function<void(int, int)> rec = [&](int pos, int from) {
            if (pos == m) {
                Design D{g, m, {}};
                for (int i : idx) D.pat.push_back(T[i]);
                auto r = evaluate(D);
                if (r.lambda < 1e17) res.push_back({r.lambda, show(D)});
                return;
            }
            for (int t = from; t < (int)T.size(); t++) { idx[pos] = t; rec(pos + 1, t); }
        };
        rec(0, 0);
        sort(res.begin(), res.end());
        for (int i = 0; i < min<int>(10, res.size()); i++)
            printf("lambda=%.6f per_window=%.6f total64=%.3f | %s\n", res[i].first, res[i].first / g,
                   res[i].first * 64 / g, res[i].second.c_str());
        return 0;
    }
    if (mode == "search") {
        int iters = atoi(argv[4]);
        mt19937 rng(argc > 5 ? atoi(argv[5]) : 1);
        // 初期: 単セル紙を全部入れて残りはランダム
        Design D{g, m, {}};
        for (int w = 0; w < g && (int)D.pat.size() < m; w++)
            for (char c : string("01")) {
                string s(g, '.');
                s[w] = c;
                if ((int)D.pat.size() < m) D.pat.push_back(s);
            }
        while ((int)D.pat.size() < m) D.pat.push_back(T[rng() % T.size()]);
        double cur = evaluate(D, 200, 1e-6).lambda, best = cur;
        Design B = D;
        fprintf(stderr, "init %.6f | %s\n", cur, show(D).c_str());
        for (int it = 0; it < iters; it++) {
            Design E = D;
            E.pat[rng() % m] = T[rng() % T.size()];
            double v = evaluate(E, 200, 1e-6).lambda;
            double temp = 0.05 * (1.0 - (double)it / iters) + 1e-6;
            if (v <= cur || exp((cur - v) / temp) > uniform_real_distribution<double>(0, 1)(rng)) {
                D = E;
                cur = v;
                if (v < best) {
                    best = v;
                    B = E;
                    fprintf(stderr, "it %d best %.6f | %s\n", it, best, show(B).c_str());
                }
            }
        }
        printf("g=%d m=%d lambda=%.6f per_window=%.6f total64=%.3f | %s\n", g, m, best, best / g, best * 64 / g,
               show(B).c_str());
        return 0;
    }
    return 1;
}

// 02_block_mdp: 窓を連続 g 窓のブロックに分け、ブロックごとの紙の重ね順を
// 平均コスト MDP で解いて方策を決める。E=0 保証（検証して E を数える）。
#include <bits/stdc++.h>
using namespace std;

int N, K, P, R;
vector<string> A, S;
vector<int> stk;

const bool USE_EMPIRICAL = false;  // true: 入力の A からブロック模様の経験分布を w_Y に使う

struct Design {
    int g, m;
    vector<string> pats;
    int ns;
    vector<vector<int>> perms;
    vector<int> disp;
    vector<vector<int>> radj;
    vector<vector<double>> DY;  // DY[Y][s]
    vector<double> V;
    vector<int> code2id;
    int maxIter = 300;
    double eps = 1e-6;

    int enc(const vector<int>& p) const {
        int c = 0;
        for (int x : p) c = c * m + x;
        return c;
    }
    int dispOf(const vector<int>& p) const {
        int Y = 0;
        for (int w = 0; w < g; w++) {
            int c = 0;
            for (int x : p) {
                char ch = pats[x][w];
                if (ch != '.') { c = ch - '0'; break; }
            }
            Y |= c << w;
        }
        return Y;
    }
    vector<bool> visibleSet(const vector<int>& p) const {
        vector<bool> vis(m, false);
        for (int w = 0; w < g; w++)
            for (int x : p)
                if (pats[x][w] != '.') { vis[x] = true; break; }
        return vis;
    }
    void build() {
        m = pats.size();
        vector<int> p(m);
        iota(p.begin(), p.end(), 0);
        int tot = 1;
        for (int i = 0; i < m; i++) tot *= m;
        code2id.assign(tot, -1);
        do {
            code2id[enc(p)] = perms.size();
            perms.push_back(p);
        } while (next_permutation(p.begin(), p.end()));
        ns = perms.size();
        disp.resize(ns);
        for (int s = 0; s < ns; s++) disp[s] = dispOf(perms[s]);
        radj.assign(ns, {});
        for (int s = 0; s < ns; s++) {
            auto vis = visibleSet(perms[s]);
            for (int i = 0; i < m; i++) {
                if (!vis[perms[s][i]]) continue;
                vector<int> q = perms[s];
                int x = q[i];
                q.erase(q.begin() + i);
                for (int j = 0; j < m; j++) {
                    if (j == i) continue;
                    vector<int> r = q;
                    r.insert(r.begin() + j, x);
                    radj[code2id[enc(r)]].push_back(s);
                }
            }
        }
        for (auto& v : radj) { sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end()); }
        int NY = 1 << g;
        DY.assign(NY, vector<double>(ns));
        V.assign(ns, 0);
        vector<double> NV(ns);
        double lam = 0;
        int it;
        for (it = 0; it < maxIter; it++) {
            fill(NV.begin(), NV.end(), 0.0);
            for (int y = 0; y < NY; y++) {
                dijkstra(y);
                for (int s = 0; s < ns; s++) NV[s] += DY[y][s] / NY;
            }
            double mn = 1e18, mx = -1e18;
            for (int s = 0; s < ns; s++) { mn = min(mn, NV[s] - V[s]); mx = max(mx, NV[s] - V[s]); }
            lam = (mn + mx) / 2;
            double base = NV[0];
            for (int s = 0; s < ns; s++) V[s] = NV[s] - base;
            if (mx - mn < eps) break;
        }
        // 最終 V に対する D_Y
        for (int y = 0; y < NY; y++) dijkstra(y);
        cerr << "design g=" << g << " m=" << m << " states=" << ns << " lambda=" << lam << " iters=" << it << endl;
    }
    void dijkstra(int y) {
        auto& D = DY[y];
        priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>> pq;
        fill(D.begin(), D.end(), 1e18);
        for (int s = 0; s < ns; s++) if (disp[s] == y) { D[s] = V[s]; pq.push({V[s], s}); }
        while (!pq.empty()) {
            auto [dv, u] = pq.top(); pq.pop();
            if (dv > D[u]) continue;
            for (int v : radj[u])
                if (D[v] > dv + 1) { D[v] = dv + 1; pq.push({D[v], v}); }
        }
    }
    // s から目標 Y へ向かう次の1手。停止なら false
    bool nextMove(int s, int Y, int& paper, int& q, int& ns_) const {
        const auto& D = DY[Y];
        if (disp[s] == Y && D[s] > V[s] - 1e-7) return false;
        auto vis = visibleSet(perms[s]);
        for (int i = 0; i < m; i++) {
            if (!vis[perms[s][i]]) continue;
            vector<int> pp = perms[s];
            int x = pp[i];
            pp.erase(pp.begin() + i);
            for (int j = 0; j < m; j++) {
                if (j == i) continue;
                vector<int> r = pp;
                r.insert(r.begin() + j, x);
                int id = code2id[enc(r)];
                if (fabs(D[id] + 1 - D[s]) < 1e-7) { paper = x; q = j; ns_ = id; return true; }
            }
        }
        return false;
    }
};

struct Block {
    int start, g, design;
    vector<int> papers;  // 全体の紙番号（ローカル番号順）
};

int main() {
    cin >> N >> K >> P >> R;
    A.resize(P);
    for (auto& a : A) cin >> a;

    Design D0;
    D0.g = 4;
    D0.pats = {"001.", "10..", ".001", ".1..", "00.1", "0010", "0000"};
    vector<Design> ds(1);
    ds[0] = D0;
    vector<Block> blocks;
    for (int b = 0; b < 16; b++) blocks.push_back({4 * b, 4, 0, {}});
    S.assign(K, string(N, '.'));
    int nxt = 0;
    for (auto& bl : blocks)
        for (auto& pt : ds[bl.design].pats) {
            for (int w = 0; w < bl.g; w++) S[nxt][bl.start + w] = pt[w];
            bl.papers.push_back(nxt++);
        }
    assert(nxt <= K);
    ds[0].build();

    for (auto& s : S) cout << s << '\n';
    cout.flush();
    stk.resize(K);
    iota(stk.begin(), stk.end(), 0);

    auto display = [&]() {
        string res(N, '0');
        vector<bool> done(N, false);
        for (int k : stk)
            for (int j = 0; j < N; j++)
                if (!done[j] && S[k][j] != '.') { done[j] = true; res[j] = S[k][j]; }
        return res;
    };

    long long T = 0;
    int E = 0;
    for (int r = 0; r < R; r++) {
        int a;
        if (!(cin >> a) || a < 0) return 0;
        const string& target = A[a];
        vector<pair<int, int>> ops;
        vector<int> pos(K);
        for (int i = 0; i < K; i++) pos[stk[i]] = i;
        for (auto& bl : blocks) {
            Design& D = ds[bl.design];
            // 現在状態: ブロックの紙をスタック位置順に並べる
            vector<int> loc(D.m);
            iota(loc.begin(), loc.end(), 0);
            sort(loc.begin(), loc.end(), [&](int x, int y) { return pos[bl.papers[x]] < pos[bl.papers[y]]; });
            int s = D.code2id[D.enc(loc)];
            int Y = 0;
            for (int w = 0; w < bl.g; w++) Y |= (target[bl.start + w] - '0') << w;
            int paper, q, s2;
            while (D.nextMove(s, Y, paper, q, s2)) {
                int k = bl.papers[paper];
                // k を除いた列で、ブロック内の他の紙の並び（s の順序から k を除く）
                vector<int> others;
                for (int x : D.perms[s]) if (x != paper) others.push_back(bl.papers[x]);
                stk.erase(find(stk.begin(), stk.end(), k));
                int d;
                if (q == 0) d = find(stk.begin(), stk.end(), others[0]) - stk.begin();
                else d = find(stk.begin(), stk.end(), others[q - 1]) - stk.begin() + 1;
                stk.insert(stk.begin() + d, k);
                ops.push_back({k, d});
                s = s2;
            }
        }
        if (display() != target) E++;
        T += ops.size();
        cout << ops.size() << '\n';
        for (auto [k, d] : ops) cout << k << ' ' << d << '\n';
        cout.flush();
    }
    cerr << "E=" << E << " T=" << T << endl;
    return 0;
}

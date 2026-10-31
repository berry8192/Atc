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
    vector<string> pats;  // 紙ごとの模様（長さ g）
    int ns;
    vector<vector<int>> perms;  // 状態 -> 順列（上から、紙のローカル番号）
    vector<int> disp;           // 状態 -> 表示 (bit w = 窓 w)
    vector<vector<int>> dist;   // 全点対距離
    vector<vector<int>> pol;    // pol[s][Y] = 目標状態 s'
    vector<double> V;
    vector<int> code2id;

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
    // 見えている紙 = どこかの窓で最上位の非穴
    vector<bool> visibleSet(const vector<int>& p) const {
        vector<bool> vis(m, false);
        for (int w = 0; w < g; w++)
            for (int x : p)
                if (pats[x][w] != '.') { vis[x] = true; break; }
        return vis;
    }
    void build(const vector<double>& wY) {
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
        // 隣接
        vector<vector<int>> adj(ns);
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
                    adj[s].push_back(code2id[enc(r)]);
                }
            }
        }
        dist.assign(ns, vector<int>(ns, 1e9));
        for (int s = 0; s < ns; s++) {
            queue<int> qu;
            dist[s][s] = 0;
            qu.push(s);
            while (!qu.empty()) {
                int u = qu.front(); qu.pop();
                for (int v : adj[u])
                    if (dist[s][v] > dist[s][u] + 1) {
                        dist[s][v] = dist[s][u] + 1;
                        qu.push(v);
                    }
            }
        }
        int NY = 1 << g;
        vector<vector<int>> grp(NY);
        for (int s = 0; s < ns; s++) grp[disp[s]].push_back(s);
        V.assign(ns, 0);
        vector<double> nv(ns);
        for (int it = 0; it < 1000; it++) {
            for (int s = 0; s < ns; s++) {
                double sum = 0;
                for (int Y = 0; Y < NY; Y++) {
                    if (grp[Y].empty() || wY[Y] == 0) continue;
                    double b = 1e18;
                    for (int t : grp[Y]) b = min(b, dist[s][t] + V[t]);
                    sum += wY[Y] * b;
                }
                nv[s] = sum;
            }
            double base = nv[0];
            double mx = -1e18, mn = 1e18;
            for (int s = 0; s < ns; s++) {
                nv[s] -= base;
                double d = nv[s] - V[s];
                mx = max(mx, d); mn = min(mn, d);
            }
            V = nv;
            if (mx - mn < 1e-9) break;
        }
        pol.assign(ns, vector<int>(NY, -1));
        for (int s = 0; s < ns; s++)
            for (int Y = 0; Y < NY; Y++) {
                double b = 1e18;
                for (int t : grp[Y]) {
                    double c = dist[s][t] + V[t];
                    if (c < b - 1e-12) { b = c; pol[s][Y] = t; }
                }
            }
        double lam = 0;
        for (int Y = 0; Y < NY; Y++) if (pol[0][Y] >= 0) lam += wY[Y] * dist[0][pol[0][Y]];
        cerr << "design g=" << g << " m=" << m << " states=" << ns << " cost0=" << lam << endl;
    }
    // 状態 s から目標 Y へ向かう次の1手: (移す紙のローカル番号, 移動先ブロック内位置, 次状態)
    bool nextMove(int s, int t, int& paper, int& q, int& ns_) const {
        if (s == t) return false;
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
                if (dist[id][t] == dist[s][t] - 1) { paper = x; q = j; ns_ = id; return true; }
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

    // 設計
    vector<Design> ds(2);
    ds[0].g = 3;
    ds[0].pats = {"011", "1.1", "..0", "001", "01.", "101"};
    ds[1].g = 1;
    ds[1].pats = {"0", "1"};
    vector<Block> blocks;
    for (int b = 0; b < 21; b++) blocks.push_back({3 * b, 3, 0, {}});
    blocks.push_back({63, 1, 1, {}});

    S.assign(K, string(N, '.'));
    int nxt = 0;
    for (auto& bl : blocks) {
        for (auto& pt : ds[bl.design].pats) {
            for (int w = 0; w < bl.g; w++) S[nxt][bl.start + w] = pt[w];
            bl.papers.push_back(nxt++);
        }
    }
    assert(nxt <= K);

    // MDP 構築（設計ごと）
    for (int d = 0; d < 2; d++) {
        int g = ds[d].g, NY = 1 << g;
        vector<double> w(NY, 1.0 / NY);
        if (USE_EMPIRICAL) {
            fill(w.begin(), w.end(), 0.0);
            for (auto& bl : blocks) {
                if (bl.design != d) continue;
                for (auto& a : A) {
                    int Y = 0;
                    for (int x = 0; x < g; x++) Y |= (a[bl.start + x] - '0') << x;
                    w[Y] += 1;
                }
            }
            double sm = accumulate(w.begin(), w.end(), 0.0);
            for (auto& x : w) x /= sm;
        }
        ds[d].build(w);
    }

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
            int t = D.pol[s][Y];
            int paper, q, s2;
            while (D.nextMove(s, t, paper, q, s2)) {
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

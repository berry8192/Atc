// rw_dontcare.cc — ランダム枝探索 第6回: ブロック MDP（N2c）から「全窓が毎回必要」という制約を外す
// g 窓のブロックに m 枚。各注文で「必要な窓」の集合 A がランダムに決まり（他の窓は主の紙に覆われて関係なし）、
// A の窓の色は一様ランダム。覆われた窓では紙は見えない（動かせるのは A の窓で一番上の紙だけ）。
// 状態 = m 枚の重ね順。平均コスト MDP を相対価値反復で厳密に解き、λ / E|A|（必要な窓 1 つあたりの手数）を出す。
// 単セル（1 窓 2 枚）は 0.5。
// A の作り方: mode 0 = 各窓独立に確率 u、mode 1 = 深い側からの連続（切り詰めと同じ形: 深い k 窓、k は 0..g を P(k) ∝ 与えた重み）
// 使い方: rw_dontcare g m mode u iters seed [pat ...]   （pat を与えるとその設計を評価、iters>0 なら焼きなまし）
#include <bits/stdc++.h>
using namespace std;
int g, m, NS;
vector<vector<int>> perms;
vector<int> trans;  // (s*m+i)*m+d
map<vector<int>, int> pid;
vector<double> maskProb;  // 2^g
double EA;

struct Des {
  vector<int> sup, col;
};
double solve(const Des& D, vector<double>& V, int maxIt = 300) {
  int NM = 1 << g;
  // 各状態の表示（全窓）と、マスクごとの可視紙
  vector<int> dispCol(NS), dispCov(NS);
  vector<vector<int>> topAt(NS, vector<int>(g, -1));  // 窓ごとの一番上の紙の位置
  for (int s = 0; s < NS; s++) {
    int cov = 0, colr = 0;
    for (int i = 0; i < m; i++) {
      int k = perms[s][i];
      int nw = D.sup[k] & ~cov;
      for (int w = 0; w < g; w++)
        if (nw >> w & 1) topAt[s][w] = i;
      colr |= D.col[k] & nw;
      cov |= D.sup[k];
    }
    dispCol[s] = colr, dispCov[s] = cov;
  }
  // マスクごとの逆辺
  vector<vector<vector<int>>> radj(NM, vector<vector<int>>(NS));
  for (int M = 0; M < NM; M++) {
    if (maskProb[M] == 0) continue;
    for (int s = 0; s < NS; s++) {
      int vis = 0;
      for (int w = 0; w < g; w++)
        if ((M >> w & 1) && topAt[s][w] >= 0) vis |= 1 << topAt[s][w];
      for (int i = 0; i < m; i++)
        if (vis >> i & 1)
          for (int d = 0; d < m; d++) {
            int t = trans[(s * m + i) * m + d];
            if (t != s) radj[M][t].push_back(s);
          }
    }
  }
  if ((int)V.size() != NS) V.assign(NS, 0);
  vector<double> nv(NS), W(NS);
  double lam = 0;
  for (int it = 0; it < maxIt; it++) {
    fill(nv.begin(), nv.end(), 0.0);
    for (int M = 0; M < NM; M++) {
      if (maskProb[M] == 0) continue;
      int cnt = 1 << __builtin_popcount(M);
      // 色の部分パターン Y ⊆ M
      for (int Y = M;; Y = (Y - 1) & M) {
        fill(W.begin(), W.end(), 1e18);
        priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>> pq;
        for (int s = 0; s < NS; s++)
          if ((dispCov[s] & M) == M && (dispCol[s] & M) == Y) W[s] = V[s], pq.push({V[s], s});
        while (!pq.empty()) {
          auto [w, s] = pq.top();
          pq.pop();
          if (w > W[s]) continue;
          for (int u : radj[M][s])
            if (W[u] > w + 1) W[u] = w + 1, pq.push({W[u], u});
        }
        for (int s = 0; s < NS; s++) nv[s] += maskProb[M] / cnt * min(W[s], 1000.0 + V[s]);
        if (Y == 0) break;
      }
    }
    double ref = nv[0], mx = -1e18, mn = 1e18;
    for (int s = 0; s < NS; s++) mx = max(mx, nv[s] - V[s]), mn = min(mn, nv[s] - V[s]);
    lam = (mx + mn) / 2;
    for (int s = 0; s < NS; s++) V[s] = 0.5 * V[s] + 0.5 * (nv[s] - ref);
    if (mx - mn < 1e-7) break;
  }
  return lam;
}
string show(const Des& D, int k) {
  string r;
  for (int w = 0; w < g; w++) r += (D.sup[k] >> w & 1) ? ((D.col[k] >> w & 1) ? '1' : '0') : '.';
  return r;
}
int main(int argc, char** argv) {
  g = atoi(argv[1]), m = atoi(argv[2]);
  int mode = atoi(argv[3]);
  double u = atof(argv[4]);
  long iters = atol(argv[5]);
  mt19937 rng(atoi(argv[6]));
  int NM = 1 << g;
  maskProb.assign(NM, 0);
  if (mode == 0) {
    for (int M = 0; M < NM; M++) {
      int a = __builtin_popcount(M);
      maskProb[M] = pow(u, a) * pow(1 - u, g - a);
    }
  } else {
    // 深い側からの連続: 窓 g-1 が一番深い。k 窓が必要になる確率は二項分布 Bin(g,u) と同じ重み（平均 u·g）
    for (int k = 0; k <= g; k++) {
      double pk = 1;
      for (int i = 0; i < k; i++) pk *= (double)(g - i) / (i + 1);
      pk *= pow(u, k) * pow(1 - u, g - k);
      int M = 0;
      for (int i = 0; i < k; i++) M |= 1 << (g - 1 - i);
      maskProb[M] += pk;
    }
  }
  EA = 0;
  for (int M = 0; M < NM; M++) EA += maskProb[M] * __builtin_popcount(M);
  vector<int> p(m);
  iota(p.begin(), p.end(), 0);
  do {
    pid[p] = perms.size();
    perms.push_back(p);
  } while (next_permutation(p.begin(), p.end()));
  NS = perms.size();
  trans.assign(NS * m * m, 0);
  for (int s = 0; s < NS; s++)
    for (int i = 0; i < m; i++) {
      vector<int> rest;
      for (int j = 0; j < m; j++)
        if (j != i) rest.push_back(perms[s][j]);
      for (int d = 0; d < m; d++) {
        vector<int> q = rest;
        q.insert(q.begin() + d, perms[s][i]);
        trans[(s * m + i) * m + d] = pid[q];
      }
    }
  Des D;
  D.sup.assign(m, 0), D.col.assign(m, 0);
  if (argc > 7) {
    for (int k = 0; k < m && 7 + k < argc; k++) {
      string s = argv[7 + k];
      for (int w = 0; w < g; w++)
        if (s[w] != '.') D.sup[k] |= 1 << w, D.col[k] |= (s[w] == '1') << w;
    }
  } else {
    // 単セル初期（窓 w に白・黒）、余りはランダム
    for (int k = 0; k < m; k++) {
      int w = (k / 2) % g;
      if (k < 2 * g) D.sup[k] = 1 << w, D.col[k] = (k & 1) << w;
      else D.sup[k] = rng() % NM, D.col[k] = rng() % NM & D.sup[k];
    }
  }
  vector<double> V;
  double cur = solve(D, V);
  printf("g=%d m=%d mode=%d u=%.2f E|A|=%.3f init lam=%.4f per-active=%.4f\n", g, m, mode, u, EA, cur, cur / EA);
  double best = cur;
  Des bestD = D;
  for (long it = 0; it < iters; it++) {
    double T = 0.3 * pow(0.003 / 0.3, (double)it / iters);
    Des E = D;
    int k = rng() % m, w = rng() % g, c = rng() % 3;
    E.sup[k] &= ~(1 << w), E.col[k] &= ~(1 << w);
    if (c < 2) E.sup[k] |= 1 << w, E.col[k] |= c << w;
    if (E.sup == D.sup && E.col == D.col) continue;
    vector<double> V2 = V;
    double nl = solve(E, V2);
    if (nl <= cur || exp((cur - nl) / T) > (rng() % 1000000) / 1e6) {
      D = E, cur = nl, V = V2;
      if (cur < best - 1e-9) best = cur, bestD = D;
    }
  }
  printf("  best lam=%.4f per-active=%.4f design:", best, best / EA);
  for (int k = 0; k < m; k++) printf(" %s", show(bestD, k).c_str());
  printf("\n");
}

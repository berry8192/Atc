// rw_small.cc — ランダム枝探索 第1回: 問題そのものの小さい版を厳密に解く
// N 窓, K 枚 (K<=7), P 目標（重み N/2、一様ランダム）, 注文は直前以外から一様。
// 状態 = 紙の重ね順（K! 通り）。設計を固定すると平均コスト MDP を相対価値反復で厳密に解ける。
// 各注文: 手で移る or 諦める（2K + その場）。λ = 1 注文あたりの最適平均コスト。
// 設計は焼きなまし（1 セルを 白/黒/穴 に変える）。初期解: ランダム / グループ構造。
// 使い方: rw_small N K P seed iters [mode] [pen=100]
//   mode 0: ランダム初期, 1: グループ初期 (K=3P/4 のとき), 2: グループ固定で X,Y,Z の自由セルのみ
#include <bits/stdc++.h>
using namespace std;
int N, K, P;
double PEN = 100;
vector<uint32_t> tgt;
int NS;
vector<array<int8_t, 8>> perms;
map<array<int8_t, 8>, int> pid;
// trans[s][i][d] : 位置 i の紙を取り出し、残りの上から d 枚の下へ
vector<int> trans;
mt19937 rng;

struct Design {
  vector<uint32_t> sup, col;
};

// 表示と可視性
void evalStates(const Design& D, vector<int>& disp, vector<uint32_t>& vis) {
  disp.assign(NS, -1);
  vis.assign(NS, 0);
  unordered_map<uint32_t, int> tid;
  for (int t = 0; t < P; t++) tid[tgt[t]] = t;
  for (int s = 0; s < NS; s++) {
    uint32_t covered = 0, color = 0, v = 0;
    for (int i = 0; i < K; i++) {
      int k = perms[s][i];
      uint32_t nw = D.sup[k] & ~covered;
      if (nw) v |= 1u << i;
      color |= D.col[k] & nw;
      covered |= D.sup[k];
    }
    vis[s] = v;
    auto it = tid.find(color);
    if (it != tid.end()) disp[s] = it->second;
  }
}

double solveMDP(const Design& D, vector<double>& V, int maxIt = 400) {
  vector<int> disp;
  vector<uint32_t> vis;
  evalStates(D, disp, vis);
  // 逆辺
  vector<vector<int>> radj(NS);
  for (int s = 0; s < NS; s++)
    for (int i = 0; i < K; i++)
      if (vis[s] >> i & 1)
        for (int d = 0; d < K; d++) {
          int t = trans[(s * K + i) * K + d];
          if (t != s) radj[t].push_back(s);
        }
  vector<vector<int>> byT(P);
  for (int s = 0; s < NS; s++)
    if (disp[s] >= 0) byT[disp[s]].push_back(s);
  if ((int)V.size() != NS) V.assign(NS, 0.0);
  double lam = 0;
  vector<double> W(NS), nv(NS);
  vector<vector<double>> Wt(P, vector<double>(NS));
  double pen = PEN;
  for (int it = 0; it < maxIt; it++) {
    for (int t = 0; t < P; t++) {
      // 多始点ダイクストラ（辺コスト 1）
      fill(W.begin(), W.end(), 1e18);
      priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>> pq;
      for (int s : byT[t]) {
        W[s] = V[s];
        pq.push({W[s], s});
      }
      while (!pq.empty()) {
        auto [w, s] = pq.top();
        pq.pop();
        if (w > W[s]) continue;
        for (int u : radj[s])
          if (W[u] > w + 1) {
            W[u] = w + 1;
            pq.push({W[u], u});
          }
      }
      for (int s = 0; s < NS; s++) Wt[t][s] = min(W[s], pen + V[s]);
    }
    for (int s = 0; s < NS; s++) {
      double sum = 0;
      int cnt = 0;
      for (int t = 0; t < P; t++)
        if (t != disp[s]) sum += Wt[t][s], cnt++;
      nv[s] = sum / cnt;
    }
    double ref = nv[0];
    double diffmax = -1e18, diffmin = 1e18;
    for (int s = 0; s < NS; s++) {
      double d = nv[s] - V[s];
      diffmax = max(diffmax, d), diffmin = min(diffmin, d);
    }
    lam = (diffmax + diffmin) / 2;
    for (int s = 0; s < NS; s++) V[s] = 0.5 * V[s] + 0.5 * (nv[s] - ref);
    if (diffmax - diffmin < 1e-6) break;
  }
  return lam;
}

string show(const Design& D, int k) {
  string r;
  for (int j = 0; j < N; j++) r += (D.sup[k] >> j & 1) ? (D.col[k] >> j & 1 ? '1' : '0') : '.';
  return r;
}
string bits(uint32_t x) {
  string r;
  for (int j = 0; j < N; j++) r += (x >> j & 1) ? '1' : '0';
  return r;
}

int main(int argc, char** argv) {
  N = atoi(argv[1]), K = atoi(argv[2]), P = atoi(argv[3]);
  int seed = atoi(argv[4]);
  long iters = atol(argv[5]);
  int mode = argc > 6 ? atoi(argv[6]) : 0;
  if (argc > 7) PEN = atof(argv[7]);
  rng.seed(seed);
  // 目標
  set<uint32_t> st;
  while ((int)st.size() < P) {
    vector<int> idx(N);
    iota(idx.begin(), idx.end(), 0);
    shuffle(idx.begin(), idx.end(), rng);
    uint32_t x = 0;
    for (int i = 0; i < N / 2; i++) x |= 1u << idx[i];
    st.insert(x);
  }
  tgt.assign(st.begin(), st.end());
  shuffle(tgt.begin(), tgt.end(), rng);
  // 重ね順
  array<int8_t, 8> p{};
  for (int i = 0; i < K; i++) p[i] = i;
  do {
    pid[p] = perms.size();
    perms.push_back(p);
  } while (next_permutation(p.begin(), p.begin() + K));
  NS = perms.size();
  trans.assign(NS * K * K, 0);
  for (int s = 0; s < NS; s++)
    for (int i = 0; i < K; i++) {
      vector<int8_t> rest;
      for (int j = 0; j < K; j++)
        if (j != i) rest.push_back(perms[s][j]);
      for (int d = 0; d < K; d++) {
        array<int8_t, 8> q{};
        int pos = 0;
        for (int j = 0; j < d; j++) q[pos++] = rest[j];
        q[pos++] = perms[s][i];
        for (int j = d; j < K - 1; j++) q[pos++] = rest[j];
        trans[(s * K + i) * K + d] = pid[q];
      }
    }
  uint32_t full = (1u << N) - 1;
  Design D;
  D.sup.assign(K, 0), D.col.assign(K, 0);
  vector<char> frozen(K * N, 0);
  if (mode == 0) {
    for (int k = 0; k < K; k++) D.sup[k] = rng() & full, D.col[k] = rng() & D.sup[k];
  } else {
    // グループ: 目標 4g..4g+3 → X=t1, Y=t2, Z=t3 の (t1≠t3) 窓 + 他窓は穴
    for (int g = 0; g * 3 + 2 < K && g * 4 + 3 < P; g++) {
      uint32_t t1 = tgt[4 * g], t2 = tgt[4 * g + 1], t3 = tgt[4 * g + 2];
      D.sup[3 * g] = full, D.col[3 * g] = t1;
      D.sup[3 * g + 1] = full, D.col[3 * g + 1] = t2;
      D.sup[3 * g + 2] = (t1 ^ t3) & full, D.col[3 * g + 2] = t3 & (t1 ^ t3);
      if (mode == 2)
        for (int j = 0; j < N; j++) {
          frozen[(3 * g) * N + j] = 1, frozen[(3 * g + 1) * N + j] = 1;
          if ((t1 ^ t3) >> j & 1) frozen[(3 * g + 2) * N + j] = 1;
        }
    }
  }
  vector<double> V;
  double cur = solveMDP(D, V);
  double best = cur;
  Design bestD = D;
  fprintf(stderr, "init lam=%.4f\n", cur);
  double T0 = 0.5, T1 = 0.005;
  for (long it = 0; it < iters; it++) {
    double T = T0 * pow(T1 / T0, (double)it / iters);
    int k, j;
    do {
      k = rng() % K, j = rng() % N;
    } while (frozen[k * N + j]);
    Design E = D;
    int c = rng() % 3;  // 0 白 1 黒 2 穴
    uint32_t b = 1u << j;
    E.sup[k] &= ~b, E.col[k] &= ~b;
    if (c < 2) E.sup[k] |= b, E.col[k] |= c ? b : 0;
    if (E.sup[k] == D.sup[k] && E.col[k] == D.col[k]) continue;
    vector<double> V2 = V;
    double nl = solveMDP(E, V2);
    if (nl <= cur || exp((cur - nl) / T) > (rng() % 1000000) / 1e6) {
      D = E, cur = nl, V = V2;
      if (cur < best - 1e-9) best = cur, bestD = D;
    }
  }
  printf("N=%d K=%d P=%d seed=%d mode=%d best lam=%.4f\n", N, K, P, seed, mode, best);
  for (int t = 0; t < P; t++) printf("  T%d %s\n", t, bits(tgt[t]).c_str());
  for (int k = 0; k < K; k++) printf("  S%d %s\n", k, show(bestD, k).c_str());
  // どの重ね順でどの目標を出すか: 各目標を出す状態の例と、出すときの上位の紙
  vector<int> disp;
  vector<uint32_t> vis;
  evalStates(bestD, disp, vis);
  vector<int> cntT(P, 0);
  for (int s = 0; s < NS; s++)
    if (disp[s] >= 0) cntT[disp[s]]++;
  printf("  displayable states per target:");
  for (int t = 0; t < P; t++) printf(" %d", cntT[t]);
  printf("\n");
  // 1 回の注文に使う手数の分布（定常方策でシミュレーション）
  {
    vector<double> Vb;
    solveMDP(bestD, Vb);
    // 簡易シミュ: 各注文で Dijkstra して最良の終点へ
    vector<vector<int>> adj(NS);
    for (int s = 0; s < NS; s++)
      for (int i = 0; i < K; i++)
        if (vis[s] >> i & 1)
          for (int d = 0; d < K; d++) {
            int t = trans[(s * K + i) * K + d];
            if (t != s) adj[s].push_back(t);
          }
    int s = 0, curT = disp[0];
    map<int, int> hist;
    long tot = 0, err = 0, visCnt = 0, nOk = 0;
    vector<vector<int>> usedBy(K, vector<int>(P, 0));
    int R = 20000;
    for (int r = 0; r < R; r++) {
      int t;
      do t = rng() % P;
      while (t == curT);
      vector<int> dist(NS, -1);
      deque<int> q;
      dist[s] = 0;
      q.push_back(s);
      double bestv = PEN + Vb[s];
      int bs = -1;
      while (!q.empty()) {
        int u = q.front();
        q.pop_front();
        if (disp[u] == t && dist[u] + Vb[u] < bestv - 1e-9) bestv = dist[u] + Vb[u], bs = u;
        for (int w : adj[u])
          if (dist[w] < 0) dist[w] = dist[u] + 1, q.push_back(w);
      }
      if (bs < 0) {
        err++;
        tot += PEN;
        hist[-1]++;
      } else {
        tot += dist[bs];
        hist[dist[bs]]++;
        s = bs;
        visCnt += __builtin_popcount(vis[bs]);
        for (int i = 0; i < K; i++)
          if (vis[bs] >> i & 1) usedBy[perms[bs][i]][t]++;
        nOk++;
      }
      curT = t;
    }
    printf("  visible papers in end state: %.3f\n", (double)visCnt / max(1L, nOk));
    for (int k = 0; k < K; k++) {
      int c = 0;
      for (int t = 0; t < P; t++) c += usedBy[k][t] * 10 > 0 ? 0 : 0;
      int ntar = 0;
      for (int t = 0; t < P; t++) {
        long tt = 0;
        for (int u = 0; u < K; u++) tt += 0;
        // 目標 t の注文のうち紙 k が見えていた割合 >= 50%
        long all = 0;
        for (int u = 0; u < K; u++) all = max(all, (long)usedBy[u][t]);
        if (all > 0 && usedBy[k][t] * 2 >= all) ntar++;
      }
      printf("  S%d visible-for-targets(>=50%%): %d\n", k, ntar);
    }
    printf("  sim avg=%.4f err=%ld hist:", (double)tot / R, err);
    for (auto [a, b] : hist) printf(" %d:%d", a, b);
    printf("\n");
  }
}

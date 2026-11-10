// rw_deep.cc — ランダム枝探索 第2回: 深い窓の後始末（反転・範囲塗り）を小さい版で厳密に解く
// 模型: 深い窓 n 個（窓の順番 0..n-1）。一番上の主の紙 M は固定で、窓の部分集合 C を正しい色で覆う。
// 窓 p の区間に c 枚（両色を含む）。区間 p の紙の台 = {p} ∪ (p より浅い窓を密度 rho で)、浅い窓の色はランダム。
// 重ね順: M, 区間0, 区間1, ..., 区間 n-1。覆われない窓 U の表示を目標に合わせる。
// コスト = 手数 + 終了時に区間の外にいる紙の数（次の注文で戻す 1 手）
// 比較: (a) 反転だけ、(b) 範囲塗りの貪欲 + 反転、(c) 厳密最小（反復深化）
// 使い方: rw_deep n c u rho trials seed
#include <bits/stdc++.h>
using namespace std;
int n, c, K;
double u, rho;
vector<uint64_t> sup, col;
vector<int> home;
uint64_t U, tg;  // 覆われない窓、目標の色（U 上）

struct St {
  vector<int> ord;  // M の下の並び（紙番号）
};
uint64_t disp(const vector<int>& ord, uint64_t& visMaskOut, vector<char>* vis = nullptr) {
  uint64_t cov = ~U, color = 0;  // 覆われた窓は M
  if (vis) vis->assign(K, 0);
  for (int i = 0; i < K; i++) {
    int k = ord[i];
    uint64_t nw = sup[k] & ~cov;
    if (nw) {
      color |= col[k] & nw;
      if (vis) (*vis)[k] = 1;
    }
    cov |= sup[k];
  }
  visMaskOut = cov;
  return color;
}
int wrong(const vector<int>& ord) {
  uint64_t cm;
  uint64_t d = disp(ord, cm);
  return __builtin_popcountll((d ^ tg) & U);
}
int outside(const vector<int>& ord) {
  // 区間の外 = 非減少でない部分を直すのに要る枚数 = K - LNDS(home)
  vector<int> tails;
  for (int i = 0; i < K; i++) {
    int h = home[ord[i]];
    auto it = upper_bound(tails.begin(), tails.end(), h);
    if (it == tails.end()) tails.push_back(h);
    else *it = h;
  }
  return K - (int)tails.size();
}
// 差し込み位置の候補: 各区間の先頭の直前、自区間内の全位置、末尾
vector<int> insertPositions(const vector<int>& ord, int k) {
  // ord から k を除いた並びでの位置 0..K-1
  vector<int> rest;
  for (int x : ord)
    if (x != k) rest.push_back(x);
  set<int> pos;
  int prevh = -1;
  for (int i = 0; i < (int)rest.size(); i++) {
    if (home[rest[i]] != prevh) pos.insert(i), prevh = home[rest[i]];
    if (home[rest[i]] == home[k]) pos.insert(i), pos.insert(i + 1);
  }
  pos.insert(rest.size());
  return vector<int>(pos.begin(), pos.end());
}
vector<int> applyMove(const vector<int>& ord, int k, int d) {
  vector<int> rest;
  for (int x : ord)
    if (x != k) rest.push_back(x);
  rest.insert(rest.begin() + d, k);
  return rest;
}
int bestFound;
long nodes;
void dfs(const vector<int>& ord, int g) {
  nodes++;
  int w = wrong(ord);
  int o = outside(ord);
  // 下界: 誤りが残れば最低 1 手、区間外の紙は 1 手ずつ（反転は区間内なので戻しと同じ手にはならない…緩く 0）
  if (w == 0) {
    bestFound = min(bestFound, g + o);
    return;
  }
  if (g + 1 >= bestFound) return;
  if (nodes > 30000000) return;
  vector<char> vis;
  uint64_t cm;
  disp(ord, cm, &vis);
  for (int k = 0; k < K; k++)
    if (vis[k])
      for (int d : insertPositions(ord, k)) {
        vector<int> nx = applyMove(ord, k, d);
        if (nx == ord) continue;
        dfs(nx, g + 1);
      }
}

int main(int argc, char** argv) {
  n = atoi(argv[1]), c = atoi(argv[2]);
  u = atof(argv[3]), rho = atof(argv[4]);
  int trials = atoi(argv[5]);
  mt19937_64 rng(atoi(argv[6]));
  K = n * c;
  double sa = 0, sb = 0, sc = 0;
  long cntBetterB = 0, cntBetterC = 0, aborted = 0;
  map<int, int> gainHist;
  for (int tr = 0; tr < trials; tr++) {
    sup.assign(K, 0), col.assign(K, 0), home.assign(K, 0);
    for (int p = 0; p < n; p++)
      for (int j = 0; j < c; j++) {
        int k = p * c + j;
        home[k] = p;
        uint64_t s = 1ull << p;
        for (int q = 0; q < p; q++)
          if ((rng() % 1000000) / 1e6 < rho) s |= 1ull << q;
        sup[k] = s;
        col[k] = rng() & s & ~(1ull << p);
        int colp = (j == 0) ? 0 : (j == 1 ? 1 : (int)(rng() & 1));
        if (colp) col[k] |= 1ull << p;
      }
    U = 0;
    for (int p = 0; p < n; p++)
      if ((rng() % 1000000) / 1e6 < u) U |= 1ull << p;
    tg = rng() & U;
    vector<int> ord(K);
    // 区間内はランダム順
    for (int p = 0; p < n; p++) {
      vector<int> s;
      for (int j = 0; j < c; j++) s.push_back(p * c + j);
      shuffle(s.begin(), s.end(), rng);
      for (int j = 0; j < c; j++) ord[p * c + j] = s[j];
    }
    // (a) 反転だけ: 誤り窓 p ごとに、区間 p の中で正しい色の最初の紙の上にある枚数 (c=2 なら 1)
    int a = 0;
    {
      for (int p = 0; p < n; p++)
        if ((U >> p & 1)) {
          int top = ord[p * c];
          int topc = col[top] >> p & 1;
          if (topc != (int)(tg >> p & 1)) {
            int i = 1;
            while (i < c && (int)(col[ord[p * c + i]] >> p & 1) == topc) i++;
            a += i;  // 上の i 枚を正しい色の紙の下へ（1 枚ずつ）… c=2 なら 1
          }
        }
    }
    // (b) 貪欲: 1 手で「直る窓 − 壊れる窓 − 戻し 1」が最大の手（>0）を繰り返し、最後に反転
    int b;
    {
      vector<int> cur = ord;
      int moves = 0;
      while (true) {
        int w0 = wrong(cur);
        int o0 = outside(cur);
        vector<char> vis;
        uint64_t cm;
        disp(cur, cm, &vis);
        int bestGain = 0;
        vector<int> bestNx;
        for (int k = 0; k < K; k++)
          if (vis[k])
            for (int d : insertPositions(cur, k)) {
              vector<int> nx = applyMove(cur, k, d);
              int g = (w0 - wrong(nx)) - (outside(nx) - o0) - 1;
              if (g > bestGain) bestGain = g, bestNx = nx;
            }
        if (bestGain <= 0) break;
        cur = bestNx;
        moves++;
      }
      // 残りは反転（区間内の手。区間の外に出た紙は数えない近似: 残り誤り窓 = 1 手ずつ）
      b = moves + wrong(cur) + outside(cur);
    }
    // (c) 厳密
    bestFound = min(a, b) + 1;
    nodes = 0;
    for (int D = 1; D <= min(a, b); D++) {
      // 反復深化: 上限 D で探す
      int save = bestFound;
      bestFound = D + 1;
      dfs(ord, 0);
      if (bestFound <= D) break;
      bestFound = save;
    }
    if (nodes > 30000000) aborted++;
    int cc = min({bestFound, a, b});
    if (wrong(ord) == 0) cc = 0;
    sa += a, sb += b, sc += cc;
    if (b < a) cntBetterB++;
    if (cc < min(a, b)) cntBetterC++;
    gainHist[min(a, b) - cc]++;
  }
  printf("n=%d c=%d u=%.2f rho=%.2f trials=%d : flips=%.3f greedy=%.3f exact=%.3f  (greedy<flips %ld, exact<both %ld, aborted %ld)\n",
         n, c, u, rho, trials, sa / trials, sb / trials, sc / trials, cntBetterB, cntBetterC, aborted);
  printf("  gain hist:");
  for (auto [g, cnt] : gainHist) printf(" %d:%d", g, cnt);
  printf("\n");
}

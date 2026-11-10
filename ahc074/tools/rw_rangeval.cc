// rw_rangeval.cc — ランダム枝探索 第5回: 範囲塗り（くじ）の価値が「覆われない窓の不一致率 m」でどう変わるか
// rw_deep.cc の模型（貪欲のみ）。区間の一番上の色が目標と違う確率を m にする（今は m=0.5、色そろえ N5h で下がる）。
// 出力: 反転だけ / 貪欲（範囲塗り+反転）/ 差（範囲塗りの得）
// 模型: 深い窓 n 個（窓の順番 0..n-1）。一番上の主の紙 M は固定で、窓の部分集合 C を正しい色で覆う。
// 窓 p の区間に c 枚（両色を含む）。区間 p の紙の台 = {p} ∪ (p より浅い窓を密度 rho で)、浅い窓の色はランダム。
// 重ね順: M, 区間0, 区間1, ..., 区間 n-1。覆われない窓 U の表示を目標に合わせる。
// コスト = 手数 + 終了時に区間の外にいる紙の数（次の注文で戻す 1 手）
// 比較: (a) 反転だけ、(b) 範囲塗りの貪欲 + 反転、(c) 厳密最小（反復深化）
// 使い方: rw_rangeval n c u rho m trials seed
#include <bits/stdc++.h>
using namespace std;
int n, c, K;
double RET = getenv("RET") ? atof(getenv("RET")) : 1.0;  // 区間の外に残した紙 1 枚の費用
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
  double mm = atof(argv[5]);
  int trials = atoi(argv[6]);
  mt19937_64 rng(atoi(argv[7]));
  K = n * c;
  double sa = 0, sb = 0, sc = 0;
  (void)sc;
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
    // 区間内はランダム順。ただし覆われない窓では一番上の色が目標と違う確率を mm にする
    for (int p = 0; p < n; p++) {
      vector<int> s;
      for (int j = 0; j < c; j++) s.push_back(p * c + j);
      shuffle(s.begin(), s.end(), rng);
      if (U >> p & 1) {
        int want = tg >> p & 1;
        bool mis = (rng() % 1000000) / 1e6 < mm;
        int needTop = mis ? 1 - want : want;
        for (int j = 0; j < c; j++)
          if ((int)(col[s[j]] >> p & 1) == needTop) {
            swap(s[0], s[j]);
            break;
          }
        // 2 枚目は反対の色（反転 1 手で済む前提）
        for (int j = 1; j < c; j++)
          if ((int)(col[s[j]] >> p & 1) != needTop) {
            swap(s[1], s[j]);
            break;
          }
      }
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
    double bd;
    {
      vector<int> cur = ord;
      int moves = 0;
      while (true) {
        int w0 = wrong(cur);
        int o0 = outside(cur);
        vector<char> vis;
        uint64_t cm;
        disp(cur, cm, &vis);
        double bestGain = 0;
        vector<int> bestNx;
        for (int k = 0; k < K; k++)
          if (vis[k])
            for (int d : insertPositions(cur, k)) {
              vector<int> nx = applyMove(cur, k, d);
              double g = (w0 - wrong(nx)) - RET * (outside(nx) - o0) - 1;
              if (g > bestGain + 1e-9) bestGain = g, bestNx = nx;
            }
        if (bestGain <= 0) break;
        cur = bestNx;
        moves++;
      }
      // 残りは反転（区間内の手。区間の外に出た紙は数えない近似: 残り誤り窓 = 1 手ずつ）
      bd = moves + wrong(cur) + RET * outside(cur);
    }
    double b = bd;
    double cc = b;
    sa += a, sb += b, sc += cc;
    if (b < a) cntBetterB++;
  }
  printf("RET=%.1f n=%d c=%d u=%.2f rho=%.2f m=%.2f trials=%d : flips=%.3f greedy=%.3f gain=%.3f (greedy<flips %ld)\n", RET, n, c, u, rho, mm, trials, sa / trials,
         sb / trials, (sa - sb) / trials, cntBetterB);
}

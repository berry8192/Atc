// rw_group8.cc — 第4回の続き: T 目標を M 枚で表す「組」を一般化して、1 窓あたりのコストを焼きなましで最小化
// 各目標は M 枚から順序付き部分集合（大きさ 1〜3）を選ぶ。窓ごとにセル（3^M 通り）を最良に選ぶ。
// コスト（パターン一様）= Σ_t [未被覆] U、確定誤りは禁止。使う紙の合計は USES 以下に制限。
// 比較: 07 の組（4 目標 3 枚, X,Y,ZX,ZY）を T/4 個並べたもの = 1 窓あたり 0.5 × T/4。
// 使い方: rw_group8 T M USES iters seed
#include <bits/stdc++.h>
using namespace std;
int T, M, USES;
double U = 0.5;
vector<vector<int>> sub;  // 目標ごとの順序付き部分集合
int ncell;
vector<int> pw3;
double evalCost(int& perfect) {
  int NP = 1 << T;
  vector<int> bestUnc(NP, 99);
  for (int cell = 0; cell < ncell; cell++) {
    int cs[8];
    for (int k = 0; k < M; k++) cs[k] = cell / pw3[k] % 3;
    int C = 0, D = 0;
    for (int t = 0; t < T; t++)
      for (int x : sub[t])
        if (cs[x] != 2) {
          C |= 1 << t;
          if (cs[x]) D |= 1 << t;
          break;
        }
    int unc = T - __builtin_popcount(C);
    int free = (NP - 1) & ~C;
    // p = D | s, s ⊆ free
    for (int s = free;; s = (s - 1) & free) {
      int p = D | s;
      if (unc < bestUnc[p]) bestUnc[p] = unc;
      if (s == 0) break;
    }
  }
  double sum = 0;
  perfect = 0;
  for (int p = 0; p < NP; p++) {
    sum += bestUnc[p] * U;
    if (bestUnc[p] == 0) perfect++;
  }
  return sum / NP;
}
int main(int argc, char** argv) {
  T = atoi(argv[1]), M = atoi(argv[2]), USES = atoi(argv[3]);
  long iters = atol(argv[4]);
  mt19937 rng(atoi(argv[5]));
  pw3.assign(M + 1, 1);
  for (int k = 1; k <= M; k++) pw3[k] = pw3[k - 1] * 3;
  ncell = pw3[M];
  // 初期: 07 の組を並べる（T が 4 の倍数、M = 3T/4 のとき）、それ以外はランダム
  sub.assign(T, {});
  if (T % 4 == 0 && M == 3 * T / 4) {
    for (int g = 0; g < T / 4; g++) {
      int X = 3 * g, Y = 3 * g + 1, Z = 3 * g + 2;
      sub[4 * g] = {X}, sub[4 * g + 1] = {Y}, sub[4 * g + 2] = {Z, X}, sub[4 * g + 3] = {Z, Y};
    }
  } else {
    for (int t = 0; t < T; t++) sub[t] = {(int)(rng() % M)};
  }
  auto uses = [&]() {
    int u = 0;
    for (auto& s : sub) u += s.size();
    return u;
  };
  int perf;
  double cur = evalCost(perf);
  printf("init (07 groups tiled): cost/window=%.4f perfect=%d/%d uses=%d\n", cur, perf, 1 << T, uses());
  double best = cur;
  auto bestSub = sub;
  int bestPerf = perf;
  for (long it = 0; it < iters; it++) {
    double temp = 0.3 * pow(0.003 / 0.3, (double)it / iters);
    auto save = sub;
    int t = rng() % T;
    int typ = rng() % 3;
    if (typ == 0 && sub[t].size() < 3) {
      int x = rng() % M;
      if (find(sub[t].begin(), sub[t].end(), x) != sub[t].end()) continue;
      sub[t].insert(sub[t].begin() + rng() % (sub[t].size() + 1), x);
    } else if (typ == 1 && sub[t].size() > 1) {
      sub[t].erase(sub[t].begin() + rng() % sub[t].size());
    } else {
      int i = rng() % sub[t].size();
      int x = rng() % M;
      if (find(sub[t].begin(), sub[t].end(), x) != sub[t].end()) {
        if (sub[t].size() >= 2) swap(sub[t][0], sub[t][1]);
        else continue;
      } else
        sub[t][i] = x;
    }
    if (uses() > USES) {
      sub = save;
      continue;
    }
    int p2;
    double nc = evalCost(p2);
    if (nc <= cur || exp((cur - nc) / temp) > (rng() % 1000000) / 1e6) {
      cur = nc;
      if (cur < best - 1e-12) best = cur, bestSub = sub, bestPerf = p2;
    } else
      sub = save;
  }
  printf("best: cost/window=%.4f perfect=%d/%d (07 tiled = %.4f)\n", best, bestPerf, 1 << T, 0.5 * T / 4);
  for (int t = 0; t < T; t++) {
    printf("  t%d:", t);
    for (int x : bestSub[t]) printf(" %c", 'A' + x);
    printf("\n");
  }
}

// rw_grp_assign.cc — 第4回の続き: 組の形（目標→紙の重ね方）を固定し、実際の 256 目標を組へ割り当てる焼きなまし
// 目的 = Σ_組 Σ_窓 0.5×(その窓の色パターンで未被覆になる目標数)（確定誤りは禁止、自由アクセスの理想化）
// 出力: 1 目標あたりの未被覆の期待反転、全員が完全に表示できる窓の数の平均（浅い窓に使える窓の目安）
// 使い方: rw_grp_assign input.txt iters spec
//   spec 例: "A,B,CA,CB"（4 目標 3 枚 = 07）/ "E,DB,A,BC,E,F,DC,CB"（8 目標 6 枚）
//   [alt]: 最後に、組ごとに別の形 alt（同じ T,M）へ切り替えたときの未被覆の減り（目標の並べ替え T! 通りの最良）を出す
#include <bits/stdc++.h>
using namespace std;
int main(int argc, char** argv) {
  ifstream in(argv[1]);
  long iters = atol(argv[2]);
  string spec = argv[3];
  int N, K, P, R;
  in >> N >> K >> P >> R;
  vector<uint64_t> A(P);
  for (int i = 0; i < P; i++) {
    string s;
    in >> s;
    for (int j = 0; j < N; j++)
      if (s[j] == '1') A[i] |= 1ull << j;
  }
  auto parse = [](string sp) {
    vector<vector<int>> sb;
    stringstream ss(sp);
    string tok;
    while (getline(ss, tok, ',')) {
      vector<int> v;
      for (char c : tok) v.push_back(c - 'A');
      sb.push_back(v);
    }
    return sb;
  };
  vector<vector<int>> sub;
  if (0) {
    stringstream ss(spec);
    string tok;
    while (getline(ss, tok, ',')) {
      vector<int> v;
      for (char c : tok) v.push_back(c - 'A');
      sub.push_back(v);
    }
  }
  sub = parse(spec);
  int T = sub.size(), M = 0;
  for (auto& v : sub)
    for (int x : v) M = max(M, x + 1);
  int NP = 1 << T;
  vector<int> pw3(M + 1, 1);
  for (int k = 1; k <= M; k++) pw3[k] = pw3[k - 1] * 3;
  auto table = [&](const vector<vector<int>>& sub) {
  vector<int> bestUnc(NP, 99);
  for (int cell = 0; cell < pw3[M]; cell++) {
    int C = 0, D = 0;
    for (int t = 0; t < T; t++)
      for (int x : sub[t]) {
        int c = cell / pw3[x] % 3;
        if (c != 2) {
          C |= 1 << t;
          if (c) D |= 1 << t;
          break;
        }
      }
    int unc = T - __builtin_popcount(C);
    int fr = (NP - 1) & ~C;
    for (int s = fr;; s = (s - 1) & fr) {
      bestUnc[D | s] = min(bestUnc[D | s], unc);
      if (s == 0) break;
    }
  }
  return bestUnc;
  };
  vector<int> bestUnc = table(sub);
  int G = P / T;
  mt19937 rng(777);
  vector<int> perm(P);
  iota(perm.begin(), perm.end(), 0);
  shuffle(perm.begin(), perm.end(), rng);
  auto blockCost = [&](int g, int& perfectW) {
    int c = 0;
    perfectW = 0;
    for (int w = 0; w < N; w++) {
      int p = 0;
      for (int t = 0; t < T; t++) p |= (int)(A[perm[g * T + t]] >> w & 1) << t;
      c += bestUnc[p];
      if (bestUnc[p] == 0) perfectW++;
    }
    return c;
  };
  vector<int> bc(G);
  long tot = 0;
  int pw;
  for (int g = 0; g < G; g++) tot += bc[g] = blockCost(g, pw);
  double init = tot * 0.5 / P;
  double T0 = 2.0, T1 = 0.02;
  for (long it = 0; it < iters; it++) {
    double temp = T0 * pow(T1 / T0, (double)it / iters);
    int i = rng() % P, j = rng() % P;
    int gi = i / T, gj = j / T;
    if (i == j) continue;
    swap(perm[i], perm[j]);
    int ci = blockCost(gi, pw), cj = gi == gj ? ci : blockCost(gj, pw);
    long d = gi == gj ? ci - bc[gi] : (ci + cj) - (bc[gi] + bc[gj]);
    if (d <= 0 || exp(-d * 0.5 / temp) > (rng() % 1000000) / 1e6) {
      bc[gi] = ci;
      if (gi != gj) bc[gj] = cj;
      tot += d;
    } else
      swap(perm[i], perm[j]);
  }
  double perfSum = 0;
  int minPerf = 99;
  for (int g = 0; g < G; g++) {
    blockCost(g, pw);
    perfSum += pw, minPerf = min(minPerf, pw);
  }
  if (argc > 4) {
    vector<int> alt = table(parse(argv[4]));
    double gainAt[6] = {0, 0, 0, 0, 0, 0};
    double thr[6] = {0, 2, 3, 4, 5, 6};
    vector<int> sav;
    for (int g = 0; g < G; g++) {
      vector<int> idx(T);
      iota(idx.begin(), idx.end(), 0);
      int bestAlt = 1 << 30;
      do {
        int c = 0;
        for (int w = 0; w < N; w++) {
          int p = 0;
          for (int t = 0; t < T; t++) p |= (int)(A[perm[g * T + idx[t]]] >> w & 1) << t;
          c += alt[p];
        }
        bestAlt = min(bestAlt, c);
      } while (next_permutation(idx.begin(), idx.end()));
      double saving = (bc[g] - bestAlt) * 0.5;  // 4 目標の反転の合計の減り
      sav.push_back((int)(saving * 2));
      for (int k = 0; k < 6; k++)
        if (saving > thr[k]) gainAt[k] += saving - thr[k];
    }
    sort(sav.rbegin(), sav.rend());
    printf("alt=%s : per-order gain if switching groups whose saving > access cost c (c=0,2,3,4,5,6):", argv[4]);
    for (int k = 0; k < 6; k++) printf(" %.3f", gainAt[k] / P);
    printf("\n  top savings (flips, sum over group):");
    for (int i = 0; i < min(G, 12); i++) printf(" %.1f", sav[i] * 0.5);
    printf("\n");
  }
  printf("spec=%s T=%d M=%d : uniform=%.3f  random-assign=%.3f  SA-assign=%.3f flips/target ; perfect windows per block avg=%.1f min=%d\n", spec.c_str(), T, M,
         [&] {
           double s = 0;
           for (int p = 0; p < NP; p++) s += bestUnc[p];
           return s / NP * 0.5 * N / T;
         }(),
         init, tot * 0.5 / P, perfSum / G, minPerf);
}

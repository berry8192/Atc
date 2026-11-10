// rw_rest.cc — ランダム枝探索 第3回: 深い窓の「置きっぱなしの色」と切り詰めの向きをそろえる
// 簡易模型: 目標 256 個（seed の入力ファイルから読む）、各目標に全面紙 1 枚。
// 窓の順番（浅い GS 窓 + 深い窓）。紙は駐車 rank p に置き、p より深い窓は切り詰め（未被覆）。
// 未被覆の窓の表示は、その窓の区間の一番上の紙の色 = 最後にその窓を必要とした目標の色（今の反転の動き）。
//   → 窓 w の期待反転 = 2·n0·n1/(n0+n1)（n0, n1 = w で未被覆になる目標のうち白/黒の数、注文は一様）
//   基準（色がそろわない前提）= 未被覆 1 セル 0.5
// 露出 = κ·Σ c_r(c_r−1)/2 / 256（区間内の位置の平均）
// 焼きなまし: 目標の駐車 rank、窓の順番。目的関数を (A) 基準 0.5/セル, (B) 2n0n1/n で比べる。
// 出力は 1 注文あたり（256 目標平均）。
// 使い方: rw_rest input.txt iters mode(0=A,1=B) [GS=14] [kappa=1] [share=1]
//   share=g: g 個の目標（番号の連続 g 個）が同じ駐車 rank を共有（紙 1 枚を g 目標で使う模型、露出は紙単位）
#include <bits/stdc++.h>
using namespace std;
int N = 64, P = 256, GS = 14;
double kappa = 1.0;
int SH = 1;
vector<uint64_t> A;
int main(int argc, char** argv) {
  ifstream in(argv[1]);
  long iters = atol(argv[2]);
  int mode = atoi(argv[3]);
  if (argc > 4) GS = atoi(argv[4]);
  if (argc > 5) kappa = atof(argv[5]);
  if (argc > 6) SH = atoi(argv[6]);
  int n, k, p, r;
  in >> n >> k >> p >> r;
  A.resize(P);
  for (int i = 0; i < P; i++) {
    string s;
    in >> s;
    uint64_t x = 0;
    for (int j = 0; j < N; j++)
      if (s[j] == '1') x |= 1ull << j;
    A[i] = x;
  }
  mt19937_64 rng(12345);
  // ord[rank] = 窓
  vector<int> ord(N);
  iota(ord.begin(), ord.end(), 0);
  shuffle(ord.begin(), ord.end(), rng);
  // 駐車 rank: GS..N-1。初期は一様
  vector<int> pk(P);
  for (int t = 0; t < P; t++) pk[t] = (t % SH) ? pk[t - 1] : GS + rng() % (N - GS);
  // n0[rank], n1[rank]: rank の窓で未被覆の目標数
  auto evalAll = [&](vector<int>& n0, vector<int>& n1, vector<int>& cap) {
    n0.assign(N, 0), n1.assign(N, 0), cap.assign(N, 0);
    for (int t = 0; t < P; t++) {
      if (t % SH == 0) cap[pk[t]]++;
      for (int rk = pk[t] + 1; rk < N; rk++) {
        int w = ord[rk];
        if (A[t] >> w & 1) n1[rk]++;
        else n0[rk]++;
      }
    }
  };
  auto costW = [&](int a, int b) -> double {
    if (mode == 0) return 0.5 * (a + b);
    if (a + b == 0) return 0;
    return 2.0 * a * b / (a + b);
  };
  auto total = [&](const vector<int>& n0, const vector<int>& n1, const vector<int>& cap, double& flips, double& expo, double& unc) {
    flips = 0, expo = 0, unc = 0;
    for (int rk = 0; rk < N; rk++) {
      flips += costW(n0[rk], n1[rk]);
      unc += n0[rk] + n1[rk];
      expo += SH * kappa * cap[rk] * (cap[rk] - 1) / 2.0;
    }
    return flips + expo;
  };
  vector<int> n0, n1, cap;
  evalAll(n0, n1, cap);
  double fl, ex, un;
  double cur = total(n0, n1, cap, fl, ex, un);
  double T0 = 3, T1 = 0.01;
  for (long it = 0; it < iters; it++) {
    double T = T0 * pow(T1 / T0, (double)it / iters);
    int typ = rng() % 4;
    if (typ < 3) {
      // 目標 t の駐車 rank を変える
      int t0 = (rng() % P) / SH * SH;
      int np = GS + rng() % (N - GS);
      int op = pk[t0];
      if (np == op) continue;
      double d = 0;
      int lo = min(op, np) + 1, hi = max(op, np);  // rank lo..hi の未被覆が変わる
      // op < np: rank op+1..np が被覆に戻る（未被覆から外す）。op > np: rank np+1..op が未被覆に
      int sgn = (op < np) ? -1 : 1;
      for (int rk = lo; rk <= hi; rk++) {
        int w = ord[rk];
        int a0 = n0[rk], a1 = n1[rk], c0 = a0, c1 = a1;
        for (int t = t0; t < t0 + SH; t++) {
          int b = A[t] >> w & 1;
          if (b) c1 += sgn; else c0 += sgn;
        }
        d += costW(c0, c1) - costW(a0, a1);
      }
      d += SH * kappa * ((cap[np]) - (cap[op] - 1));  // c(c-1)/2 の差分
      if (d <= 0 || exp(-d / T) > (rng() % 1000000) / 1e6) {
        for (int rk = lo; rk <= hi; rk++) {
          int w = ord[rk];
          for (int t = t0; t < t0 + SH; t++) {
            int b = A[t] >> w & 1;
            if (b) n1[rk] += sgn;
            else n0[rk] += sgn;
          }
        }
        cap[op]--, cap[np]++;
        for (int t = t0; t < t0 + SH; t++) pk[t] = np;
        cur += d;
      }
    } else {
      // 深い側の隣り合う 2 rank の窓を入れ替える
      int rk = GS + rng() % (N - GS - 1);
      int w1 = ord[rk], w2 = ord[rk + 1];
      // rank rk の窓が w2 に、rk+1 が w1 に。未被覆の集合: rank rk は pk<rk の目標、rk+1 は pk<rk+1 の目標
      int a0 = 0, a1 = 0, b0 = 0, b1 = 0;
      for (int t = 0; t < P; t++) {
        if (pk[t] < rk) {
          if (A[t] >> w2 & 1) a1++;
          else a0++;
        }
        if (pk[t] < rk + 1) {
          if (A[t] >> w1 & 1) b1++;
          else b0++;
        }
      }
      double d = costW(a0, a1) + costW(b0, b1) - costW(n0[rk], n1[rk]) - costW(n0[rk + 1], n1[rk + 1]);
      if (d <= 0 || exp(-d / T) > (rng() % 1000000) / 1e6) {
        swap(ord[rk], ord[rk + 1]);
        n0[rk] = a0, n1[rk] = a1, n0[rk + 1] = b0, n1[rk + 1] = b1;
        cur += d;
      }
    }
  }
  evalAll(n0, n1, cap);
  cur = total(n0, n1, cap, fl, ex, un);
  // 同じ設計を両方の尺度で
  int sm = mode;
  mode = 0;
  double flA, exA, unA;
  total(n0, n1, cap, flA, exA, unA);
  mode = 1;
  double flB, exB, unB;
  total(n0, n1, cap, flB, exB, unB);
  mode = sm;
  printf("share=%d mode=%d GS=%d kappa=%.2f : per order  uncovered=%.2f  flips(0.5/cell)=%.3f  flips(last-color)=%.3f  expo=%.3f  obj=%.3f\n", SH, mode, GS, kappa,
         unA / P, flA / P, flB / P, exA / P, cur / P);
  // 色のそろい具合
  double bias = 0, wsum = 0;
  for (int rk = GS; rk < N; rk++) {
    int m = n0[rk] + n1[rk];
    if (m) bias += (double)max(n0[rk], n1[rk]) / m * m, wsum += m;
  }
  printf("  weighted majority fraction=%.3f\n", bias / max(1.0, wsum));
}

// rw_group.cc — ランダム枝探索 第4回: 4 目標 3 枚グループを 1 窓ずつ厳密に解く
// 各目標は 3 枚 {X,Y,Z} の「順序付きの部分集合」を一番上に重ねて表示する（使わない紙は駐車して隠れている＝自由アクセスの理想化）。
// 窓ごとに 3 枚のセル（白/黒/穴 = 27 通り）を選ぶ。4 目標の色パターン（16 通り）ごとに最小コスト:
//   目標ごとに: 最初に台がある紙の色が正しければ 0、誤色なら E（確定誤り）、どの紙も穴なら U（未被覆→期待 0.5 反転）
// 全 16^4 通りの「目標→重ね方」の組み合わせを総当たりし、
//   完全に表示できるパターン数（コスト 0）、平均コスト（パターン一様）、使う紙の枚数 を出す。
// さらに、パターンの頻度を「組分けで偏らせた」場合の参考として、上位 k パターンだけ数えた値も出す。
#include <bits/stdc++.h>
using namespace std;
int main(int argc, char** argv) {
  double U = argc > 1 ? atof(argv[1]) : 0.5;
  double E = argc > 2 ? atof(argv[2]) : 1e9;
  // 順序付き部分集合の列挙
  vector<vector<int>> subs;
  subs.push_back({});
  for (int a = 0; a < 3; a++) subs.push_back({a});
  for (int a = 0; a < 3; a++)
    for (int b = 0; b < 3; b++)
      if (a != b) subs.push_back({a, b});
  for (int a = 0; a < 3; a++)
    for (int b = 0; b < 3; b++)
      for (int c = 0; c < 3; c++)
        if (a != b && b != c && a != c) subs.push_back({a, b, c});
  int S = subs.size();  // 16
  auto name = [&](const vector<int>& v) {
    string s;
    for (int x : v) s += "XYZ"[x];
    return s.empty() ? string("-") : s;
  };
  struct Res {
    int perfect;
    double avg;
    int papers;
    array<int, 4> comb;
    int mask;
  };
  vector<Res> all;
  for (int i0 = 0; i0 < S; i0++)
    for (int i1 = 0; i1 < S; i1++)
      for (int i2 = 0; i2 < S; i2++)
        for (int i3 = 0; i3 < S; i3++) {
          array<int, 4> cb = {i0, i1, i2, i3};
          int perfect = 0, mask = 0;
          double sum = 0;
          for (int p = 0; p < 16; p++) {
            double best = 1e18;
            for (int cell = 0; cell < 27; cell++) {
              int cs[3] = {cell % 3, cell / 3 % 3, cell / 9};  // 0 白 1 黒 2 穴
              double c = 0;
              for (int t = 0; t < 4; t++) {
                int want = p >> t & 1;
                int shown = -1;
                for (int x : subs[cb[t]])
                  if (cs[x] != 2) {
                    shown = cs[x];
                    break;
                  }
                if (shown < 0) c += U;
                else if (shown != want) c += E;
              }
              best = min(best, c);
            }
            if (best == 0) perfect++, mask |= 1 << p;
            sum += best;
          }
          int papers = 0;
          for (int t = 0; t < 4; t++) papers += subs[cb[t]].size();
          all.push_back({perfect, sum / 16, papers, cb, mask});
        }
  // 紙の枚数ごとの最良（完全パターン数の最大、平均コストの最小）
  map<int, pair<int, double>> bestByPapers;
  for (auto& r : all) {
    auto& b = bestByPapers[r.papers];
    if (b.first == 0 && b.second == 0) b = {r.perfect, r.avg};
    b.first = max(b.first, r.perfect);
    b.second = min(b.second, r.avg);
  }
  printf("U=%.2f E=%.0e\n", U, E);
  printf("papers-used(4 targets) : max perfect patterns / min avg cost per window-target-set\n");
  for (auto [k, v] : bestByPapers) printf("  %2d : %2d / %.4f\n", k, v.first, v.second);
  // 07 の構造
  auto idx = [&](string s) {
    for (int i = 0; i < S; i++)
      if (name(subs[i]) == s) return i;
    return -1;
  };
  array<int, 4> g07 = {idx("X"), idx("Y"), idx("ZX"), idx("ZY")};
  for (auto& r : all)
    if (r.comb == g07) printf("07 structure X,Y,ZX,ZY: perfect=%d avg=%.4f papers=%d\n", r.perfect, r.avg, r.papers);
  // 完全パターン数が最大の組み合わせ（紙の枚数が少ない順に数個）
  int mp = 0;
  for (auto& r : all) mp = max(mp, r.perfect);
  printf("max perfect = %d; examples:\n", mp);
  vector<Res> top;
  for (auto& r : all)
    if (r.perfect >= mp - 1) top.push_back(r);
  sort(top.begin(), top.end(), [](auto& a, auto& b) {
    if (a.papers != b.papers) return a.papers < b.papers;
    if (a.perfect != b.perfect) return a.perfect > b.perfect;
    return a.avg < b.avg;
  });
  set<pair<int, int>> shown;
  int cnt = 0;
  for (auto& r : top) {
    if (shown.count({r.papers, r.perfect})) continue;
    shown.insert({r.papers, r.perfect});
    printf("  papers=%d perfect=%d avg=%.4f : t1=%s t2=%s t3=%s t4=%s\n", r.papers, r.perfect, r.avg, name(subs[r.comb[0]]).c_str(),
           name(subs[r.comb[1]]).c_str(), name(subs[r.comb[2]]).c_str(), name(subs[r.comb[3]]).c_str());
    if (++cnt > 12) break;
  }
  // 1 目標あたり 1.5 枚（計 6 枚）で、完全パターン数が最大の組み合わせを全部（同型を含む）数える
  map<int, int> hist6;
  for (auto& r : all)
    if (r.papers == 6) hist6[r.perfect]++;
  printf("papers=6 perfect histogram:");
  for (auto [a, b] : hist6) printf(" %d:%d", a, b);
  printf("\n");
}

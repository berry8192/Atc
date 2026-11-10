// rw_shapes16.cc — ランダム枝探索 第23回: ブロックの形（目標 ≤16, 紙 ≤12）の 1 窓の厳密な値（rw_shapes.py の C++ 版）。
// 色パターンが一様なとき、確定誤りなしで覆えない目標の数を最小にする「色を持つ紙の集合 m」を総当たりし、
//   full = 全員を出せる色パターンの割合、unc = 覆えない目標の期待数 / 目標、紙の重み（使う目標の数）を出す。
// 書式は rw_skewdesk と同じ（目標を ','、各目標は上から順の紙の文字。土台は単独の目標、上乗せ紙の色は最初にそれを一番上に持つ目標の色）。
// 使い方: rw_shapes16 spec [spec ...]
#include <bits/stdc++.h>
using namespace std;
int main(int argc, char** argv) {
    for (int a = 1; a < argc; a++) {
        string spec = argv[a];
        vector<vector<int>> tok;
        { stringstream ss(spec); string t; while (getline(ss, t, ',')) { vector<int> v; for (char c : t) v.push_back(c - 'A'); tok.push_back(v); } }
        int T = tok.size(), M = 0;
        for (auto& v : tok) for (int x : v) M = max(M, x + 1);
        vector<int> csrc(M, -1), wgt(M, 0);
        for (int t = 0; t < T; t++) { for (int x : tok[t]) wgt[x]++; if (tok[t].size() == 1) csrc[tok[t][0]] = t; }
        for (int t = 0; t < T; t++) if (tok[t].size() >= 2 && csrc[tok[t][0]] < 0) csrc[tok[t][0]] = t;
        int NP = 1 << T;
        vector<int> best(NP, 99);
        // m を覆えない数の少ない順に
        vector<pair<int, int>> ms;
        vector<vector<pair<int, int>>> cons(1 << M);
        for (int m = 0; m < (1 << M); m++) {
            int u = 0;
            for (int t = 0; t < T; t++) {
                int vis = -1;
                for (int x : tok[t]) if (m >> x & 1) { vis = x; break; }
                if (vis < 0) u++;
                else if (csrc[vis] != t) cons[m].push_back({t, csrc[vis]});
            }
            ms.push_back({u, m});
        }
        sort(ms.begin(), ms.end());
        int left = NP;
        for (auto [u, m] : ms) {
            if (!left) break;
            auto& c = cons[m];
            for (int p = 0; p < NP; p++) {
                if (best[p] <= u) continue;
                bool ok = true;
                for (auto& q : c) if (((p >> q.first) ^ (p >> q.second)) & 1) { ok = false; break; }
                if (ok) { best[p] = u; left--; }
            }
        }
        double s = 0; int full = 0;
        for (int p = 0; p < NP; p++) { s += best[p]; full += best[p] == 0; }
        vector<int> w = wgt; sort(w.rbegin(), w.rend());
        double mean = 0, var = 0; for (int x : w) mean += x; mean /= M; for (int x : w) var += (x - mean) * (x - mean); var /= M;
        printf("%-60s T=%d M=%d full=%.4f unc/target-window=%.4f weight-var=%.3f weights=", spec.c_str(), T, M, (double)full / NP, s / NP / T, var);
        for (int x : w) printf("%d", x);
        printf("\n");
    }
}

// rw_fixpaper.cc — ランダム枝探索 第19回: 「固定の 256 種を当てにした小さな直し用の紙」の価値の上限を、07 の実際の設計で測る。
// 直し用の紙 F = 窓の組 S（s 窓）と色 c。目標 t に効く = S が t の覆えない窓 U_t に全部入り、t の色が S で c と全部一致する。
// （理想化: F を主の紙の真下に差し込めば S の窓だけに色を出せる。掘り出し 0、範囲の制約なし）
// 効く目標の数の最大を、全目標の U_t の s 窓の部分集合を数え上げて求める（s=2..4。s>=5 の最大は s=4 の最大以下）。
// 価値（1 注文あたり）= 効く目標数/256 × E[max(0, 誤りの窓の数 − 2)]（差し込み + 戻すで 2 手、誤りは各窓 1/2 で 1 手）
// 使い方: g++ -O2 -o bin/rw_fixpaper tools/rw_fixpaper.cc && bin/rw_fixpaper dump0.txt [R0 SMAX]（s>=5 は rank>=R0 の窓だけ数える）
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
int main(int argc, char** argv) {
    ifstream in(argv[1]);
    string line;
    map<int, u64> supp; int rk[64]; int R0 = argc > 2 ? atoi(argv[2]) : 0; int SMAX = argc > 3 ? atoi(argv[3]) : 4;
    vector<u64> tg(256);
    vector<vector<int>> ml(256);
    while (getline(in, line)) {
        istringstream ss(line);
        string tag; ss >> tag;
        if (tag == "DW") { int w, r; ss >> w >> r; rk[w] = r; }
        else if (tag == "DP") { int k, a; u64 s, c; ss >> k >> a >> s >> c; supp[k] = s; }
        else if (tag == "DT") { int a; u64 t; ss >> a >> t; tg[a] = t; int k; while (ss >> k) ml[a].push_back(k); }
    }
    vector<vector<int>> U(256);
    double avgU = 0;
    for (int a = 0; a < 256; a++) {
        u64 cov = 0; for (int k : ml[a]) cov |= supp[k];
        for (int w = 0; w < 64; w++) if (!(cov >> w & 1)) U[a].push_back(w);
        avgU += U[a].size();
    }
    // 主の紙 1 枚の価値の目安: 台の窓 × 使う目標数 × 0.39 / 256 の平均
    map<int, int> users; for (int a = 0; a < 256; a++) for (int k : ml[a]) users[k]++;
    double mv = 0; for (auto [k, n] : users) mv += __builtin_popcountll(supp[k]) * n; mv = mv / users.size() * 0.39 / 256;
    printf("%s: 覆えない窓/目標 %.1f, 主の紙 1 枚の価値の目安 %.3f 手/注文\n", argv[1], avgU / 256, mv);
    for (int s = 2; s <= SMAX; s++) {
        unordered_map<u64, int> cnt; cnt.reserve(1 << 22);
        // key: S を 64bit マスクで持ち、色は t&S。2 つを混ぜたハッシュではなく、(S, c) を別々に持つため pair を 1 つの文字列にせず 2 段の map に
        unordered_map<u64, unordered_map<u64, int>> m2;
        long long tot = 0;
        for (int a = 0; a < 256; a++) {
            vector<int> u; for (int w : U[a]) if (s <= 4 || rk[w] >= R0) u.push_back(w); int n = u.size();
            vector<int> idx(s); iota(idx.begin(), idx.end(), 0);
            if (n < s) continue;
            while (true) {
                u64 S = 0; for (int i : idx) S |= 1ULL << u[i];
                m2[S][tg[a] & S]++; tot++;
                int i = s - 1; while (i >= 0 && idx[i] == n - s + i) i--;
                if (i < 0) break;
                idx[i]++; for (int j = i + 1; j < s; j++) idx[j] = idx[j - 1] + 1;
            }
        }
        int best = 0; map<int, long long> hist; vector<int> all;
        for (auto& [S, mm] : m2) for (auto& [c, v] : mm) { best = max(best, v); hist[v]++; all.push_back(v); }
        sort(all.rbegin(), all.rend());
        double g = 0; for (int k = 0; k <= s; k++) { double p = 1; for (int i = 0; i < k; i++) p = p * (s - i) / (i + 1); g += p * max(0, k - 2) / pow(2, s); }
        long long top10 = 0; for (int i = 0; i < 10 && i < (int)all.size(); i++) top10 += all[i];
        printf("  s=%d: 効く目標の最大 %d（上位: ", s, best);
        int shown = 0; for (auto it = hist.rbegin(); it != hist.rend() && shown < 4; ++it, ++shown) printf("%d目標×%lld組 ", it->first, it->second);
        printf("）→ 1 枚の価値 %.4f 手/注文（E[max(0,誤り-2)]=%.3f）、上位 10 枚の和 %.4f\n", best / 256.0 * g, g, top10 / 256.0 * g);
        // s>=5 の上界: s=4 の最大目標数 × E[max(0, Bin(s,1/2)-2)]
        if (s == 4) for (int t = 5; t <= 8; t++) {
            double gg = 0; for (int k = 0; k <= t; k++) { double p = 1; for (int i = 0; i < k; i++) p = p * (t - i) / (i + 1); gg += p * max(0, k - 2) / pow(2, t); }
            printf("    s=%d の上界: %d 目標 × %.3f / 256 = %.4f 手/注文\n", t, best, gg, best * gg / 256);
        }
    }
}

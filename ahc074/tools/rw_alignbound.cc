// rw_alignbound.cc — ランダム枝探索 第29回（N5h × 下界を考える）
// 08_skew の設計（AHC_DCACHE の書き出し）で、切り詰め（主の最も深い待機 rank より深い窓）で覆えない窓の
// 「色そろえ」が最大でどこまで効くかの上限を出す。
//   模型: 窓 w で切り詰められる目標の集合 S_w（rank(w) > c_t）。次に w が必要になったとき、見えている色は
//         「S_w の中の直前の利用者の色」（N5h の模型。0.5 からの改善の上限を見るため、楽観的な仮定）。
//         誤りの期待値 = Σ_w 2·W·(n−W)/(n−1) / 256（n=|S_w|, W=白の数）
//   上限の焼きなまし: 目標ごとの切り詰めの深さ c_t の割り当て（多重集合は 08 のまま）と、深い窓の順番を
//         色そろえだけを目的に自由に動かす（掘り出し・パターンの穴・ブロックの紙の共有は無視 = 甘い上限）
// 使い方: rw_alignbound input.txt dcache_dir [iters=20000000] [seed=1] [mode=0|1] [truncOnly=0|1] [cntw=0.5]
//   mode 0: 目標ごとの切り詰めの深さを自由に入れ替え（甘い上限）/ 1: 同じ重さの紙どうしで待機の rank を入れ替え（区間の重さの並びが同じなので掘り出しは不変。ただし覆いの模型が甘く、覆えない窓の数が不自然に減るので参考値）
//   mode 2: mode 0 と同じだが、パターンの穴を窓ごとの固定の利用者として数える（覆えない窓の数は動かない。第29回の本命の上限）
//   mode 3: mode 1（同じ重さの紙の rank の入れ替え、目標の切り詰め = 主の最も深い rank）に mode 2 の固定の穴を合わせたもの（ブロックの紙の共有込み）
//   パターンの穴（主の最も深い待機より浅い窓で覆えない窓）は窓の集合として固定し、truncOnly=0 なら色の混ざりに数える
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
const int N = 64;
int main(int argc, char** argv) {
    ifstream in(argv[1]);
    string dcdir = argv[2];
    long long IT = argc > 3 ? atoll(argv[3]) : 20000000;
    unsigned seed = argc > 4 ? atoi(argv[4]) : 1;
    int n_, k_, P, R; in >> n_ >> k_ >> P >> R;
    vector<u64> tgt(P);
    for (int i = 0; i < P; i++) { string s; in >> s; u64 m = 0; for (int j = 0; j < N; j++) if (s[j] == '1') m |= 1ULL << j; tgt[i] = m; }
    u64 h = 1469598103934665603ULL;
    for (u64 t : tgt) { h ^= t; h *= 1099511628211ULL; h ^= h >> 29; }
    h ^= (u64)8 * 0x9E3779B97F4A7C15ULL;
    char buf[64]; snprintf(buf, sizeof(buf), "/%016llx.txt", (unsigned long long)h);
    ifstream dc(dcdir + buf);
    if (!dc) { fprintf(stderr, "no dcache\n"); return 1; }
    int GS, np; dc >> GS >> np;
    vector<int> rankOfWin(N), winOfRank(N);
    for (int w = 0; w < N; w++) { dc >> rankOfWin[w]; winOfRank[rankOfWin[w]] = w; }
    vector<u64> sup(np), col(np); vector<int> pwin(np);
    for (int i = 0; i < np; i++) { int sg, wp; dc >> sup[i] >> col[i] >> sg >> pwin[i] >> wp; }
    vector<int> cut(P); vector<u64> cov(P, 0);
    for (int a = 0; a < P; a++) {
        int role, g, c; dc >> role >> g >> c;
        int mx = -1;
        for (int i = 0; i < c; i++) { int x; dc >> x; mx = max(mx, rankOfWin[pwin[x]]); cov[a] |= sup[x]; }
        cut[a] = mx;
    }
    // 実際の覆えない窓の内訳（切り詰め / それ以外）
    double trunc = 0, other = 0;
    for (int a = 0; a < P; a++) for (int w = 0; w < N; w++) if (!(cov[a] >> w & 1)) { if (rankOfWin[w] > cut[a]) trunc++; else other++; }
    printf("uncovered/target: truncation %.2f other %.2f\n", trunc / P, other / P);
    // 模型: 窓 w で覆えない目標 = 切り詰め (rank(w) > c_t) か パターンの穴 (holes[t] の窓、固定)
    vector<u64> holes(P);
    for (int a = 0; a < P; a++) { holes[a] = 0; for (int w = 0; w < N; w++) if (!(cov[a] >> w & 1) && rankOfWin[w] <= cut[a]) holes[a] |= 1ULL << w; }
    int MODE = argc > 5 ? atoi(argv[5]) : 0;  // 0: 目標ごとの c を自由に入れ替え / 1: 同じ重さの紙どうしで rank を入れ替え（掘り出しは不変）
    int TRUNCONLY = argc > 6 ? atoi(argv[6]) : 0;  // 1: パターンの穴を数えない（N5h の探索者の模型）
    const double CNTW = argc > 7 ? atof(argv[7]) : 0.5;  // 覆えない窓 1 つの値（0.5 で中立、1.0 以上なら窓を増やす動きは損）
    vector<int> wr2 = winOfRank, c = cut;
    vector<int> nR(N, 0), WR(N, 0);
    // MODE 2: 切り詰めは mode 0 と同じく目標ごとに自由、パターンの穴は窓ごとの固定の利用者（hn, hw）として足す（覆えない数は不変）
    vector<int> hn(N, 0), hw(N, 0);
    if (MODE >= 2) for (int a = 0; a < P; a++) for (int w = 0; w < N; w++) if (holes[a] >> w & 1) { hn[w]++; hw[w] += tgt[a] >> w & 1; }
    auto unc = [&](int a, int r) { int w = wr2[r]; return c[a] < r || (!TRUNCONLY && MODE < 2 && (holes[a] >> w & 1)); };
    auto rebuild = [&]() {
        double tot = 0;
        for (int r = GS; r < N; r++) {
            nR[r] = 0; WR[r] = 0; int w = wr2[r];
            for (int a = 0; a < P; a++) if (unc(a, r)) { nR[r]++; WR[r] += tgt[a] >> w & 1; }
            nR[r] += hn[w]; WR[r] += hw[w];
            int n = nR[r], W = WR[r];
            tot += (n >= 2 ? 2.0 * W * (n - W) / (n - 1) : 0.0) - 0.5 * n + (CNTW - 0.5) * n;
        }
        return tot;
    };
    // 焼きなましの目的は「表の誤り − 0.5 × 覆えない数」（色そろえの分だけ。覆えない窓の数の増減は五分五分の値で中立にする。
    // 固定したパターンの穴と切り詰めが重なると数が減るので、それを得と数えないため）
    auto termR = [&](int r) { int n = nR[r], W = WR[r]; return (n >= 2 ? 2.0 * W * (n - W) / (n - 1) : 0.0) - 0.5 * n + (CNTW - 0.5) * n; };
    auto stats = [&](const char* tag, double tot) {
        double maj = 0, nn = 0, half = 0;
        for (int r = GS; r < N; r++) if (nR[r]) { maj += max(WR[r], nR[r] - WR[r]); nn += nR[r]; if (nR[r] >= 2) half += 0.5 * nR[r] * nR[r] / (nR[r] - 1.0); }
        double err = 0; for (int r = GS; r < N; r++) if (nR[r] >= 2) err += 2.0 * WR[r] * (nR[r] - WR[r]) / (nR[r] - 1);
        printf("%s: model errors/order %.3f  excess over coin-flip %.3f  uncovered/order %.2f  err/uncovered %.3f  majority %.3f\n", tag, err / P, tot / P, nn / P, err / nn, maj / nn);
    };
    double base = rebuild();
    stats("08 design", base);
    // 目標 a の c を nc に変える（差分）
    auto setCut = [&](int a, int nc) {
        double d = 0;
        int lo = min(c[a], nc), hi = max(c[a], nc);
        for (int r = max(lo + 1, GS); r <= hi && r < N; r++) {
            int w = wr2[r];
            bool before = unc(a, r);
            int oc = c[a]; c[a] = nc; bool after = unc(a, r); c[a] = oc;
            if (before == after) continue;
            double o = termR(r);
            int col = tgt[a] >> w & 1;
            if (after) { nR[r]++; WR[r] += col; } else { nR[r]--; WR[r] -= col; }
            d += termR(r) - o;
        }
        c[a] = nc;
        return d;
    };
    // 紙 → 使う目標、紙の rank
    vector<vector<int>> users(np);
    vector<vector<int>> mains(P);
    {
        ifstream dc2(dcdir + buf);
        int g2, n2; dc2 >> g2 >> n2; for (int w = 0; w < N; w++) { int x; dc2 >> x; }
        for (int i = 0; i < np; i++) { u64 a, b; int sg, win, wp; dc2 >> a >> b >> sg >> win >> wp; }
        for (int a = 0; a < P; a++) { int role, g, cc; dc2 >> role >> g >> cc; for (int i = 0; i < cc; i++) { int x; dc2 >> x; mains[a].push_back(x); users[x].push_back(a); } }
    }
    vector<int> prk(np), pwt(np);
    for (int i = 0; i < np; i++) { prk[i] = rankOfWin[pwin[i]]; pwt[i] = (int)users[i].size(); }
    mt19937_64 rg(seed);
    double cur = base;
    double T0 = 2.0, T1 = 0.01;
    auto U01 = [&]() { return (rg() >> 11) * (1.0 / 9007199254740992.0); };
    for (long long it = 0; it < IT; it++) {
        double T = T0 * pow(T1 / T0, (double)it / IT);
        if (rg() % 8 == 0) {
            int r1 = GS + rg() % (N - GS), r2 = GS + rg() % (N - GS);
            if (r1 == r2) continue;
            double old = termR(r1) + termR(r2);
            int o1n = nR[r1], o1w = WR[r1], o2n = nR[r2], o2w = WR[r2];
            swap(wr2[r1], wr2[r2]);
            for (int r : {r1, r2}) { nR[r] = 0; WR[r] = 0; int w = wr2[r]; for (int a = 0; a < P; a++) if (unc(a, r)) { nR[r]++; WR[r] += tgt[a] >> w & 1; } nR[r] += hn[w]; WR[r] += hw[w]; }
            double d = termR(r1) + termR(r2) - old;
            if (d <= 0 || exp(-d / T) > U01()) cur += d;
            else { swap(wr2[r1], wr2[r2]); nR[r1] = o1n; WR[r1] = o1w; nR[r2] = o2n; WR[r2] = o2w; }
        } else if (MODE == 0 || MODE == 2) {
            int a = rg() % P, b = rg() % P;
            if (c[a] == c[b]) continue;
            int ca = c[a], cb = c[b];
            double d = setCut(a, cb); d += setCut(b, ca);
            if (d <= 0 || exp(-d / T) > U01()) cur += d;
            else { setCut(b, cb); setCut(a, ca); }
        } else {
            int p = rg() % np, q = rg() % np;
            if (p == q || pwt[p] != pwt[q] || prk[p] == prk[q]) continue;
            vector<int> aff = users[p]; for (int a : users[q]) aff.push_back(a);
            sort(aff.begin(), aff.end()); aff.erase(unique(aff.begin(), aff.end()), aff.end());
            vector<int> oldc; for (int a : aff) oldc.push_back(c[a]);
            swap(prk[p], prk[q]);
            double d = 0;
            for (int a : aff) { int mx = -1; for (int x : mains[a]) mx = max(mx, prk[x]); d += setCut(a, mx); }
            if (d <= 0 || exp(-d / T) > U01()) cur += d;
            else { swap(prk[p], prk[q]); for (size_t i = 0; i < aff.size(); i++) setCut(aff[i], oldc[i]); }
        }
    }
    double chk = rebuild();
    char tag[128]; snprintf(tag, sizeof(tag), "alignment-only SA mode=%d truncOnly=%d (%lld it, inc %.3f)", MODE, TRUNCONLY, IT, cur / P);
    stats(tag, chk);
    printf("  alignment gain vs 08 design (excess change): %.3f wrong windows/order\n", (base - chk) / P);
    return 0;
}

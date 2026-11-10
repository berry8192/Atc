// desk07p: 比較用。ペア一致集合ステンシル 128 枚 + 浅い窓 (rank<S) に単セル 2 枚ずつ、desk07 と同じ机上モデル
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
static inline int pc(u64 x) { return __builtin_popcountll(x); }
int P; vector<u64> A; mt19937_64 rng(7);
double U01() { return (rng() >> 11) * (1.0 / 9007199254740992.0); }
int main(int argc, char** argv) {
    int S = argc > 1 ? atoi(argv[1]) : 32;
    int N, K, R; cin >> N >> K >> P >> R;
    A.resize(P);
    for (int i = 0; i < P; i++) { string s; cin >> s; u64 x = 0; for (int j = 0; j < N; j++) if (s[j] == '1') x |= 1ULL << j; A[i] = x; }
    // ペア (貪欲 + 2-opt)
    vector<int> mate(P, -1);
    vector<tuple<int,int,int>> pr;
    for (int a = 0; a < P; a++) for (int b = a + 1; b < P; b++) pr.push_back({64 - pc(A[a] ^ A[b]), a, b});
    sort(pr.rbegin(), pr.rend());
    for (auto [ag, a, b] : pr) if (mate[a] < 0 && mate[b] < 0) { mate[a] = b; mate[b] = a; }
    vector<u64> want, col;
    for (int a = 0; a < P; a++) if (a < mate[a]) { u64 s = ~(A[a] ^ A[mate[a]]); want.push_back(s); col.push_back(A[a]); }
    int NS = want.size();
    vector<int> rk(NS);
    auto pre = [&](int r) { return r >= 63 ? ~0ULL : ((1ULL << (r + 1)) - 1); };
    for (int k = 0; k < NS; k++) { do rk[k] = 63 - (int)(rng() % 20); while (!(want[k] >> rk[k] & 1)); }
    auto evalAll = [&](double& fl, double& ex, int& ms) {
        vector<int> cnt(64, 0); vector<array<int,2>> has(64, {0,0});
        for (int k = 0; k < NS; k++) { cnt[rk[k]]++; has[rk[k]][col[k] >> rk[k] & 1] = 1; }
        fl = 0; ex = 0;
        for (int k = 0; k < NS; k++) { fl += 2 * (64 - pc(want[k] & pre(rk[k]))) * 0.5; ex += 2 * (cnt[rk[k]] - 1) / 2.0; }
        ms = 0; for (int r = S; r < 64; r++) ms += !has[r][0] + !has[r][1];
        return fl + ex + 30.0 * max(0, ms + 2 * S + NS - 192);
    };
    double fl, ex; int ms;
    double cur = evalAll(fl, ex, ms);
    long long IT2 = 300000;
    for (long long it = 0; it < IT2; it++) {
        double T = 3.0 * pow(0.01, (double)it / IT2);
        int k = rng() % NS; int old = rk[k];
        int nr = (rng() % 2) ? S + rng() % (64 - S) : max(S, min(63, old + (int)(rng() % 5) - 2));
        if (nr == old || !(want[k] >> nr & 1)) continue;
        rk[k] = nr;
        double nv = evalAll(fl, ex, ms);
        if (nv <= cur || exp((cur - nv) / T) > U01()) cur = nv; else rk[k] = old;
    }
    cur = evalAll(fl, ex, ms);
    printf("pairs S=%d: flips %.2f + paint/remove 2.00 + expose %.2f = %.2f per target (papers %d)\n", S, fl / P, ex / P, (fl + ex) / P + 2, NS + 2 * S + ms);
}

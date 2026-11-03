// notes_beyond §4: 「静的に隠す」を外した緩めた問題の焼きなまし（64 ビット・紙 192 枚・目標 256 個そのまま）
// 費用 = Σ_目標 [ Σ_主 掘り出し(主) + φ × 覆えないビット(目標) ] / 256 （+ 主を置く・戻す 2 × 1.5 は定数なので足さない）
//   掘り出し(y) = min_{b ∈ 色のあるビット(y)} #{ y より重ねの上にいて b に色のある紙 }（どんな状態でも成り立つ下限の形。待つ紙が他のビットで顔を出す損は数えない = 甘い）
//   紙の色は「その紙が一番上の主になる目標の色」に合わせる（主の下の紙は上の主が覆うビットでは色を問わない）。誤った色を表に出す変更は採らない
//   反転の両色の決まり、2 枚の主を出す順、待つ紙が顔を出したときの直しは数えない（どれも階段でない形に甘い）
// 使い方: relax <設計キャッシュ> <入力> [反復 1e6 単位] [φ] [乱数] [mode]
//   mode 0: 自由（色の足し引き・重ねの入れ替え）、mode 1: 色を足すのは禁止（引くのと重ねの入れ替えだけ）
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
int nP, GS; int rk[64];
vector<u64> supp, colr, supp0; vector<int> win;
vector<vector<int>> ml; vector<u64> tgt;
vector<vector<int>> usersOf;   // 紙 → 使う目標
int ordv[256], posv[256];
static short cnt[256][64];
int dig[256]; int useN[256];
double PHI = 0.37;
mt19937_64 rng(1);
int unc[256];
int calcDig(int y) { int best = 1000; u64 s = supp[y]; while (s) { int b = __builtin_ctzll(s); s &= s - 1; best = min(best, (int)cnt[y][b]); } return s == 0 && supp[y] == 0 ? 0 : best; }
void rebuildAll() {
    short c[64] = {0};
    for (int p = 0; p < nP; p++) { int y = ordv[p]; for (int b = 0; b < 64; b++) cnt[y][b] = c[b]; u64 s = supp[y]; while (s) { int b = __builtin_ctzll(s); s &= s - 1; c[b]++; } }
    for (int y = 0; y < nP; y++) dig[y] = calcDig(y);
}
int calcUnc(int a) { u64 c = 0; for (int x : ml[a]) c |= supp[x]; return 64 - __builtin_popcountll(c); }
bool okTarget(int a) { u64 d = 0, c = 0; for (int x : ml[a]) { d = (d & ~supp[x]) | (colr[x] & supp[x]); c |= supp[x]; } return ((d ^ tgt[a]) & c) == 0; }
double digSum() { double s = 0; for (int y = 0; y < nP; y++) s += useN[y] * dig[y]; return s / 256; }
double uncSum() { double s = 0; for (int a = 0; a < 256; a++) s += unc[a]; return s / 256; }
int main(int argc, char** argv) {
    ifstream in(argv[1]); in >> GS >> nP;
    for (int w = 0; w < 64; w++) in >> rk[w];
    supp.resize(nP); colr.resize(nP); win.resize(nP);
    for (int i = 0; i < nP; i++) { int sg; double wp; in >> supp[i] >> colr[i] >> sg >> win[i] >> wp; }
    ml.resize(256);
    for (int a = 0; a < 256; a++) { int r, g, c; in >> r >> g >> c; ml[a].resize(c); for (auto& x : ml[a]) in >> x; }
    ifstream ip(argv[2]); int N, K, P, R; ip >> N >> K >> P >> R; tgt.resize(256);
    for (int a = 0; a < 256; a++) { string s; ip >> s; u64 m = 0; for (int j = 0; j < 64; j++) if (s[j] == '1') m |= 1ULL << j; tgt[a] = m; }
    double iters = argc > 3 ? atof(argv[3]) * 1e6 : 2e6; if (argc > 4) PHI = atof(argv[4]); if (argc > 5) rng.seed(atoi(argv[5]));
    int mode = argc > 6 ? atoi(argv[6]) : 0;
    supp0 = supp;
    usersOf.assign(nP, {});
    for (int a = 0; a < 256; a++) for (int x : ml[a]) usersOf[x].push_back(a), useN[x]++;
    // 初めの重ね順: 取っ手のビットの並べ順、束の中は重さの順（08yp の休みの状態に近い）
    vector<int> o(nP); iota(o.begin(), o.end(), 0);
    stable_sort(o.begin(), o.end(), [&](int a, int b) { if (rk[win[a]] != rk[win[b]]) return rk[win[a]] < rk[win[b]]; return useN[a] > useN[b]; });
    if (mode >= 2) shuffle(o.begin(), o.end(), rng);
    for (int p = 0; p < nP; p++) { ordv[p] = o[p]; posv[o[p]] = p; }
    if (mode == 3) {
        // 色を足せるビットに全部足す（目標の色に合う所だけ）
        for (int z = 0; z < nP; z++) for (int b = 0; b < 64; b++) {
            if (supp[z] >> b & 1) continue;
            int need = -1; bool conf = false;
            for (int a : usersOf[z]) { bool top = true, seen = false; for (int x : ml[a]) { if (x == z) { seen = true; continue; } if (seen && (supp[x] >> b & 1)) top = false; } if (!top) continue; int c = tgt[a] >> b & 1; if (need < 0) need = c; else if (need != c) conf = true; }
            if (conf || need < 0) continue;
            u64 os = supp[z], oc = colr[z];
            supp[z] |= 1ULL << b; colr[z] = (colr[z] & ~(1ULL << b)) | ((u64)need << b);
            bool ok = true; for (int a : usersOf[z]) if (!okTarget(a)) ok = false;
            if (!ok) { supp[z] = os; colr[z] = oc; }
        }
    }
    for (int a = 0; a < 256; a++) { unc[a] = calcUnc(a); if (!okTarget(a)) { fprintf(stderr, "bad target %d\n", a); } }
    for (int a = 0; a < 256; a++) unc[a] = calcUnc(a);
    rebuildAll();
    double D0 = digSum(), U0 = uncSum();
    { u64 cover = 0; int vis = 0; for (int p = 0; p < nP; p++) { int y = ordv[p]; if (supp[y] & ~cover) vis++; cover |= supp[y]; } printf("start visible=%d\n", vis); }
    double cur = D0 + PHI * U0, best = cur;
    printf("start dig=%.3f unc=%.3f obj=%.3f\n", D0, U0, cur);
    double T0 = argc > 7 ? atof(argv[7]) : 0.004, T1 = argc > 8 ? atof(argv[8]) : 0.00003;
    long long acc = 0;
    vector<int> aff;
    for (long long it = 0; it < (long long)iters; it++) {
        double T = T0 * pow(T1 / T0, it / iters);
        int typ = rng() % 3;
        if (typ < 2) {
            // 色の足し引き (z, b)
            int z = rng() % nP, b = rng() % 64;
            bool had = supp[z] >> b & 1;
            if (!had && mode == 1 && !(supp0[z] >> b & 1)) continue;
            u64 os = supp[z], oc = colr[z];
            if (had) { supp[z] &= ~(1ULL << b); }
            else {
                // 色: z が一番上の主になる目標の色（食い違えば採らない）
                int need = -1; bool conf = false;
                for (int a : usersOf[z]) {
                    bool top = true; bool seen = false;
                    for (int x : ml[a]) { if (x == z) { seen = true; continue; } if (seen && (supp[x] >> b & 1)) top = false; }
                    if (!top) continue;
                    int c = tgt[a] >> b & 1;
                    if (need < 0) need = c; else if (need != c) conf = true;
                }
                if (conf) continue;
                if (need < 0) need = 0;
                supp[z] |= 1ULL << b; colr[z] = (colr[z] & ~(1ULL << b)) | ((u64)need << b);
            }
            bool ok = true;
            for (int a : usersOf[z]) if (!okTarget(a)) { ok = false; break; }
            if (!ok) { supp[z] = os; colr[z] = oc; continue; }
            // 差分: z より下の紙の cnt[.][b]、z 自身の掘り出し、z を使う目標の覆えない数
            double d = 0;
            int pz = posv[z]; int delta = had ? -1 : 1;
            aff.clear();
            for (int p = pz + 1; p < nP; p++) { int y = ordv[p]; cnt[y][b] += delta; if (supp[y] >> b & 1) aff.push_back(y); }
            aff.push_back(z);
            vector<pair<int,int>> oldd; oldd.reserve(aff.size());
            for (int y : aff) { oldd.push_back({y, dig[y]}); int nd = calcDig(y); d += useN[y] * (nd - dig[y]) / 256.0; dig[y] = nd; }
            vector<pair<int,int>> oldu;
            for (int a : usersOf[z]) { oldu.push_back({a, unc[a]}); int nu = calcUnc(a); d += PHI * (nu - unc[a]) / 256.0; unc[a] = nu; }
            if (d <= 0 || exp(-d / T) > (rng() % 1000000) / 1e6) { cur += d; acc++; }
            else {
                supp[z] = os; colr[z] = oc;
                for (int p = pz + 1; p < nP; p++) cnt[ordv[p]][b] -= delta;
                for (auto& q : oldd) dig[q.first] = q.second;
                for (auto& q : oldu) unc[q.first] = q.second;
            }
        } else {
            // 重ねの中で 1 枚を別の位置へ（近くへ）
            int z = rng() % nP; int pz = posv[z];
            int span = 1 + rng() % 12; int pn = pz + ((rng() & 1) ? span : -span);
            if (pn < 0 || pn >= nP || pn == pz) continue;
            // 状態を保存（影響範囲だけ）
            int lo = min(pz, pn), hi = max(pz, pn);
            static short sc[256][64]; static int sd[256];
            for (int p = lo; p <= hi; p++) { int y = ordv[p]; memcpy(sc[p], cnt[y], sizeof(cnt[y])); sd[p] = dig[y]; }
            vector<int> so(ordv + lo, ordv + hi + 1);
            // 動かす
            if (pn > pz) { for (int p = pz; p < pn; p++) { ordv[p] = ordv[p + 1]; posv[ordv[p]] = p; } }
            else { for (int p = pz; p > pn; p--) { ordv[p] = ordv[p - 1]; posv[ordv[p]] = p; } }
            ordv[pn] = z; posv[z] = pn;
            // cnt の作り直し（lo..hi）
            short c[64];
            if (lo == 0) memset(c, 0, sizeof(c));
            else { int y0 = ordv[lo - 1]; for (int b = 0; b < 64; b++) c[b] = cnt[y0][b] + ((supp[y0] >> b) & 1); }
            double d = 0;
            for (int p = lo; p <= hi; p++) { int y = ordv[p]; int od = dig[y]; memcpy(cnt[y], c, sizeof(c)); u64 s = supp[y]; while (s) { int b = __builtin_ctzll(s); s &= s - 1; c[b]++; } int nd = calcDig(y); d += useN[y] * (nd - od) / 256.0; dig[y] = nd; }
            if (d <= 0 || exp(-d / T) > (rng() % 1000000) / 1e6) { cur += d; acc++; }
            else {
                for (int p = lo; p <= hi; p++) { ordv[p] = so[p - lo]; posv[ordv[p]] = p; }
                for (int p = lo; p <= hi; p++) { int y = ordv[p]; memcpy(cnt[y], sc[p], sizeof(cnt[y])); dig[y] = sd[p]; }
            }
        }
        if (cur < best) best = cur;
    }
    rebuildAll();
    for (int a = 0; a < 256; a++) unc[a] = calcUnc(a);
    double D1 = digSum(), U1 = uncSum();
    // 静的に隠すからのずれ: 待つ紙のうち 2 つ以上のビットで列の先頭になる紙、取っ手より後ろの色
    u64 cover = 0; int multi = 0, vis = 0;
    for (int p = 0; p < nP; p++) { int y = ordv[p]; u64 v = supp[y] & ~cover; int k = __builtin_popcountll(v); if (k) vis++; if (k >= 2) multi++; cover |= supp[y]; }
    int dig0 = 0; for (int y = 0; y < nP; y++) if (dig[y] == 0) dig0++;
    int added = 0, removed = 0; for (int y = 0; y < nP; y++) { added += __builtin_popcountll(supp[y] & ~supp0[y]); removed += __builtin_popcountll(supp0[y] & ~supp[y]); }
    printf("cells added=%d removed=%d\n", added, removed);
    printf("end dig=%.3f unc=%.3f obj=%.3f (diff %.3f) acc=%lld visible=%d multiVisible=%d dig0papers=%d\n", D1, U1, D1 + PHI * U1, D1 + PHI * U1 - (D0 + PHI * U0), acc, vis, multi, dig0);
    // 「階段か」の判定: 紙を重ねの上から見て、その紙が列の先頭になるビットの数の分布
    return 0;
}

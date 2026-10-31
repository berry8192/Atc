// rw_interval.cc — ランダム枝探索 第24回（N2b × 小さく厳密に解く）: 深い窓の「区間」1 つの並べ方を平均コスト MDP として厳密に解く。
//
// 模型: 区間に c 枚の紙（紙 i は待機窓で色 col[i]、1 注文あたり利用確率 a[i] = wgt[i]/256）。動かせるのは区間の一番上だけ。
// 1 注文の出来事（互いに排他）:
//   - 紙 j を主として使う（確率 a[j]）: 掘り出し = j の上にある枚数（どけた紙は元の順のまま j の下へ）。j は区間から出る
//   - そうでなく、窓が覆えない（確率 u）: 必要な色 x は白黒 1/2。一番上の色が x になるまで一番上を
//     新しい一番上より下の任意の位置へ動かす（1 手ずつ、どけた紙どうしの順も自由）
//   - 何もない
// 注文の始めに、前の注文で出た紙を区間の任意の位置へ戻す。戻す 1 手そのものは数えない（出す・戻すの 2 手は別勘定）
// 状態 = (区間の並び, 出ている紙)。相対価値反復で平均費用（掘り出し + 反転）を求める。方策:
//   opt      : 戻す位置をこの注文の出来事を知ってから選ぶ（07 の reinsert は必要な色を見て選ぶ）
//   opt-blind: 戻す位置を出来事を知る前に選ぶ
//   sorted   : 戻す紙・反転でどけた紙を重い順の位置へ（上 2 枚の色がそろうときは 1 番目へ）、出来事は見ない
// 物差し: PAIR0 = Σ a × 重い順の位置 (0,1,2,…) + 反転 u(1−Σa)/2、PAIR1 = 0・1 番目をどちらも 0.5（第21回の机上の既定）
// 最後に、各方策の掘り出しと反転の内訳を模擬で出す
// 使い方: rw_interval wgt col u   例: rw_interval 322211 010101 0.6
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
int c;
vector<double> a;
vector<int> col;
u64 enc(const vector<int>& v, int out) {
    u64 x = out + 1;
    for (int i : v) x = x * 16 + i;
    return x * 16 + v.size();
}
struct XR { u64 x; XR(u64 s) : x(s * 0x9E3779B97F4A7C15ULL + 1) {} u64 nx() { x ^= x << 13; x ^= x >> 7; x ^= x << 17; return x; } double d() { return (nx() >> 11) * (1.0 / 9007199254740992.0); } };
int main(int argc, char** argv) {
    string ws = argv[1], cs = argv[2];
    double u = atof(argv[3]);
    c = ws.size();
    for (char ch : ws) a.push_back((ch - '0') / 256.0);
    for (char ch : cs) col.push_back(ch - '0');
    double SA = accumulate(a.begin(), a.end(), 0.0);
    vector<pair<vector<int>, int>> st;
    unordered_map<u64, int> id;
    int F;  // 全 c 枚が区間にいる状態の数 (= c!)
    {
        vector<int> p(c); iota(p.begin(), p.end(), 0);
        do { id[enc(p, -1)] = st.size(); st.push_back({p, -1}); } while (next_permutation(p.begin(), p.end()));
        F = st.size();
        for (int o = 0; o < c; o++) {
            vector<int> q; for (int i = 0; i < c; i++) if (i != o) q.push_back(i);
            do { id[enc(q, o)] = st.size(); st.push_back({q, o}); } while (next_permutation(q.begin(), q.end()));
        }
    }
    int S = st.size();
    vector<int> srt(c); iota(srt.begin(), srt.end(), 0);
    stable_sort(srt.begin(), srt.end(), [&](int x, int y) { return a[x] > a[y]; });
    vector<int> rankOf(c); for (int i = 0; i < c; i++) rankOf[srt[i]] = i;
    // 全 c 枚の並び f についての遷移を前計算
    vector<array<int, 16>> usePos(F), useNext(F);
    vector<array<int, 2>> flipK(F);
    vector<array<vector<int>, 2>> flipNext(F);
    vector<array<int, 2>> flipSorted(F);  // sorted 方策での反転の行き先
    auto sortedInsert = [&](const vector<int>& v, int k, int lo) {  // v の lo 番目以降へ、重い順の位置に。上 2 枚の色がそろうなら 1 番目へ
        int pos = lo; while (pos < (int)v.size() && rankOf[v[pos]] < rankOf[k]) pos++;
        vector<int> r = v; r.insert(r.begin() + pos, k);
        if (r.size() >= 2 && col[r[0]] == col[r[1]]) {
            for (int p2 = max(lo, 1); p2 <= (int)v.size(); p2++) {
                vector<int> r2 = v; r2.insert(r2.begin() + p2, k);
                if (col[r2[0]] != col[r2[1]]) return r2;
            }
        }
        return r;
    };
    for (int f = 0; f < F; f++) {
        auto& v = st[f].first;
        for (int j = 0; j < c; j++) {
            int pos = find(v.begin(), v.end(), j) - v.begin();
            vector<int> r; for (int x : v) if (x != j) r.push_back(x);
            usePos[f][j] = pos; useNext[f][j] = id[enc(r, j)];
        }
        for (int x = 0; x < 2; x++) {
            int k = 0; while (k < c && col[v[k]] != x) k++;
            flipK[f][x] = k;
            if (k == c) { flipK[f][x] = -1; continue; }
            if (k == 0) { flipNext[f][x] = {f}; flipSorted[f][x] = f; continue; }
            vector<int> fl(v.begin(), v.begin() + k), rest(v.begin() + k + 1, v.end());
            int top = v[k];
            set<int> seen;
            sort(fl.begin(), fl.end());
            do {
                int n = fl.size() + rest.size();
                vector<int> sel(n, 0); for (int i = 0; i < (int)fl.size(); i++) sel[n - 1 - i] = 1;
                do {
                    vector<int> r = {top}; int fi = 0, ri = 0;
                    for (int i = 0; i < n; i++) r.push_back(sel[i] ? fl[fi++] : rest[ri++]);
                    seen.insert(id[enc(r, -1)]);
                } while (next_permutation(sel.begin(), sel.end()));
            } while (next_permutation(fl.begin(), fl.end()));
            flipNext[f][x].assign(seen.begin(), seen.end());
            vector<int> r(v.begin() + k, v.end());
            for (int i = 0; i < k; i++) {
                vector<int> tail(r.begin() + 1, r.end());
                vector<int> rr = sortedInsert(r, v[i], 1);
                r = rr;
            }
            flipSorted[f][x] = id[enc(r, -1)];
        }
    }
    // 出ている紙の戻し先
    vector<vector<int>> insAll(S);
    vector<int> insSorted(S);
    for (int s = 0; s < S; s++) {
        auto& [v0, out] = st[s];
        if (out < 0) { insAll[s] = {s}; insSorted[s] = s; continue; }
        for (int p = 0; p <= (int)v0.size(); p++) { auto r = v0; r.insert(r.begin() + p, out); insAll[s].push_back(id[enc(r, -1)]); }
        insSorted[s] = id[enc(sortedInsert(v0, out, 0), -1)];
    }
    const char* names[3] = {"opt", "opt-blind", "sorted"};
    for (int pol = 0; pol < 3; pol++) {
        vector<double> h(S, 0), nh(S);
        double g = 0;
        auto evUse = [&](int f, int j, const vector<double>& hh) { return usePos[f][j] + hh[useNext[f][j]]; };
        auto evFlip = [&](int f, int x, const vector<double>& hh) {
            int k = flipK[f][x]; if (k < 0) return 1e9;
            if (pol == 2) return k + hh[flipSorted[f][x]];
            double b = 1e18; for (int t : flipNext[f][x]) b = min(b, hh[t]); return k + b;
        };
        for (int it = 0; it < 100000; it++) {
            for (int s = 0; s < S; s++) {
                double tot = 0;
                if (pol == 0) {
                    for (int j = 0; j < c; j++) { double b = 1e18; for (int f : insAll[s]) b = min(b, evUse(f, j, h)); tot += a[j] * b; }
                    for (int x = 0; x < 2; x++) { double b = 1e18; for (int f : insAll[s]) b = min(b, evFlip(f, x, h)); tot += (1 - SA) * u * 0.5 * b; }
                    { double b = 1e18; for (int f : insAll[s]) b = min(b, h[f]); tot += (1 - SA) * (1 - u) * b; }
                } else {
                    double bb = 1e18;
                    vector<int> cand = pol == 1 ? insAll[s] : vector<int>{insSorted[s]};
                    for (int f : cand) {
                        double t2 = 0;
                        for (int j = 0; j < c; j++) t2 += a[j] * evUse(f, j, h);
                        for (int x = 0; x < 2; x++) t2 += (1 - SA) * u * 0.5 * evFlip(f, x, h);
                        t2 += (1 - SA) * (1 - u) * h[f];
                        bb = min(bb, t2);
                    }
                    tot = bb;
                }
                nh[s] = tot;
            }
            g = nh[0] - h[0];
            double ref = nh[0], diff = 0;
            for (int s = 0; s < S; s++) { double v = nh[s] - ref; diff = max(diff, fabs(v - h[s])); h[s] = v; }
            if (diff < 1e-11) break;
        }
        // 模擬で内訳
        XR rg(12345 + pol);
        int s = 0; double dig = 0, flp = 0; long long NS = 2000000;
        for (long long t = 0; t < NS; t++) {
            double r = rg.d();
            int ev = -3;  // j>=0: 使う, -1/-2: 色 0/1 が必要, -3: 何もない
            double acc = 0;
            for (int j = 0; j < c; j++) { acc += a[j]; if (r < acc) { ev = j; break; } }
            if (ev == -3) { double r2 = rg.d(); if (r2 < u) ev = rg.d() < 0.5 ? -1 : -2; }
            // 戻す位置
            int fsel = -1;
            if (pol == 0) {
                double b = 1e18;
                for (int f : insAll[s]) { double v = ev >= 0 ? evUse(f, ev, h) : ev == -3 ? h[f] : evFlip(f, -1 - ev, h); if (v < b) { b = v; fsel = f; } }
            } else if (pol == 1) {
                double bb = 1e18;
                for (int f : insAll[s]) {
                    double t2 = 0;
                    for (int j = 0; j < c; j++) t2 += a[j] * evUse(f, j, h);
                    for (int x = 0; x < 2; x++) t2 += (1 - SA) * u * 0.5 * evFlip(f, x, h);
                    t2 += (1 - SA) * (1 - u) * h[f];
                    if (t2 < bb) { bb = t2; fsel = f; }
                }
            } else fsel = insSorted[s];
            if (ev >= 0) { dig += usePos[fsel][ev]; s = useNext[fsel][ev]; }
            else if (ev == -3) s = fsel;
            else {
                int x = -1 - ev; int k = flipK[fsel][x]; flp += k;
                if (pol == 2) s = flipSorted[fsel][x];
                else { double b = 1e18; int bt = -1; for (int t2 : flipNext[fsel][x]) if (h[t2] < b) { b = h[t2]; bt = t2; } s = bt; }
            }
        }
        printf("%-9s avg=%.5f  (sim: dig %.5f + flips %.5f)\n", names[pol], g, dig / NS, flp / NS);
    }
    double p0 = 0, p1 = 0;
    for (int i = 0; i < c; i++) { int r = rankOf[i]; p0 += a[i] * r; p1 += a[i] * (r < 2 ? 0.5 : r); }
    double fl = u * (1 - SA) * 0.5;
    printf("PAIR0     avg=%.5f  (dig %.5f + flips %.5f)\nPAIR1     avg=%.5f  (dig %.5f)\n", p0 + fl, p0, fl, p1 + fl, p1);
}

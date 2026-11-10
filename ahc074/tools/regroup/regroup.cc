// 待つ位置（取っ手）を決めたあとで、目標の組み替えだけで覆わないビットがどこまで減るかの机上の上限（2026-11-07）
// 使い方: regroup <設計キャッシュ.txt> <入力> <モード 0=今の組分けの点（64 ビット全部の食い違い） 1=取っ手より前だけ> <反復> <乱数>
// 紙の役（どの目標がどの紙を上・下に使うか）と取っ手は設計のまま固定し、目標どうしの入れ替えだけを焼きなます。
// 紙の色の決め方: 紙はそれが見える目標（単独で使う目標、または上の紙が色を持たないビットでの下の目標）が全員同じ色のビットだけ色を持つ。
// 守る決まり: 紙は自分の取っ手のビットに色を持つ / 束（同じ取っ手）には白と黒の両方がある。先頭 GS ビットの直し役の決まりは見ない（甘い）。
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
int GS, NP, rk[64];
vector<u64> supp0, colr0; vector<int> win, hr; vector<double> wP;
int role[256], grp[256]; vector<int> ml[256];
u64 tgt[256], GSM, RM[200];  // RM[p]: 並べ順で p の取っ手以下のビット
int NG;
// 組 g の中の 8 つの席（役）ごとの紙の並び（下, 上）
struct Slot { int g, r; vector<int> ml; };
vector<Slot> slot;              // 席 → 紙の並び
vector<vector<int>> gslots;     // 組 → 席
vector<vector<int>> gpapers;    // 組 → 紙
int occ[256];                   // 席 → 目標
int MODE;
double PEN = 1000;
double WGS = 1.3;
// 組 g を評価: 各紙の色のマスを作り、各席の覆わないビットと決まりの違反を返す
struct GE { double cost; int viol; u64 col[8], cl[8]; };
int pidx[200];  // 紙 → 組の中の番号
// 紙ごとの使われ方（組の中で固定）
struct PU { vector<int> top, bot; vector<int> botTop; };  // top: 単独/上として使う席, bot: 下として使う席, botTop: その席の上の紙
vector<PU> pu;
vector<int> overlayFirst;  // 組ごとではなく紙全体で: 下として使われない紙を先に
GE evalGroup(int g, const vector<int>& tg /*席の番号 → 目標*/) {
    GE e; e.cost = 0; e.viol = 0;
    auto& ps = gpapers[g];
    static u64 C[200], Col[200];
    // 下として使われない紙（上乗せ・単独）を先に、そのあと土台
    for (int pass = 0; pass < 2; pass++) for (int p : ps) {
        bool isBase = !pu[p].bot.empty();
        if ((pass == 0) == isBase) continue;
        // この紙が見える席: top の席は全ビット、bot の席は上の紙が色を持たないビット
        vector<pair<u64, u64>> seen;  // (見えるビット, 目標)
        for (int s : pu[p].top) seen.push_back({~0ULL, tgt[tg[s]]});
        for (size_t i = 0; i < pu[p].bot.size(); i++) seen.push_back({~C[pu[p].botTop[i]], tgt[tg[pu[p].bot[i]]]});
        u64 conf = 0, any = 0;
        for (size_t i = 0; i < seen.size(); i++) {
            any |= seen[i].first;
            for (size_t j = i + 1; j < seen.size(); j++) conf |= seen[i].first & seen[j].first & (seen[i].second ^ seen[j].second);
        }
        u64 c = RM[p] & ~conf & any;
        // 色: 見える目標のどれか（食い違いのないビットだけなので、どれでも同じ）
        u64 col = 0, done = 0;
        for (auto& sv : seen) { u64 m = sv.first & c & ~done; col |= m & sv.second; done |= m; }
        C[p] = c; Col[p] = col;
        if (!((c >> win[p]) & 1)) e.viol++;  // 取っ手のビットに色がない
    }
    for (int i = 0; i < 8; i++) {
        int s = gslots[g][i];
        u64 cov = 0;
        for (int p : slot[s].ml) cov |= C[p];
        u64 unc = ~cov;
        e.cost += __builtin_popcountll(unc & ~GSM) + WGS * __builtin_popcountll(unc & GSM);
    }
    for (int p : ps) { e.col[pidx[p]] = Col[p]; e.cl[pidx[p]] = C[p]; }
    return e;
}
// 今の組分けの点（モード 0）: 取っ手を見ずに 64 ビット全部で食い違いを数える（RM を全ビットにして同じ式）
int main(int argc, char** argv) {
    ifstream in(argv[1]); in >> GS >> NP;
    for (int w = 0; w < 64; w++) in >> rk[w];
    supp0.resize(NP); colr0.resize(NP); win.resize(NP); hr.resize(NP); wP.resize(NP);
    for (int i = 0; i < NP; i++) { int sg; in >> supp0[i] >> colr0[i] >> sg >> win[i] >> wP[i]; hr[i] = rk[win[i]]; }
    for (int a = 0; a < 256; a++) { int c; in >> role[a] >> grp[a] >> c; ml[a].resize(c); for (auto& x : ml[a]) in >> x; }
    ifstream inp(argv[2]); string s; for (int i = 0; i < 4; i++) inp >> s;
    for (int a = 0; a < 256; a++) { inp >> s; tgt[a] = 0; for (int j = 0; j < 64; j++) if (s[j] == '1') tgt[a] |= 1ULL << j; }
    if (getenv("RG_PEN")) PEN = atof(getenv("RG_PEN"));
    MODE = atoi(argv[3]); long long IT = atoll(argv[4]); unsigned seed = atoi(argv[5]);
    GSM = 0; for (int w = 0; w < 64; w++) if (rk[w] < GS) GSM |= 1ULL << w;
    for (int p = 0; p < NP; p++) { RM[p] = 0; for (int w = 0; w < 64; w++) if (rk[w] <= hr[p]) RM[p] |= 1ULL << w; }
    NG = 0; for (int a = 0; a < 256; a++) NG = max(NG, grp[a] + 1);
    gslots.assign(NG, {}); gpapers.assign(NG, {});
    for (int a = 0; a < 256; a++) { Slot sl{grp[a], role[a], ml[a]}; occ[slot.size()] = a; gslots[grp[a]].push_back(slot.size()); slot.push_back(sl); }
    pu.assign(NP, {});
    for (size_t si = 0; si < slot.size(); si++) {
        auto& m = slot[si].ml;
        if (m.size() == 1) pu[m[0]].top.push_back(si);
        else { pu[m[1]].top.push_back(si); pu[m[0]].bot.push_back(si); pu[m[0]].botTop.push_back(m[1]); }
        for (int p : m) if (find(gpapers[slot[si].g].begin(), gpapers[slot[si].g].end(), p) == gpapers[slot[si].g].end()) gpapers[slot[si].g].push_back(p);
    }
    for (int g = 0; g < NG; g++) for (size_t i = 0; i < gpapers[g].size(); i++) pidx[gpapers[g][i]] = i;
    for (int p = 0; p < NP; p++) if (!pu[p].bot.empty() && !pu[p].top.empty()) {
        for (int t : pu[p].botTop) if (!pu[t].bot.empty()) { fprintf(stderr, "想定外の重ね方\n"); return 1; }
    }
    // 検算: 今の割り当てで、作った紙のマスが設計のマスと合うか
    vector<int> tgAll(slot.size()); for (size_t i = 0; i < slot.size(); i++) tgAll[i] = occ[i];
    {
        long long diffCells = 0, missCells = 0, extraCells = 0; double c0 = 0; int v0 = 0;
        for (int g = 0; g < NG; g++) {
            GE e = evalGroup(g, tgAll); c0 += e.cost; v0 += e.viol;
            for (int p : gpapers[g]) {
                u64 mine = e.cl[pidx[p]];
                missCells += __builtin_popcountll(supp0[p] & ~mine);   // 設計にあって式にない
                extraCells += __builtin_popcountll(mine & ~supp0[p]);  // 式にあって設計にない
                diffCells += __builtin_popcountll((e.col[pidx[p]] ^ colr0[p]) & mine & supp0[p]);
            }
        }
        // 設計そのものの覆わないビット
        double cd = 0;
        for (int a = 0; a < 256; a++) { u64 cov = 0; for (int x : ml[a]) cov |= supp0[x]; cd += __builtin_popcountll(~cov & ~GSM) + WGS * __builtin_popcountll(~cov & GSM); }
        printf("check: model=%.2f design=%.2f per target (model %.3f / design %.3f) viol=%d cells miss=%lld extra=%lld colordiff=%lld\n",
               c0, cd, c0 / 256, cd / 256, v0, missCells, extraCells, diffCells);
    }
    // 束の白黒: 取っ手のビットでの色の数
    auto bundleViol = [&](const vector<u64>& colAt) {
        int cnt[64][2] = {};
        for (int p = 0; p < NP; p++) cnt[hr[p]][(colAt[p] >> win[p]) & 1]++;
        int v = 0; for (int r = GS; r < 64; r++) { int n = cnt[r][0] + cnt[r][1]; if (n >= 2 && (cnt[r][0] == 0 || cnt[r][1] == 0)) v++; }
        return v;
    };
    // 焼きなまし（目標どうしの入れ替え）。モード 0 は取っ手を見ない点で焼き、最後に取っ手ありの点で測る
    u64 RMsave[200]; memcpy(RMsave, RM, sizeof(RM));
    auto setMode = [&](int m) { if (m == 0) for (int p = 0; p < NP; p++) RM[p] = ~0ULL; else memcpy(RM, RMsave, sizeof(RM)); };
    setMode(MODE);
    vector<GE> ge(NG); double cur = 0; vector<u64> colAt(NP);
    auto refreshCol = [&](int g) { for (int p : gpapers[g]) colAt[p] = ge[g].col[pidx[p]]; };
    for (int g = 0; g < NG; g++) { ge[g] = evalGroup(g, tgAll); cur += ge[g].cost + PEN * ge[g].viol; refreshCol(g); }
    int bv = bundleViol(colAt); cur += PEN * bv;
    mt19937 rng(seed);
    double T0 = getenv("RG_T0") ? atof(getenv("RG_T0")) : 2.0, T1 = getenv("RG_T1") ? atof(getenv("RG_T1")) : 0.05;
    // 近い目標（ハミング距離）の表と、目標 → 席
    const int KN = 8;
    vector<array<int, KN>> near(256);
    for (int a = 0; a < 256; a++) {
        vector<pair<int, int>> v;
        for (int b = 0; b < 256; b++) if (b != a) v.push_back({__builtin_popcountll(tgt[a] ^ tgt[b]), b});
        sort(v.begin(), v.end());
        for (int k = 0; k < KN; k++) near[a][k] = v[k].second;
    }
    vector<int> slotOf(256); for (size_t i = 0; i < slot.size(); i++) slotOf[tgAll[i]] = i;
    double cur0 = cur; long long acc[3] = {}, tri[3] = {};
    for (long long it = 0; it < IT; it++) {
        double T = T0 * pow(T1 / T0, (double)it / IT);
        int s1 = rng() % slot.size(), s2, mt = rng() % 3;
        if (mt == 0) { s2 = rng() % slot.size(); }                                   // でたらめな 2 つ
        else if (mt == 1) { auto& gs = gslots[slot[s1].g]; s2 = gs[rng() % gs.size()]; }  // 同じ組の中で役を入れ替え
        else {  // 同じ組の相手の目標に近い目標と入れ替え
            auto& gs = gslots[slot[s1].g]; int sp = gs[rng() % gs.size()]; if (sp == s1) continue;
            int c = near[tgAll[sp]][rng() % KN]; s2 = slotOf[c];
        }
        int g1 = slot[s1].g, g2 = slot[s2].g;
        if (s1 == s2) continue;
        tri[mt]++;
        swap(tgAll[s1], tgAll[s2]);
        GE n1 = evalGroup(g1, tgAll), n2 = g2 != g1 ? evalGroup(g2, tgAll) : n1;
        double old = ge[g1].cost + PEN * ge[g1].viol + (g2 != g1 ? ge[g2].cost + PEN * ge[g2].viol : 0);
        double nw = n1.cost + PEN * n1.viol + (g2 != g1 ? n2.cost + PEN * n2.viol : 0);
        vector<u64> save1, save2;
        GE o1 = ge[g1], o2 = ge[g2];
        ge[g1] = n1; refreshCol(g1); if (g2 != g1) { ge[g2] = n2; refreshCol(g2); }
        int nbv = bundleViol(colAt);
        double d = nw - old + PEN * (nbv - bv);
        if (getenv("RG_HIST")) { static map<int, long long> H; H[(int)floor(d * 10)]++; if (it == IT - 1 || (it % 2000000) == 1999999) { for (auto& kv : H) if (kv.first < 40) fprintf(stderr, "%.1f:%lld ", kv.first / 10.0, kv.second); fprintf(stderr, "\n"); } }
        if (d <= 0 || exp(-d / T) * 4294967296.0 > rng()) { if (getenv("RG_DBG") && d < 0) fprintf(stderr, "acc d=%.2f cur=%.2f it=%lld mt=%d\n", d, (cur + d) / 256, it, mt); cur += d; bv = nbv; acc[mt]++; slotOf[tgAll[s1]] = s1; slotOf[tgAll[s2]] = s2; }
        else { swap(tgAll[s1], tgAll[s2]); ge[g1] = o1; refreshCol(g1); if (g2 != g1) { ge[g2] = o2; refreshCol(g2); } }
    }
    // 取っ手ありの本物の点で測る
    setMode(1);
    double fin = 0; int fv = 0;
    for (int g = 0; g < NG; g++) { GE e = evalGroup(g, tgAll); fin += e.cost; fv += e.viol; ge[g] = e; refreshCol(g); }
    int moved = 0; for (size_t i = 0; i < slot.size(); i++) moved += tgAll[i] != occ[i];
    printf("mode=%d obj %.3f -> %.3f  true final=%.3f per target viol=%d bundleViol=%d moved=%d acc(rand,in,near)=%lld/%lld %lld/%lld %lld/%lld\n", MODE, cur0 / 256, cur / 256, fin / 256, fv, bundleViol(colAt), moved, acc[0], tri[0], acc[1], tri[1], acc[2], tri[2]);
}

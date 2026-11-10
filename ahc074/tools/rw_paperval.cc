// rw_paperval.cc — 第27回: rw_skewdesk2.cc の写しで、紙の枚数 G×M ≠ 192 を許す（余った紙は全部穴、F4。192 を超える形は仮の比較用）。紙 1 枚の限界の値打ち（影の値段）を測る。
// 以下は rw_skewdesk2.cc の説明: 第24回: rw_skewdesk.cc に PAIR=2 を足した写し（区間の上 2 枚を「一番重い白」と「一番重い黒」にする掘り出しの数え方。tools/rw_interval.cc の厳密解で確かめた形）。
// 元の説明（第21回、N5k の机上評価）: 「ハブの土台＋単独紙」の形を、07 と同じ机上の物差しで今の形と比べる。
//
// 物差し（07_group / 07b の designGroup の机上コストを一般化したもの、notes_07g.md）
//   - 窓の順番: rank 0..GS-1 は浅い窓（駐車なし、全目標が主の紙で正しく覆われる必要がある）、rank GS..63 は深い窓
//   - 紙 p は rank rk[p] の窓で待つ。台は rank ≤ rk[p] の窓に限る（階段）。自分の駐車窓は必ず台に入る
//   - (ブロック, 窓) ごとに、使える紙のうちどれがその窓を持つか m を選ぶ。目標ごとに「重ねた紙のうち m に入る一番上の紙」の色が出る。
//     色が違えば確定誤り（INF）、どれも無ければ覆えない（UNC=0.5 の反転）。最小の費用の m を表で引く
//   - 紙の色: 単独でも目標になる紙（土台）はその目標の色。上乗せ紙は、それを一番上に持つ最初の目標の色（07 の Z = t3 の色と同じ）
//   - 掘り出し（露出）: rank ごとの区間の紙を「使う目標の数」の多い順に並べ、Σ 使う目標の数 × 位置。全部 2 なら 07 の Σc(c−1) と同じ
//   - 両色の条件: 深い rank ごとに、そこに待つ紙の駐車窓での色に白と黒の両方（欠け 1 つ WMISS）
//   - 2 枚の目標（上 U, 下 L）は rk[U] ≠ rk[L]（同じ rank だと先に塗った紙がもう 1 枚の駐車窓を覆う。07 の制約 extra と同じ）
//   - 机上の手数/注文 = 出す・戻す 2×1.5 + (Σ セルの費用 + Σ 掘り出し) / 256（07 の desk と同じ定義）
// 焼きなましは 07 と同じ 2 段: (1) 組分け（全紙が使えるとしたセルの費用 + 浅い窓の矛盾に罰）、(2) rank・窓の順番・目標の入れ替えを同時に
//
// 形の書き方（rw_grp_assign と同じ）: 目標を ',' 区切り、各目標は上から順の紙の文字。
//   今の形 "A,B,CA,CB"、ハブ 64＋単独 64 "A,B,CA,CB,DA,DB,E,F"、8 目標 6 枚 "A,B,C,DA,DB,EA,EC,F"
// 使い方: rw_skewdesk input.txt spec [IT1=10000000] [IT2=1800000] [GS=14] [seed=1] [KAP=1.25] [PAIR=1] [UNC=0.5]
//   出力の desk は UNC で数えた値。「phi=0.39 estimate」は 3 + 掘り出し + 0.39 × 覆えない窓（07 の実測に合わせた換算）
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
struct XR {
    u64 x;
    explicit XR(u64 s) : x(s * 0x9E3779B97F4A7C15ULL + 0x1234567ULL) {}
    inline u64 next() { x ^= x << 13; x ^= x >> 7; x ^= x << 17; return x; }
    inline unsigned u32() { return (unsigned)(next() >> 32); }
    inline double d01() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
};
const int N = 64;
const float INFC = 1000.0f;
int T, M, G, P3;          // 目標/ブロック, 紙/ブロック, ブロック数, 3^M
vector<vector<int>> tok;  // 目標 → 紙 (上から)
vector<int> csrc, wgt, isBase;
vector<float> tbl;        // [pat * P3 + state] → 最小費用
vector<uint8_t> tblU, tblM;  // 覆えない目標数, 選んだ m
vector<float> allC;       // [pat] 全紙が使えるときの費用
vector<int> pw3;
vector<pair<int, int>> two;  // (U, L)

int main(int argc, char** argv) {
    ifstream in(argv[1]);
    string spec = argv[2];
    long long IT1 = argc > 3 ? atoll(argv[3]) : 10000000, IT2 = argc > 4 ? atoll(argv[4]) : 1800000;
    int GS = argc > 5 ? atoi(argv[5]) : 14;
    u64 seed = argc > 6 ? atoll(argv[6]) : 1;
    double KAP = argc > 7 ? atof(argv[7]) : 1.25, WMISS = 30, UNC = 0.5, WSH1 = 50, WSH2 = 100000;
    // PAIR=1: 反転で区間の上 2 枚が入れ替わるので、2 枚以上の区間の 0・1 番目はどちらも掘り出し 0.5（重い紙を 0 番目に固定できない）
    int PAIR = argc > 8 ? atoi(argv[8]) : 1;
    if (argc > 9) UNC = atof(argv[9]);  // 覆えない窓 1 つの費用（07 の焼きなましは 0.5、実測の平均の直しの単価は約 0.39〜0.41）
    int n_, k_, P, R;
    in >> n_ >> k_ >> P >> R;
    vector<u64> A(P);
    for (int i = 0; i < P; i++) { string s; in >> s; for (int j = 0; j < N; j++) if (s[j] == '1') A[i] |= 1ULL << j; }
    { stringstream ss(spec); string t; while (getline(ss, t, ',')) { vector<int> v; for (char c : t) v.push_back(c - 'A'); tok.push_back(v); } }
    T = tok.size(); M = 0;
    for (auto& v : tok) for (int x : v) M = max(M, x + 1);
    G = P / T;
    if (G * T != P || G * M > 256) { fprintf(stderr, "bad spec: G=%d T=%d M=%d\n", G, T, M); return 1; }
    csrc.assign(M, -1); wgt.assign(M, 0); isBase.assign(M, 0);
    for (int t = 0; t < T; t++) { for (int x : tok[t]) wgt[x]++; if (tok[t].size() == 1) { csrc[tok[t][0]] = t; isBase[tok[t][0]] = 1; } }
    for (int t = 0; t < T; t++) if (tok[t].size() >= 2 && csrc[tok[t][0]] < 0) csrc[tok[t][0]] = t;
    for (int t = 0; t < T; t++) if (tok[t].size() == 2) two.push_back({tok[t][0], tok[t][1]});
    pw3.assign(M + 1, 1); for (int i = 1; i <= M; i++) pw3[i] = pw3[i - 1] * 3;
    P3 = pw3[M];
    int NP = 1 << T;
    // 表: cost(pat, m) → min over forced ⊆ m ⊆ allowed
    vector<float> cm(NP << M); vector<uint8_t> um(NP << M);
    for (int pat = 0; pat < NP; pat++) for (int m = 0; m < (1 << M); m++) {
        float c = 0; int u = 0;
        for (int t = 0; t < T; t++) {
            int vis = -1;
            for (int x : tok[t]) if (m >> x & 1) { vis = x; break; }
            if (vis < 0) { c += UNC; u++; }
            else if ((pat >> csrc[vis] & 1) != (pat >> t & 1)) { c = INFC; break; }
        }
        cm[(pat << M) | m] = min(c, INFC); um[(pat << M) | m] = u;
    }
    tbl.assign((size_t)NP * P3, INFC); tblU.assign((size_t)NP * P3, 0); tblM.assign((size_t)NP * P3, 0);
    for (int st = 0; st < P3; st++) {
        int al = 0, fo = 0;
        for (int x = 0; x < M; x++) { int d = st / pw3[x] % 3; if (d >= 1) al |= 1 << x; if (d == 2) fo |= 1 << x; }
        for (int pat = 0; pat < NP; pat++) {
            float best = INFC; int bm = fo, bu = 0;
            for (int s = al;; s = (s - 1) & al) {
                if ((s & fo) == fo) { float c = cm[(pat << M) | s]; if (c < best) { best = c; bm = s; bu = um[(pat << M) | s]; } }
                if (s == 0) break;
            }
            size_t id = (size_t)pat * P3 + st;
            tbl[id] = best; tblU[id] = bu; tblM[id] = bm;
        }
    }
    allC.assign(NP, 0);
    { int st = 0; for (int x = 0; x < M; x++) st += pw3[x]; for (int pat = 0; pat < NP; pat++) allC[pat] = tbl[(size_t)pat * P3 + st]; }

    XR rg(seed);
    // ---- 状態 ----
    vector<int> tg(P); iota(tg.begin(), tg.end(), 0);
    for (int i = P - 1; i > 0; i--) swap(tg[i], tg[rg.u32() % (i + 1)]);
    vector<int> wr(N), rw(N);
    iota(wr.begin(), wr.end(), 0);
    for (int i = N - 1; i > 0; i--) swap(wr[i], wr[rg.u32() % (i + 1)]);
    for (int r = 0; r < N; r++) rw[wr[r]] = r;
    vector<vector<uint16_t>> pat(G, vector<uint16_t>(N));
    auto setPat = [&](int b) { for (int w = 0; w < N; w++) { int p = 0; for (int t = 0; t < T; t++) p |= (int)(A[tg[b * T + t]] >> w & 1) << t; pat[b][w] = p; } };
    for (int b = 0; b < G; b++) setPat(b);

    // ===== 1) 組分け =====
    auto bcost1 = [&](int b) { double c = 0; for (int w = 0; w < N; w++) { float v = allC[pat[b][w]]; if (rw[w] < GS) c += v > 0 ? WSH1 : 0; else c += v; } return c; };
    vector<double> bc(G); double tot = 0;
    for (int b = 0; b < G; b++) tot += bc[b] = bcost1(b);
    {
        double T0 = 4.0, T1 = 0.02, temp = T0;
        for (long long it = 0; it < IT1; it++) {
            if ((it & 255) == 0) temp = T0 * pow(T1 / T0, (double)it / IT1);
            if ((rg.u32() & 1023) < 16 && GS > 0) {  // 浅い窓集合の入れ替え（rank の入れ替え）
                int a = rg.u32() % GS, c = GS + rg.u32() % (N - GS);
                swap(wr[a], wr[c]); rw[wr[a]] = a; rw[wr[c]] = c;
                double nt = 0; vector<double> nb(G);
                for (int b = 0; b < G; b++) { nb[b] = bcost1(b); nt += nb[b]; }
                if (nt <= tot || exp((tot - nt) / temp) > rg.d01()) { tot = nt; bc = nb; }
                else { swap(wr[a], wr[c]); rw[wr[a]] = a; rw[wr[c]] = c; }
                continue;
            }
            int i = rg.u32() % P, j = rg.u32() % P;
            int bi = i / T, bj = j / T;
            if (i == j) continue;
            swap(tg[i], tg[j]); setPat(bi); if (bj != bi) setPat(bj);
            double ni = bcost1(bi), nj = bj == bi ? ni : bcost1(bj);
            double d = ni + (bj == bi ? 0 : nj) - bc[bi] - (bj == bi ? 0 : bc[bj]);
            if (d <= 0 || exp(-d / temp) > rg.d01()) { bc[bi] = ni; if (bj != bi) bc[bj] = nj; tot += d; }
            else { swap(tg[i], tg[j]); setPat(bi); if (bj != bi) setPat(bj); }
        }
    }
    double grpObj = tot;

    // ===== 2) rank・窓の順番・目標を同時に =====
    int K = G * M;
    vector<int> rk(K);
    for (int k = 0; k < K; k++) rk[k] = GS + rg.u32() % (N - GS);
    vector<vector<float>> cc(G, vector<float>(N, 0));
    double sumC = 0;
    auto cellVal = [&](int b, int w) -> float {
        int r = rw[w], p = pat[b][w];
        if (r < GS) { float v = allC[p]; return v > 0 ? (float)WSH2 : 0.0f; }
        int st = 0;
        for (int x = 0; x < M; x++) { int R2 = rk[b * M + x]; if (R2 >= r) st += pw3[x] * (R2 == r ? 2 : 1); }
        return tbl[(size_t)p * P3 + st];
    };
    auto setCell = [&](int b, int w) { float v = cellVal(b, w); sumC += v - cc[b][w]; cc[b][w] = v; };
    for (int b = 0; b < G; b++) for (int w = 0; w < N; w++) setCell(b, w);
    // 区間: rank ごとの重みの数, 色の数
    vector<array<int, 8>> cntW(N); for (auto& a : cntW) a.fill(0);
    vector<array<int, 2>> hasC(N); for (auto& a : hasC) a.fill(0);
    vector<array<array<int, 2>, 8>> cWC(N); for (auto& a : cWC) for (auto& b : a) b.fill(0);  // [rank][重み][色]
    auto colAt = [&](int k) { int b = k / M, x = k % M; return (int)(A[tg[b * T + csrc[x]]] >> wr[rk[k]] & 1); };
    auto expoR = [&](int r) {
        int tot = 0; for (int w = 1; w < 8; w++) tot += cntW[r][w];
        double e = 0; int pos = 0;
        if (PAIR == 2 && tot >= 2) {
            // 上 2 枚 = 一番重い白と一番重い黒（どちらも 0.5）。片方の色しか無ければ PAIR=1 と同じ
            int h0 = 0, h1 = 0;
            for (int w = 7; w >= 1; w--) { if (!h0 && cWC[r][w][0]) h0 = w; if (!h1 && cWC[r][w][1]) h1 = w; }
            if (h0 && h1) {
                e = 0.5 * (h0 + h1); pos = 2;
                for (int w = 7; w >= 1; w--) {
                    int n = cntW[r][w] - (w == h0) - (w == h1);
                    for (int i = 0; i < n; i++, pos++) e += w * (double)pos;
                }
                return e;
            }
        }
        for (int w = 7; w >= 1; w--) for (int i = 0; i < cntW[r][w]; i++, pos++) e += w * ((PAIR && tot >= 2 && pos < 2) ? 0.5 : (double)pos);
        return e;
    };
    auto missR = [&](int r) { return r < GS ? 0 : (hasC[r][0] == 0) + (hasC[r][1] == 0); };
    for (int k = 0; k < K; k++) { cntW[rk[k]][wgt[k % M]]++; hasC[rk[k]][colAt(k)]++; cWC[rk[k]][wgt[k % M]][colAt(k)]++; }
    double expo = 0; int missing = 0;
    for (int r = 0; r < N; r++) { expo += expoR(r); missing += missR(r); }
    auto ordB = [&](int b) { int c = 0; for (auto [U, L] : two) c += rk[b * M + U] == rk[b * M + L]; return c; };
    int ordc = 0; for (int b = 0; b < G; b++) ordc += ordB(b);
    auto objv = [&]() { return sumC + KAP * expo + WMISS * missing + INFC * ordc; };
    // 紙 k の rank を nr へ
    auto moveRank = [&](int k, int nr) {
        int b = k / M, r0 = rk[k];
        ordc -= ordB(b);
        expo -= expoR(r0) + (nr != r0 ? expoR(nr) : 0);
        missing -= missR(r0) + (nr != r0 ? missR(nr) : 0);
        cntW[r0][wgt[k % M]]--; hasC[r0][colAt(k)]--; cWC[r0][wgt[k % M]][colAt(k)]--;
        rk[k] = nr;
        cntW[nr][wgt[k % M]]++; hasC[nr][colAt(k)]++; cWC[nr][wgt[k % M]][colAt(k)]++;
        expo += expoR(r0) + (nr != r0 ? expoR(nr) : 0);
        missing += missR(r0) + (nr != r0 ? missR(nr) : 0);
        ordc += ordB(b);
        int lo = min(r0, nr), hi = max(r0, nr);
        for (int r = lo; r <= hi; r++) setCell(b, wr[r]);
    };
    // rank a<c の窓を入れ替え（a は浅い窓でもよい）
    vector<int> memK;
    auto swapWin = [&](int a, int c) {
        // a, c の駐車色を外す
        missing -= missR(a) + missR(c);
        expo -= expoR(a) + expoR(c);
        for (int k = 0; k < K; k++) if (rk[k] == a || rk[k] == c) { hasC[rk[k]][colAt(k)]--; cWC[rk[k]][wgt[k % M]][colAt(k)]--; }
        int wa = wr[a], wc = wr[c];
        swap(wr[a], wr[c]); rw[wa] = c; rw[wc] = a;
        for (int k = 0; k < K; k++) if (rk[k] == a || rk[k] == c) { hasC[rk[k]][colAt(k)]++; cWC[rk[k]][wgt[k % M]][colAt(k)]++; }
        missing += missR(a) + missR(c);
        expo += expoR(a) + expoR(c);
        for (int b = 0; b < G; b++) { setCell(b, wa); setCell(b, wc); }
    };
    auto swapTg = [&](int i, int j) {
        int bi = i / T, bj = j / T;
        auto unhook = [&](int b, int sgn) {
            for (int x = 0; x < M; x++) { int k = b * M + x, r = rk[k]; missing -= missR(r); expo -= expoR(r); hasC[r][colAt(k)] += sgn; cWC[r][wgt[k % M]][colAt(k)] += sgn; missing += missR(r); expo += expoR(r); }
        };
        unhook(bi, -1); if (bj != bi) unhook(bj, -1);
        swap(tg[i], tg[j]); setPat(bi); if (bj != bi) setPat(bj);
        unhook(bi, +1); if (bj != bi) unhook(bj, +1);
        for (int w = 0; w < N; w++) { setCell(bi, w); if (bj != bi) setCell(bj, w); }
    };
    double cur = objv();
    {
        double T0 = 3.0, T1 = 0.02, temp = T0;
        for (long long it = 0; it < IT2; it++) {
            if ((it & 255) == 0) temp = T0 * pow(T1 / T0, (double)it / IT2);
            unsigned u = rg.u32() % 100;
            if (u < 50) {
                int k = rg.u32() % K, r0 = rk[k], nr = GS + rg.u32() % (N - GS);
                if (nr == r0) continue;
                moveRank(k, nr);
                double nv = objv();
                if (nv <= cur || exp((cur - nv) / temp) > rg.d01()) cur = nv; else moveRank(k, r0);
            } else if (u < 75) {
                int a = rg.u32() % N, c = GS + rg.u32() % (N - GS);
                if (a == c) continue;
                if (a > c) swap(a, c);
                swapWin(a, c);
                double nv = objv();
                if (nv <= cur || exp((cur - nv) / temp) > rg.d01()) cur = nv; else swapWin(a, c);
            } else {
                int i = rg.u32() % P, j = rg.u32() % P;
                if (i == j) continue;
                swapTg(i, j);
                double nv = objv();
                if (nv <= cur || exp((cur - nv) / temp) > rg.d01()) cur = nv; else swapTg(i, j);
            }
        }
    }
    // ---- 集計 ----
    double flips = 0; long long unc = 0, uncSh = 0; int inf = 0, shErr = 0;
    // 土台の穴: 土台が使える窓（rank ≤ 自分の rank、浅い窓を含む）なのに m に入らない窓
    vector<double> holeW(8, 0); vector<int> nW(8, 0);
    long long uncTr = 0;  // 主の紙の最も深い rank より深い窓で覆えない（切り詰め）
    for (int b = 0; b < G; b++) {
        for (int w = 0; w < N; w++) {
            int r = rw[w], p = pat[b][w];
            int st = 0;
            if (r < GS) { for (int x = 0; x < M; x++) st += pw3[x]; }
            else for (int x = 0; x < M; x++) { int R2 = rk[b * M + x]; if (R2 >= r) st += pw3[x] * (R2 == r ? 2 : 1); }
            size_t id = (size_t)p * P3 + st;
            float v = tbl[id];
            if (r < GS && v > 0) shErr++;
            if (v >= INFC) { inf++; continue; }
            flips += v; unc += tblU[id];
            int m = tblM[id];
            for (int x = 0; x < M; x++) if (isBase[x] && (st / pw3[x] % 3) >= 1 && !(m >> x & 1)) holeW[wgt[x]] += 1;
            // 切り詰め: 目標ごとに、その目標の紙の最大 rank < r なら切り詰め
            for (int t = 0; t < T; t++) {
                int vis = -1; for (int x : tok[t]) if (m >> x & 1) { vis = x; break; }
                if (vis >= 0) continue;
                int mr = -1; for (int x : tok[t]) mr = max(mr, rk[b * M + x]);
                if (r > mr) uncTr++;
            }
        }
        for (int x = 0; x < M; x++) if (isBase[x]) nW[wgt[x]]++;
    }
    string seg;
    for (int r = GS; r < N; r++) { int c = 0; for (int w = 1; w < 8; w++) c += cntW[r][w]; seg += to_string(c) + " "; }
    { double e2 = 0; for (int r = 0; r < N; r++) e2 += expoR(r); if (fabs(e2 - expo) > 1e-6) fprintf(stderr, "expo drift %.6f vs %.6f\n", expo, e2);
      // PAIR=2 の数え方での掘り出し（PAIR=1 で焼いた設計の評価用）
      int sv = PAIR; PAIR = 2; double e3 = 0; for (int r = 0; r < N; r++) e3 += expoR(r); PAIR = sv;
      printf("  dig counted with PAIR=2 (heaviest white + heaviest black on top): %.3f\n", e3 / 256.0); }
    double dig = expo / 256.0, fl = flips / 256.0;
    printf("spec=%s G=%d GS=%d IT=%lld/%lld seed=%llu KAP=%.2f PAIR=%d UNC=%.2f\n", spec.c_str(), G, GS, IT1, IT2, (unsigned long long)seed, KAP, PAIR, UNC);
    printf("  desk=%.3f (3.0 + flips %.3f + dig %.3f)  uncovered/target=%.2f (truncation %.2f, other %.2f)  missing=%d inf=%d shErr=%d ord=%d grpObj/blk=%.2f\n",
           3.0 + fl + dig, fl, dig, unc / 256.0, uncTr / 256.0, (unc - uncTr) / 256.0, missing, inf, shErr, ordc, grpObj / G);
    printf("  phi=0.39 estimate: 3.0 + dig + 0.39*unc = %.3f\n", 3.0 + dig + 0.39 * unc / 256.0);
    printf("  base holes inside own prefix per base paper by weight:");
    for (int w = 1; w < 8; w++) if (nW[w]) printf(" w%d:%.2f(n=%d)", w, holeW[w] / nW[w], nW[w]);
    printf("\n  avg rank by weight:");
    for (int w = 1; w < 8; w++) { double s = 0; int n = 0; for (int k = 0; k < K; k++) if (wgt[k % M] == w) { s += rk[k]; n++; } if (n) printf(" w%d:%.1f(n=%d)", w, s / n, n); }
    printf("\n  seg sizes: %s\n", seg.c_str());
}

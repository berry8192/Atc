// 08yp_plan: 08yo の写し。組分けの焼きなましの S1 の形（重さ 3 の紙が 2 枚の組）への足し AHC_SHB1 の既定を 1 → 0 にしただけ (notes_designw2.md)。
//   08yo の計画は区間を重さの順に保つので、掘り出しの減る S1 の形が前より得になった。AHC_SHB1=1 で 08yo と同じ出力
// 08yn_plan: 08ym の写し。組分けの焼きなましを、計算の中身 (乱数の列・受理と却下の判定・状態の変化・出力) を変えずに速くしたもの (notes_08yn.md)。
//   (1) ブロックの罰を目標の組 3 つ (A = t0,t3,t5 / B = t1,t4 / C = t2,t6) ごとに持ち (pG)、動かした役が関わらない組の罰を下限に足す → 罰を数えずに捨てる手が増える。
//   (2) 直し役 E だけの色が変わる手: どの目標も「D で直せない」は変わらないので、ほかのブロックの新しい罰にも下限がある (LBT)。
//   (3) 先頭 20 ビットの手 (shMove7): 費用が下がる側でも受理の乱数を先に見て、捨てると決まった所で罰の数え直しを打ち切る。罰が正のブロックから数える。
//       入れ替える 2 ビットが「穴か覆えないビット」に入らないブロック (平均 30 個中 16.5 個) は費用も罰も今のまま (数えない)。
//   (4) 部品の手を、下限で捨てるまで (gps7) と続き (gps7t) に分ける。直し役の色が変わる手の数え直し (fxSlow9) でも、色の変わったビットに穴が掛からないブロックは数えない。
//   AHC_YN=0 で 08ym の道 (innerG<., ., 0>)
// 08ym_plan: 08yl の写し。組分けの焼きなましの「先頭 GS 個のビットの穴」の罰 AHC_WSH の既定を 5 → 3 にしただけ (notes_designw.md)。
//   今の計画では穴 1 個の本当の費用 (直し役で直す) は覆えないビット 1 個とあまり変わらず、罰 5 は約 2.5 倍重かった。AHC_WSH=5 で 08yl と同じ出力
// 08yl_plan: 08yk の写し。待たせ方の焼きなまし (ParkFast) の掘り出しの見込みに、紙を作る最後の「上 2 枚の色の手直し」
//   (区間の上 2 枚の取っ手のビットの色が同じなら、違う色の一番重い紙を 2 番目へ上げる) で増える費用を足したもの (notes_designvar.md)。
//   区間ごとの (重さ 3/2/1 × 取っ手のビットの色 0/1) の枚数 cntWC から adjC で数える。AHC_KADJ (既定 1) が係数、AHC_KADJ=0 で 08yk と同じ出力
// 08yk_plan: 08yi の写しに「手の詰め」を足したもの (notes_plangap.md)。計画の手の列から 1 手を抜き、残りの手を「その手の後に直上にあった紙」の
//   直下へ差し込み直して最後までたどる。どの手も見えている紙を動かし、表示が目標なら採る (何回でも)。
//   - CMP=1: 2 回以上動かす紙の前の方の手を抜き、終わりの重ね順が元とまったく同じものだけ (後の注文に影響しない)
//   - CMPA=1: 候補の計画を比べる前に各候補も同じように詰める (詰めた長さで比べる)
//   - CMPL=2: 採った計画で、1 回だけ動かす紙の手も抜いてみる。終わりの重ね順は変わるが、帳簿が整い外の紙が増えないなら採る
//   - CMPF=1: CMPL=2 の速い下見 (終わりの状態で k だけを始まりの位置へ戻した表示が目標でなければ、たどり直さない)。計画の時間を抑える
//   固定の設計 400 seed で 08yi より −0.052 手/注文 (CMP だけで −0.041、400 勝 0 敗)。AHC_CMP=0 AHC_CMPA=0 AHC_CMPL=0 で 08yi と同じ出力
// 08yi_plan: 08yg (08ye と同じ計算で組分けが速い版) に 08yh の変更 (浅い窓の数 GS 18 → 20、直せない目標の罰 AHC_FXW 2 → 4、片方だけの罰 AHC_FXW1D=2) を移したもの。08yg の途中で打ち切る罰の数え直し (fxSlow8・shMove6) にも片方だけの罰を入れた。反復固定の経路で 08yh と出力が同じ、AHC_GS=18 AHC_FXW=2 AHC_FXW1D=0 で 08yg と同じ。詳細は notes_08yi.md
// 08yg_plan: 08ye の写し。組分けの焼きなまし (GroupFast::run4) を、計算の中身 (乱数の列・判定・結果) を変えずに速くしたもの (下限で捨てる手をすぐ抜ける、まれな道を別の関数に、乱数を SSE2 の 2 つの欄で作る、罰の数え直しを途中で打ち切る、KT を差分で作る)。反復固定の経路で 08ye と出力が同じ。AHC_YG=0 で 08ye の道。詳細は notes_08yg.md
// 08ye_plan: 08yd (08ya + N5t) の写しに、08yc の非常手段 (計画の候補がどれも使えないとき・2K 手を超えるときの立て直し、fbRescue) を足したもの。非常手段が動かない注文では 08yd と同じ出力。詳細は notes_08yc.md・notes_08yd.md
// 08yd_plan: 08ya (N5x1) の写しに、08yb のブロックごとの形 S0/S1 (N5t、組分けだけで形を変える版) を足したもの。N5x1 の速い組分け run4 も形に対応 (罰の式も形ごと)。AHC_SHAPE=0 で 08ya と同じ出力。詳細は notes_08yd.md
// 08yb_plan: 08y の写しに、08x のブロックごとの形 S0/S1 (N5t、組分けだけで形を変える版) を足し、速い組分け GroupFast::run2 と速い駐車 ParkFast でも形を使えるようにしたもの。詳細は notes_08yb.md
// 08x_plan: 08v の写しに、ブロックごとの形 S0/S1 (N5t) を遅いループだけに入れた見積もり用の版。詳細は notes_08x.md
// 08ya_plan: 08y の写しに N5x1 を足したもの (組分けで浅い穴の色を直し役の区間の 2 枚に合わせる。直し役の 2 枚を組分けで決め、駐車で rank GS に固定)。AHC_N5X1=0 で 08y と同じ。詳細は notes_08ya.md
// 08y_plan: 08v の写し。組分けの焼きなまし (GroupFast) の 1 反復を速くしただけで、計算の中身は同じ (詳細と測定は notes_08y.md)
//  - 反復固定の経路 (AHC_DTIME=0 AHC_GIT=2e7 AHC_PIT=4e6 AHC_PSTOP=1e9 ...) で 08v と同じ設計・同じ T になる。AHC_GF2=0 で 08v の GroupFast::run
//  - GroupFast::run2: 乱数を先に表へ作っておく (同じ列)、費用を 6 つの xor の組の差分で、受理の判定を整数の表 KT[d] で、
//    256 反復の本体を関数の呼び出しのない inner に。1 反復 約 23 → 約 18 ns (手元、1 コア)
// 08v_plan: 08t の写しで、浅い窓の数 GS の既定を 14 → 18 にしただけ (ランダム枝探索 第63回 N5z: N5x の直し役と組んで初めて効く。時間の A/B 200 対 −0.125±0.014)。AHC_GS=14 で 08t と同じ
// 08t_plan: 08s の写し。設計の焼きなまし (組分け・駐車) の 1 反復を速くしただけで、計算の中身は同じ。詳細と測定は notes_08t.md
//  - 反復固定の経路 (AHC_DTIME=0 AHC_GIT=2e7 AHC_PIT=4e6 AHC_PSTOP=1e9 ...) で 08s と同じ設計・同じ出力になる
//  - 駐車: 状態を固定長の配列にまとめた構造体 ParkFast で回す (AHC_PFAST=0 で designSkew の中のループ)。IVS の和を表で、
//    同じブロックの 2 枚の交換を差分で、Ar/Br を 1 つの配列に、fixRank の分岐なし化など。1 反復 約 125 → 約 72 ns (手元)
//  - 組分け: 同じく構造体 GroupFast (AHC_GFASTS=0 で従来のループ)。速さはほぼ同じ
// 08s_plan: 08q に「浅い窓の決まりをゆるめる」(ランダム枝探索 第55〜57回 N5x) を足したもの。詳細と測定は notes_08s.md
//  - 組分けの浅い窓の罰の終わりを AHC_WSH=5 に (08q は 50)。浅い穴 (主が覆わない浅い窓) を許し、窓を落とす修復はしない
//  - 設計の厳密な検査: 全目標・穴のある区間 r (その窓に色を持つ紙がいる一番浅い区間) に「直し役」(r の穴全部と、主が覆わない待機窓の色が
//    正しい紙) がいること。いなければ紙の rank 移動・rank 交換・目標の入れ替えで修復。それでも残れば 08q の設計を 0.12 s でやり直す (戻す道)
//  - 計画: 外す段の後・主の前に、直し役を区間の一番上へ (直しの段)。穴のある注文では「表示が合えば直さない」候補も試す
//  - AHC_SHX=0 で 08q と同じ出力
// 08q_plan: 08p に「浅い窓の罰の焼きなまし」だけを足したもの (ランダム枝探索 第51回 N5w、v6 上の時間の対の A/B で −0.028±0.014 と −0.021±0.012)。
//  - 組分けの焼きなましで、浅い窓の決まり (AHC_WSH、既定 50) の罰を AHC_WSH0=1 から始め、組分けの時間の割合 AHC_WSHP=0.3 で 50 に戻す (対数で補間)。
//    終わりは 08p と同じ。最後の修復 (shallow repair) も 08p と同じで、浅い窓が残ると窓を落として GS を減らす (安全)。
//    08p と同じ処理: AHC_WSH0=0。測定は RANDOM_WALK.md 第51回と今回の 08p との対の A/B を参照
// 08p_plan: 08_skew v6 の写し。注文ごとの計画の候補を足した (設計は 08 と同一)。詳細と測定は notes_08p.md
//  - 外しの省略の見直し (AHC_SKIPREF=1 既定): 採った候補の計画で「外す」(LAZY) の段が外した紙を 1 枚ずつ外さずに
//    同じ設定で計画し直し (外す枚数まで、AHC_SKN=10)、「手数 + 0.7 × 塗り済みの枚数」が下がれば採る
//  - 候補 6 個目 kcBRrvm: 2 枚の主のとき、1 枚目を置いた後・2 枚目を置く前に被せる (m、主を置くと隠れる紙も使える)
//  - 時間: 見直しは「使える計画の数 ≥ 候補の数 + AHC_REFMARG(2)」の注文だけ (負荷が高いと見直しから先に止まる)。
//    設計の締め切り AHC_DEND 1.35 → 1.30 s、計画の締め切り AHC_PLANTL 1.65 → 1.72 s
//  - v6 と同じ処理: AHC_SKIPREF=0 AHC_VARS=BR,kcBRav,kcBRrv,kcBRp,kcBRrav AHC_DEND=1.35 AHC_PLANTL=1.65
//  - 試して既定に入れなかったもの (env で使える): 反転の先読み F、範囲塗りを 1 枚使わない AHC_SKIPRA、設定の切り替え AHC_REFT、
//    外す先の切り替え AHC_REPDEST、主の前の被せ M。ビームとの差の測定は -DGAPTOOL (tools/gapbeam.inc)
// 08_skew: 07b_group_plan の紙の使い方を「8 目標 6 枚」のブロックに変えたもの (ランダム枝探索 第20〜21回の N5k)。
//  - ブロック = 目標 8 個・紙 6 枚: t0=A, t1=B, t2=C, t3=D∘A, t4=D∘B, t5=E∘A, t6=E∘C, t7=F (∘ は上に重ねる)。32 ブロック × 6 = 192 枚
//  - 紙の重さ (使われる目標の数): A 3, B/C/D/E 2, F 1。待機の区間の中を重い順に並べ、掘り出しの手 Σ 重さ × 位置 を減らす
//  - 設計 designSkew: 組分け (全紙が使えるときのセルの費用を閉じた形のビット演算で、2000 万反復) →
//    rank・窓の順番の焼きなまし (rank ごとの紙の状態を 3 進数で持ち、評価してから適用、400 万反復)。浅い窓 14
//  - 計画は 07b と同じ。区間へ戻す位置の評価に WEXP × (Σ 重さ × 位置 の増え) を足した (AHC_WEXP=0.05)
//  - AHC_FORM=4 で 07b と同じ設計・同じ出力 (4 目標 3 枚)。詳細と測定は notes_08skew.md
//  - v3: 設計を時間で決める (開始から 1.35s まで、組分け 55% / 駐車 45%、AHC_DEND / AHC_GFRAC)。焼きなましの温度を
//    組分け 3.0→0.5、駐車 1.5→0.1 に (07 の 0.02 は低すぎた)。計画の締め切り 1.75s (AHC_PLANTL)
//    v1 と同じ出力: AHC_DTIME=0 AHC_GT0=4 AHC_GT1=0.02 AHC_PT0=3 AHC_PT1=0.02 AHC_PLANTL=1.6
//  - v4: 焼きなましの 1 反復を速くした (駐車: rank ごとの差分 Ar/Br を持ち、間の rank の和で評価。組分け: 目標のビット列を直接持つ)。
//    窓の入れ替えを 12/32 に。最後に単独紙 F の目標どうしを入れ替えて覆えない窓の色をそろえる (N5n)。計画の締め切り 1.65s
//    v3 と同じ処理: AHC_SKFAST=0 AHC_N5N=0 AHC_PLANTL=1.75
//  - v5: 駐車の焼きなましに「隣り合う2区間を窓と紙ごと入れ替える」手 (AHC_IVS=4/32)、組分けの焼きなましに
//    「部品 (3〜4目標の組) を2ブロックの間で役ごと入れ替える」手 (AHC_GPS=4/32, AHC_GPMASK=496)。ランダム枝探索 第35・36回
//    v4 と同じ処理: AHC_IVS=0 AHC_GPS=0
//  - v6: 組分けの焼きなましに「近い目標からの提案」(役の相手にハミング距離が近い AHC_NNK=4 個から入れ替え相手を選ぶ手、AHC_NNP=4/32)。
//    ランダム枝探索 第40回。v5 と同じ処理: AHC_NNP=0
// 07b_group_plan: 07_group (v5) の注文ごとの計画 (solveGroup) に「近道の候補」を足したもの。設計は 07 と同一。
//  - 注文ごとに複数の計画 (候補) を状態のコピーの上で最後まで模擬し、表示が目標と一致し・見えない紙を動かさず・
//    帳簿 (区間にいる紙は rank 順、塗り済みの紙は自分の区間より上) が整っているものの中から
//    「手数 + PNU × 塗り済みの紙 (主以外) の枚数」が最小のものを採る (PNU=0.7: 塗り済みの紙は後で外す手がかかる)
//  - 候補 (AHC_VARS、既定 "BR,kcBRav,kcBRrv,kcBRp,kcBRrav"): k=塗り済みの主を区間へ戻さず使う (仮置き)、v=主の後の被せ、
//    p=主の前の被せ、r=外すを省く、a=範囲塗り Phase A を省く (主を先に)、B=Phase B で主の駐車窓を避けない (07 の制限を外す)、
//    R=反転の段で外す紙も範囲の位置へ移す (REPOS)。AHC_VARS=0 AHC_PNU=0 AHC_REPTH=0 で 07 と同じ出力
//  - applyMove の上位 3 枚を差分更新して計画 1 回を約 2.7 倍速くした (結果は同一、AHC_VERIFY=1 で素朴な再生と照合)
//  - 時間: 計画を開始から 1.75s (AHC_PLANTL) までに終える見込みで、足りない注文だけ候補の数を減らす
//  詳細と測定は notes_07b.md
// 06_range_paint: 03_paint_search v3 の方策を「範囲塗りの計画」(solvePlan, AHC_PLAN=1 既定) に置き換えたもの。
//  - Phase A: 主ステンシル M を塗る前に、他のステンシルを「ランク θ の区間の直上」へ差し込む (範囲塗り)。
//    M が後で上に来るので supp(M) の窓は不一致でよい → 駐車窓が M に覆われるステンシルも使え、駐車窓で一致しなくてよい。
//  - 範囲塗りの θ は窓ごとの「入る θ の上限」でバケットに分けて深い側から走査 (区間の DP)。不一致の純単セル窓は
//    正しい色の単セルを差し込み位置の上へ浮かせて守る (−MISW)。正味 = 値 − 露出 − 1 − REM > L2TH を貪欲 (+1 手先読み LA)。
//  - 塗り済みの紙は M に覆われない窓で誤るときだけ外す (LAZY)。外すときは区間へ戻すか範囲塗りの位置へ移す (REPOS)。
//  - 設計の焼きなまし: 8M 反復 (xorshift)、浅い窓 (ランク < 30) の被覆を 1.5 倍に数える (WA)。
//  詳細と結果は notes_06.md。以下は 03 の説明 (MODE=0/1 と旧 MODE=2 方策 solveAnchor は AHC_PLAN=0 で残っている)。
// 03_paint_search: 塗りモデル (多セル紙を一番上へ移して一度に塗る)
// AHC_MODE で方式を切り替える (既定 2)。AHC_LOCAL=1 で tester なしの自己シミュレーション (入力ファイルを stdin)。
//  MODE=0: 単セル 128 枚 + 小ステンシル 64 枚 (サイズ AHC_SZ) + 注文ごとのビームサーチ。
//          → ステンシルは一度使うと埋もれて二度と見えなくなり、32.0 手から改善しない (失敗例として残す)
//  MODE=1: 単セル 128 枚 + 「目標ペアの一致集合」ステンシル 64 枚 + マクロ方策 (外す→露出して塗る→単セル反転)。
//          AHC_D>0 で駐車窓 (深い窓) に置き支持を接頭辞に制限、AHC_HALF=1 で単セルの間に半駐車。24.1 手
//  MODE=2 (既定): アンカー区間方式。窓を深さ順に並べ、各窓の紙 (単セル / その窓に駐車するステンシル) を
//          重ね順の連続区間に置く。目標を 128 ペアに分け、各ペアの一致集合 ∩ {浅い窓} をステンシルにして
//          駐車窓の区間に置く → 駐車窓以外では必ず隠れる。ステンシルが両色をまかなう窓は単セルを省き 192 枚に収める。
//          設計 (ペア・窓順・駐車窓・可変容量) は差分評価の焼きなまし (反復回数固定 AHC_SAIT=4M で決定的)。
//          注文ごとに: 誤り窓を出している塗り済みステンシルを区間へ戻す → 目標のステンシルを駐車窓で露出して一番上へ →
//          (L2) 他のステンシルを「ランク θ 以上の区間の直上」へ差し込み、見える窓が目標と一致するものを第2層として使う →
//          残りの誤り窓をアンカー反転。E=0 は各窓が両色のアンカーを持つことで保証。
#pragma GCC target("popcnt")
#include <bits/stdc++.h>
#include <emmintrin.h>  // 08yg: SSE2 (x86-64 の基本の命令。target の指定は要らない)
using namespace std;
typedef unsigned long long u64;

static const int N = 64, K = 192;
int P_, R_;
vector<u64> tgt;

static double envd(const char* name, double def) {
    const char* s = getenv(name);
    return s ? atof(s) : def;
}

// ---- 設定 ----
int NS;          // ステンシル枚数
int SSZ;         // ステンシルサイズ
int INIT;        // 0: ステンシルを上, 1: 下, 2: 単セルの間 (W_j の下, B_j の上)
int BEAMW;       // ビーム幅
double LAMBDA;   // ビーム中のペナルティ係数 (ステンシルが最上位の窓数)
double MU;       // 解選択時のペナルティ係数 (見えているステンシル数)
double MUW;      // 解選択時のペナルティ係数 (ステンシルが最上位の窓数)
int SLACK;       // 最短解から何手先まで探すか
int CBLK;        // ブロック窓のコスト
double BETA;     // 設計: 窓使用回数のペナルティ
int LOCAL;
int SINGLE_ALL;  // 単セル候補を全窓で出すか
int MODE;        // 0: ビームサーチ (小ステンシル), 1: マクロ方策 (目標グループの一致集合ステンシル)
int GROUPM;      // MODE=1: 1 枚のステンシルが担当する目標数
int SZMAX;       // MODE=1: ステンシルサイズの上限
double REM;      // MODE=1: 使用判定での「後で外す」コスト
double NETTH;    // MODE=1: 使用判定のしきい値

// ---- 紙 ----
u64 supp[K], colr[K];
bool isS[K];  // 単セルか
int partner_[K];
vector<uint8_t> column_[N];
vector<uint8_t> anchList_[N];  // 08p: 窓 p を駐車窓とする紙 (番号順)。anchorsAt の高速化
u64 Z0[N][256], Z1[N][256];

static inline int colorAt(int k, int j) { return (int)((colr[k] >> j) & 1ULL); }

struct State {
    uint8_t ord[K], pos[K];
    uint8_t c0[N], c1[N], c2[N];
    uint8_t cost[N];
    u64 disp;
    int h;
    int pen;  // ステンシルが最上位の窓数
    u64 hash;
};

static inline int costOf(int t, int u, int j, int tj) {
    if (colorAt(t, j) == tj) return 0;
    if (u != 255 && colorAt(u, j) == tj) return 1;
    return CBLK;
}

void calcWindow(State& s, int j, int tj) {
    int b0 = 255, b1 = 255, b2 = 255, p0 = 999, p1 = 999, p2 = 999;
    for (uint8_t x : column_[j]) {
        int p = s.pos[x];
        if (p < p0) { b2 = b1; p2 = p1; b1 = b0; p1 = p0; b0 = x; p0 = p; }
        else if (p < p1) { b2 = b1; p2 = p1; b1 = x; p1 = p; }
        else if (p < p2) { b2 = x; p2 = p; }
    }
    s.c0[j] = b0; s.c1[j] = b1; s.c2[j] = b2;
    int dc = colorAt(b0, j);
    s.disp = (s.disp & ~(1ULL << j)) | ((u64)dc << j);
    s.cost[j] = costOf(b0, b1, j, tj);
}

void fullCalc(State& s, u64 T) {
    s.disp = 0; s.h = 0; s.pen = 0; s.hash = 0;
    for (int j = 0; j < N; j++) {
        calcWindow(s, j, (T >> j) & 1);
        s.h += s.cost[j];
        s.pen += !isS[s.c0[j]];
        s.hash ^= Z0[j][s.c0[j]] ^ Z1[j][s.c1[j]];
    }
}

// 07b: c0/c1/c2 は applyMove が常に正しく保つので、目標が変わったときは cost/h だけ計算し直す
void retarget(State& s, u64 T) {
    s.h = 0;
    for (int j = 0; j < N; j++) { s.cost[j] = costOf(s.c0[j], s.c1[j], j, (T >> j) & 1); s.h += s.cost[j]; }
}

// k を np2 (親の番号付けで 2倍した位置。x は 2pos[x] < np2 なら上) へ。d を返す
int applyMove(State& s, int k, int np2, u64 T) {
    int d = (np2 + 1) / 2 - (2 * s.pos[k] < np2 ? 1 : 0);
    int pk = s.pos[k];
    if (d > pk) {
        memmove(s.ord + pk, s.ord + pk + 1, d - pk);
    } else if (d < pk) {
        memmove(s.ord + d + 1, s.ord + d, pk - d);
    }
    s.ord[d] = k;
    int lo = min(d, pk), hi = max(d, pk);
    for (int i = lo; i <= hi; i++) s.pos[s.ord[i]] = i;
    u64 m = supp[k];
    // 07b: 窓ごとの上位 3 枚 (c0,c1,c2) を差分で更新する (k 以外の紙の相対順は変わらない)。
    // 上位 3 枚にいた k が 3 枚目より下へ動いたときだけ列を走査し直す
    const int pkn = s.pos[k];
    while (m) {
        int j = __builtin_ctzll(m); m &= m - 1;
        s.h -= s.cost[j];
        s.pen -= !isS[s.c0[j]];
        s.hash ^= Z0[j][s.c0[j]] ^ Z1[j][s.c1[j]];
        int a0 = s.c0[j], a1 = s.c1[j], a2 = s.c2[j];
        int L[4], n = 0;
        bool need = false;
        if (a0 == k || a1 == k || a2 == k) {
            if (a0 != k && a0 != 255) L[n++] = a0;
            if (a1 != k && a1 != 255) L[n++] = a1;
            if (a2 != k && a2 != 255) L[n++] = a2;
            if (n > 0 && pkn > s.pos[L[n - 1]] && a2 != 255) need = true;
            else {
                int i = n;
                while (i > 0 && s.pos[L[i - 1]] > pkn) { L[i] = L[i - 1]; i--; }
                L[i] = (uint8_t)k; n++;
            }
        } else {
            L[0] = a0; L[1] = a1; L[2] = a2; n = 3;
            if (pkn < s.pos[a2]) {
                int i = 2;
                while (i > 0 && s.pos[L[i - 1]] > pkn) { L[i] = L[i - 1]; i--; }
                L[i] = k;
            }
        }
        if (need) {
            // 残った 2 枚 (L[0], L[1]) の下を重ね順でたどり、j を覆う次の紙 (k を含む) を 3 枚目にする
            int x3 = 255;
            for (int i = s.pos[L[n - 1]] + 1; i < K; i++) { int x = s.ord[i]; if (supp[x] >> j & 1) { x3 = x; break; } }
            L[n++] = x3;
            s.c0[j] = (uint8_t)L[0]; s.c1[j] = (uint8_t)L[1]; s.c2[j] = (uint8_t)L[2];
            int dc = colorAt(L[0], j);
            s.disp = (s.disp & ~(1ULL << j)) | ((u64)dc << j);
            s.cost[j] = costOf(L[0], L[1], j, (T >> j) & 1);
        } else {
            s.c0[j] = (uint8_t)L[0]; s.c1[j] = n > 1 ? (uint8_t)L[1] : 255; s.c2[j] = n > 2 ? (uint8_t)L[2] : 255;
            int dc = colorAt(L[0], j);
            s.disp = (s.disp & ~(1ULL << j)) | ((u64)dc << j);
            s.cost[j] = costOf(L[0], n > 1 ? L[1] : 255, j, (T >> j) & 1);
        }
        s.h += s.cost[j];
        s.pen += !isS[s.c0[j]];
        s.hash ^= Z0[j][s.c0[j]] ^ Z1[j][s.c1[j]];
#ifdef VERIFYMOVE
        { State t = s; calcWindow(t, j, (T >> j) & 1); if (t.c0[j] != s.c0[j] || t.c1[j] != s.c1[j] || t.c2[j] != s.c2[j] || t.disp != s.disp) { cerr << "VERIFY FAIL" << endl; exit(3); } }
#endif
    }
    return d;
}

struct Cand {
    float score;
    int parent;
    uint8_t k;
    int16_t np2;
    int h, pen;
    u64 hash;
};

// 候補評価
static inline void evalMove(const State& s, int k, int np2, u64 T, int& dh, int& dpen, u64& dhash) {
    dh = 0; dpen = 0; dhash = 0;
    u64 m = supp[k];
    while (m) {
        int j = __builtin_ctzll(m); m &= m - 1;
        int a0, a1;
        if (s.c0[j] == k) { a0 = s.c1[j]; a1 = s.c2[j]; }
        else if (s.c1[j] == k) { a0 = s.c0[j]; a1 = s.c2[j]; }
        else { a0 = s.c0[j]; a1 = s.c1[j]; }
        int t, u;
        if (a0 != 255 && 2 * s.pos[a0] < np2) { t = a0; u = (a1 != 255 && 2 * s.pos[a1] < np2) ? a1 : k; }
        else { t = k; u = a0; }
        int tj = (T >> j) & 1;
        dh += costOf(t, u, j, tj) - s.cost[j];
        dpen += (int)!isS[t] - (int)!isS[s.c0[j]];
        dhash ^= Z0[j][s.c0[j]] ^ Z0[j][t] ^ Z1[j][s.c1[j]] ^ Z1[j][u];
    }
}

// 状態 s から生成する候補手 (k, np2) を列挙
void genMoves(const State& s, vector<pair<int, int>>& out) {
    out.clear();
    static bool seen[K];
    static int stamp[2 * K + 2];
    static int stampId = 0;
    memset(seen, 0, sizeof(seen));
    for (int j = 0; j < N; j++) {
        int k = s.c0[j];
        if (seen[k]) continue;
        seen[k] = true;
        if (isS[k]) {
            if (SINGLE_ALL || s.cost[j] > 0 || !isS[s.c1[j]]) {
                out.push_back({k, 2 * s.pos[partner_[k]] + 1});
            }
            continue;
        }
        // ステンシル
        stampId++;
        int pk = s.pos[k];
        u64 m = supp[k];
        while (m) {
            int jj = __builtin_ctzll(m); m &= m - 1;
            if (s.c0[jj] == k) {
                // 下げる: c1, c2 の直下
                int q1 = s.c1[jj], q2 = s.c2[jj];
                if (q1 != 255) { int np = 2 * s.pos[q1] + 1; if (stamp[np] != stampId) { stamp[np] = stampId; out.push_back({k, np}); } }
                if (q2 != 255) { int np = 2 * s.pos[q2] + 1; if (stamp[np] != stampId) { stamp[np] = stampId; out.push_back({k, np}); } }
            } else {
                // 上げる: その窓の最上位の直上
                int t = s.c0[jj];
                int np = 2 * s.pos[t] - 1;
                if (stamp[np + 1] != stampId) { stamp[np + 1] = stampId; out.push_back({k, np}); }
            }
        }
        if (pk != K - 1) {
            int np = 2 * (K - 1) + 1;
            if (stamp[np] != stampId) { stamp[np] = stampId; out.push_back({k, np}); }
        }
    }
}

int visibleStencils(const State& s) {
    static bool seen[K];
    memset(seen, 0, sizeof(seen));
    int c = 0;
    for (int j = 0; j < N; j++) {
        int k = s.c0[j];
        if (!seen[k]) { seen[k] = true; if (!isS[k]) c++; }
    }
    return c;
}

// 貪欲補完 (必ず完成する)
void greedyComplete(State& s, u64 T, vector<pair<int, int>>& ops) {
    while (true) {
        u64 bad = s.disp ^ T;
        if (!bad) break;
        int j = __builtin_ctzll(bad);
        int k = s.c0[j];
        int np2;
        if (isS[k]) np2 = 2 * s.pos[partner_[k]] + 1;
        else np2 = 2 * (K - 1) + 1;
        int d = applyMove(s, k, np2, T);
        ops.push_back({k, d});
    }
}

double finalPen(const State& s) {
    return MU * visibleStencils(s) + MUW * s.pen;
}

mt19937_64 rng(12345);
State cur;

// 統計
long long statStencilMoves = 0, statFallback = 0, statSearchOps = 0;
long long statVisSum = 0, statPenSum = 0, statMaxOps = 0;

vector<pair<int, int>> solve(u64 T, int W) {
    // ビームサーチ
    vector<State> beam(1, cur), nbeam;
    beam[0].h = 0;
    fullCalc(beam[0], T);
    struct Rec { int parent; uint8_t k; int16_t np2; int d; };
    vector<vector<Rec>> hist;
    vector<pair<int, int>> moves;
    vector<Cand> cands;
    double bestVal = 1e18;
    int bestLevel = -1, bestIdx = -1;
    State bestState;
    if (beam[0].h == 0) {
        bestVal = finalPen(beam[0]);
        bestLevel = 0; bestIdx = 0; bestState = beam[0];
    }
    const int MAXD = 120;
    unordered_set<u64> used;
    for (int level = 1; level <= MAXD; level++) {
        if (bestLevel >= 0 && level > bestLevel + SLACK) break;
        cands.clear();
        for (int bi = 0; bi < (int)beam.size(); bi++) {
            const State& s = beam[bi];
            genMoves(s, moves);
            for (auto [k, np2] : moves) {
                int dh, dp; u64 dhs;
                evalMove(s, k, np2, T, dh, dp, dhs);
                Cand c;
                c.h = s.h + dh;
                c.pen = s.pen + dp;
                c.score = (float)(c.h + LAMBDA * c.pen + (rng() & 1023) * 1e-5);
                c.parent = bi; c.k = k; c.np2 = np2; c.hash = s.hash ^ dhs;
                cands.push_back(c);
            }
        }
        if (cands.empty()) break;
        int keep = min((int)cands.size(), W * 4);
        nth_element(cands.begin(), cands.begin() + keep - 1, cands.end(), [](const Cand& a, const Cand& b) { return a.score < b.score; });
        sort(cands.begin(), cands.begin() + keep, [](const Cand& a, const Cand& b) { return a.score < b.score; });
        used.clear();
        nbeam.clear();
        vector<Rec> rec;
        for (int i = 0; i < keep && (int)nbeam.size() < W; i++) {
            if (!used.insert(cands[i].hash).second) continue;
            State ns = beam[cands[i].parent];
            int d = applyMove(ns, cands[i].k, cands[i].np2, T);
            rec.push_back({cands[i].parent, cands[i].k, cands[i].np2, d});
            nbeam.push_back(ns);
            if (ns.h == 0) {
                double v = level + finalPen(ns);
                if (v < bestVal) { bestVal = v; bestLevel = level; bestIdx = (int)nbeam.size() - 1; bestState = ns; }
            }
        }
        hist.push_back(rec);
        swap(beam, nbeam);
        if (bestLevel == level) {
            // 記録した解の状態を保持しておく
        }
    }
    vector<pair<int, int>> ops;
    if (bestLevel < 0) {
        // 失敗: 最良状態から貪欲補完
        statFallback++;
        // beam[0] は最終レベルの最良
        int idx = 0;
        int L = (int)hist.size();
        vector<pair<int, int>> path;
        for (int lv = L - 1; lv >= 0; lv--) {
            path.push_back({hist[lv][idx].k, hist[lv][idx].d});
            idx = hist[lv][idx].parent;
        }
        reverse(path.begin(), path.end());
        State s = beam[0];
        ops = path;
        greedyComplete(s, T, ops);
        cur = s;
        return ops;
    }
    if (bestLevel == 0) { cur = bestState; return ops; }
    // 経路復元: bestLevel のレベルの bestIdx から
    int idx = bestIdx;
    vector<pair<int, int>> path;
    for (int lv = bestLevel - 1; lv >= 0; lv--) {
        path.push_back({hist[lv][idx].k, hist[lv][idx].d});
        idx = hist[lv][idx].parent;
    }
    reverse(path.begin(), path.end());
    ops = path;
    cur = bestState;
    return ops;
}


// ---- MODE=1: マクロ方策 ----
vector<vector<int>> matchList;  // 目標ごとに完全一致するステンシル (物理番号)
long long statUses = 0, statExpose = 0, statRemove = 0, statGain = 0;
int PARK;  // MODE=1: 外すとき 0=一番下 / 1=支持窓のうち最も深い単セルの直下 (駐車)
int singleOf[N][2];
const int BOTTOM2 = 2 * (K - 1) + 1;

int BPARK;  // MODE=1: 露出時の邪魔なステンシルも駐車するか
static inline int parkNp2(const State& s, int k) {
    int dp = -1;
    u64 m = supp[k];
    while (m) {
        int j = __builtin_ctzll(m); m &= m - 1;
        dp = max(dp, max((int)s.pos[singleOf[j][0]], (int)s.pos[singleOf[j][1]]));
    }
    return dp > s.pos[k] ? 2 * dp + 1 : BOTTOM2;
}

vector<pair<int, int>> solveMacro(u64 T, int b) {
    State s = cur;
    fullCalc(s, T);
    vector<pair<int, int>> ops;
    auto mv = [&](int k, int np2) { int d = applyMove(s, k, np2, T); ops.push_back({k, d}); };
    // 1. 見えているステンシルのうち誤り窓で最上位のものを一番下へ
    while (true) {
        u64 bad = s.disp ^ T;
        int found = -1;
        while (bad) {
            int j = __builtin_ctzll(bad); bad &= bad - 1;
            if (!isS[s.c0[j]]) { found = s.c0[j]; break; }
        }
        if (found < 0) break;
        mv(found, PARK ? parkNp2(s, found) : BOTTOM2);
        statRemove++;
    }
    // 2. 一致ステンシルを露出して一番上へ
    const vector<int>& cand = matchList[b];
    while (true) {
        double bestNet = NETTH;
        int bk = -1, bj = -1;
        for (int k : cand) {
            u64 Tk = 0;
            u64 m = supp[k];
            while (m) { int j = __builtin_ctzll(m); m &= m - 1; if (s.c0[j] == k) Tk |= 1ULL << j; }
            if (Tk == supp[k]) continue;
            int gain = __builtin_popcountll((s.disp ^ T) & supp[k]);
            int e = 1000, ej = -1;
            if (Tk) e = 0;
            else {
                m = supp[k];
                int pk = s.pos[k];
                while (m) {
                    int j = __builtin_ctzll(m); m &= m - 1;
                    if (!isS[s.c0[j]]) continue;  // 最上位が他のステンシルの窓は使わない
                    int c = 0;
                    for (uint8_t x : column_[j]) c += s.pos[x] < pk;
                    if (c < e || (c == e && ((s.disp ^ T) >> j & 1))) { e = c; ej = j; }
                }
            }
            double net = gain - e - 1 - REM;
            if (net > bestNet) { bestNet = net; bk = k; bj = ej; }
        }
        if (bk < 0) break;
        if (bj >= 0) {
            while (s.c0[bj] != bk) {
                int t = s.c0[bj];
                if (isS[t]) mv(t, 2 * s.pos[bk] + 1);
                else {
                    int np2 = BPARK ? parkNp2(s, t) : BOTTOM2;
                    if (np2 < 2 * s.pos[bk]) np2 = BOTTOM2;  // k より下へ行かないなら一番下
                    mv(t, np2);
                }
                statExpose++;
            }
        }
        statGain += (long long)__builtin_popcountll((s.disp ^ T) & supp[bk]);
        mv(bk, -1);
        statUses++;
    }
    // 3. 残りを単セルで (誤ったステンシルが出たら一番下へ)
    greedyComplete(s, T, ops);
    cur = s;
    return ops;
}


// ---- MODE=1 / HALF=1: 半駐車つきマクロ方策 ----
// painted[k]: 一番上へ塗ったステンシル (次に外すまで)。駐車中のステンシルは高々その駐車窓でだけ見える
bool painted[K];
int HALF;
long long statFlipExtra = 0;

static inline u64 topMask(const State& s, int k) {
    u64 Tk = 0, m = supp[k];
    while (m) { int j = __builtin_ctzll(m); m &= m - 1; if (s.c0[j] == k) Tk |= 1ULL << j; }
    return Tk;
}

// 窓 j で k を np2 へ動かした後の (top, sec)
static inline void afterMoveAt(const State& s, int k, int np2, int j, int& t, int& u) {
    int a0, a1;
    if (s.c0[j] == k) { a0 = s.c1[j]; a1 = s.c2[j]; }
    else if (s.c1[j] == k) { a0 = s.c0[j]; a1 = s.c2[j]; }
    else { a0 = s.c0[j]; a1 = s.c1[j]; }
    if (a0 != 255 && 2 * s.pos[a0] < np2) { t = a0; u = (a1 != 255 && 2 * s.pos[a1] < np2) ? a1 : k; }
    else { t = k; u = a0; }
}

// 塗ったステンシル k を外す位置: 支持窓のうち単セルが最も深い窓 p で、p の単セルの上/間/下のうち良いもの
int removeNp2(const State& s, int k, u64 T) {
    int p = -1, lop = -1, L2 = -1;
    u64 m = supp[k];
    while (m) {
        int j = __builtin_ctzll(m); m &= m - 1;
        int lo = max((int)s.pos[singleOf[j][0]], (int)s.pos[singleOf[j][1]]);
        if (lo > lop) { L2 = lop; lop = lo; p = j; }
        else if (lo > L2) L2 = lo;
    }
    int hi = min((int)s.pos[singleOf[p][0]], (int)s.pos[singleOf[p][1]]);
    int cands[3] = {2 * hi - 1, 2 * hi + 1, 2 * lop + 1};
    int best = 2 * lop + 1;
    double bs = 1e9;
    int tp = (T >> p) & 1;
    for (int i = (HALF ? 0 : 2); i < 3; i++) {
        int np2 = cands[i];
        if (np2 <= 2 * L2 + 1) continue;      // 他の支持窓の単セルより下でなければならない
        if (np2 <= 2 * s.pos[k]) continue;    // 下げる方向のみ
        int t, u;
        afterMoveAt(s, k, np2, p, t, u);
        double sc = (colorAt(t, p) != tp ? 1.0 : 0.0) + (u != 255 && colorAt(u, p) == colorAt(t, p) ? 0.6 : 0.0) + i * 0.01;
        if (sc < bs) { bs = sc; best = np2; }
    }
    return best;
}

vector<pair<int, int>> solveMacro2(u64 T, int b) {
    State s = cur;
    fullCalc(s, T);
    vector<pair<int, int>> ops;
    auto mv = [&](int k, int np2) { int d = applyMove(s, k, np2, T); ops.push_back({k, d}); };
    auto removeK = [&](int k) { mv(k, removeNp2(s, k, T)); painted[k] = false; statRemove++; };
    // 1. 塗ったステンシルで誤り窓があるものを外す
    while (true) {
        int found = -1;
        u64 bad = s.disp ^ T;
        while (bad) {
            int j = __builtin_ctzll(bad); bad &= bad - 1;
            if (painted[s.c0[j]]) { found = s.c0[j]; break; }
        }
        if (found < 0) break;
        removeK(found);
    }
    // 2. 一致ステンシルを露出して一番上へ
    const vector<int>& cand = matchList[b];
    while (true) {
        double bestNet = NETTH;
        int bk = -1, bj = -1;
        u64 badNow = s.disp ^ T;
        for (int k : cand) {
            if (painted[k]) continue;
            u64 Tk = topMask(s, k);
            int gain = __builtin_popcountll(badNow & supp[k]);
            int e = 1000, ej = -1;
            if (Tk) { e = 0; ej = -1; }
            else {
                u64 m = supp[k];
                int pk = s.pos[k];
                while (m) {
                    int j = __builtin_ctzll(m); m &= m - 1;
                    if (painted[s.c0[j]]) continue;
                    int c = 0;
                    for (uint8_t x : column_[j]) c += s.pos[x] < pk;
                    // 誤り窓なら最初の1手は必要な反転を兼ねる
                    int ce = c - (int)((badNow >> j) & 1);
                    if (ce < e) { e = ce; ej = j; }
                }
            }
            double net = gain - e - 1 - REM;
            if (net > bestNet) { bestNet = net; bk = k; bj = ej; }
        }
        if (bk < 0) break;
        if (bj >= 0) {
            // 邪魔な紙を上から順に、相対順を保って k の直下へ
            int last = bk;
            while (s.c0[bj] != bk) {
                int t = s.c0[bj];
                mv(t, 2 * s.pos[last] + 1);
                last = t;
                statExpose++;
            }
        }
        statGain += (long long)__builtin_popcountll((s.disp ^ T) & supp[bk]);
        mv(bk, -1);
        painted[bk] = true;
        statUses++;
    }
    // 3. 反転: 誤り窓の最上位を、正しい色の最初の紙の直下へ (c1 が正しければ c1 の直下)
    int guard = 0;
    while (guard++ < 300) {
        u64 bad = s.disp ^ T;
        if (!bad) break;
        int j = __builtin_ctzll(bad);
        int t = s.c0[j];
        if (painted[t]) { removeK(t); continue; }
        int tj = (T >> j) & 1;
        // 列 j で t より下の、正しい色の最初の紙
        int q = -1, pq = 1000;
        for (uint8_t x : column_[j]) {
            int px = s.pos[x];
            if (px > s.pos[t] && px < pq && colorAt(x, j) == tj) { pq = px; q = x; }
        }
        if (q < 0) break;  // 起きないはず
        if (q != s.c1[j]) statFlipExtra++;
        mv(t, 2 * pq + 1);
    }
    if (s.disp != T) {
        // 保険
        for (int k = 0; k < K; k++) painted[k] = false;
        greedyComplete(s, T, ops);
    }
    cur = s;
    return ops;
}


// ---- MODE=2: アンカー方策 ----
// 窓を深さ順 (rank) に並べ、各窓の「アンカー」(その窓に属する紙: 単セル / その窓に駐車するステンシル) を
// 重ね順の連続区間に置く。ステンシル k は深い窓 p_k に駐車し、支持は A_k ∩ {rank ≤ rank(p_k)}。
// → k は p_k 以外の支持窓では必ず (浅い窓の区間に) 隠れる。深い窓はステンシルだけで両色をまかない単セルを省く。
int anchorWin[K];
int rankOfWin[N];
long long statReinsert = 0;
long long statL2 = 0, statL2Gain = 0, statL2Exp = 0;
double REINS;      // 戻す位置の好み (+: 区間の上, -: 下)
int PREM; double PREMTH; long long statPrem = 0;
int L2;            // 第2層 (目標のステンシルの下に、他のステンシルを部分的に差し込む)
double L2TH;       // 第2層の採用しきい値

struct PaperDef { u64 supp, colr; bool single; int win; };

vector<PaperDef> designAnchor(int D, int NP, double saTime, double t0sec) {
    // 1. ペア (一致集合が大きい順に貪欲)
    vector<tuple<int, int, int>> pr;
    for (int a = 0; a < P_; a++)
        for (int b = a + 1; b < P_; b++) pr.push_back({64 - __builtin_popcountll(tgt[a] ^ tgt[b]), a, b});
    sort(pr.rbegin(), pr.rend());
    vector<bool> used(P_, false);
    vector<u64> A, C;
    vector<int> PA, PB;
    for (auto [ag, a, b] : pr) {
        if ((int)A.size() >= NP) break;
        if (used[a] || used[b]) continue;
        used[a] = used[b] = true;
        u64 S = ~(tgt[a] ^ tgt[b]);
        A.push_back(S); C.push_back(tgt[a] & S);
        PA.push_back(a); PB.push_back(b);
    }
    NP = (int)A.size();
    // 2. 窓の並び win[r] と ステンシル→深いスロット r_k (64-D..63)
    vector<int> win(N);
    iota(win.begin(), win.end(), 0);
    // 焼きなまし用の高速な乱数 (xorshift64)。AHC_SARNG=0 で mt19937
    struct XRng {
        u64 x; bool mt; mt19937 m;
        explicit XRng(unsigned sd, bool useMt) : x(0x9E3779B97F4A7C15ULL ^ ((u64)sd * 0xBF58476D1CE4E5B9ULL)), mt(useMt), m(sd) {}
        typedef unsigned result_type;
        static constexpr unsigned min() { return 0; }
        static constexpr unsigned max() { return 0xffffffffu; }
        unsigned operator()() {
            if (mt) return m();
            x ^= x << 13; x ^= x >> 7; x ^= x << 17;
            return (unsigned)(x >> 32);
        }
    };
    XRng rg((unsigned)envd("AHC_SASEED", 2024), envd("AHC_SARNG", 1) == 0);
    int base = N - D;
    int cap = (NP + D - 1) / D;
    vector<int> slot(NP, -1);
    vector<int> cnt(N, 0);
    // 貪欲: 深いスロットから
    {
        vector<bool> asg(NP, false);
        for (int r = N - 1; r >= base; r--) {
            int p = win[r];
            u64 pre = 0;
            for (int q = 0; q <= r; q++) pre |= 1ULL << win[q];
            vector<pair<int, int>> cs;
            for (int k = 0; k < NP; k++) if (!asg[k] && (A[k] >> p & 1)) cs.push_back({-__builtin_popcountll(A[k] & pre), k});
            sort(cs.begin(), cs.end());
            for (int i = 0; i < (int)cs.size() && cnt[r] < cap; i++) { asg[cs[i].second] = true; slot[cs[i].second] = r; cnt[r]++; }
        }
        for (int k = 0; k < NP; k++) if (!asg[k]) {
            // 空きのあるスロットへ (制約違反は SA で直す)
            for (int r = N - 1; r >= base; r--) if (cnt[r] < cap) { slot[k] = r; cnt[r]++; asg[k] = true; break; }
        }
    }
    // 評価: 目的 = Σ|S_k| - κ Σ_r c_r(c_r-1) (露出コスト) - 違反ペナルティ
    double KAPPA = envd("AHC_KAPPA", 1.0);
    int LOCSW = (int)envd("AHC_LOCSW", 15);  // 窓入れ替えのうち近傍入れ替えの割合 (/16)
    int SAMODE = (int)envd("AHC_SAMODE", 2);  // 0: 旧 (固定容量), 1: 可変容量 + ペア組み替え, 2: 1 の差分評価版
    auto evalAll = [&](const vector<int>& w, const vector<int>& sl) {
        u64 pre[N];
        u64 m = 0;
        for (int r = 0; r < N; r++) { m |= 1ULL << w[r]; pre[r] = m; }
        double v = 0;
        int viol = 0;
        int has[N][2], cntR[N];
        memset(has, 0, sizeof(has));
        memset(cntR, 0, sizeof(cntR));
        for (int k = 0; k < NP; k++) {
            int r = sl[k], p = w[r];
            if (!(A[k] >> p & 1)) { viol++; continue; }
            v += __builtin_popcountll(A[k] & pre[r]);
            has[r][(C[k] >> p) & 1] = 1;
            cntR[r]++;
        }
        if (SAMODE == 0) {
            for (int r = base; r < N; r++) if (!(has[r][0] && has[r][1])) viol++;
        } else {
            int papers = NP;
            for (int r = 0; r < N; r++) {
                papers += (!has[r][0]) + (!has[r][1]);
                v -= KAPPA * cntR[r] * (cntR[r] - 1);
            }
            if (papers > K) viol += papers - K;
        }
        return v - 1000.0 * viol;
    };
    double curv = evalAll(win, slot);
    double bestv = curv;
    vector<int> bw = win, bs = slot;
    vector<int> bPA = PA, bPB = PB;
    auto tstart = chrono::steady_clock::now();
    long long it = 0;
    double T0 = envd("AHC_T0", 1.0), T1 = envd("AHC_T1", 0.05);
    double temp = T0;
    auto setPair = [&](int k, int a, int b2) { PA[k] = a; PB[k] = b2; A[k] = ~(tgt[a] ^ tgt[b2]); C[k] = tgt[a] & A[k]; };
    // 反復回数固定で決定的に (AHC_SAIT)。saTime は暴走防止の安全弁 (通常は届かない)
    long long SAIT = (long long)envd("AHC_SAIT", 8000000);
    if (SAMODE == 2) {
        // 差分評価版 (SAMODE=1 と同じ目的関数)
        u64 pre[N];
        auto rebuildPre = [&](int lo, int hi) {
            u64 m = lo > 0 ? pre[lo - 1] : 0;
            for (int r = lo; r <= hi; r++) { m |= 1ULL << win[r]; pre[r] = m; }
        };
        rebuildPre(0, N - 1);
        vector<vector<int>> mem(N);
        for (int k = 0; k < NP; k++) mem[slot[k]].push_back(k);
        int cnt[N], hc[N][2];
        memset(cnt, 0, sizeof(cnt)); memset(hc, 0, sizeof(hc));
        long long sumF = 0; double pen = 0; int missing = 2 * N, vio = 0;
        // 浅い窓の重み (06): ランク < WR0 の窓を 1+WA 倍に数える
        double WA = envd("AHC_WA", 0.5); int WR0 = (int)envd("AHC_WR0", 30);
        double sumW = 0;
        auto contrib = [&](int k, int sg) {
            int r = slot[k], p = win[r];
            if (A[k] >> p & 1) {
                sumF += sg * __builtin_popcountll(A[k] & pre[r]);
                if (WA != 0) sumW += sg * WA * __builtin_popcountll(A[k] & pre[min(r, WR0 - 1)]);
                int c = (C[k] >> p) & 1;
                int b0 = (hc[r][c] == 0);
                hc[r][c] += sg;
                missing += (hc[r][c] == 0) - b0;
                pen -= KAPPA * cnt[r] * (cnt[r] - 1);
                cnt[r] += sg;
                pen += KAPPA * cnt[r] * (cnt[r] - 1);
            } else vio += sg;
        };
        for (int k = 0; k < NP; k++) contrib(k, +1);
        auto objv = [&]() { return (double)sumF + sumW - pen - 1000.0 * (vio + max(0, NP + missing - K)); };
        curv = objv();
        bestv = curv;
        auto replaceIn = [&](vector<int>& v, int from, int to) { for (auto& x : v) if (x == from) { x = to; return; } };
        auto eraseIn = [&](vector<int>& v, int x) { for (size_t i = 0; i < v.size(); i++) if (v[i] == x) { v[i] = v.back(); v.pop_back(); return; } };
        vector<int> aff;
        static float logT[65536];
        for (int i = 0; i < 65536; i++) logT[i] = (float)log((i + 0.5) / 65536.0);
        while (it < SAIT) {
            if ((it & 1023) == 0) {
                double el = chrono::duration<double>(chrono::steady_clock::now() - tstart).count();
                if (el > saTime) break;
                temp = T0 * pow(T1 / T0, (double)it / SAIT);
            }
            it++;
            unsigned rr = rg();
            int typ = rr & 3;
            auto accept = [&](double nv) { return nv >= curv || nv - curv > temp * logT[rg() & 65535]; };
            if (typ == 0) {
                int a = rg() % NP, b2 = rg() % NP;
                if (slot[a] == slot[b2]) continue;
                auto doit = [&]() {
                    contrib(a, -1); contrib(b2, -1);
                    replaceIn(mem[slot[a]], a, b2); replaceIn(mem[slot[b2]], b2, a);
                    swap(slot[a], slot[b2]);
                    contrib(a, +1); contrib(b2, +1);
                };
                doit();
                double nv = objv();
                if (accept(nv)) curv = nv; else doit();
            } else if (typ == 1) {
                int a = rg() % N, b2;
                if ((int)(rg() % 16) < LOCSW) { b2 = a + 1 + rg() % 6; if (b2 >= N) continue; }
                else { b2 = rg() % N; if (b2 == a) continue; }
                int lo = min(a, b2), hi = max(a, b2);
                // 端のスロット (lo, hi) のステンシルだけ contrib で入れ替え、間のスロットは
                // 接頭辞から x=win[lo] が抜けて y=win[hi] が入るだけなので差分 [y∈A]−[x∈A] で足す
                aff.clear();
                for (int k : mem[lo]) aff.push_back(k);
                for (int k : mem[hi]) aff.push_back(k);
                int x = win[lo], y = win[hi];
                long long midF = 0; double extraW = 0;
                bool crossW = (WA != 0 && lo <= WR0 - 1 && WR0 - 1 < hi);
                for (int r = lo + 1; r < hi; r++) {
                    int pr = win[r];
                    for (int k : mem[r]) if (A[k] >> pr & 1) {
                        int dd = (int)((A[k] >> y) & 1) - (int)((A[k] >> x) & 1);
                        midF += dd;
                        if (WA != 0 && (r <= WR0 - 1 || crossW)) extraW += WA * dd;
                    }
                }
                if (crossW) {
                    int ex = 0;
                    for (int r = hi + 1; r < N; r++) for (int k : mem[r]) if (A[k] >> win[r] & 1) ex += (int)((A[k] >> y) & 1) - (int)((A[k] >> x) & 1);
                    extraW += WA * ex;
                }
                int dirW = 1;
                auto doit = [&]() {
                    for (int k : aff) contrib(k, -1);
                    swap(win[lo], win[hi]);
                    rebuildPre(lo, hi);
                    for (int k : aff) contrib(k, +1);
                    sumF += dirW * midF;
                    sumW += dirW * extraW; dirW = -dirW;
                };
                doit();
                double nv = objv();
                if (accept(nv)) curv = nv; else doit();
            } else if (typ == 2) {
                int k = rg() % NP;
                int r = rg() % N;
                if (r == slot[k] || !(A[k] >> win[r] & 1)) continue;
                int old = slot[k];
                auto mvk = [&](int to) {
                    contrib(k, -1);
                    eraseIn(mem[slot[k]], k); mem[to].push_back(k);
                    slot[k] = to;
                    contrib(k, +1);
                };
                mvk(r);
                double nv = objv();
                if (accept(nv)) curv = nv; else mvk(old);
            } else {
                int k1 = rg() % NP, k2 = rg() % NP;
                if (k1 == k2) continue;
                int a1 = PA[k1], b1 = PB[k1], a2 = PA[k2], b2 = PB[k2];
                contrib(k1, -1); contrib(k2, -1);
                if (rg() & 1) { setPair(k1, a1, a2); setPair(k2, b1, b2); }
                else { setPair(k1, a1, b2); setPair(k2, b1, a2); }
                contrib(k1, +1); contrib(k2, +1);
                double nv = objv();
                if (accept(nv)) curv = nv;
                else {
                    contrib(k1, -1); contrib(k2, -1);
                    setPair(k1, a1, b1); setPair(k2, a2, b2);
                    contrib(k1, +1); contrib(k2, +1);
                }
            }
            if (curv > bestv) { bestv = curv; bw = win; bs = slot; bPA = PA; bPB = PB; }
        }
        // 検算
        if (getenv("AHC_DBG")) {
            double fw = 0; long long ff = 0;
            for (int k = 0; k < NP; k++) {
                int r = slot[k], p = win[r];
                if (!(A[k] >> p & 1)) continue;
                ff += __builtin_popcountll(A[k] & pre[r]);
                fw += WA * __builtin_popcountll(A[k] & pre[min(r, WR0 - 1)]);
            }
            cerr << "SA incr sumF=" << sumF << " full=" << ff << " sumW=" << sumW << " full=" << fw << endl;
            vector<int> tPA = PA, tPB = PB;
            for (int k = 0; k < NP; k++) setPair(k, bPA[k], bPB[k]);
            cerr << "SA best=" << bestv << " recheck=" << evalAll(bw, bs) << endl;
            for (int k = 0; k < NP; k++) setPair(k, tPA[k], tPB[k]);
        }
    } else {
    // 反復回数固定で決定的に (AHC_SAIT)。saTime は暴走防止の安全弁 (通常は届かない)
    long long SAIT = (long long)envd("AHC_SAIT", 4000000);
    while (it < SAIT) {
        if ((it & 255) == 0) {
            double el = chrono::duration<double>(chrono::steady_clock::now() - tstart).count();
            if (el > saTime) break;
            temp = T0 * pow(T1 / T0, (double)it / SAIT);
        }
        it++;
        int typ = rg() % (SAMODE == 0 ? 3 : 4);
        auto accept = [&](double nv) { return nv >= curv || exp((nv - curv) / temp) > (rg() % 100000) / 100000.0; };
        if (typ == 0) {
            int a = rg() % NP, b2 = rg() % NP;
            if (slot[a] == slot[b2]) continue;
            swap(slot[a], slot[b2]);
            double nv = evalAll(win, slot);
            if (accept(nv)) curv = nv; else swap(slot[a], slot[b2]);
        } else if (typ == 1 || (SAMODE == 0 && typ == 2)) {
            int a = rg() % N, b2 = (SAMODE == 0 && typ == 1) ? base + rg() % D : rg() % N;
            if (a == b2) continue;
            swap(win[a], win[b2]);
            double nv = evalAll(win, slot);
            if (accept(nv)) curv = nv; else swap(win[a], win[b2]);
        } else if (typ == 2) {
            // 可変容量: ステンシルを別のスロットへ (その窓を覆うものに限る)
            int k = rg() % NP;
            int r = rg() % N;
            if (r == slot[k] || !(A[k] >> win[r] & 1)) continue;
            int old = slot[k];
            slot[k] = r;
            double nv = evalAll(win, slot);
            if (accept(nv)) curv = nv; else slot[k] = old;
        } else {
            // ペア組み替え
            int k1 = rg() % NP, k2 = rg() % NP;
            if (k1 == k2) continue;
            int a1 = PA[k1], b1 = PB[k1], a2 = PA[k2], b2 = PB[k2];
            if (rg() & 1) { setPair(k1, a1, a2); setPair(k2, b1, b2); }
            else { setPair(k1, a1, b2); setPair(k2, b1, a2); }
            double nv = evalAll(win, slot);
            if (accept(nv)) curv = nv; else { setPair(k1, a1, b1); setPair(k2, a2, b2); }
        }
        if (curv > bestv) { bestv = curv; bw = win; bs = slot; bPA = PA; bPB = PB; }
    }
    }
    for (int k = 0; k < NP; k++) setPair(k, bPA[k], bPB[k]);
    win = bw; slot = bs;
    // 3. 実行可能化: 駐車窓を覆わないステンシルは捨てる → 紙が K 枚を超えるなら冗長なステンシルを捨てる
    vector<bool> keep(NP, true);
    for (int k = 0; k < NP; k++) if (!(A[k] >> win[slot[k]] & 1)) keep[k] = false;
    auto prefOf = [&](int r) { u64 m = 0; for (int q = 0; q <= r; q++) m |= 1ULL << win[q]; return m; };
    auto countPapers = [&]() {
        int c = 0;
        for (int r = 0; r < N; r++) {
            int has[2] = {0, 0};
            for (int k = 0; k < NP; k++) if (keep[k] && slot[k] == r) { c++; has[(C[k] >> win[r]) & 1]++; }
            c += (!has[0]) + (!has[1]);
        }
        return c;
    };
    for (int guard = 0; guard < 300 && countPapers() > K; guard++) {
        int bk = -1, bsz = 1000;
        for (int k = 0; k < NP; k++) {
            if (!keep[k]) continue;
            int r = slot[k], j = win[r], c = (C[k] >> j) & 1;
            int same = 0, tot = 0;
            for (int q = 0; q < NP; q++) if (keep[q] && slot[q] == r) { tot++; if ((int)((C[q] >> j) & 1) == c) same++; }
            int sz = __builtin_popcountll(A[k] & prefOf(r)) + (same < 2 ? 100 : 0);  // その色の唯一の提供者は後回し
            if (sz < bsz) { bsz = sz; bk = k; }
        }
        if (bk < 0) break;
        keep[bk] = false;  // 枚数は単調非増加。全部捨てれば単セル 128 枚になるので必ず K 以下に収まる
    }
    for (int r = 0; r < N; r++) rankOfWin[win[r]] = r;
    // 4. 紙の生成 (初期の重ね順)
    vector<PaperDef> papers;
    u64 pre = 0;
    double sumS = 0, sumA = 0; int nk = 0;
    for (int r = 0; r < N; r++) {
        int j = win[r];
        pre |= 1ULL << j;
        vector<PaperDef> col[2];
        for (int k = 0; k < NP; k++) {
            if (!keep[k] || slot[k] != r) continue;
            u64 S = A[k] & pre;
            sumS += __builtin_popcountll(S); sumA += __builtin_popcountll(A[k]); nk++;
            col[(C[k] >> j) & 1].push_back(PaperDef{S, C[k] & S, false, j});
        }
        for (int c = 0; c < 2; c++) if (col[c].empty()) col[c].push_back(PaperDef{1ULL << j, c ? (1ULL << j) : 0ULL, true, j});
        // 区間内の並び: 色を交互に (上 2 枚が異色になるように)
        size_t i0 = 0, i1 = 0;
        int turn = (col[0].size() >= col[1].size()) ? 0 : 1;
        while (i0 < col[0].size() || i1 < col[1].size()) {
            if (turn == 0 && i0 < col[0].size()) papers.push_back(col[0][i0++]);
            else if (turn == 1 && i1 < col[1].size()) papers.push_back(col[1][i1++]);
            else if (i0 < col[0].size()) papers.push_back(col[0][i0++]);
            else papers.push_back(col[1][i1++]);
            turn ^= 1;
        }
    }
    {
        int hist[20] = {0};
        string rk;
        for (int r = 0; r < N; r++) { int c = 0; for (int k = 0; k < NP; k++) if (keep[k] && slot[k] == r) c++; hist[min(c, 19)]++; rk += to_string(c) + (r % 8 == 7 ? "|" : ""); }
        cerr << "design: stencils=" << nk << " avgS=" << sumS / max(1, nk) << " avgA=" << sumA / max(1, nk) << " SAit=" << it << " capByRank=" << rk << endl;
    }
    return papers;
}

vector<pair<int, int>> solveAnchor(u64 T, int b) {
    State s = cur;
    fullCalc(s, T);
    vector<pair<int, int>> ops;
    auto mv = [&](int k, int np2) { int d = applyMove(s, k, np2, T); ops.push_back({k, d}); };
    // p の (塗られていない) アンカーを上から
    auto anchorsAt = [&](int p, vector<int>& out) {
        out.clear();
        for (uint8_t x : column_[p]) if (anchorWin[x] == p && !painted[x]) out.push_back(x);
        sort(out.begin(), out.end(), [&](int a, int c) { return s.pos[a] < s.pos[c]; });
    };
    vector<int> anc;
    auto reinsert = [&](int k) {
        int p = anchorWin[k];
        anchorsAt(p, anc);
        if (anc.empty()) { mv(k, BOTTOM2); painted[k] = false; return; }  // 起きないはず
        int tp = (T >> p) & 1;
        int best = -1; double bsc = 1e9;
        int L = (int)anc.size();
        for (int i = 0; i <= L; i++) {
            int np2 = (i == 0) ? 2 * s.pos[anc[0]] - 1 : 2 * s.pos[anc[i - 1]] + 1;
            if (np2 <= 2 * s.pos[k]) continue;
            int t, u;
            afterMoveAt(s, k, np2, p, t, u);
            double sc = (colorAt(t, p) != tp ? 1.0 : 0.0) + (u != 255 && colorAt(u, p) == colorAt(t, p) ? 0.6 : 0.0) + i * REINS;
            if (sc < bsc) { bsc = sc; best = np2; }
        }
        if (best < 0) best = 2 * s.pos[anc.back()] + 1;
        mv(k, best);
        painted[k] = false;
        statRemove++;
    };
    // 1. 誤り窓で最上位の塗ったステンシルを戻す
    //    PREM=1: 区間へ戻す代わりに「ランク θ 以上の区間の直上」へ下げ、深い側の見えている窓 (今回の目標と一致) を残す
    u64 newMain = 0; int newP = -1;
    for (int k : matchList[b]) if (!painted[k]) { newMain |= supp[k]; newP = anchorWin[k]; }
    for (int guard = 0; guard < 200; guard++) {
        int found = -1;
        u64 bad = s.disp ^ T;
        while (bad) {
            int j = __builtin_ctzll(bad); bad &= bad - 1;
            if (painted[s.c0[j]]) { found = s.c0[j]; break; }
        }
        if (found < 0) break;
        bool done = false;
        if (PREM && anchorWin[found] >= 0) {
            int k = found;
            int regTop[N + 1];
            for (int r = 0; r <= N; r++) regTop[r] = 1000;
            for (int x = 0; x < K; x++) {
                if (anchorWin[x] < 0 || painted[x] || !supp[x]) continue;
                int r = rankOfWin[anchorWin[x]];
                regTop[r] = min(regTop[r], (int)s.pos[x]);
            }
            for (int r = N - 1; r >= 0; r--) regTop[r] = min(regTop[r], regTop[r + 1]);
            int rp = rankOfWin[anchorWin[k]];
            int th = 1, ip = -1;
            u64 V = 0;
            bool ok = false;
            for (int it2 = 0; it2 < 10 && th <= rp; it2++) {
                ip = regTop[th];
                if (ip >= 1000 || ip <= s.pos[k]) break;
                V = 0;
                int mb = -1;
                u64 m = supp[k];
                while (m) {
                    int j = __builtin_ctzll(m); m &= m - 1;
                    if (rankOfWin[j] < th) continue;
                    int t0 = s.c0[j];
                    if (t0 == k || s.pos[t0] >= ip) {
                        V |= 1ULL << j;
                        bool need = !(newMain >> j & 1) || j == newP;
                        if (need && (colorAt(k, j) != (int)((T >> j) & 1) || j == newP)) mb = max(mb, rankOfWin[j]);
                    }
                }
                if (mb < 0) { ok = true; break; }
                th = mb + 1;
            }
            if (ok && V) {
                // 区間へ戻した場合に V ∖ newMain で誤りになる窓 (直下の紙の色) と比べる
                int gain = 0;
                u64 m = V & ~newMain;
                while (m) {
                    int j = __builtin_ctzll(m); m &= m - 1;
                    if (s.c0[j] == k && colorAt(s.c1[j], j) != (int)((T >> j) & 1)) gain++;
                }
                if (gain > REM + PREMTH) {
                    int q = s.ord[ip];
                    mv(k, 2 * s.pos[q] - 1);
                    statPrem++;
                    done = true;
                }
            }
        }
        if (!done) reinsert(found);
    }
    // 2. 一致ステンシルを駐車窓で露出して一番上へ
    const vector<int>& cand = matchList[b];
    for (int guard = 0; guard < 20; guard++) {
        double bestNet = NETTH;
        int bk = -1;
        u64 badNow = s.disp ^ T;
        for (int k : cand) {
            if (painted[k]) {
                // 前の注文から残っている (第2層などで部分的に塗られた) 一致ステンシル: 見えていればそのまま一番上へ
                if (s.c0[0] == k && s.pos[k] == 0) continue;
                if (!topMask(s, k)) continue;
                int gain = __builtin_popcountll(badNow & supp[k]);
                double net = gain - 1;
                if (gain > 0 && net > bestNet) { bestNet = net; bk = k; }
                continue;
            }
            int p = anchorWin[k];
            if (p < 0 || !(supp[k] >> p & 1)) continue;
            if (painted[s.c0[p]]) continue;
            anchorsAt(p, anc);
            if ((int)anc.size() <= 1) continue;  // 最後のアンカーは塗らない
            int blockers = 0;
            for (int x : anc) { if (x == k) break; blockers++; }
            int gain = __builtin_popcountll(badNow & supp[k]);
            int e = blockers - (blockers > 0 ? (int)((badNow >> p) & 1) : 0);
            double net = gain - e - 1 - REM;
            if (net > bestNet) { bestNet = net; bk = k; }
        }
        if (bk < 0) {
            if (guard == 0 && getenv("AHC_DBG2")) {
                for (int k : cand) {
                    int p = anchorWin[k];
                    int why = 0;
                    if (painted[k]) why = 1;
                    else if (p < 0 || !(supp[k] >> p & 1)) why = 2;
                    else if (painted[s.c0[p]]) why = 3;
                    else { anchorsAt(p, anc); if ((int)anc.size() <= 1) why = 4; else why = 5; }
                    cerr << "skip k=" << k << " why=" << why << " gain=" << __builtin_popcountll(badNow & supp[k]) << endl;
                }
                if (cand.empty()) cerr << "skip nocand" << endl;
            }
            break;
        }
        if (painted[bk]) {
            statGain += (long long)__builtin_popcountll((s.disp ^ T) & supp[bk]);
            mv(bk, -1);
            statUses++;
            continue;
        }
        int p = anchorWin[bk];
        int last = bk;
        for (int g2 = 0; g2 < 64 && s.c0[p] != bk; g2++) {
            int t = s.c0[p];
            mv(t, 2 * s.pos[last] + 1);
            last = t;
            statExpose++;
        }
        statGain += (long long)__builtin_popcountll((s.disp ^ T) & supp[bk]);
        mv(bk, -1);
        painted[bk] = true;
        statUses++;
    }

    // 2b. 第2層: 他のステンシル k' を、塗った紙の下 (ランク θ 以上の区間の直上) へ差し込む。
    //     k' が最上位になる窓 V で目標と一致していること (一致しない窓が出ないよう θ を深くする)。
    if (L2) {
        for (int guard = 0; guard < 6; guard++) {
            // 区間ごとの最上位 (塗られていない紙)
            int regTop[N + 1];
            for (int r = 0; r <= N; r++) regTop[r] = 1000;
            for (int x = 0; x < K; x++) {
                if (anchorWin[x] < 0 || painted[x] || !supp[x]) continue;
                int r = rankOfWin[anchorWin[x]];
                regTop[r] = min(regTop[r], (int)s.pos[x]);
            }
            for (int r = N - 1; r >= 0; r--) regTop[r] = min(regTop[r], regTop[r + 1]);
            u64 badNow = s.disp ^ T;
            double bestNet = L2TH;
            int bk = -1, bip = -1;
            for (int k = 0; k < K; k++) {
                if (isS[k] || painted[k] || !supp[k] || anchorWin[k] < 0) continue;
                int p = anchorWin[k];
                if (painted[s.c0[p]]) continue;
                int rp = rankOfWin[p];
                int th = 0, ip = 0;
                u64 V = 0;
                bool ok = false;
                for (int it2 = 0; it2 < 8; it2++) {
                    if (th > rp) break;
                    ip = regTop[th];
                    if (ip >= 1000) break;
                    V = 0;
                    u64 m = supp[k];
                    int mb = -1;
                    while (m) {
                        int j = __builtin_ctzll(m); m &= m - 1;
                        int t0 = s.c0[j];
                        if (t0 == k || s.pos[t0] >= ip) {
                            if (rankOfWin[j] < th) continue;
                            V |= 1ULL << j;
                            if (colorAt(k, j) != (int)((T >> j) & 1)) mb = max(mb, rankOfWin[j]);
                        }
                    }
                    if (mb < 0) { ok = true; break; }
                    th = mb + 1;
                }
                if (!ok) continue;
                int gain = __builtin_popcountll(V & badNow);
                if (gain <= 0) continue;
                anchorsAt(p, anc);
                if ((int)anc.size() <= 1) continue;
                int blockers = 0;
                for (int x : anc) { if (x == k) break; blockers++; }
                int e = blockers - (blockers > 0 ? (int)((badNow >> p) & 1) : 0);
                double net = gain - e - 1 - REM;
                if (net > bestNet) { bestNet = net; bk = k; bip = ip; }
            }
            if (bk < 0) break;
            int p = anchorWin[bk];
            int last = bk;
            for (int g2 = 0; g2 < 64 && s.c0[p] != bk; g2++) {
                int t = s.c0[p];
                mv(t, 2 * s.pos[last] + 1);
                last = t;
                statL2Exp++;
            }
            // 露出で位置がずれるので差し込み位置 (区間 θ の最上位紙の直上) を取り直す: bip の紙を記録しておく
            // bip は露出前の位置。露出は p の区間内の並べ替えだけなので、区間の先頭紙は不変とみなせる
            int q = s.ord[bip];
            u64 before = s.disp ^ T;
            mv(bk, 2 * s.pos[q] - 1);
            painted[bk] = true;
            statL2++;
            statL2Gain += __builtin_popcountll(before & ~(s.disp ^ T));
        }
    }
    // 3. 反転: 誤り窓の最上位アンカーを、正しい色の最初のアンカーの直下へ
    int guard = 0;
    while (guard++ < 400) {
        u64 bad = s.disp ^ T;
        if (!bad) break;
        int j = __builtin_ctzll(bad);
        int t = s.c0[j];
        if (painted[t]) { reinsert(t); continue; }
        int tj = (T >> j) & 1;
        int q = -1, pq = 1000;
        for (uint8_t x : column_[j]) {
            if (anchorWin[x] != j || painted[x]) continue;
            int px = s.pos[x];
            if (px > s.pos[t] && px < pq && colorAt(x, j) == tj) { pq = px; q = x; }
        }
        if (q < 0) break;
        if (q != s.c1[j]) statFlipExtra++;
        mv(t, 2 * pq + 1);
    }
    if (s.disp != T) {
        cerr << "anchor policy failed" << endl;
    }
    cur = s;
    return ops;
}

// ---- MODE=2 / PLAN=1: 範囲塗りの計画 (06) ----
// 状態の分類: home = 区間にいるアンカー / painted = 区間から出したステンシル (主・範囲塗り) / floated = 区間より上へ浮かせた単セル
// 範囲塗り: ステンシル k を「ランク θ の区間の最上位の直上」へ差し込む → k は supp(k) ∩ rank[θ, rp] のうち、
//   差し込み位置より上の紙に覆われていない窓 V で見える。V の窓ごとの損益:
//   誤り&一致 +1 (反転 1 手の節約) / 一致しない窓は、最上位が単セル (純単セル窓) なら差し込む前に正しい色の単セルを
//   差し込み位置の上へ浮かせて守る (−MISW、誤り窓なら反転も要るが元々 1 手なので差 −1) / それ以外は不可。
//   各 k について θ を深い側から走査して最良を取り (区間の DP)、正味 = 値 − 露出 − 1 − REM が最大のものを貪欲に採用。
// PHASEA=1: 主ステンシル M を塗る前にも範囲塗りを行う (M に覆われる駐車窓のステンシルも使える。M の駐車窓は覆わない制約)
// LAZY=1: 塗り済みの紙は、M に覆われない窓で誤りを出すときだけ外す
static const double PLAN_DEFAULT_L2TH = -0.5;
int GROUP;
int FORM = 8;
double WEXP = 0.2;
int RETMODE = 0;  // 1: 区間へ戻す位置を、並び全体の Σ 重さ × 位置 (上 2 枚は 0.5) で数える (第24回の厳密解の形)  // 08: 区間へ戻す位置の評価に足す「Σ 重さ × 位置」の増えの重み
int PLAN, PHASEA, L2MAX, LAZY, FLOATON, REPOS;
double MISW, REPTH, L2THB, LAW;
int REINSCOV; double REINSC, REINSU, REINSU2; double TBV, TBW; int PAIR, PAIRN; double PAIRTH; bool DBG_TRACE = false, DBG_3 = false;
long long statPair = 0, statFlipPure = 0, statFlipDeep = 0, statFixPure = 0, statFixDeep = 0;
int LA;
bool floated[K];
int winOfRank[N];
bool pureSingle[N];
int otherSingle[K];
long long statFloat = 0, statL2A = 0, statL2B = 0, statMainSkip = 0, statMainHidden = 0, statMainLast = 0, statFail = 0;
long long statRepos = 0, statReposGain = 0, statLbHit = 0, statLbLoss = 0; double statLbLossV = 0; int DBGLB = 0;

vector<pair<int, int>> solvePlan(u64 T, int b) {
    State s = cur;
    fullCalc(s, T);
    vector<pair<int, int>> ops;
    auto mv = [&](int k, int np2) {
        int d = (np2 + 1) / 2 - (2 * s.pos[k] < np2 ? 1 : 0);
        if (d == s.pos[k]) return;
        applyMove(s, k, np2, T);
        ops.push_back({k, d});
    };
    u64 covM = 0;
    int pM = -1;
    auto isHome = [&](int x) { return anchorWin[x] >= 0 && !painted[x] && !floated[x]; };
    vector<int> anc;
    auto anchorsAt = [&](int p, vector<int>& out) {
        out.clear();
        for (uint8_t x : column_[p]) if (anchorWin[x] == p && isHome(x)) out.push_back(x);
        sort(out.begin(), out.end(), [&](int a, int c) { return s.pos[a] < s.pos[c]; });
    };
    auto reinsert = [&](int k) {
        int p = anchorWin[k];
        anchorsAt(p, anc);
        if (anc.empty()) { mv(k, BOTTOM2); painted[k] = false; return; }  // 起きないはず
        int tp = (T >> p) & 1;
        int best = -1; double bsc = 1e9;
        int L = (int)anc.size();
        for (int i = 0; i <= L; i++) {
            int np2 = (i == 0) ? 2 * s.pos[anc[0]] - 1 : 2 * s.pos[anc[i - 1]] + 1;
            if (np2 <= 2 * s.pos[k]) continue;
            int t, u;
            afterMoveAt(s, k, np2, p, t, u);
            bool cvp = REINSCOV && (covM >> p & 1);
            double sc = (colorAt(t, p) != tp ? (cvp ? 0.0 : 1.0) : 0.0) + (u != 255 && colorAt(u, p) == colorAt(t, p) ? (cvp ? REINSU : REINSU2) : 0.0) + i * (cvp ? REINSC : REINS);
            if (sc < bsc) { bsc = sc; best = np2; }
        }
        if (best < 0) best = 2 * s.pos[anc.back()] + 1;
        mv(k, best);
        painted[k] = false;
        statRemove++;
    };
    // 0. 主ステンシル
    int M = -1; bool Mpainted = false;
    for (int k : matchList[b]) {
        if (painted[k]) {
            if (topMask(s, k)) { M = k; Mpainted = true; break; }
            statMainHidden++;
        } else if (M < 0 && anchorWin[k] >= 0 && (supp[k] >> anchorWin[k] & 1)) M = k;
    }
    covM = 0;
    pM = -1;
    if (M >= 0) {
        covM = supp[M];
        if (!Mpainted) pM = anchorWin[M];
    }
    bool Mexpose = (M >= 0 && !Mpainted);
    // 塗り済みの紙 f を外す代わりに、範囲塗りの位置 (ランク θ の区間の直上) へ移す。
    // 移した後に f が見える窓は (M に覆われる窓を除き) 全て一致、他の塗り済みの紙が誤りを出さない、M の駐車窓を覆わない。
    // 区間へ戻す場合と比べて、誤り窓の減少 − REM > REPTH なら採用
    auto evalMoveBad = [&](int f, int np2, int& nbad, bool& ok) {
        nbad = 0; ok = true;
        u64 m = supp[f];
        while (m) {
            int j = __builtin_ctzll(m); m &= m - 1;
            int t, u;
            afterMoveAt(s, f, np2, j, t, u);
            if (Mexpose && j == pM && t != M && !isHome(t)) { ok = false; return; }
            if (covM >> j & 1) continue;
            bool wrong = colorAt(t, j) != (int)((T >> j) & 1);
            if (wrong) {
                if (painted[t]) { ok = false; return; }
                nbad++;
            }
        }
    };
    auto tryRepos = [&](int f) -> bool {
        int p = anchorWin[f];
        if (p < 0) return false;
        // 区間へ戻す場合の位置 (reinsert と同じ規則) と誤り窓数
        anchorsAt(p, anc);
        if (anc.empty()) return false;
        int homeNp2 = -1;
        {
            int tp = (T >> p) & 1; double bsc = 1e9; int L = (int)anc.size();
            for (int i = 0; i <= L; i++) {
                int np2 = (i == 0) ? 2 * s.pos[anc[0]] - 1 : 2 * s.pos[anc[i - 1]] + 1;
                if (np2 <= 2 * s.pos[f]) continue;
                int t, u;
                afterMoveAt(s, f, np2, p, t, u);
                double sc = (colorAt(t, p) != tp ? 1.0 : 0.0) + (u != 255 && colorAt(u, p) == colorAt(t, p) ? 0.6 : 0.0) + i * REINS;
                if (sc < bsc) { bsc = sc; homeNp2 = np2; }
            }
            if (homeNp2 < 0) homeNp2 = 2 * s.pos[anc.back()] + 1;
        }
        int hb; bool hok;
        evalMoveBad(f, homeNp2, hb, hok);
        if (!hok) hb += 2;
        // 区間の最上位
        int regTop[N + 1];
        for (int r = 0; r <= N; r++) regTop[r] = 1000;
        for (int x = 0; x < K; x++) {
            if (!isHome(x) || !supp[x]) continue;
            int r = rankOfWin[anchorWin[x]];
            regTop[r] = min(regTop[r], (int)s.pos[x]);
        }
        for (int r = N - 1; r >= 0; r--) regTop[r] = min(regTop[r], regTop[r + 1]);
        int rp = rankOfWin[p];
        double best = REPTH; int bnp = -1;
        for (int th = rp - 1; th >= 0; th--) {
            if (regTop[th] >= 1000) continue;
            int q = s.ord[regTop[th]];
            if (q == f) continue;
            int np2 = 2 * regTop[th] - 1;
            int nb; bool ok;
            evalMoveBad(f, np2, nb, ok);
            if (!ok) continue;
            double v = (hb - nb) - REM;
            if (v > best) { best = v; bnp = np2; }
        }
        if (bnp < 0) return false;
        mv(f, bnp);
        statRepos++;
        statReposGain += (long long)(best + REM);
        return true;
    };
    // 1. 外す: M に覆われない窓で誤りを出している塗り済みの紙 / M の駐車窓を覆う紙
    for (int guard = 0; guard < 300; guard++) {
        int found = -1;
        u64 bad = (s.disp ^ T) & (LAZY ? ~covM : ~0ULL);
        while (bad) {
            int j = __builtin_ctzll(bad); bad &= bad - 1;
            int t = s.c0[j];
            if (painted[t] && t != M) { found = t; break; }
        }
        if (found < 0 && Mexpose) {
            int t = s.c0[pM];
            if (t != M && !isHome(t)) found = t;
        }
        if (found < 0) break;
        if (painted[found]) {
            if (REPOS && tryRepos(found)) continue;
            reinsert(found);
        }
        else { mv(found, 2 * s.pos[M] + 1); floated[found] = false; }  // M の駐車窓を覆う浮いた単セル: M の直下 (区間) へ
    }
    // 主ステンシルを使うか (外した後で判定)
    if (M >= 0) {
        bool use = true;
        if (Mpainted) {
            int gain = __builtin_popcountll((s.disp ^ T) & supp[M]);
            if (s.pos[M] == 0 || gain - 1 <= NETTH) use = false;
        } else {
            anchorsAt(pM, anc);
            if ((int)anc.size() <= 1) { statMainLast++; use = false; }
            else {
                int blockers = 0;
                for (int x : anc) { if (x == M) break; blockers++; }
                int gain = __builtin_popcountll((s.disp ^ T) & supp[M]);
                if (gain - blockers - 1 - REM <= NETTH) use = false;
            }
        }
        if (!use) { statMainSkip++; M = -1; pM = -1; covM = 0; Mexpose = false; }
    }
    // 範囲塗りの貪欲 (LA>0: 上位 LA 候補について 1 手先の最良を足して選ぶ)
    struct RCand { double net; int k, th; };
    int regTop[N + 1];
    static int tauOfPos[K];
    auto prepRegions = [&]() {
        for (int r = 0; r <= N; r++) regTop[r] = 1000;
        for (int x = 0; x < K; x++) {
            if (!isHome(x) || !supp[x]) continue;
            int r = rankOfWin[anchorWin[x]];
            regTop[r] = min(regTop[r], (int)s.pos[x]);
        }
        for (int r = N - 1; r >= 0; r--) regTop[r] = min(regTop[r], regTop[r + 1]);
        int th = -1;
        for (int ps = 0; ps < K; ps++) {
            while (th + 1 < N && regTop[th + 1] <= ps) th++;
            tauOfPos[ps] = th;
        }
    };
    // 窓 j (最上位 t0) を、差し込む紙より上へ単セルを浮かせて守れるか。good: 今一致している
    auto canFloat = [&](int j, int t0, bool good, int k) -> bool {
        if (anchorWin[t0] != j || painted[t0] || anchorWin[k] == j) return false;
        int r = good ? t0 : (int)s.c1[j];
        if (r == 255 || !isS[r] || anchorWin[r] != j || painted[r]) return false;
        if (!good && colorAt(r, j) != (int)((T >> j) & 1)) return false;
        if (FLOATON == 1) return pureSingle[j] && isHome(good ? otherSingle[t0] : r);
        // r を浮かせた後も home アンカーが残ること
        int nh = 0;
        for (uint8_t x : column_[j]) if (x != r && anchorWin[x] == j && (isHome(x) || (!good && x == t0 && !painted[x]))) nh++;
        return nh > 0;
    };
    // 候補 k 1 枚の評価。freeMask: 後で覆われるとみなす窓 (covM に加えて)、lb0: θ の下限、avoid2: 覆ってはいけない窓
    // 戻り値: 正味 (不可なら -1e18)、bth に最良の θ
    static double bval[N];
    static bool binf[N];
    u64 badNowE = 0;
    auto evalOne = [&](int k, bool phaseA, u64 freeMask, int lb0, int avoid2, double cut, int& bth) -> double {
        const double NG = -1e18;
        if (isS[k] || !supp[k] || anchorWin[k] < 0 || k == M) return NG;
        if (painted[k]) return NG;
        int p = anchorWin[k], rp = rankOfWin[p];
        if (phaseA && p == pM) return NG;
        int t0p = s.c0[p];
        if (t0p != k && !isHome(t0p)) return NG;
        u64 cov = covM | freeMask;
        int ub = __builtin_popcountll(badNowE & supp[k] & ~cov);
        if (ub - 1 - REM <= cut) return NG;
        anchorsAt(p, anc);
        if ((int)anc.size() <= 1) return NG;
        int blockers = 0;
        for (int x : anc) { if (x == k) break; blockers++; }
        if (ub - blockers - 1 - REM <= cut) return NG;
        int lb = lb0;
        if (phaseA && (supp[k] >> pM & 1)) lb = max(lb, rankOfWin[pM] + 1);
        if (avoid2 >= 0 && (supp[k] >> avoid2 & 1)) lb = max(lb, rankOfWin[avoid2] + 1);
        if (lb >= rp) return NG;
        for (int r = 0; r <= rp; r++) { bval[r] = 0; binf[r] = false; }
        u64 m = supp[k] & ~cov;
        while (m) {
            int j = __builtin_ctzll(m); m &= m - 1;
            int t0 = s.c0[j];
            int e = (t0 == k) ? rp : min(rankOfWin[j], tauOfPos[s.pos[t0]]);
            if (e < 0) continue;
            int tj = (T >> j) & 1, kc = colorAt(k, j), cc = colorAt(t0, j);
            if (kc == tj) bval[e] += (cc != tj);
            else if (FLOATON && t0 != k && canFloat(j, t0, cc == tj, k)) bval[e] -= MISW;
            else binf[e] = true;
        }
        double v = bval[rp];
        bool inf = binf[rp];
        double bestV = -1e9; int bestTh = -1;
        for (int th = rp - 1; th >= lb; th--) {
            v += bval[th]; inf = inf || binf[th];
            if (inf) break;
            if (v > bestV) { bestV = v; bestTh = th; }
        }
        if (bestTh < 0) return NG;
        bth = bestTh;
        return bestV - blockers - 1 - REM;
    };
    // 候補を評価し、正味が thr を超えるものを上位 topn 個まで out に (正味の降順)
    auto evalCands = [&](bool phaseA, double thr, int topn, vector<RCand>& out) {
        out.clear();
        prepRegions();
        badNowE = (s.disp ^ T) & ~covM;
        double cut = thr;  // out が topn 個そろったら、その最小値
        for (int k = 0; k < K; k++) {
            int th;
            double net = evalOne(k, phaseA, 0, 0, -1, cut, th);
            if (net <= cut) continue;
            out.push_back({net, k, th});
            sort(out.begin(), out.end(), [](const RCand& a, const RCand& c) { return a.net > c.net; });
            if ((int)out.size() > topn) out.pop_back();
            if ((int)out.size() == topn) cut = max(thr, out.back().net);
        }
    };
    auto applyCand = [&](int bk, int bth, bool phaseA, u64 freeMask = 0) -> bool {
        prepRegions();
        int p = anchorWin[bk];
        vector<int> fl;
        {
            u64 m = supp[bk] & ~covM & ~freeMask;
            while (m) {
                int j = __builtin_ctzll(m); m &= m - 1;
                int t0 = s.c0[j];
                int e = (t0 == bk) ? rankOfWin[p] : min(rankOfWin[j], tauOfPos[s.pos[t0]]);
                if (e < bth) continue;
                if (colorAt(bk, j) != (int)((T >> j) & 1)) fl.push_back(j);
            }
        }
        for (int j : fl) {
            int t0 = s.c0[j];
            if (colorAt(t0, j) != (int)((T >> j) & 1)) {
                int q = s.c1[j];
                mv(t0, 2 * s.pos[q] + 1);
                floated[t0] = floated[q];
            }
        }
        vector<int> U;
        for (int j : fl) U.push_back(s.c0[j]);
        int qins = -1, pq = 1000;
        for (int x = 0; x < K; x++) {
            if (!isHome(x) || !supp[x] || rankOfWin[anchorWin[x]] < bth) continue;
            if (find(U.begin(), U.end(), x) != U.end()) continue;
            if (s.pos[x] < pq) { pq = s.pos[x]; qins = x; }
        }
        if (qins < 0) return false;  // 起きないはず
        for (int u : U) { mv(u, 2 * s.pos[qins] - 1); floated[u] = true; statFloat++; }
        int last = bk;
        for (int g2 = 0; g2 < 64 && s.c0[p] != bk; g2++) {
            int t = s.c0[p];
            mv(t, 2 * s.pos[last] + 1);
            last = t;
            statL2Exp++;
        }
        u64 before = s.disp ^ T;
        mv(bk, 2 * s.pos[qins] - 1);
        painted[bk] = true;
        if (phaseA) statL2A++; else statL2B++;
        statL2++;
        statL2Gain += __builtin_popcountll(before & ~(s.disp ^ T) & ~covM);
        {
            u64 fx = before & ~(s.disp ^ T) & ~covM & ~freeMask;
            while (fx) { int j = __builtin_ctzll(fx); fx &= fx - 1; if (pureSingle[j]) statFixPure++; else statFixDeep++; }
        }
        return true;
    };
    vector<RCand> cands, cands2;
    double bestTotG = -1e18;
    auto rangeLoop = [&](bool phaseA) {
        double thr = phaseA ? L2TH : L2THB;
        for (int it = 0; it < L2MAX; it++) {
            evalCands(phaseA, thr, max(LA > 0 ? LA : 1, PAIR ? PAIRN : 1), cands);
            bestTotG = -1e18;
            if (cands.empty()) break;
            int pick = 0;
            if (LA > 1 && cands.size() > 1) {
                // 1 手先: 状態を退避して適用し、次の最良の正味 (thr 超のみ) を足す
                State s0 = s;
                static bool pt0[K], fl0[K];
                memcpy(pt0, painted, sizeof(painted)); memcpy(fl0, floated, sizeof(floated));
                size_t nops = ops.size();
                long long st[5] = {statFloat, statL2Exp, statL2A, statL2B, statL2Gain};
                long long st2 = statL2;
                double bestTot = -1e18;
                bestTotG = -1e18;
                for (int i = 0; i < (int)cands.size(); i++) {
                    applyCand(cands[i].k, cands[i].th, phaseA);
                    evalCands(phaseA, thr, 1, cands2);
                    double tot = cands[i].net + (cands2.empty() ? 0.0 : LAW * (cands2[0].net - thr));
                    if (tot > bestTot + 1e-9) { bestTot = tot; pick = i; }
                    bestTotG = bestTot;
                    s = s0; memcpy(painted, pt0, sizeof(painted)); memcpy(floated, fl0, sizeof(floated));
                    ops.resize(nops);
                    statFloat = st[0]; statL2Exp = st[1]; statL2A = st[2]; statL2B = st[3]; statL2Gain = st[4]; statL2 = st2;
                }
            }
            if (bestTotG < -1e17) bestTotG = cands[0].net;
            if (PAIR && phaseA && LA > 1) {
                // 連鎖: k1 を先に深く差し込み、その不一致窓と駐車窓を後から浅く差し込む k2 が覆う組
                prepRegions();
                badNowE = (s.disp ^ T) & ~covM;
                double bestPair = bestTotG + PAIRTH; int pk1 = -1, pth1 = -1, pk2 = -1, pth2 = -1;
                for (int i = 0; i < (int)cands.size() && i < PAIRN; i++) {
                    int k2 = cands[i].k, th2 = cands[i].th, p2 = anchorWin[k2], rp2 = rankOfWin[p2];
                    u64 fm = 0;
                    for (int r = th2; r <= rp2; r++) { int j = winOfRank[r]; if (supp[k2] >> j & 1) fm |= 1ULL << j; }
                    for (int k1 = 0; k1 < K; k1++) {
                        if (k1 == k2 || anchorWin[k1] == p2) continue;
                        int th1;
                        double n1 = evalOne(k1, phaseA, fm, th2 + 1, p2, thr, th1);
                        if (n1 <= thr) continue;
                        double tot = n1 + cands[i].net - thr;
                        if (tot > bestPair) { bestPair = tot; pk1 = k1; pth1 = th1; pk2 = k2; pth2 = th2; }
                    }
                }
                if (pk1 >= 0) {
                    u64 fm = 0;
                    int rp2 = rankOfWin[anchorWin[pk2]];
                    for (int r = pth2; r <= rp2; r++) { int j = winOfRank[r]; if (supp[pk2] >> j & 1) fm |= 1ULL << j; }
                    if (!applyCand(pk1, pth1, phaseA, fm)) break;
                    if (!applyCand(pk2, pth2, phaseA)) break;
                    statPair++;
                    it++;
                    continue;
                }
            }
            if (!applyCand(cands[pick].k, cands[pick].th, phaseA)) break;
        }
    };
    long long l2g0 = statL2Gain, l2n0 = statL2;
    size_t opsRem = ops.size();
    int badAfterRem = __builtin_popcountll((s.disp ^ T) & ~covM);
    if (PHASEA && Mexpose) rangeLoop(true);
    size_t opsA = ops.size();
    // 2. 主ステンシルを塗る
    if (M >= 0) {
        if (!Mpainted) {
            int last = M;
            for (int g2 = 0; g2 < 64 && s.c0[pM] != M; g2++) {
                int t = s.c0[pM];
                mv(t, 2 * s.pos[last] + 1);
                last = t;
                statExpose++;
            }
        }
        statGain += (long long)__builtin_popcountll((s.disp ^ T) & supp[M]);
        mv(M, -1);
        painted[M] = true;
        statUses++;
    }
    size_t opsMain = ops.size();
    rangeLoop(false);
    size_t opsB = ops.size();
    int badBeforeFlip = __builtin_popcountll(s.disp ^ T);
    // 3. 反転
    for (int guard = 0; guard < 400; guard++) {
        u64 bad = s.disp ^ T;
        if (!bad) break;
        int j = __builtin_ctzll(bad);
        int t = s.c0[j];
        if (painted[t]) { reinsert(t); continue; }
        int tj = (T >> j) & 1;
        int q = -1, pq = 1000;
        for (uint8_t x : column_[j]) {
            if (anchorWin[x] != j || painted[x]) continue;
            int px = s.pos[x];
            if (px > s.pos[t] && px < pq && colorAt(x, j) == tj) { pq = px; q = x; }
        }
        if (q < 0) break;
        if (q != s.c1[j]) statFlipExtra++;
        mv(t, 2 * pq + 1);
        floated[t] = floated[q];
        if (pureSingle[j]) statFlipPure++; else statFlipDeep++;
    }
    if (s.disp != T) {
        statFail++;
        cerr << "plan policy failed" << endl;
    }
    if (DBG_TRACE) {
        int nvisF = 0;
        for (int k = 0; k < K; k++) if (painted[k]) nvisF++;
        cerr << "TR rem=" << opsRem << " badAfterRem=" << badAfterRem << " A=" << (opsA - opsRem) << " main=" << (opsMain - opsA)
             << " B=" << (opsB - opsMain) << " badBeforeFlip=" << badBeforeFlip << " flips=" << (ops.size() - opsB)
             << " tot=" << ops.size() << " cov=" << __builtin_popcountll(covM) << " painted=" << nvisF << endl;
    }
    if (DBG_3 && M >= 0 && Mexpose) {
        int nfree = 0;
        for (int k = 0; k < K; k++) if (!isS[k] && supp[k] && anchorWin[k] >= 0 && k != M && (covM >> anchorWin[k] & 1)) nfree++;
        cerr << "DBG3 " << rankOfWin[pM] << " " << nfree << " " << (statL2Gain - l2g0) << " " << (statL2 - l2n0) << " " << ops.size() << " " << __builtin_popcountll(covM) << endl;
    }
    cur = s;
    return ops;
}

// ===================== 07: 4 目標 3 枚グループ =====================
// グループ (t1,t2,t3,t4) に紙 X(t1 の色), Y(t2 の色), Z(t3 の色) の 3 枚。t1=X, t2=Y, t3=Z∘X, t4=Z∘Y。
// 浅い窓 (rank < GS) には駐車窓がなく、どの目標でも主の紙 (X か Y) が正しく覆う → 単セル不要。
// 窓ごと・グループごとに X/Y/Z がその窓を持つか (x,y,z) を選ぶ (表 cellC)。確定誤り (上の紙が誤色) は不可。
// 未被覆の窓は区間の反転で直す (期待 0.5 手)。深い rank はすべて両色の紙を駐車させる (E=0)。
// 2 枚の目標 (t3: X の上に Z, t4: Y の上に Z) は「下を先に塗っても上の駐車窓が下に覆われない」か
// 「上を先に塗っても下の駐車窓が上に覆われない」のどちらかを満たす (制約 extra)。
namespace G7 {
int SHX = 1;  // 08s: 浅い窓の決まりをゆるめる (N5x)。0 なら 08q と同じ
float UNC = 0.5f; const float INFC = 1000.0f, INFSH = 100000.0f;  // 浅い窓の矛盾は確定誤りより重くする (入れ替えで移らないように)
float cellC[1 << 14]; uint8_t cellM[1 << 14];
inline int cidx(int pat, int av, int fo, int sh, int fb) { return pat | (av << 4) | (fo << 7) | (sh << 10) | (fb << 11); }
void buildTable() {
    for (int idx = 0; idx < (1 << 14); idx++) {
        int pat = idx & 15, av = (idx >> 4) & 7, fo = (idx >> 7) & 7, sh = (idx >> 10) & 1, fb = (idx >> 11) & 7;
        int c1 = pat & 1, c2 = pat >> 1 & 1, c3 = pat >> 2 & 1, c4 = pat >> 3 & 1;
        float best = sh ? INFSH : INFC; int bm = 0;
        for (int m = 0; m < 8; m++) {
            if ((m & ~av) || (fo & ~m) || (m & fb)) continue;
            int x = m & 1, y = m >> 1 & 1, z = m >> 2 & 1;
            float e1 = x ? 0 : UNC, e2 = y ? 0 : UNC, e3, e4;
            if (z) e3 = 0; else if (x) e3 = (c1 == c3) ? 0 : INFC; else e3 = UNC;
            if (z) e4 = (c3 == c4) ? 0 : INFC; else if (y) e4 = (c2 == c4) ? 0 : INFC; else e4 = UNC;
            float c = e1 + e2 + e3 + e4;
            if (c > INFC) c = INFC;
            if (sh && c > 0) c = INFSH;
            if (c < best) { best = c; bm = m; }
        }
        cellC[idx] = best; cellM[idx] = (uint8_t)bm;
    }
}
int GS = 12;
vector<array<int, 4>> grp;          // (t1,t2,t3,t4)
vector<vector<int>> mainList;       // 目標 → 物理番号 [下, 上] または [1 枚]
int roleOf[256], groupOf[256];
double deskFlips = 0, deskExpo = 0; int deskMissing = 0, deskInf = 0, deskShErr = 0;
}

chrono::steady_clock::time_point PROG_T0 = chrono::steady_clock::now();  // main の先頭で取り直す
struct XR64 {
    u64 x;
    explicit XR64(u64 s) : x(s * 0x9E3779B97F4A7C15ULL + 0x1234567ULL) {}
    inline u64 next() { x ^= x << 13; x ^= x >> 7; x ^= x << 17; return x; }
    inline unsigned u32() { return (unsigned)(next() >> 32); }
    inline double d01() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
};

vector<PaperDef> designGroup() {
    using namespace G7;
    auto G7T0 = chrono::steady_clock::now();
    UNC = (float)envd("AHC_UNC", 0.5);
    buildTable();
    const int G = P_ / 4;
    GS = (int)envd("AHC_GS", 20);
    XR64 rg((u64)envd("AHC_SASEED", 2024));
    // ---------- 1) 組分け: 深い窓のパターンコスト (全紙が使えるとき) + 浅い窓の不可能に重い罰則 ----------
    float pcD[16], pcS[16];
    for (int p = 0; p < 16; p++) { pcD[p] = cellC[cidx(p, 7, 0, 0, 0)]; pcS[p] = cellC[cidx(p, 7, 3, 1, 0)] > 0 ? 1.0f : 0.0f; }
    const double WSH = envd("AHC_WSH", 50);
    u64 SH = 0;
    {
        vector<int> pm(N); iota(pm.begin(), pm.end(), 0);
        for (int i = N - 1; i > 0; i--) swap(pm[i], pm[rg.u32() % (i + 1)]);
        for (int i = 0; i < GS; i++) SH |= 1ULL << pm[i];
    }
    grp.assign(G, {0, 0, 0, 0});
    {
        vector<int> pm(P_); iota(pm.begin(), pm.end(), 0);
        for (int i = P_ - 1; i > 0; i--) swap(pm[i], pm[rg.u32() % (i + 1)]);
        for (int g = 0; g < G; g++) for (int r = 0; r < 4; r++) grp[g][r] = pm[4 * g + r];
    }
    // パターン p の窓集合を部分積で作る (a1,a2 → a3 → a4)
    auto gcost1 = [&](int t1, int t2, int t3, int t4) {
        u64 a1 = tgt[t1], a2 = tgt[t2], a3 = tgt[t3], a4 = tgt[t4];
        u64 m12[4] = {~a1 & ~a2, a1 & ~a2, ~a1 & a2, a1 & a2};
        double c = 0;
        u64 nSH = ~SH;
        for (int q = 0; q < 4; q++) {
            u64 m0 = m12[q] & ~a3, m1 = m12[q] & a3;
            u64 mm[4] = {m0 & ~a4, m1 & ~a4, m0 & a4, m1 & a4};  // p = q | (c3<<2) | (c4<<3)
            for (int r = 0; r < 4; r++) {
                int p = q | ((r & 1) << 2) | ((r >> 1) << 3);
                if (pcD[p] != 0) c += pcD[p] * __builtin_popcountll(mm[r] & nSH);
                if (pcS[p] != 0) c += WSH * __builtin_popcountll(mm[r] & SH);
            }
        }
        return c;
    };
    // 閉じた形: 表示できないパターンは 6 通り。inf1 = (c1≠c3 かつ c4≠c3): c2==c1 なら 1、違えば 2 / inf2 = (c1=c2=c3≠c4): 1
    auto gcostF = [&](int t1, int t2, int t3, int t4) {
        u64 a1 = tgt[t1], a2 = tgt[t2], a3 = tgt[t3], a4 = tgt[t4];
        u64 d13 = a1 ^ a3, d34 = a3 ^ a4, e12 = ~(a1 ^ a2);
        u64 inf1 = d13 & d34, inf2 = ~d13 & e12 & d34;
        u64 nSH = ~SH;
        return (double)(__builtin_popcountll(inf1 & e12 & nSH) + 2 * __builtin_popcountll(inf1 & ~e12 & nSH) + __builtin_popcountll(inf2 & nSH))
             + WSH * __builtin_popcountll((inf1 | inf2) & SH);
    };
    {
        // 表の版との一致を確認 (UNC=0.5 のときだけ一致する)
        if (UNC == 0.5f) for (int i = 0; i < 50; i++) {
            int t1 = rg.u32() % P_, t2 = rg.u32() % P_, t3 = rg.u32() % P_, t4 = rg.u32() % P_;
            if (fabs(gcostF(t1, t2, t3, t4) - gcost1(t1, t2, t3, t4)) > 1e-6) { cerr << "G7 gcostF mismatch " << gcostF(t1, t2, t3, t4) << " " << gcost1(t1, t2, t3, t4) << endl; break; }
        }
    }
    bool FASTG = UNC == 0.5f && envd("AHC_FASTG", 1) != 0;
    auto gcost = [&](const array<int, 4>& x) {
        if (FASTG) return min(gcostF(x[0], x[1], x[2], x[3]), gcostF(x[1], x[0], x[2], x[3]));
        return min(gcost1(x[0], x[1], x[2], x[3]), gcost1(x[1], x[0], x[2], x[3]));
    };
    vector<double> gc(G);
    double tot = 0;
    for (int g = 0; g < G; g++) { gc[g] = gcost(grp[g]); tot += gc[g]; }
    long long IT1 = (long long)envd("AHC_GIT", 10000000);
    double T0g = envd("AHC_GT0", 4.0), T1g = envd("AHC_GT1", 0.02);
    int SHSW = (int)envd("AHC_SHSW", 16);  // /1024: 浅い窓集合の入れ替え
    double T = T0g;
    static float logU[4096];
    for (int i = 0; i < 4096; i++) logU[i] = (float)-log((i + 0.5) / 4096.0);
    for (long long it = 0; it < IT1; it++) {
        if ((it & 255) == 0) T = T0g * pow(T1g / T0g, (double)it / IT1);
        if (GS > 0 && GS < N && (int)(rg.u32() & 1023) < SHSW) {
            int i = rg.u32() % N, j = rg.u32() % N;
            if (((SH >> i) & 1) == ((SH >> j) & 1)) continue;
            u64 old = SH; SH ^= (1ULL << i) | (1ULL << j);
            double nt = 0;
            static double ng[64];
            for (int x = 0; x < G; x++) { ng[x] = gcost(grp[x]); nt += ng[x]; }
            if (nt <= tot || exp((tot - nt) / T) > rg.d01()) { tot = nt; for (int x = 0; x < G; x++) gc[x] = ng[x]; } else SH = old;
            continue;
        }
        int a = rg.u32() % G, b2 = rg.u32() % G, r = rg.u32() % 4, q = rg.u32() % 4;
        if (a == b2 && r == q) continue;
        swap(grp[a][r], grp[b2][q]);
        double na = gcost(grp[a]), nb = a == b2 ? na : gcost(grp[b2]);
        double d = na + (a == b2 ? 0 : nb) - gc[a] - (a == b2 ? 0 : gc[b2]);
        if (d <= 0 || d < T * logU[rg.u32() & 4095]) { gc[a] = na; if (a != b2) gc[b2] = nb; tot += d; }
        else swap(grp[a][r], grp[b2][q]);
    }
    for (int g = 0; g < G; g++) if (gcost1(grp[g][1], grp[g][0], grp[g][2], grp[g][3]) < gcost1(grp[g][0], grp[g][1], grp[g][2], grp[g][3])) swap(grp[g][0], grp[g][1]);
    // 修復: 浅い窓で表示できないグループ (t3 か t4 が X/Y/Z の組で作れない) を目標の入れ替え 1〜2 回で解消する
    {
        auto shOK = [&](int g) {
            u64 a1 = tgt[grp[g][0]], a2 = tgt[grp[g][1]], a3 = tgt[grp[g][2]], a4 = tgt[grp[g][3]];
            u64 d13 = a1 ^ a3, d34 = a3 ^ a4;
            return (((d13 & d34) | (~d13 & ~(a1 ^ a2) & d34)) & SH) == 0;
        };
        int nrep = 0;
        for (int guard = 0; guard < 64; guard++) {
            int bad = -1;
            for (int g = 0; g < G; g++) if (!shOK(g)) { bad = g; break; }
            if (bad < 0) break;
            bool done = false;
            // 1 回の入れ替え
            double bestd = 1e18; int b1 = -1, b2 = -1, b3 = -1;
            for (int ra = 0; ra < 4; ra++) for (int gb = 0; gb < G; gb++) for (int rb = 0; rb < 4; rb++) {
                if (gb == bad && rb <= ra) continue;
                swap(grp[bad][ra], grp[gb][rb]);
                if (shOK(bad) && shOK(gb)) {
                    double d = gcost(grp[bad]) + (gb != bad ? gcost(grp[gb]) : 0) - gc[bad] - (gb != bad ? gc[gb] : 0);
                    if (d < bestd) { bestd = d; b1 = ra; b2 = gb; b3 = rb; }
                }
                swap(grp[bad][ra], grp[gb][rb]);
            }
            if (b1 >= 0) {
                swap(grp[bad][b1], grp[b2][b3]);
                done = true;
            } else {
                // 2 回: bad を直す入れ替えで壊れた gb を、別の入れ替えで直す
                for (int ra = 0; ra < 4 && !done; ra++) for (int gb = 0; gb < G && !done; gb++) for (int rb = 0; rb < 4 && !done; rb++) {
                    if (gb == bad) continue;
                    swap(grp[bad][ra], grp[gb][rb]);
                    if (shOK(bad)) {
                        for (int rx = 0; rx < 4 && !done; rx++) for (int gc2 = 0; gc2 < G && !done; gc2++) for (int rc = 0; rc < 4 && !done; rc++) {
                            if (gc2 == bad || gc2 == gb) continue;
                            swap(grp[gb][rx], grp[gc2][rc]);
                            if (shOK(gb) && shOK(gc2)) done = true;
                            else swap(grp[gb][rx], grp[gc2][rc]);
                        }
                    }
                    if (!done) swap(grp[bad][ra], grp[gb][rb]);
                }
            }
            if (!done) break;
            nrep++;
            tot = 0;
            for (int g = 0; g < G; g++) { gc[g] = gcost(grp[g]); tot += gc[g]; }
        }
        int nbad = 0;
        for (int g = 0; g < G; g++) nbad += !shOK(g);
        // それでも残るなら、矛盾の出ている浅い窓を深い側へ移す (GS を減らす)。E=0 のための最後の手段
        int dropped = 0;
        while (nbad > 0) {
            u64 badw = 0;
            for (int g = 0; g < G; g++) {
                u64 a1 = tgt[grp[g][0]], a2 = tgt[grp[g][1]], a3 = tgt[grp[g][2]], a4 = tgt[grp[g][3]];
                u64 d13 = a1 ^ a3, d34 = a3 ^ a4;
                badw |= ((d13 & d34) | (~d13 & ~(a1 ^ a2) & d34)) & SH;
            }
            if (!badw) break;
            int w = __builtin_ctzll(badw);
            SH &= ~(1ULL << w); GS--; dropped++;
            nbad = 0;
            for (int g = 0; g < G; g++) nbad += !shOK(g);
        }
        if (getenv("AHC_DBG") || dropped) cerr << "G7 shallow repair: swaps=" << nrep << " dropped=" << dropped << " GS=" << GS << endl;
    }
    double tGroupSA = chrono::duration<double>(chrono::steady_clock::now() - G7T0).count();
    // ---------- 2) 窓の並び (深い窓) + 駐車 rank + 組分けの微調整を同時に焼きなます ----------
    // 紙 k = 3g + role (0:X 1:Y 2:Z)、rank は [GS, 63]
    vector<int> wr(N), rw(N);  // rank → 窓, 窓 → rank
    {
        int r = 0;
        for (int w = 0; w < N; w++) if (SH >> w & 1) wr[r++] = w;
        vector<int> deep;
        for (int w = 0; w < N; w++) if (!(SH >> w & 1)) deep.push_back(w);
        for (int i = (int)deep.size() - 1; i > 0; i--) swap(deep[i], deep[rg.u32() % (i + 1)]);
        for (int w : deep) wr[r++] = w;
        for (int i = 0; i < N; i++) rw[wr[i]] = i;
    }
    // preW[r] = rank ≤ r の窓集合 (窓の入れ替えで更新)
    vector<u64> preW(N);
    {
        u64 m = 0;
        for (int r = 0; r < N; r++) { m |= 1ULL << wr[r]; preW[r] = m; }
    }
    const int NPp = 3 * G;
    vector<int> rk(NPp);
    for (int k = 0; k < NPp; k++) rk[k] = GS + (int)(rg.u32() % (N - GS));
    vector<vector<int>> mem(N);
    for (int k = 0; k < NPp; k++) mem[rk[k]].push_back(k);
    vector<array<uint8_t, 64>> patC(G);
    auto patAt0 = [&](int g, int w) {
        return (int)((tgt[grp[g][0]] >> w & 1) | ((tgt[grp[g][1]] >> w & 1) << 1) | ((tgt[grp[g][2]] >> w & 1) << 2) | ((tgt[grp[g][3]] >> w & 1) << 3));
    };
    auto setPat = [&](int g) { for (int w = 0; w < N; w++) patC[g][w] = (uint8_t)patAt0(g, w); };
    for (int g = 0; g < G; g++) setPat(g);
    auto cellOf = [&](int g, int w, int fb) {
        int r = rw[w];
        int r0 = rk[3 * g], r1 = rk[3 * g + 1], r2 = rk[3 * g + 2];
        int av = (r <= r0) | ((r <= r1) << 1) | ((r <= r2) << 2);
        int fo = (r == r0) | ((r == r1) << 1) | ((r == r2) << 2);
        int sh = r < GS;
        if (sh) fo |= 3;
        return patC[g][w] | (av << 4) | (fo << 7) | (sh << 10) | (fb << 11);
    };
    vector<array<float, 64>> cc(G);
    vector<float> gsum(G, 0), gex(G, 0);
    // N5h (NEWC=1): 未被覆の期待反転を窓ごとに 2·n0·n1/(n0+n1) で数える (n0/n1 = その窓で未被覆になる目標の白/黒の数)。
    // 区間の一番上には最後にその窓を必要とした目標の色が残るので、未被覆になる目標どうしの色がそろうほど反転が減る。
    // NEWC=0 は従来の 0.5/セル。どちらでもセルの (x,y,z) の選び方は表のまま (覆う方が常に得)
    const bool NEWC = envd("AHC_NEWC", 0) != 0;  // 既定は従来 (N5h は 07 では効かなかった: notes_07g.md)
    static uint8_t u0t[1 << 14], u1t[1 << 14];
    static float penT[1 << 14];
    for (int idx = 0; idx < (1 << 14); idx++) {
        int pat = idx & 15, m = cellM[idx];
        int x = m & 1, y = m >> 1 & 1, z = m >> 2 & 1;
        int c[4] = {pat & 1, pat >> 1 & 1, pat >> 2 & 1, pat >> 3 & 1};
        bool unc[4] = {!x, !y, !z && !x, !z && !y};
        int a0 = 0, a1 = 0;
        for (int i = 0; i < 4; i++) if (unc[i]) { if (c[i]) a1++; else a0++; }
        bool inf = cellC[idx] >= INFC;
        u0t[idx] = inf ? 0 : a0; u1t[idx] = inf ? 0 : a1;
        penT[idx] = inf ? cellC[idx] : 0.0f;
    }
    static float fT[257][257];
    for (int a = 0; a <= 256; a++) for (int c = 0; c <= 256; c++) fT[a][c] = (a + c) ? (float)(2.0 * a * c / (a + c)) : 0.0f;
    vector<array<int16_t, 64>> cid(G);
    const int ZIDX = cidx(0, 7, 0, 0, 0);  // 費用 0・未被覆なしのセル (初期値)
    for (int g = 0; g < G; g++) for (int w = 0; w < N; w++) { cid[g][w] = (int16_t)ZIDX; cc[g][w] = 0; }
    int n0w[64], n1w[64];
    memset(n0w, 0, sizeof(n0w)); memset(n1w, 0, sizeof(n1w));
    vector<float> gpen(G, 0);
    double sumG = 0, sumWin = 0, sumPen = 0, sumEx = 0;
    auto setCell = [&](int g, int w, int idx) {
        if (!NEWC) {  // 従来の数え方: cc だけ (v5 と同じ速さ)
            float v = cellC[idx], dv = v - cc[g][w];
            gsum[g] += dv; sumG += dv; cc[g][w] = v;
            return;
        }
        int old = cid[g][w];
        if (old == idx) return;
        float dv = cellC[idx] - cc[g][w];
        gsum[g] += dv; sumG += dv; cc[g][w] = cellC[idx];
        {
            int a0 = n0w[w], a1 = n1w[w];
            int b0 = a0 + u0t[idx] - u0t[old], b1 = a1 + u1t[idx] - u1t[old];
            sumWin += fT[b0][b1] - fT[a0][a1];
            n0w[w] = b0; n1w[w] = b1;
            float dp = penT[idx] - penT[old];
            gpen[g] += dp; sumPen += dp;
        }
        cid[g][w] = (int16_t)idx;
    };
    // 2 枚目標の制約: t3 は (pZ ∉ supp X) or (pX ∉ supp Z)、t4 は (pZ ∉ supp Y) or (pY ∉ supp Z)
    // 選択肢 A: 下の紙の pZ を穴にする / B: Z の p下 を穴にする。4 通りの最小の追加コスト
    auto extraOf = [&](int g, int* bestOpt) {
        int pX = wr[rk[3 * g]], pY = wr[rk[3 * g + 1]], pZ = wr[rk[3 * g + 2]];
        float best = 1e9; int bo = 0;
        for (int opt = 0; opt < 4; opt++) {
            int ws[4], fbs[4], nw = 0;
            auto add = [&](int w, int f) {
                for (int i = 0; i < nw; i++) if (ws[i] == w) { fbs[i] |= f; return; }
                ws[nw] = w; fbs[nw] = f; nw++;
            };
            if (opt & 1) add(pX, 4); else add(pZ, 1);  // t3
            if (opt & 2) add(pY, 4); else add(pZ, 2);  // t4
            float d = 0;
            for (int i = 0; i < nw; i++) d += cellC[cellOf(g, ws[i], fbs[i])] - cc[g][ws[i]];
            if (d < best) { best = d; bo = opt; }
        }
        if (bestOpt) *bestOpt = bo;
        return best;
    };
    auto setEx = [&](int g, float v) { float d = v - gex[g]; sumG += d; sumEx += d; gex[g] = v; };
    auto fullGroup = [&](int g) {
        for (int w = 0; w < N; w++) setCell(g, w, cellOf(g, w, 0));
        setEx(g, extraOf(g, nullptr));
    };
    for (int g = 0; g < G; g++) fullGroup(g);
    int cntR[N], hasC[N][2];
    memset(cntR, 0, sizeof(cntR)); memset(hasC, 0, sizeof(hasC));
    auto colAtPark = [&](int k) { int g = k / 3, role = k % 3; int t = grp[g][role == 2 ? 2 : role]; return (int)(tgt[t] >> wr[rk[k]] & 1); };
    for (int k = 0; k < NPp; k++) { cntR[rk[k]]++; hasC[rk[k]][colAtPark(k)]++; }
    int missing = 0;
    for (int r = GS; r < N; r++) missing += (hasC[r][0] == 0) + (hasC[r][1] == 0);
    double KAP = envd("AHC_GKAPPA", 1.25), WMISS = envd("AHC_WMISS", 30.0);
    double expo = 0;
    for (int r = 0; r < N; r++) expo += cntR[r] * (cntR[r] - 1);
    auto flipPart = [&]() { return NEWC ? sumWin + sumPen + sumEx : sumG; };
    auto objv = [&]() { return flipPart() + KAP * expo + WMISS * missing; };
    double curv = objv();
    // 増分更新の補助: グループの印
    vector<int> stampG(G, 0); int stampId = 0;
    vector<int> touched;
    long long IT2 = (long long)envd("AHC_PIT", 1800000);
    double T0 = envd("AHC_PT0", 3.0), T1 = envd("AHC_PT1", 0.02);
    double temp = T0;
    // 紙 k を rank nr へ (cc/gsum/gex/cnt/has/missing/sumG/expo を更新)
    auto moveRank = [&](int k, int nr) {
        int g = k / 3, r0 = rk[k];
        int c0 = colAtPark(k);
        expo -= cntR[r0] * (cntR[r0] - 1) + (nr != r0 ? cntR[nr] * (cntR[nr] - 1) : 0);
        missing -= (hasC[r0][0] == 0) + (hasC[r0][1] == 0) + (nr != r0 ? (hasC[nr][0] == 0) + (hasC[nr][1] == 0) : 0);
        cntR[r0]--; hasC[r0][c0]--;
        for (size_t i = 0; i < mem[r0].size(); i++) if (mem[r0][i] == k) { mem[r0][i] = mem[r0].back(); mem[r0].pop_back(); break; }
        rk[k] = nr; mem[nr].push_back(k);
        int c1 = colAtPark(k);
        cntR[nr]++; hasC[nr][c1]++;
        expo += cntR[r0] * (cntR[r0] - 1) + (nr != r0 ? cntR[nr] * (cntR[nr] - 1) : 0);
        missing += (hasC[r0][0] == 0) + (hasC[r0][1] == 0) + (nr != r0 ? (hasC[nr][0] == 0) + (hasC[nr][1] == 0) : 0);
        int lo = min(r0, nr), hi = max(r0, nr);
        for (int r = lo; r <= hi; r++) { int w = wr[r]; setCell(g, w, cellOf(g, w, 0)); }
        setEx(g, extraOf(g, nullptr));
    };
    // 深い rank a<b の窓を入れ替え
    auto swapWin = [&](int a, int b2) {
        int wa = wr[a], wb = wr[b2];
        // 駐車色の更新 (rank a, b の紙)
        missing -= (hasC[a][0] == 0) + (hasC[a][1] == 0) + (hasC[b2][0] == 0) + (hasC[b2][1] == 0);
        for (int k : mem[a]) hasC[a][colAtPark(k)]--;
        for (int k : mem[b2]) hasC[b2][colAtPark(k)]--;
        swap(wr[a], wr[b2]); rw[wa] = b2; rw[wb] = a;
        for (int r = a; r < b2; r++) preW[r] = (preW[r] & ~(1ULL << wa)) | (1ULL << wb);
        for (int k : mem[a]) hasC[a][colAtPark(k)]++;
        for (int k : mem[b2]) hasC[b2][colAtPark(k)]++;
        missing += (hasC[a][0] == 0) + (hasC[a][1] == 0) + (hasC[b2][0] == 0) + (hasC[b2][1] == 0);
        stampId++;
        touched.clear();
        for (int r = a; r <= b2; r++) for (int k : mem[r]) { int g = k / 3; if (stampG[g] != stampId) { stampG[g] = stampId; touched.push_back(g); } }
        for (int g : touched) { setCell(g, wa, cellOf(g, wa, 0)); setCell(g, wb, cellOf(g, wb, 0)); }
        // 制約項は駐車窓のセルだけに依存 → rank a, b に紙を持つグループだけ再計算
        stampId++;
        for (int r : {a, b2}) for (int k : mem[r]) {
            int g = k / 3;
            if (stampG[g] == stampId) continue;
            stampG[g] = stampId;
            setEx(g, extraOf(g, nullptr));
        }
    };
    // 2 つの位置 (グループ, 役) の目標を入れ替え
    auto swapTargets = [&](int ga, int ra, int gb, int rb) {
        // 影響する紙の駐車色を外す
        int ks[6], nk = 0;
        for (int i = 0; i < 3; i++) { ks[nk++] = 3 * ga + i; if (gb != ga) ks[nk++] = 3 * gb + i; }
        for (int i = 0; i < nk; i++) { int r = rk[ks[i]]; missing -= (hasC[r][0] == 0) + (hasC[r][1] == 0); hasC[r][colAtPark(ks[i])]--; missing += (hasC[r][0] == 0) + (hasC[r][1] == 0); }
        swap(grp[ga][ra], grp[gb][rb]);
        setPat(ga); if (gb != ga) setPat(gb);
        for (int i = 0; i < nk; i++) { int r = rk[ks[i]]; missing -= (hasC[r][0] == 0) + (hasC[r][1] == 0); hasC[r][colAtPark(ks[i])]++; missing += (hasC[r][0] == 0) + (hasC[r][1] == 0); }
        fullGroup(ga);
        if (gb != ga) fullGroup(gb);
    };
    // グループ g の全窓のセルコストの和をビット演算で (表と同じ値)。z=1 が可能なら常に最適:
    //   z=1 (Z が使え c3==c4): 未被覆は X, Y が使えない窓だけ → 0.5(!ax) + 0.5(!ay)
    //   z=0 (Z の駐車窓でない): x は c1==c3 かつ使えるとき 1 (強制なのに c1≠c3 なら不可)、y も同様。x=0 なら t1,t3 で 1、y=0 なら t2,t4 で 1
    auto bpCost = [&](int g) -> double {
        u64 a1 = tgt[grp[g][0]], a2 = tgt[grp[g][1]], a3 = tgt[grp[g][2]], a4 = tgt[grp[g][3]];
        int rX = rk[3 * g], rY = rk[3 * g + 1], rZ = rk[3 * g + 2];
        u64 SHm = GS > 0 ? preW[GS - 1] : 0;
        u64 AX = preW[rX], AY = preW[rY], AZ = preW[rZ];
        u64 FX = (1ULL << wr[rX]) | SHm, FY = (1ULL << wr[rY]) | SHm, FZ = 1ULL << wr[rZ];
        u64 e34 = ~(a3 ^ a4), e13 = ~(a1 ^ a3), e24 = ~(a2 ^ a4);
        u64 Z1 = AZ & e34;
        u64 XG = AX & e13, YG = AY & e24;
        u64 Z0v = ~FZ & ~(FX & ~e13) & ~(FY & ~e24);
        u64 n1 = ~Z1;
        int t2 = __builtin_popcountll(Z1 & ~AX) + __builtin_popcountll(Z1 & ~AY)
               + 2 * (__builtin_popcountll(n1 & Z0v & ~XG) + __builtin_popcountll(n1 & Z0v & ~YG));
        u64 inf = n1 & ~Z0v;
        u64 shBad = SHm & ((Z1 & (~AX | ~AY)) | (n1 & Z0v & (~XG | ~YG)) | inf);
        double c = 0.5 * t2 + INFC * __builtin_popcountll(inf & ~SHm);
        // 浅い窓で正の値: 表では INFSH に置き換わる (その窓の通常分を引いて INFSH を足す)
        if (shBad) {
            u64 m = shBad;
            while (m) {
                int w = __builtin_ctzll(m); m &= m - 1;
                double v;
                if (inf >> w & 1) v = 0;  // 浅い窓の不可能は上の INFC 項に入れていない
                else if (Z1 >> w & 1) v = 0.5 * (int)(!(AX >> w & 1)) + 0.5 * (int)(!(AY >> w & 1));
                else v = (int)(!(XG >> w & 1)) + (int)(!(YG >> w & 1));
                c += INFSH - v;
            }
        }
        return c;
    };
    // 制約項 (セルを cc ではなくその場で計算する版。目標を入れ替えた直後の評価用)
    auto extraFresh = [&](int g) -> double {
        int pX = wr[rk[3 * g]], pY = wr[rk[3 * g + 1]], pZ = wr[rk[3 * g + 2]];
        auto cellP = [&](int w, int fb) {
            int r = rw[w];
            int r0 = rk[3 * g], r1 = rk[3 * g + 1], r2 = rk[3 * g + 2];
            int av = (r <= r0) | ((r <= r1) << 1) | ((r <= r2) << 2);
            int fo = (r == r0) | ((r == r1) << 1) | ((r == r2) << 2);
            int sh = r < GS;
            if (sh) fo |= 3;
            return cellC[patAt0(g, w) | (av << 4) | (fo << 7) | (sh << 10) | (fb << 11)];
        };
        float best = 1e9;
        for (int opt = 0; opt < 4; opt++) {
            int ws[4], fbs[4], nw = 0;
            auto add = [&](int w, int f) {
                for (int i = 0; i < nw; i++) if (ws[i] == w) { fbs[i] |= f; return; }
                ws[nw] = w; fbs[nw] = f; nw++;
            };
            if (opt & 1) add(pX, 4); else add(pZ, 1);
            if (opt & 2) add(pY, 4); else add(pZ, 2);
            float d = 0;
            for (int i = 0; i < nw; i++) d += cellP(ws[i], fbs[i]) - cellP(ws[i], 0);
            best = min(best, d);
        }
        return best;
    };
    {
        // 検算: ビット版 = 表の和
        int bad = 0;
        for (int g = 0; g < G; g++) if (fabs(bpCost(g) - gsum[g]) > 1e-3 || fabs(extraFresh(g) - gex[g]) > 1e-3) bad++;
        if (bad) cerr << "G7 bpCost mismatch groups=" << bad << endl;
    }
    // 目標の入れ替えの差分 (状態は変えない)
    auto deltaSwapT = [&](int ga, int ra, int gb, int rb) -> double {
        int ks[6], nk = 0;
        for (int i = 0; i < 3; i++) { ks[nk++] = 3 * ga + i; if (gb != ga) ks[nk++] = 3 * gb + i; }
        // 色の欠け: 影響する rank の hasC を一時的に書き換えて数える
        int rs[6], nr = 0;
        for (int i = 0; i < nk; i++) { int r = rk[ks[i]]; bool f = false; for (int j = 0; j < nr; j++) if (rs[j] == r) f = true; if (!f) rs[nr++] = r; }
        int m0 = 0; for (int j = 0; j < nr; j++) m0 += (hasC[rs[j]][0] == 0) + (hasC[rs[j]][1] == 0);
        for (int i = 0; i < nk; i++) hasC[rk[ks[i]]][colAtPark(ks[i])]--;
        swap(grp[ga][ra], grp[gb][rb]);
        for (int i = 0; i < nk; i++) hasC[rk[ks[i]]][colAtPark(ks[i])]++;
        int m1 = 0; for (int j = 0; j < nr; j++) m1 += (hasC[rs[j]][0] == 0) + (hasC[rs[j]][1] == 0);
        double d = bpCost(ga) + extraFresh(ga) - gsum[ga] - gex[ga];
        if (gb != ga) d += bpCost(gb) + extraFresh(gb) - gsum[gb] - gex[gb];
        for (int i = 0; i < nk; i++) hasC[rk[ks[i]]][colAtPark(ks[i])]--;
        swap(grp[ga][ra], grp[gb][rb]);
        for (int i = 0; i < nk; i++) hasC[rk[ks[i]]][colAtPark(ks[i])]++;
        return d + WMISS * (m1 - m0);
    };
    // 紙 k を rank nr へ動かしたときのグループ g の (セル + 制約) の変化量。状態は変えない (一時的に書き換えて戻す)
    // 一時的に適用 (記録を残す) → 戻す。2 枚の rank 交換では 1 枚目を適用したまま 2 枚目を評価する (窓の n0/n1 が共有されるため)
    struct TLog { int g, w, idx; };
    static TLog tlog[512]; int ntlog = 0;
    struct TEx { int g; float v; };
    static TEx texl[8]; int ntex = 0;
    struct TRk { int k, r; };
    static TRk trk[4]; int ntrk = 0;
    auto tempMove = [&](int k, int nr) -> double {
        double before = flipPart();
        int g = k / 3, r0 = rk[k];
        int lo = min(r0, nr), hi = max(r0, nr);
        trk[ntrk++] = {k, r0};
        rk[k] = nr;
        for (int r = lo; r <= hi; r++) { int w = wr[r]; tlog[ntlog++] = {g, w, cid[g][w]}; setCell(g, w, cellOf(g, w, 0)); }
        texl[ntex++] = {g, gex[g]};
        setEx(g, extraOf(g, nullptr));
        return flipPart() - before;
    };
    auto undoTemp = [&]() {
        while (ntex > 0) { ntex--; setEx(texl[ntex].g, texl[ntex].v); }
        while (ntlog > 0) { ntlog--; setCell(tlog[ntlog].g, tlog[ntlog].w, tlog[ntlog].idx); }
        while (ntrk > 0) { ntrk--; rk[trk[ntrk].k] = trk[ntrk].r; }
    };
    auto deltaGroup = [&](int k, int nr) -> double { double d = tempMove(k, nr); undoTemp(); return d; };
    // 書き込みなしの差分 (rank を一時的に変えるだけ)。窓ごとの n0/n1 の変化を貯めて最後にまとめて f を評価する
    static int dn0[64], dn1[64], twin[128]; static bool inTw[64]; int ntw = 0;
    memset(inTw, 0, sizeof(inTw)); memset(dn0, 0, sizeof(dn0)); memset(dn1, 0, sizeof(dn1));
    double dPenAcc = 0, dOldAcc = 0;
    auto extraOfH = [&](int g) {
        int pX = wr[rk[3 * g]], pY = wr[rk[3 * g + 1]], pZ = wr[rk[3 * g + 2]];
        float best = 1e9;
        for (int opt = 0; opt < 4; opt++) {
            int ws[4], fbs[4], nw = 0;
            auto add = [&](int w, int f) {
                for (int i = 0; i < nw; i++) if (ws[i] == w) { fbs[i] |= f; return; }
                ws[nw] = w; fbs[nw] = f; nw++;
            };
            if (opt & 1) add(pX, 4); else add(pZ, 1);
            if (opt & 2) add(pY, 4); else add(pZ, 2);
            float d = 0;
            for (int i = 0; i < nw; i++) d += cellC[cellOf(g, ws[i], fbs[i])] - cellC[cellOf(g, ws[i], 0)];
            best = min(best, d);
        }
        return best;
    };
    auto accMove = [&](int k, int nr) {  // 紙 k を nr へ動かしたときのセル変化を貯める (rank は戻す)。戻り値は制約項の変化
        int g = k / 3, r0 = rk[k];
        int lo = min(r0, nr), hi = max(r0, nr);
        rk[k] = nr;
        for (int r = lo; r <= hi; r++) {
            int w = wr[r], idx = cellOf(g, w, 0);
            if (!NEWC) { dOldAcc += cellC[idx] - cc[g][w]; continue; }
            int old = cid[g][w];
            if (idx == old) continue;
            dOldAcc += cellC[idx] - cellC[old];
            {
                dPenAcc += penT[idx] - penT[old];
                dn0[w] += u0t[idx] - u0t[old]; dn1[w] += u1t[idx] - u1t[old];
                if (!inTw[w]) { inTw[w] = true; twin[ntw++] = w; }
            }
        }
        double dex = extraOfH(g) - gex[g];
        rk[k] = r0;
        return dex;
    };
    auto accFinish = [&]() -> double {  // 貯めた変化の評価値 (フリップ部) を返して片付ける
        double d;
        if (NEWC) {
            d = dPenAcc;
            for (int i = 0; i < ntw; i++) {
                int w = twin[i];
                d += fT[n0w[w] + dn0[w]][n1w[w] + dn1[w]] - fT[n0w[w]][n1w[w]];
                dn0[w] = dn1[w] = 0; inTw[w] = false;
            }
        } else d = dOldAcc;
        ntw = 0; dPenAcc = 0; dOldAcc = 0;
        return d;
    };
    auto missOf = [&](int r, int h0, int h1) { return (h0 == 0) + (h1 == 0); };
    static float logT[65536];
    for (int i = 0; i < 65536; i++) logT[i] = (float)log((i + 0.5) / 65536.0);
    int PSW = (int)envd("AHC_PSW", 8);
    bool EVAL1 = envd("AHC_EVAL1", 1) != 0;   // /32: 窓入れ替え
    int TSW = (int)envd("AHC_TSW", 0);   // /32: 目標入れ替え (効かないので既定 0)
    int DEEPN = N - GS;
    // 安全弁: プログラム開始からの経過で打ち切る (通常は反復回数で終わる)。
    // AtCoder はローカルより約 15% 遅いので、開始から 1.15s で止め、注文の処理 (~0.25s) を含めて全体 1.5s 以内に収める
    double SATL = envd("AHC_PSTOP", 1.15);
    long long it = 0;
    // 第 3 段 (IT3 > 0): 低温で目標の入れ替え (切り詰めを見た組分けの微調整) と駐車を混ぜる
    long long IT3 = (long long)envd("AHC_P3IT", 0);
    double T30 = envd("AHC_P3T0", 0.3), T31 = envd("AHC_P3T1", 0.02);
    int PSW2 = PSW, TSW2 = TSW, PSW3 = (int)envd("AHC_P3PSW", 8), TSW3 = (int)envd("AHC_P3TSW", 8);
    for (; it < IT2 + IT3; it++) {
        if ((it & 1023) == 0) {
            if (it < IT2) { temp = T0 * pow(T1 / T0, (double)it / IT2); PSW = PSW2; TSW = TSW2; }
            else { temp = T30 * pow(T31 / T30, (double)(it - IT2) / IT3); PSW = PSW3; TSW = TSW3; }
            if (chrono::duration<double>(chrono::steady_clock::now() - PROG_T0).count() > SATL) break;
        }
        unsigned rr = rg.u32() & 31;
        double thr = curv - temp * logT[rg.u32() & 65535];  // 最小化: 新しい値 <= thr なら受理
        if ((int)rr < PSW) {
            int a = GS + rg.u32() % DEEPN, b2;
            if (rg.u32() & 3) { b2 = a + 1 + rg.u32() % 5; if (b2 >= N) continue; } else { b2 = GS + rg.u32() % DEEPN; if (b2 == a) continue; }
            if (a > b2) swap(a, b2);
            swapWin(a, b2);
            double nv = objv();
            if (nv <= thr) curv = nv; else swapWin(a, b2);
        } else if ((int)rr < PSW + TSW) {
            int ga = rg.u32() % G, gb = rg.u32() % G, ra = rg.u32() % 4, rb = rg.u32() % 4;
            if (ga == gb && ra == rb) continue;
            if (EVAL1 && !NEWC) {
                double nv = curv + deltaSwapT(ga, ra, gb, rb);
                if (nv <= thr) { swapTargets(ga, ra, gb, rb); curv = objv(); }
            } else {
                swapTargets(ga, ra, gb, rb);
                double nv = objv();
                if (nv <= thr) curv = nv; else swapTargets(ga, ra, gb, rb);
            }
        } else if (rr & 1) {
            int k = rg.u32() % NPp, r0 = rk[k];
            int nr = (rg.u32() & 1) ? GS + (int)(rg.u32() % DEEPN) : r0 + (int)(rg.u32() % 7) - 3;
            if (nr < GS || nr >= N || nr == r0) continue;
            if (EVAL1) {
                // 先に差分を評価し、受理するときだけ適用する
                int c0 = colAtPark(k);
                int c1 = (int)(tgt[grp[k / 3][k % 3 == 2 ? 2 : k % 3]] >> wr[nr] & 1);
                int a0 = cntR[r0], a1 = cntR[nr];
                double dex = (double)(a0 - 1) * (a0 - 2) + (double)(a1 + 1) * a1 - (double)a0 * (a0 - 1) - (double)a1 * (a1 - 1);
                int h00 = hasC[r0][0] - (c0 == 0), h01 = hasC[r0][1] - (c0 == 1);
                int h10 = hasC[nr][0] + (c1 == 0), h11 = hasC[nr][1] + (c1 == 1);
                int dmiss = missOf(r0, h00, h01) + missOf(nr, h10, h11) - missOf(r0, hasC[r0][0], hasC[r0][1]) - missOf(nr, hasC[nr][0], hasC[nr][1]);
                double dg = accMove(k, nr); dg += accFinish();
                double nv = curv + dg + KAP * dex + WMISS * dmiss;
                if (nv <= thr) { moveRank(k, nr); curv = objv(); }
            } else {
                moveRank(k, nr);
                double nv = objv();
                if (nv <= thr) curv = nv; else moveRank(k, r0);
            }
        } else {
            int k1 = rg.u32() % NPp, k2 = rg.u32() % NPp;
            int r1 = rk[k1], r2 = rk[k2];
            if (r1 == r2) continue;
            if (EVAL1 && k1 / 3 != k2 / 3) {
                // 別グループの紙どうしの rank 交換: 区間の枚数は変わらない。色の欠けは r1, r2 で再計算
                int ca1 = colAtPark(k1), ca2 = colAtPark(k2);
                int cb1 = (int)(tgt[grp[k1 / 3][k1 % 3 == 2 ? 2 : k1 % 3]] >> wr[r2] & 1);
                int cb2 = (int)(tgt[grp[k2 / 3][k2 % 3 == 2 ? 2 : k2 % 3]] >> wr[r1] & 1);
                int h10 = hasC[r1][0] - (ca1 == 0) + (cb2 == 0), h11 = hasC[r1][1] - (ca1 == 1) + (cb2 == 1);
                int h20 = hasC[r2][0] - (ca2 == 0) + (cb1 == 0), h21 = hasC[r2][1] - (ca2 == 1) + (cb1 == 1);
                int dmiss = missOf(r1, h10, h11) + missOf(r2, h20, h21) - missOf(r1, hasC[r1][0], hasC[r1][1]) - missOf(r2, hasC[r2][0], hasC[r2][1]);
                double dg = accMove(k1, r2) + accMove(k2, r1); dg += accFinish();
                double nv = curv + dg + WMISS * dmiss;
                if (nv <= thr) { moveRank(k1, r2); moveRank(k2, r1); curv = objv(); }
            } else {
                moveRank(k1, r2); moveRank(k2, r1);
                double nv = objv();
                if (nv <= thr) curv = nv; else { moveRank(k2, r2); moveRank(k1, r1); }
            }
        }
    }
    // 修復: 不可能なセル (浅い窓の矛盾・確定誤り) が残ったグループは、目標の入れ替えを総当たりで直す
    // 候補: 目標の入れ替え / グループの紙の rank 変更 / グループの紙と他の紙の rank 交換。最良の改善を繰り返す
    for (int rep = 0; rep < 100; rep++) {
        int bad = -1;
        for (int g = 0; g < G; g++) if (gsum[g] + gex[g] >= INFC * 0.5) { bad = g; break; }
        if (bad < 0 && missing == 0) break;
        double bestv = objv(); int bt = -1, b1 = -1, b2 = -1, b3 = -1, b4 = -1;
        vector<int> gs;
        if (bad >= 0) gs.push_back(bad);
        else {
            // 色の欠け: 欠けた rank にその色を駐車できる紙を探すため、全グループの紙を候補に
            for (int g = 0; g < G; g++) gs.push_back(g);
        }
        for (int g : gs) {
            if (bad >= 0) {
                for (int ra = 0; ra < 4; ra++) for (int gb = 0; gb < G; gb++) for (int rb = 0; rb < 4; rb++) {
                    if (gb == g && rb == ra) continue;
                    swapTargets(g, ra, gb, rb);
                    double nv = objv();
                    if (nv < bestv - 1e-9) { bestv = nv; bt = 0; b1 = g; b2 = ra; b3 = gb; b4 = rb; }
                    swapTargets(g, ra, gb, rb);
                }
            }
            for (int i = 0; i < 3; i++) {
                int k = 3 * g + i, r0 = rk[k];
                for (int nr = GS; nr < N; nr++) {
                    if (nr == r0) continue;
                    moveRank(k, nr);
                    double nv = objv();
                    if (nv < bestv - 1e-9) { bestv = nv; bt = 1; b1 = k; b2 = nr; }
                    moveRank(k, r0);
                }
                if (bad >= 0) for (int k2 = 0; k2 < NPp; k2++) {
                    int r2 = rk[k2];
                    if (r2 == r0) continue;
                    moveRank(k, r2); moveRank(k2, r0);
                    double nv = objv();
                    if (nv < bestv - 1e-9) { bestv = nv; bt = 2; b1 = k; b2 = k2; }
                    moveRank(k2, r2); moveRank(k, r0);
                }
            }
        }
        if (getenv("AHC_DBG")) cerr << "G7 repair bad=" << bad << " missing=" << missing << " best=" << bestv << " type=" << bt << endl;
        if (bt < 0) break;
        if (bt == 0) swapTargets(b1, b2, b3, b4);
        else if (bt == 1) moveRank(b1, b2);
        else { int ra = rk[b1], rb = rk[b2]; moveRank(b1, rb); moveRank(b2, ra); }
        curv = objv();
    }
    // 検算
    {
        double f0 = flipPart(), g0 = sumG;
        // 一から数え直す
        for (int g = 0; g < G; g++) { for (int w = 0; w < N; w++) { cid[g][w] = (int16_t)ZIDX; cc[g][w] = 0; } gsum[g] = 0; gex[g] = 0; gpen[g] = 0; }
        memset(n0w, 0, sizeof(n0w)); memset(n1w, 0, sizeof(n1w));
        sumG = sumWin = sumPen = sumEx = 0;
        for (int g = 0; g < G; g++) fullGroup(g);
        if (getenv("AHC_DBG")) cerr << "G7 SA incr=" << g0 << " full=" << sumG << " flipPart incr=" << f0 << " full=" << flipPart() << " sumWin=" << sumWin << endl;
    }
    deskFlips = (NEWC ? sumWin + sumPen + sumEx : sumG) / P_; deskExpo = expo / P_; deskMissing = missing;
    if (getenv("AHC_DBGN")) {
        cerr << "G7 uncovered n0/n1 by rank:";
        for (int r = GS; r < N; r++) cerr << " " << r << ":" << n0w[wr[r]] << "/" << n1w[wr[r]] << "(" << cntR[r] << ")";
        cerr << endl;
    }
    // ---------- 3) 紙の生成 ----------
    // グループごとに制約の選択肢を適用し、窓ごとに (x,y,z) を決める
    vector<u64> sup(NPp, 0), col(NPp, 0);
    deskInf = 0; deskShErr = 0;
    for (int g = 0; g < G; g++) {
        int bo; extraOf(g, &bo);
        int pX = wr[rk[3 * g]], pY = wr[rk[3 * g + 1]], pZ = wr[rk[3 * g + 2]];
        int fbw[N]; memset(fbw, 0, sizeof(fbw));
        if (bo & 1) fbw[pX] |= 4; else fbw[pZ] |= 1;
        if (bo & 2) fbw[pY] |= 4; else fbw[pZ] |= 2;
        for (int w = 0; w < N; w++) {
            int idx = cellOf(g, w, fbw[w]);
            if (cellC[idx] >= INFC) { deskInf++; if (rw[w] < GS) deskShErr++; if (getenv("AHC_DBG")) cerr << "G7 INF cell g=" << g << " w=" << w << " rank=" << rw[w] << " pat=" << (int)patC[g][w] << " fb=" << fbw[w] << " rk=" << rk[3*g] << "," << rk[3*g+1] << "," << rk[3*g+2] << " gsum=" << gsum[g] << " gex=" << gex[g] << endl; }
            int m = cellM[idx];
            for (int i = 0; i < 3; i++) if (m >> i & 1) sup[3 * g + i] |= 1ULL << w;
        }
        col[3 * g] = tgt[grp[g][0]]; col[3 * g + 1] = tgt[grp[g][1]]; col[3 * g + 2] = tgt[grp[g][2]];
    }
    for (int k = 0; k < NPp; k++) col[k] &= sup[k];
    for (int r = 0; r < N; r++) rankOfWin[wr[r]] = rw[wr[r]];
    for (int w = 0; w < N; w++) rankOfWin[w] = rw[w];
    // 重ね順: rank GS..63 の区間を浅い順に。区間内は色を交互に
    vector<PaperDef> papers;
    vector<int> physOf(NPp, -1);
    for (int r = GS; r < N; r++) {
        int w = wr[r];
        vector<int> cs[2];
        for (int k : mem[r]) cs[(col[k] >> w) & 1].push_back(k);
        size_t i0 = 0, i1 = 0;
        int turn = cs[0].size() >= cs[1].size() ? 0 : 1;
        while (i0 < cs[0].size() || i1 < cs[1].size()) {
            int k;
            if (turn == 0 && i0 < cs[0].size()) k = cs[0][i0++];
            else if (turn == 1 && i1 < cs[1].size()) k = cs[1][i1++];
            else if (i0 < cs[0].size()) k = cs[0][i0++];
            else k = cs[1][i1++];
            turn ^= 1;
            physOf[k] = (int)papers.size();
            papers.push_back(PaperDef{sup[k], col[k], false, w});
        }
    }
    mainList.assign(P_, {});
    for (int g = 0; g < G; g++) {
        int X = physOf[3 * g], Y = physOf[3 * g + 1], Z = physOf[3 * g + 2];
        int t1 = grp[g][0], t2 = grp[g][1], t3 = grp[g][2], t4 = grp[g][3];
        mainList[t1] = {X}; mainList[t2] = {Y}; mainList[t3] = {X, Z}; mainList[t4] = {Y, Z};
        roleOf[t1] = 0; roleOf[t2] = 1; roleOf[t3] = 2; roleOf[t4] = 3;
        for (int i = 0; i < 4; i++) groupOf[grp[g][i]] = g;
    }
    {
        string rkS;
        for (int r = GS; r < N; r++) rkS += to_string(cntR[r]) + " ";
        double sS = 0; for (int k = 0; k < NPp; k++) sS += __builtin_popcountll(sup[k]);
        cerr << "G7 time: groupSA=" << tGroupSA << " total=" << chrono::duration<double>(chrono::steady_clock::now() - G7T0).count() << endl;
        cerr << "G7 design: GS=" << GS << " groupObj=" << tot / G << " SAit=" << it << " deskFlips=" << deskFlips << " deskExpo=" << deskExpo
             << " desk=" << deskFlips + deskExpo + 3.0 << " missing=" << missing << " inf=" << deskInf << " shErr=" << deskShErr
             << " avgSupp=" << sS / NPp << " capByRank=" << rkS << endl;
    }
    return papers;
}

// ---- 08: 「8 目標 6 枚」のブロック (使われ方に偏りのある形) の設計 ----
// ブロック = 目標 8 個 (役 0..7) と紙 6 枚 (A,B,C,D,E,F)。目標の重ね方 (上から): t0=A, t1=B, t2=C, t3=D∘A, t4=D∘B, t5=E∘A, t6=E∘C, t7=F
// 紙の色: A=t0, B=t1, C=t2, D=t3, E=t5, F=t7 の色。使われる目標の数 (重さ): A 3, B/C/D/E 2, F 1
// 待機の区間の中は重い紙ほど上に並べる (掘り出しの手が Σ 重さ × 位置 で減る)
// 08x (N5t): ブロックごとの形。S0 = 今の 8 目標 6 枚 (t6 = E∘C)、S1 = ハブ (t6 = E∘B: B の重さ 3、C は単独で重さ 1)。
//   模様の番号の 9 ビット目 (256) が形。表は NSH 形ぶん (S1 の行は形を使うときだけ作る)
namespace SK {
const int TB = 8, MB = 6, P3 = 729, NSH = 2;
const int STKS[NSH][8][2] = {{{0, -1}, {1, -1}, {2, -1}, {3, 0}, {3, 1}, {4, 0}, {4, 2}, {5, -1}},
                             {{0, -1}, {1, -1}, {2, -1}, {3, 0}, {3, 1}, {4, 0}, {4, 1}, {5, -1}}};  // 上から
const int (&STK)[8][2] = STKS[0];
const int CSRC[6] = {0, 1, 2, 3, 5, 7};
const int WGTS[NSH][6] = {{3, 2, 2, 2, 2, 1}, {3, 3, 1, 2, 2, 1}};
const int (&WGT)[6] = WGTS[0];
const int PAIRSS[NSH][4][2] = {{{3, 0}, {3, 1}, {4, 0}, {4, 2}}, {{3, 0}, {3, 1}, {4, 0}, {4, 1}}};  // (上 U, 下 L)
const int (&PAIRS)[4][2] = PAIRSS[0];
int pw3[7];
float tbl[NSH * 256 * P3]; uint8_t tblM[NSH * 256 * P3], tblU[NSH * 256 * P3];
int16_t tblI[NSH * 256 * P3];  // 速い差分用: 費用を UNC 単位の整数で (覆えない目標の数、不可は INFI)
const int INFI = 2000;
int ALL1;
int builtNsh = 0; float builtUnc = -1;
void buildTable(float unc, int nsh = 1) {
    if (builtUnc == unc && builtNsh >= nsh) return;
    builtUnc = unc; builtNsh = nsh;
    pw3[0] = 1; for (int i = 1; i <= 6; i++) pw3[i] = pw3[i - 1] * 3;
    ALL1 = 0; for (int x = 0; x < MB; x++) ALL1 += pw3[x];
    static float cm[NSH * 256][64]; static uint8_t um[NSH * 256][64];
    for (int pat = 0; pat < nsh * 256; pat++) for (int m = 0; m < 64; m++) {
        const int (*STK)[2] = STKS[pat >> 8];
        float c = 0; int u = 0;
        for (int t = 0; t < TB; t++) {
            int vis = -1;
            for (int i = 0; i < 2; i++) { int x = STK[t][i]; if (x >= 0 && (m >> x & 1)) { vis = x; break; } }
            if (vis < 0) { c += unc; u++; }
            else if ((pat >> CSRC[vis] & 1) != (pat >> t & 1)) { c = G7::INFC; break; }
        }
        cm[pat][m] = min(c, G7::INFC); um[pat][m] = (uint8_t)u;
    }
    for (int st = 0; st < P3; st++) {
        int al = 0, fo = 0;
        for (int x = 0; x < MB; x++) { int d = st / pw3[x] % 3; if (d >= 1) al |= 1 << x; if (d == 2) fo |= 1 << x; }
        for (int pat = 0; pat < nsh * 256; pat++) {
            float best = G7::INFC; int bm = fo, bu = 0;
            for (int s = al;; s = (s - 1) & al) {
                if ((s & fo) == fo) { float c = cm[pat][s]; if (c < best) { best = c; bm = s; bu = um[pat][s]; } }
                if (s == 0) break;
            }
            tbl[pat * P3 + st] = best; tblM[pat * P3 + st] = (uint8_t)bm; tblU[pat * P3 + st] = (uint8_t)bu;
            tblI[pat * P3 + st] = (int16_t)(best >= G7::INFC ? INFI : bu);
        }
    }
}
int wP[K];  // 紙 (物理番号) の重さ。計画で区間へ戻す位置に使う
}

// 08t: 駐車の焼きなましの本体 (既定の設定: SKFAST=1, TSW=0, UNC=0.5, G=32, N=64 のとき)。
//   designSkew の大きな関数の中では、ループの変数がレジスタに載らずスタックとの読み書きが多かった (逆アセンブルで確認)。
//   状態を固定長の配列の構造体にまとめ、別の関数で回す。処理は designSkew の中のループ (08t の版) と 1 対 1 で同じ
//   (乱数の呼び方・浮動小数の式も同じ。反復固定の経路で 08s と同じ設計・同じ手数になることを確認)
struct ParkFast {
    static const int G = 32, N = 64, MB = 6, P3 = 729, NPp = 192;
    int GS, DEEPN, PAIRE;
    double KAP, WMISS, UNI;
    int rk[NPp + 1]; int wr[N], rw[N];  // rk[NPp] は番兵 (どの rank とも一致しない)
    uint8_t memK[N][NPp]; int memN[N], memRow[N];  // 区間 r の紙の一覧 = memK[memRow[r]][0..memN[memRow[r]]-1] (並びも 08s と同じ)
    alignas(64) int16_t stR[G][N];
    alignas(64) int pb[G][N];  // 模様 × 729 (表の行の先頭)
    alignas(64) int16_t ccI[G][N];
    alignas(64) float cc[G][N];
    alignas(64) int16_t AB[G][MB][N][2];  // [0] = Ar, [1] = Br (08s の Ar/Br を並べて持つ: 受理後の書き込みの行が半分になる)
    double sumC, expo; int missing, ordc;
    int cntW[N][4], hasC[N][2];
    int cntWC[N][4][2]; double KADJ = 1.0;  // 08yl: 区間ごとの (重さ × 取っ手のビットの色) の枚数、手直しの費用の係数
    // 08yl: 手直しの費用。重さの順で上 2 枚の色が同じ (同じ重さの中で色を選んでも避けられない) とき、違う色の一番重い紙 (重さ wb) を 2 番目へ上げると、
    //   その紙より重い紙 (一番上を除く) がみな 1 つ下がる: Σ (w − wb)。上 2 枚の 0.5 (PAIRE) の差 0.5 (w1 − wb) も足す。区間が 3 枚未満か違う色がなければ 0 (missing の罰が見る)
    static inline double adjC6(int a0, int a1, int b0, int b1, int c0, int c1, int paire) {  // a = 重さ 3、b = 重さ 2、c = 重さ 1 の (色 0, 色 1) の枚数
        const int n3 = a0 + a1, n2 = b0 + b1, n1 = c0 + c1;
        if (n1 + n2 + n3 < 3) return 0;
        int wt, top0, top1, ntop;
        if (n3) { wt = 3; top0 = a0; top1 = a1; ntop = n3; } else if (n2) { wt = 2; top0 = b0; top1 = b1; ntop = n2; } else { wt = 1; top0 = c0; top1 = c1; ntop = n1; }
        if (top0 && top1) return 0;
        const int oc = top0 ? 1 : 0;  // 違う色
        const int hb = oc ? b1 : b0, hc = oc ? c1 : c0;  // 違う色の枚数 (重さ 2, 1)
        int w1;
        if (ntop >= 2) w1 = wt;
        else { w1 = (wt == 3 && n2) ? 2 : 1; if ((w1 == 2 ? hb : hc) != 0) return 0; }
        int wb = (wt == 3 && hb) ? 2 : (wt >= 2 && hc ? 1 : 0);
        if (!wb) return 0;
        double e = (ntop - 1) * (wt - wb) + ((wb == 1 && wt == 3) ? n2 : 0);
        if (paire) e += 0.5 * (w1 - wb);
        return e;
    }
    inline double adjC(const int (*c)[2]) const { return adjC6(c[3][0], c[3][1], c[2][0], c[2][1], c[1][0], c[1][1], PAIRE); }
    double adjCur[N];  // 08yl: 区間ごとの KADJ × 手直しの費用 (cntWC が変わるたびに fixAdj で直す)
    inline double adjR(int r) const { return adjCur[r]; }
    inline void fixAdj(int r) { adjCur[r] = KADJ != 0 ? KADJ * adjC(cntWC[r]) : 0.0; }
    inline double expoRfBase(int r) const { int a = cntW[r][3], b = cntW[r][2], c = cntW[r][1]; return (a < 16 && b < 16 && c < 16) ? 0.5 * expT2[a][b][c] : expoCnt(a, b, c); }
    // 区間 r に (重さ w, 色 c) を s 枚足したときの手直しの費用 (書き換えずに)
    inline double adjR1(int r, int w, int c, int s) const {
        const int (*q)[2] = cntWC[r];
        int a0 = q[3][0], a1 = q[3][1], b0 = q[2][0], b1 = q[2][1], c0 = q[1][0], c1 = q[1][1];
        const int i = w * 2 + c; a0 += (i == 6) * s; a1 += (i == 7) * s; b0 += (i == 4) * s; b1 += (i == 5) * s; c0 += (i == 2) * s; c1 += (i == 3) * s;
        return KADJ * adjC6(a0, a1, b0, b1, c0, c1, PAIRE);
    }
    inline double adjR2(int r, int w, int c, int s, int w2, int c2, int s2) const {
        const int (*q)[2] = cntWC[r];
        int a0 = q[3][0], a1 = q[3][1], b0 = q[2][0], b1 = q[2][1], c0 = q[1][0], c1 = q[1][1];
        const int i = w * 2 + c, j = w2 * 2 + c2;
        a0 += (i == 6) * s + (j == 6) * s2; a1 += (i == 7) * s + (j == 7) * s2; b0 += (i == 4) * s + (j == 4) * s2; b1 += (i == 5) * s + (j == 5) * s2; c0 += (i == 2) * s + (j == 2) * s2; c1 += (i == 3) * s + (j == 3) * s2;
        return KADJ * adjC6(a0, a1, b0, b1, c0, c1, PAIRE);
    }
    uint8_t cntRB[N][32]; uint32_t blkM[N];
    u64 colK[NPp];
    int16_t expT2[16][16][16];  // 2 × expoCnt (0.5 の倍数なので整数で正確)
    uint8_t dig[729][6]; int16_t twoS[729];
    int partN[6], partL[6][2], partI[6][2];  // partI: 相手の紙のブロック内の番号 (いなければ -1)
    // 08yb (N5t): ブロックの形 (駐車では変えない)。紙の重さ wP、上下の組・相手の紙はブロックの形ごと。形を使わなければ全部 S0 (08y と同じ値)
    uint8_t shpB[G]; int wP[NPp]; int partIS[2][6][2];
    const float* logT4;
    double curv, temp; long long it, acS[4][2], ivsTry, ivsAcc;
    uint8_t pinM[NPp + 1]; int pinIvs;  // 08ya: rank を動かさない紙 (直し役)。pinIvs なら rank GS の区間を IVS で動かさない

    static inline int sOf(int rkx, int r) { return rkx > r ? 1 : (rkx == r ? 2 : 0); }
    inline uint8_t* memP(int r) { return memK[memRow[r]]; }
    inline int& memC(int r) { return memN[memRow[r]]; }
    double expoCnt(int n3, int n2, int n1) const {
        auto S = [](int a, int b) { return (double)(a + b - 1) * (b - a) / 2.0; };
        int n = n3 + n2 + n1;
        double e = 3 * S(0, n3) + 2 * S(n3, n3 + n2) + 1 * S(n3 + n2, n);
        if (PAIRE && n >= 2) {
            auto wAt = [&](int p) { return p < n3 ? 3 : (p < n3 + n2 ? 2 : 1); };
            e += 0.5 * wAt(0) - 0.5 * wAt(1);
        }
        return e;
    }
    void init() {
        for (int st = 0; st < 729; st++) {
            int v = 0;
            for (int x = 0; x < MB; x++) { dig[st][x] = (uint8_t)(st / SK::pw3[x] % 3); if (dig[st][x] == 2) v += SK::pw3[x]; }
            twoS[st] = (int16_t)v;
        }
        for (int a = 0; a < 16; a++) for (int b = 0; b < 16; b++) for (int c = 0; c < 16; c++) expT2[a][b][c] = (int16_t)lround(2 * expoCnt(a, b, c));
        for (int x = 0; x < 6; x++) partN[x] = 0;
        for (auto& pr : SK::PAIRS) { partL[pr[0]][partN[pr[0]]++] = pr[1]; partL[pr[1]][partN[pr[1]]++] = pr[0]; }
        for (int x = 0; x < 6; x++) for (int i = 0; i < 2; i++) partI[x][i] = i < partN[x] ? partL[x][i] : -1;
        for (int sh = 0; sh < 2; sh++) {
            int pn[6] = {}, pl[6][2];
            for (auto& pr : SK::PAIRSS[sh]) { pl[pr[0]][pn[pr[0]]++] = pr[1]; pl[pr[1]][pn[pr[1]]++] = pr[0]; }
            for (int x = 0; x < 6; x++) for (int i = 0; i < 2; i++) partIS[sh][x][i] = i < pn[x] ? pl[x][i] : -1;
        }
        for (int g = 0; g < G; g++) shpB[g] = 0;
        for (int k = 0; k < NPp; k++) wP[k] = SK::WGTS[0][k % MB];
        rk[NPp] = -1000;
    }
    // expoRf を数 (重さ 3, 2, 1 の枚数) から直接 (cntW を書き換えて読み直さない)
    inline double ev(int a, int b, int c) const { return (a < 16 && b < 16 && c < 16) ? 0.5 * expT2[a][b][c] : expoCnt(a, b, c); }
    inline double expoR(int r) const { return expoCnt(cntW[r][3], cntW[r][2], cntW[r][1]) + adjR(r); }
    inline double expoRf(int r) const { int a = cntW[r][3], b = cntW[r][2], c = cntW[r][1]; return ((a < 16 && b < 16 && c < 16) ? 0.5 * expT2[a][b][c] : expoCnt(a, b, c)) + adjR(r); }
    inline int missR(int r) const { return r < GS ? 0 : (hasC[r][0] == 0) + (hasC[r][1] == 0); }
    inline int ordB(int g) const { int c = 0; for (auto& pr : SK::PAIRSS[shpB[g]]) c += rk[MB * g + pr[0]] == rk[MB * g + pr[1]]; return c; }
    inline int colAtPark(int k) const { return (int)(colK[k] >> wr[rk[k]] & 1); }
    inline int colAtW(int k, int w) const { return (int)(colK[k] >> w & 1); }
    int fpw[N]; double WFP = 0;  // 08ya: 待機窓 wr[GS] が窓 w のとき、直し役 (固定した 2 枚) の待機窓の色が合わずに落ちる要求の数 × WFP を目的に足す
    inline double objv() const { double v = sumC + KAP * expo + WMISS * missing + G7::INFC * ordc; if (WFP != 0) v += WFP * fpw[wr[GS]]; return v; }
    inline void fixRank(int g, int r) {
        int w = wr[r];
        int st = stR[g][r], base = pb[g][w];
        const int16_t* TI = SK::tblI + base + st;
        int vi = TI[0]; ccI[g][w] = (int16_t)vi;
        float v = vi == SK::INFI ? G7::INFC : 0.5f * (float)vi;
        sumC += v - cc[g][w]; cc[g][w] = v;
        for (int x = 0; x < MB; x++) {
            // 桁 d が 0/1/2 のとき、Ar は d→(1,0,0)、Br は d→(2,2,1) の状態の値との差。分岐なしで: 係数 cA = (1,-1,-2), cB = (2,1,-1)
            int d = dig[st][x], px = SK::pw3[x];
            int cA = 1 - 2 * d + (d == 2), cB = 2 - d - (d == 2);
            AB[g][x][r][0] = (int16_t)(TI[cA * px] - vi); AB[g][x][r][1] = (int16_t)(TI[cB * px] - vi);
        }
    }
    static inline int rangeSum(const int16_t (*A)[2], int a, int b) {  // A[a..b-1][0]
        int s0 = 0, s1 = 0, r = a;
        for (; r + 2 <= b; r += 2) { s0 += A[r][0]; s1 += A[r + 1][0]; }
        if (r < b) s0 += A[r][0];
        return s0 + s1;
    }
    inline void memRm(int r, int k) {
        uint8_t* v = memP(r); int& n = memC(r);
        for (int i = 0; i < n; i++) if (v[i] == k) { v[i] = v[n - 1]; n--; break; }
    }
    inline void memPush(int r, int k) { int& n = memC(r); memP(r)[n++] = (uint8_t)k; }
    void moveRank(int k, int nr) {
        int g = k / MB, r0 = rk[k], wk = wP[k];
        ordc -= ordB(g);
        expo -= expoR(r0) + (nr != r0 ? expoR(nr) : 0);
        missing -= missR(r0) + (nr != r0 ? missR(nr) : 0);
        cntW[r0][wk]--; hasC[r0][colAtPark(k)]--; cntWC[r0][wk][colAtPark(k)]--;
        memRm(r0, k);
        rk[k] = nr; memPush(nr, k);
        cntW[nr][wk]++; hasC[nr][colAtPark(k)]++; cntWC[nr][wk][colAtPark(k)]++;
        if (KADJ != 0) { fixAdj(r0); fixAdj(nr); }
        {
            int x = k % MB, lo2 = min(r0, nr), hi2 = max(r0, nr);
            for (int r = lo2; r <= hi2; r++) stR[g][r] += (int16_t)(SK::pw3[x] * (sOf(nr, r) - sOf(r0, r)));
        }
        expo += expoR(r0) + (nr != r0 ? expoR(nr) : 0);
        missing += missR(r0) + (nr != r0 ? missR(nr) : 0);
        ordc += ordB(g);
        if (--cntRB[r0][g] == 0) blkM[r0] &= ~(1u << g);
        if (cntRB[nr][g]++ == 0) blkM[nr] |= 1u << g;
        int lo = min(r0, nr), hi = max(r0, nr);
        for (int r = lo; r <= hi; r++) fixRank(g, r);
    }
    inline double deltaMove(int k, int nr) const {
        int g = k / MB, r0 = rk[k], x = k % MB;
        int lo = min(r0, nr), hi = max(r0, nr);
        int o0 = 0, o1 = 0;
        for (int i = 0; i < 2; i++) {  // 相手は 0〜2 枚。いないときは番兵 rk[NPp] を見る (分岐の予測外れを避ける)
            int p = partIS[shpB[g]][x][i]; int ry = rk[p >= 0 ? MB * g + p : NPp]; o0 += ry == r0; o1 += ry == nr;
        }
        int di = rangeSum(AB[g][x], lo + 1, hi) + AB[g][x][nr][1] + AB[g][x][r0][nr > r0 ? 1 : 0];
        return UNI * di + G7::INFC * (o1 - o0);
    }
    inline double deltaSwapWin(int a, int b2, double curv0 = 0, double thr0 = 1e300) {
        int wa = wr[a], wb = wr[b2];
        uint32_t m = 0;
        for (int r = a; r <= b2; r++) m |= blkM[r];
        int di = 0;
        while (m) {
            int g = __builtin_ctz(m); m &= m - 1;
            di += SK::tblI[pb[g][wa] + stR[g][b2]] + SK::tblI[pb[g][wb] + stR[g][a]] - ccI[g][wa] - ccI[g][wb];
        }
        double d = UNI * di;
        int m0 = missR(a) + missR(b2);
        // 区間の紙の色を窓 wa, wb で数える (08s は小さな配列 h を 1 枚ずつ増減していた。値は同じ)
        int a1a = 0, a1b = 0, b1a = 0, b1b = 0;
        const int na = memC(a), nb = memC(b2);
        int ta[4][2] = {}, tb[4][2] = {};  // 08yl: 入れ替えた後の区間の (重さ × 取っ手のビットの色) の枚数
        if (KADJ != 0) {
            { const uint8_t* v = memP(a); for (int i = 0; i < na; i++) { u64 c = colK[v[i]]; int ca = (int)(c >> wa & 1), cb = (int)(c >> wb & 1); a1a += ca; a1b += cb; ta[wP[v[i]]][cb]++; } }
            { const uint8_t* v = memP(b2); for (int i = 0; i < nb; i++) { u64 c = colK[v[i]]; int ca = (int)(c >> wa & 1), cb = (int)(c >> wb & 1); b1a += ca; b1b += cb; tb[wP[v[i]]][ca]++; } }
        } else {
        { const uint8_t* v = memP(a); for (int i = 0; i < na; i++) { u64 c = colK[v[i]]; a1a += (int)(c >> wa & 1); a1b += (int)(c >> wb & 1); } }
        { const uint8_t* v = memP(b2); for (int i = 0; i < nb; i++) { u64 c = colK[v[i]]; b1a += (int)(c >> wa & 1); b1b += (int)(c >> wb & 1); } }
        }
        int h00 = hasC[a][0] - (na - a1a) + (na - a1b), h01 = hasC[a][1] - a1a + a1b;
        int h10 = hasC[b2][0] - (nb - b1b) + (nb - b1a), h11 = hasC[b2][1] - b1b + b1a;
        int m1 = (h00 == 0) + (h01 == 0) + (h10 == 0) + (h11 == 0);
        if (WFP != 0 && a == GS) d += WFP * (fpw[wb] - fpw[wa]);
        if (KADJ != 0) {  // 08yl: 窓を入れ替えると、両方の区間の紙の取っ手のビットの色が変わる
            const double base = d + WMISS * (m1 - m0) - KAP * (adjR(a) + adjR(b2));
            if (curv0 + base > thr0) return base;  // 手直しの費用は 0 以上: これで捨てられるなら数えない
            return base + KAP * KADJ * (adjC(ta) + adjC(tb));
        }
        return d + WMISS * (m1 - m0);
    }
    void swapWin(int a, int b2) {
        int wa = wr[a], wb = wr[b2];
        missing -= missR(a) + missR(b2);
        expo -= adjR(a) + adjR(b2);  // 08yl
        { const uint8_t* v = memP(a); int n = memC(a); for (int i = 0; i < n; i++) cntWC[a][wP[v[i]]][colAtPark(v[i])]--; }
        { const uint8_t* v = memP(b2); int n = memC(b2); for (int i = 0; i < n; i++) cntWC[b2][wP[v[i]]][colAtPark(v[i])]--; }
        { const uint8_t* v = memP(a); int n = memC(a); for (int i = 0; i < n; i++) hasC[a][colAtPark(v[i])]--; }
        { const uint8_t* v = memP(b2); int n = memC(b2); for (int i = 0; i < n; i++) hasC[b2][colAtPark(v[i])]--; }
        swap(wr[a], wr[b2]); rw[wa] = b2; rw[wb] = a;
        { const uint8_t* v = memP(a); int n = memC(a); for (int i = 0; i < n; i++) hasC[a][colAtPark(v[i])]++; }
        { const uint8_t* v = memP(b2); int n = memC(b2); for (int i = 0; i < n; i++) hasC[b2][colAtPark(v[i])]++; }
        missing += missR(a) + missR(b2);
        { const uint8_t* v = memP(a); int n = memC(a); for (int i = 0; i < n; i++) cntWC[a][wP[v[i]]][colAtPark(v[i])]++; }
        { const uint8_t* v = memP(b2); int n = memC(b2); for (int i = 0; i < n; i++) cntWC[b2][wP[v[i]]][colAtPark(v[i])]++; }
        if (KADJ != 0) { fixAdj(a); fixAdj(b2); }
        expo += adjR(a) + adjR(b2);  // 08yl
        uint32_t m = 0;
        for (int r = a; r <= b2; r++) m |= blkM[r];
        for (uint32_t m2 = m; m2; m2 &= m2 - 1) { int g = __builtin_ctz(m2); fixRank(g, a); fixRank(g, b2); }
        for (uint32_t m2 = ~m; m2; m2 &= m2 - 1) {
            int g = __builtin_ctz(m2);
            for (int x = 0; x < MB; x++) { uint32_t ta, tb; memcpy(&ta, AB[g][x][a], 4); memcpy(&tb, AB[g][x][b2], 4); memcpy(AB[g][x][a], &tb, 4); memcpy(AB[g][x][b2], &ta, 4); }
        }
    }
    inline double deltaIvs(int a) const {
        int wa = wr[a], wb = wr[a + 1];
        uint32_t m = blkM[a] | blkM[a + 1];
        int di = 0;
        while (m) {
            int g = __builtin_ctz(m); m &= m - 1;
            // sB = 0 なら表の値 = ccI[g][wa] で差は 0 (sA も同じ)。分岐をなくして常に引く (値は 08s と同じ)
            int sA = twoS[stR[g][a]], sB = twoS[stR[g][a + 1]];
            di += SK::tblI[pb[g][wa] + stR[g][a] - sB] - ccI[g][wa];
            di += SK::tblI[pb[g][wb] + stR[g][a + 1] + sA] - ccI[g][wb];
        }
        return UNI * di;
    }
    void applyIvs(int a) {
        int b = a + 1;
        uint32_t m = blkM[a] | blkM[b];
        while (m) {
            int g = __builtin_ctz(m); m &= m - 1;
            int sA = twoS[stR[g][a]], sB = twoS[stR[g][b]];
            int16_t oa = stR[g][a], ob = stR[g][b];
            stR[g][a] = (int16_t)(ob + sA); stR[g][b] = (int16_t)(oa - sB);
        }
        int wa = wr[a], wb = wr[b];
        swap(wr[a], wr[b]); rw[wa] = b; rw[wb] = a;
        { const uint8_t* v = memP(a); int n = memC(a); for (int i = 0; i < n; i++) rk[v[i]] = b; }
        { const uint8_t* v = memP(b); int n = memC(b); for (int i = 0; i < n; i++) rk[v[i]] = a; }
        swap(memRow[a], memRow[b]);
        for (int i = 0; i < 4; i++) swap(cntW[a][i], cntW[b][i]);
        for (int i = 0; i < 2; i++) swap(hasC[a][i], hasC[b][i]);
        for (int i = 0; i < 4; i++) for (int j = 0; j < 2; j++) swap(cntWC[a][i][j], cntWC[b][i][j]);
        swap(adjCur[a], adjCur[b]);  // 08yl
        for (int g = 0; g < 32; g++) swap(cntRB[a][g], cntRB[b][g]);
        swap(blkM[a], blkM[b]);
        // ブロックの順番は結果に影響しない (sumC の足し算は 0.5 の倍数で正確)。ビット集合をたどり、予測の外れる分岐を避ける
        uint32_t mm = blkM[a] | blkM[b];
        for (uint32_t m2 = mm; m2; m2 &= m2 - 1) { int g = __builtin_ctz(m2); fixRank(g, a); fixRank(g, b); }
        for (uint32_t m2 = ~mm; m2; m2 &= m2 - 1) {
            int g = __builtin_ctz(m2);
            for (int x = 0; x < MB; x++) {  // 隣り合う 2 つの int16 の入れ替え = 32bit の回転
                u64 t; memcpy(&t, AB[g][x][a], 8); t = (t >> 32) | (t << 32); memcpy(AB[g][x][a], &t, 8);
            }
        }
    }
    // ループ本体。乱数の呼び方は designSkew の中のループ (SKFAST=1, TSW=0) と同じ
    template <class RNG>
    void run(RNG& rgo, bool DTIME, long long IT2, double T0, double T1, double SATL, double tP0, double tP1, int PSW, int FARW, int IVS, int SKBENCH) {
        auto since0 = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - PROG_T0).count(); };
        RNG rg = rgo;  // 手元に写す (レジスタに載せる)
        long long it = this->it; double curv = this->curv, temp = this->temp;
#define RNGF(n) ((int)(((u64)rg.u32() * (unsigned)(n)) >> 32))
        for (; DTIME || it < IT2; it++) {
            if ((it & 1023) == 0) {
                if (DTIME) {
                    double prog = (since0() - tP0) / (tP1 - tP0);
                    if (prog >= 1) break;
                    temp = T0 * pow(T1 / T0, prog);
                } else {
                    temp = T0 * pow(T1 / T0, (double)it / IT2);
                    if (since0() > SATL) break;
                }
            }
            unsigned rr = rg.u32() & 31;
            double thr = curv - temp * logT4[rg.u32() & 4095];
            if (SKBENCH) thr = -1e18;
            if (IVS && (int)(rg.u32() & 31) < IVS) {
                int a = GS + RNGF(DEEPN - 1);
                if (pinIvs && a == GS) continue;
                double nv = curv + deltaIvs(a);
                ivsTry++;
                if (nv <= thr) { applyIvs(a); curv = objv(); ivsAcc++; }
                continue;
            }
            if ((int)rr < PSW) {
                int a = GS + RNGF(DEEPN), b2;
                if ((rg.u32() & 3) >= (unsigned)FARW) { b2 = a + 1 + rg.u32() % 5; if (b2 >= N) continue; } else { b2 = GS + RNGF(DEEPN); if (b2 == a) continue; }
                if (a > b2) swap(a, b2);
                double nv = curv + deltaSwapWin(a, b2, curv, thr);
                acS[0][0]++;
                if (nv <= thr) { swapWin(a, b2); curv = objv(); acS[0][1]++; }
            } else if (rr & 1) {
                int k = RNGF(NPp), r0 = rk[k];
                int nr = (rg.u32() & 1) ? GS + (int)(RNGF(DEEPN)) : r0 + (int)(rg.u32() % 7) - 3;
                if (nr < GS || nr >= N || nr == r0) continue;
                if (pinM[k]) continue;
                int wk = wP[k];
                int c0 = colAtPark(k), c1 = colAtW(k, wr[nr]);
                const int* q0 = cntW[r0]; const int* q1 = cntW[nr];
                double e0 = ev(q0[3], q0[2], q0[1]) + ev(q1[3], q1[2], q1[1]);
                double e1 = ev(q0[3] - (wk == 3), q0[2] - (wk == 2), q0[1] - (wk == 1)) + ev(q1[3] + (wk == 3), q1[2] + (wk == 2), q1[1] + (wk == 1));
                int h00 = hasC[r0][0] - (c0 == 0), h01 = hasC[r0][1] - (c0 == 1);
                int h10 = hasC[nr][0] + (c1 == 0), h11 = hasC[nr][1] + (c1 == 1);
                int dmiss = (h00 == 0) + (h01 == 0) + (h10 == 0) + (h11 == 0) - missR(r0) - missR(nr);
                double nv = curv + deltaMove(k, nr) + KAP * (e1 - e0) + WMISS * dmiss;
                if (KADJ != 0) { nv -= KAP * (adjR(r0) + adjR(nr)); if (nv <= thr) nv += KAP * (adjR1(r0, wk, c0, -1) + adjR1(nr, wk, c1, +1)); }  // 08yl: 手直しの費用は 0 以上なので、下限で捨てられる手は数えない
                acS[1][0]++; acS[3][0] += abs(nr - r0);
                if (nv <= thr) { moveRank(k, nr); curv = objv(); acS[1][1]++; }
            } else {
                int k1 = RNGF(NPp), k2 = RNGF(NPp);
                int r1 = rk[k1], r2 = rk[k2];
                if (r1 == r2) continue;
                if (pinM[k1] | pinM[k2]) continue;
                int w1 = wP[k1], w2 = wP[k2];
                if (k1 / MB == k2 / MB) {
                    const int g = k1 / MB, x1 = k1 % MB, x2 = k2 % MB;
                    const int dpw = SK::pw3[x1] - SK::pw3[x2];
                    const int lo = min(r1, r2), hi = max(r1, r2);
                    int di = 0;
                    for (int r = lo; r <= hi; r++) {
                        int w = wr[r];
                        int st = stR[g][r] + dpw * (sOf(r2, r) - sOf(r1, r));
                        di += SK::tblI[pb[g][w] + st] - ccI[g][w];
                    }
                    double de = 0;
                    if (KADJ != 0) {  // 08yl: 色つきの手直しの費用も (重さが同じでも色が変わる)
                        int ca1 = colAtPark(k1), ca2 = colAtPark(k2), cb1 = colAtW(k1, wr[r2]), cb2 = colAtW(k2, wr[r1]);
                        double e0 = expoRf(r1) + expoRf(r2);
                        cntW[r1][w1]--; cntW[r1][w2]++; cntW[r2][w2]--; cntW[r2][w1]++;
                        cntWC[r1][w1][ca1]--; cntWC[r1][w2][cb2]++; cntWC[r2][w2][ca2]--; cntWC[r2][w1][cb1]++;
                        double e1 = expoRfBase(r1) + expoRfBase(r2) + KADJ * (adjC(cntWC[r1]) + adjC(cntWC[r2]));
                        cntW[r1][w1]++; cntW[r1][w2]--; cntW[r2][w2]++; cntW[r2][w1]--;
                        cntWC[r1][w1][ca1]++; cntWC[r1][w2][cb2]--; cntWC[r2][w2][ca2]++; cntWC[r2][w1][cb1]--;
                        de = e1 - e0;
                    } else if (w1 != w2) {
                        double e0 = expoRf(r1) + expoRf(r2);
                        cntW[r1][w1]--; cntW[r1][w2]++; cntW[r2][w2]--; cntW[r2][w1]++;
                        double e1 = expoRf(r1) + expoRf(r2);
                        cntW[r1][w1]++; cntW[r1][w2]--; cntW[r2][w2]++; cntW[r2][w1]--;
                        de = e1 - e0;
                    }
                    int ca1 = colAtPark(k1), ca2 = colAtPark(k2), cb1 = colAtW(k1, wr[r2]), cb2 = colAtW(k2, wr[r1]);
                    int h10 = hasC[r1][0] - (ca1 == 0) + (cb2 == 0), h11 = hasC[r1][1] - (ca1 == 1) + (cb2 == 1);
                    int h20 = hasC[r2][0] - (ca2 == 0) + (cb1 == 0), h21 = hasC[r2][1] - (ca2 == 1) + (cb1 == 1);
                    int dmiss = (h10 == 0) + (h11 == 0) + (h20 == 0) + (h21 == 0) - missR(r1) - missR(r2);
                    int ob0 = ordB(g); rk[k1] = r2; rk[k2] = r1; int ob1 = ordB(g); rk[k1] = r1; rk[k2] = r2;
                    double sumC2 = sumC + UNI * di, expo2 = expo + de;
                    int miss2 = missing + dmiss, ordc2 = ordc + ob1 - ob0;
                    double nv = sumC2 + KAP * expo2 + WMISS * miss2 + G7::INFC * ordc2;
                    if (nv <= thr) { moveRank(k1, r2); moveRank(k2, r1); curv = objv(); }
                    else {
                        memRm(r1, k1); memPush(r2, k1);
                        memRm(r2, k2); memPush(r1, k2);
                        memRm(r1, k2); memPush(r2, k2);
                        memRm(r2, k1); memPush(r1, k1);
                    }
                    continue;
                }
                const int* q1 = cntW[r1]; const int* q2 = cntW[r2];
                const int d3 = (w2 == 3) - (w1 == 3), d2 = (w2 == 2) - (w1 == 2), d1 = (w2 == 1) - (w1 == 1);
                double e0 = ev(q1[3], q1[2], q1[1]) + ev(q2[3], q2[2], q2[1]);
                double e1 = ev(q1[3] + d3, q1[2] + d2, q1[1] + d1) + ev(q2[3] - d3, q2[2] - d2, q2[1] - d1);
                int ca1 = colAtPark(k1), ca2 = colAtPark(k2), cb1 = colAtW(k1, wr[r2]), cb2 = colAtW(k2, wr[r1]);
                int h10 = hasC[r1][0] - (ca1 == 0) + (cb2 == 0), h11 = hasC[r1][1] - (ca1 == 1) + (cb2 == 1);
                int h20 = hasC[r2][0] - (ca2 == 0) + (cb1 == 0), h21 = hasC[r2][1] - (ca2 == 1) + (cb1 == 1);
                int dmiss = (h10 == 0) + (h11 == 0) + (h20 == 0) + (h21 == 0) - missR(r1) - missR(r2);
                double nv = curv + deltaMove(k1, r2) + deltaMove(k2, r1) + KAP * (e1 - e0) + WMISS * dmiss;
                if (KADJ != 0) { nv -= KAP * (adjR(r1) + adjR(r2)); if (nv <= thr) nv += KAP * (adjR2(r1, w1, ca1, -1, w2, cb2, +1) + adjR2(r2, w2, ca2, -1, w1, cb1, +1)); }  // 08yl
                acS[2][0]++;
                if (nv <= thr) { moveRank(k1, r2); moveRank(k2, r1); curv = objv(); acS[2][1]++; }
            }
        }
#undef RNGF
        rgo = rg; this->it = it; this->curv = curv; this->temp = temp;
    }
};

// 08t: 組分けの焼きなましの本体 (既定の設定: SKFAST=1, G=32, 目標 256 個, NNK <= 16 のとき)。
//   designSkew の中のループ (GFAST の版) と 1 対 1 で同じ処理。状態を固定長の配列にまとめて別の関数で回す
struct GroupFast {
    static const int G = 32, TB = 8, P = 256, NNKM = 16;
    int N, GS, WSH2, NNP, NNK, GPS, SHSW, npsel, psel[10];
    double WSH, WSH0, WSHP, T0g, T1g, Tt;
    u64 SH;
    alignas(64) u64 bmk[G][TB];
    int grp[G][TB], gcI[G], posB[P], posR[P], NNL[P][NNKM];
    const float* logU;
    long long itG, nnTry, nnAcc, gpsTry, gpsAcc;
    inline int gcostI(const u64* x) const {  // designSkew の gcostI と同じ
        u64 D1 = ~(x[3] ^ x[4]), E1 = ~(x[5] ^ x[6]);
        u64 nA = ~((D1 | ~(x[0] ^ x[3])) & (E1 | ~(x[0] ^ x[5])));
        u64 nB = ~(D1 | ~(x[1] ^ x[4]));
        u64 nC = ~(E1 | ~(x[2] ^ x[6]));
        u64 nSH = ~SH;
        return __builtin_popcountll(nA & nSH) + __builtin_popcountll(nA & ~D1 & nSH) + __builtin_popcountll(nA & ~E1 & nSH)
             + 2 * (__builtin_popcountll(nB & nSH) + __builtin_popcountll(nC & nSH)) + WSH2 * __builtin_popcountll((nA | nB | nC) & SH);
    }
    template <class RNG>
    void run(RNG& rgo, bool DTIME, long long IT1, double tG0, double tG1) {
        static const int PARTN[8] = {2, 1, 1, 2, 2, 2, 2, 0};
        static const int PARTL[8][2] = {{3, 5}, {4, -1}, {6, -1}, {4, 0}, {3, 1}, {6, 0}, {5, 2}, {-1, -1}};
        static const int PSET[10][4] = {{3, 4, -1, -1}, {5, 6, -1, -1}, {1, 4, -1, -1}, {2, 6, -1, -1}, {0, 3, 5, -1}, {1, 3, 4, -1},
                                        {2, 5, 6, -1}, {0, 1, 3, 4}, {0, 2, 5, 6}, {0, 3, -1, -1}};
        auto since0 = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - PROG_T0).count(); };
        RNG rg = rgo;
        double Tt = this->Tt;
        for (long long it = 0; DTIME || it < IT1; it++) {
            if ((it & 255) == 0) {
                double prog;
                if (DTIME) { prog = (since0() - tG0) / (tG1 - tG0); if (prog >= 1) break; }
                else prog = (double)it / IT1;
                Tt = T0g * pow(T1g / T0g, prog);
                if (WSH0 > 0) {
                    double wc = prog >= WSHP ? WSH : WSH0 * pow(WSH / WSH0, prog / WSHP);
                    int w2 = (int)lround(2 * wc);
                    if (w2 != WSH2) { WSH2 = w2; for (int x = 0; x < G; x++) gcI[x] = gcostI(bmk[x]); }
                }
            }
            itG = it;
            if (GS > 0 && GS < N && (int)(rg.u32() & 1023) < SHSW) {
                int i = rg.u32() % N, j = rg.u32() % N;
                if (((SH >> i) & 1) == ((SH >> j) & 1)) continue;
                u64 old = SH; SH ^= (1ULL << i) | (1ULL << j);
                int ngI[G]; int ntI = 0, totI = 0;
                for (int x = 0; x < G; x++) { ngI[x] = gcostI(bmk[x]); ntI += ngI[x]; totI += gcI[x]; }
                if (ntI <= totI || exp(0.5 * (totI - ntI) / Tt) > rg.d01()) { for (int x = 0; x < G; x++) gcI[x] = ngI[x]; } else SH = old;
                continue;
            }
            if (GPS && (int)(rg.u32() & 31) < GPS) {
                int a = (int)(((u64)rg.u32() * (unsigned)G) >> 32), b2 = (int)(((u64)rg.u32() * (unsigned)G) >> 32);
                if (a == b2) continue;
                const int* ps = PSET[psel[(((u64)rg.u32() * (unsigned)npsel) >> 32)]];
                for (int i = 0; i < 4 && ps[i] >= 0; i++) swap(bmk[a][ps[i]], bmk[b2][ps[i]]);
                int na = gcostI(bmk[a]), nb = gcostI(bmk[b2]);
                int d = na + nb - gcI[a] - gcI[b2];
                gpsTry++;
                if (d <= 0 || 0.5 * d < Tt * logU[rg.u32() & 4095]) { gcI[a] = na; gcI[b2] = nb; for (int i = 0; i < 4 && ps[i] >= 0; i++) { swap(grp[a][ps[i]], grp[b2][ps[i]]); posB[grp[a][ps[i]]] = a; posB[grp[b2][ps[i]]] = b2; } gpsAcc++; }
                else for (int i = 0; i < 4 && ps[i] >= 0; i++) swap(bmk[a][ps[i]], bmk[b2][ps[i]]);
                continue;
            }
            int nnA = -1, nnR = -1, nnB = -1, nnQ = -1;
            if (NNP && (int)(rg.u32() & 31) < NNP) {
                int a = (int)(((u64)rg.u32() * (unsigned)G) >> 32);
                unsigned rq = rg.u32();
                int r = rq % 7;
                int p = PARTL[r][PARTN[r] == 2 ? (rq >> 8) & 1 : 0];
                int y = grp[a][p];
                int x = NNL[y][((u64)rg.u32() * (unsigned)NNK) >> 32];
                if (posB[x] == a && posR[x] == r) continue;
                nnA = a; nnR = r; nnB = posB[x]; nnQ = posR[x]; nnTry++;
            }
            int a = (int)(((u64)rg.u32() * (unsigned)G) >> 32), b2 = (int)(((u64)rg.u32() * (unsigned)G) >> 32);
            unsigned rq = rg.u32();
            int r = rq & 7, q = (rq >> 3) & 7;
            if (nnA >= 0) { a = nnA; r = nnR; b2 = nnB; q = nnQ; }
            if (a == b2 && r == q) continue;
            swap(bmk[a][r], bmk[b2][q]);
            int na = gcostI(bmk[a]), nb = a == b2 ? na : gcostI(bmk[b2]);
            int d = na + (a == b2 ? 0 : nb) - gcI[a] - (a == b2 ? 0 : gcI[b2]);
            if (d <= 0 || 0.5 * d < Tt * logU[rg.u32() & 4095]) { gcI[a] = na; if (a != b2) gcI[b2] = nb; swap(grp[a][r], grp[b2][q]); posB[grp[a][r]] = a; posR[grp[a][r]] = r; posB[grp[b2][q]] = b2; posR[grp[b2][q]] = q; if (nnA >= 0) nnAcc++; }
            else swap(bmk[a][r], bmk[b2][q]);
        }
        rgo = rg; this->Tt = Tt;
    }
    // ---- 08ya (N5x1): 直し役の 2 枚を組分けで決める ----
    //   直し役の紙 = ブロック fxg0 の D (色は t3、浅い窓 w で色を持つのは t3 == t4 のとき) と、ブロック fxg1 の E (色は t5、t5 == t6 のとき)。
    //   駐車ではこの 2 枚を rank GS (一番浅い待機窓) に固定するので、組分けでもこの 2 枚は深い窓で使えないとみなす (P, Q を深い窓で 1 に)。
    //   罰: 浅い穴を持つ目標のうち、直し役の 2 枚のどちらも「その目標の浅い穴全部に正しい色を持つ」にならないもの 1 つにつき WF2
    //   (gcostI と同じ単位 = 覆えない目標 1 個)。設計の検査 (shxFails) の要求と同じ形 (待機窓の色の条件は駐車で決まるので数えない)
    int FXON = 0, WF2 = 0, fxg0 = 0, fxg1 = 1;
    // 08yh: 浅い穴を直せる直し役が 2 枚のうち片方だけの目標への罰 (gcostI の単位 = 覆えない (目標, 窓) 1 個)。
    //   sW1D = D では直せず E だけが直せる目標 1 つにつき、sW1E = E では直せず D だけが直せる目標 1 つにつき。0, 0 なら 08ye と同じ。
    //   run4 (penX / penS) の道だけで使う (遅い版 run3 の gcX では使わない)
    //   08yh の既定: sW1D = 2, sW1E = 0 (AHC_FXW1D / AHC_FXW1E)。あわせて浅い窓の数 GS の既定 18 → 20 (AHC_GS)、直せない目標の罰 WF2 の既定 2 → 4 (AHC_FXW)
    static inline int sW1D = 0, sW1E = 0;
    u64 fxM[4];  // [0] D が色 0 を出せない浅い窓, [1] D が色 1 を出せない浅い窓, [2] E が色 0, [3] E が色 1
    long long fxFull = 0;
    inline void fxMk(u64 SHl, u64* m) const {
        const u64* d = bmk[fxg0]; const u64* e = bmk[fxg1];
        u64 SD = SHl & ~(d[3] ^ d[4]), cD = d[3];
        u64 SE = SHl & ~(e[5] ^ e[6]), cE = e[5];
        m[0] = SHl & ~(SD & ~cD); m[1] = SHl & ~(SD & cD); m[2] = SHl & ~(SE & ~cE); m[3] = SHl & ~(SE & cE);
    }
    // 直し役のいない目標の数 (ブロック g、浅い窓だけ)
    inline int fxFails(const u64* x, u64 SHl, const u64* M, u64 nA, u64 nB, u64 nC, u64 P, u64 Q) const {
        u64 hA = nA & SHl, hB = nB & SHl, hC = nC & SHl;
        if (!(hA | hB | hC)) return 0;
        const u64 D0 = M[0], DX = M[0] ^ M[1], E0 = M[2], EX = M[2] ^ M[3];
        auto fl = [&](u64 h, u64 xc) { return (int)(((h & (D0 ^ (xc & DX))) != 0) & ((h & (E0 ^ (xc & EX))) != 0)); };
        return fl(hA, x[0]) + fl(hA & P, x[3]) + fl(hA & Q, x[5]) + fl(hB, x[1]) + fl(hB, x[4]) + fl(hC, x[2]) + fl(hC, x[6]);
    }
    inline int gcX(int g, const u64* x, u64 SHl, int W2, const u64* M, int wf2) const {
        const u64 nSH = ~SHl;
        u64 P = x[3] ^ x[4], Q = x[5] ^ x[6], U = x[0] ^ x[3], V = x[0] ^ x[5], R1 = x[1] ^ x[4], R2 = x[2] ^ x[6];
        u64 Pp = P | (g == fxg0 ? nSH : 0), Qp = Q | (g == fxg1 ? nSH : 0);
        u64 nA = (Pp & U) | (Qp & V), nB = Pp & R1, nC = Qp & R2;
        u64 F = nA & nSH;
        int c = __builtin_popcountll(F) + __builtin_popcountll(F & Pp) + __builtin_popcountll(F & Qp)
              + 2 * (__builtin_popcountll(nB & nSH) + __builtin_popcountll(nC & nSH)) + W2 * __builtin_popcountll((nA | nB | nC) & SHl);
        if (wf2) c += wf2 * fxFails(x, SHl, M, nA, nB, nC, P, Q);
        return c;
    }
    // 罰つきの組分け (run と同じ手の種類・同じ温度の下げ方。費用だけ gcX)。直し役の色が変わる手は全ブロックを計算し直す
    template <class RNG>
    void run3(RNG& rgo, bool DTIME, long long IT1, double tG0, double tG1) {
        static const int PARTN[8] = {2, 1, 1, 2, 2, 2, 2, 0};
        static const int PARTL[8][2] = {{3, 5}, {4, -1}, {6, -1}, {4, 0}, {3, 1}, {6, 0}, {5, 2}, {-1, -1}};
        static const int PSET[10][4] = {{3, 4, -1, -1}, {5, 6, -1, -1}, {1, 4, -1, -1}, {2, 6, -1, -1}, {0, 3, 5, -1}, {1, 3, 4, -1},
                                        {2, 5, 6, -1}, {0, 1, 3, 4}, {0, 2, 5, 6}, {0, 3, -1, -1}};
        auto since0 = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - PROG_T0).count(); };
        RNG rg = rgo;
        double Tt = this->Tt;
        int ngI[G]; u64 nM[4];
        auto allCost = [&](u64 SHl, int W2, const u64* M) { int s = 0; for (int x = 0; x < G; x++) { ngI[x] = gcX(x, bmk[x], SHl, W2, M, WF2); s += ngI[x]; } return s; };
        auto sumI = [&]() { int s = 0; for (int x = 0; x < G; x++) s += gcI[x]; return s; };
        auto sameM = [&]() { return nM[0] == fxM[0] && nM[1] == fxM[1] && nM[2] == fxM[2] && nM[3] == fxM[3]; };
        auto takeM = [&]() { for (int i = 0; i < 4; i++) fxM[i] = nM[i]; };
        fxMk(SH, fxM); allCost(SH, WSH2, fxM); for (int x = 0; x < G; x++) gcI[x] = ngI[x];
        auto isFx = [&](int g) { return g == fxg0 || g == fxg1; };
        for (long long it = 0; DTIME || it < IT1; it++) {
            if ((it & 255) == 0) {
                double prog;
                if (DTIME) { prog = (since0() - tG0) / (tG1 - tG0); if (prog >= 1) break; }
                else prog = (double)it / IT1;
                Tt = T0g * pow(T1g / T0g, prog);
                if (WSH0 > 0) {
                    double wc = prog >= WSHP ? WSH : WSH0 * pow(WSH / WSH0, prog / WSHP);
                    int w2 = (int)lround(2 * wc);
                    if (w2 != WSH2) { WSH2 = w2; allCost(SH, WSH2, fxM); for (int x = 0; x < G; x++) gcI[x] = ngI[x]; }
                }
            }
            itG = it;
            if (GS > 0 && GS < N && (int)(rg.u32() & 1023) < SHSW) {
                int i = rg.u32() % N, j = rg.u32() % N;
                if (((SH >> i) & 1) == ((SH >> j) & 1)) continue;
                u64 old = SH; SH ^= (1ULL << i) | (1ULL << j);
                fxMk(SH, nM);
                int ntI = allCost(SH, WSH2, nM), totI = sumI();
                if (ntI <= totI || exp(0.5 * (totI - ntI) / Tt) > rg.d01()) { for (int x = 0; x < G; x++) gcI[x] = ngI[x]; takeM(); } else SH = old;
                continue;
            }
            if (GPS && (int)(rg.u32() & 31) < GPS) {
                int a = (int)(((u64)rg.u32() * (unsigned)G) >> 32), b2 = (int)(((u64)rg.u32() * (unsigned)G) >> 32);
                if (a == b2) continue;
                const int* ps = PSET[psel[(((u64)rg.u32() * (unsigned)npsel) >> 32)]];
                for (int i = 0; i < 4 && ps[i] >= 0; i++) swap(bmk[a][ps[i]], bmk[b2][ps[i]]);
                bool full = false;
                if (isFx(a) || isFx(b2)) { fxMk(SH, nM); full = !sameM(); }
                int na = 0, nb = 0, d;
                if (full) { d = allCost(SH, WSH2, nM) - sumI(); fxFull++; }
                else { na = gcX(a, bmk[a], SH, WSH2, fxM, WF2); nb = gcX(b2, bmk[b2], SH, WSH2, fxM, WF2); d = na + nb - gcI[a] - gcI[b2]; }
                gpsTry++;
                if (d <= 0 || 0.5 * d < Tt * logU[rg.u32() & 4095]) {
                    if (full) { for (int x = 0; x < G; x++) gcI[x] = ngI[x]; takeM(); } else { gcI[a] = na; gcI[b2] = nb; }
                    for (int i = 0; i < 4 && ps[i] >= 0; i++) { swap(grp[a][ps[i]], grp[b2][ps[i]]); posB[grp[a][ps[i]]] = a; posB[grp[b2][ps[i]]] = b2; }
                    gpsAcc++;
                } else for (int i = 0; i < 4 && ps[i] >= 0; i++) swap(bmk[a][ps[i]], bmk[b2][ps[i]]);
                continue;
            }
            int nnA = -1, nnR = -1, nnB = -1, nnQ = -1;
            if (NNP && (int)(rg.u32() & 31) < NNP) {
                int a = (int)(((u64)rg.u32() * (unsigned)G) >> 32);
                unsigned rq = rg.u32();
                int r = rq % 7;
                int p = PARTL[r][PARTN[r] == 2 ? (rq >> 8) & 1 : 0];
                int y = grp[a][p];
                int x = NNL[y][((u64)rg.u32() * (unsigned)NNK) >> 32];
                if (posB[x] == a && posR[x] == r) continue;
                nnA = a; nnR = r; nnB = posB[x]; nnQ = posR[x]; nnTry++;
            }
            int a = (int)(((u64)rg.u32() * (unsigned)G) >> 32), b2 = (int)(((u64)rg.u32() * (unsigned)G) >> 32);
            unsigned rq = rg.u32();
            int r = rq & 7, q = (rq >> 3) & 7;
            if (nnA >= 0) { a = nnA; r = nnR; b2 = nnB; q = nnQ; }
            if (a == b2 && r == q) continue;
            swap(bmk[a][r], bmk[b2][q]);
            bool full = false;
            if (isFx(a) || isFx(b2)) { fxMk(SH, nM); full = !sameM(); }
            int na = 0, nb = 0, d;
            if (full) { d = allCost(SH, WSH2, nM) - sumI(); fxFull++; }
            else { na = gcX(a, bmk[a], SH, WSH2, fxM, WF2); nb = a == b2 ? na : gcX(b2, bmk[b2], SH, WSH2, fxM, WF2); d = na + (a == b2 ? 0 : nb) - gcI[a] - (a == b2 ? 0 : gcI[b2]); }
            if (d <= 0 || 0.5 * d < Tt * logU[rg.u32() & 4095]) {
                if (full) { for (int x = 0; x < G; x++) gcI[x] = ngI[x]; takeM(); } else { gcI[a] = na; if (a != b2) gcI[b2] = nb; }
                swap(grp[a][r], grp[b2][q]); posB[grp[a][r]] = a; posR[grp[a][r]] = r; posB[grp[b2][q]] = b2; posR[grp[b2][q]] = q; if (nnA >= 0) nnAcc++;
            }
            else swap(bmk[a][r], bmk[b2][q]);
        }
        rgo = rg; this->Tt = Tt;
    }
    // 終わりの状態の、組分けの模型での直し役のいない目標の数
    int fxCount() const {
        int s = 0;
        if (SHAPED) { for (int g = 0; g < G; g++) s += penOfS(bmk[g], g, SH, fxM, 1); return s; }  // 08yd: 形つき (run4 の後、PR と PMK が残っている)
        for (int g = 0; g < G; g++) s += gcX(g, bmk[g], SH, WSH2, fxM, 1) - gcX(g, bmk[g], SH, WSH2, fxM, 0);
        return s;
    }
    // 08y: run と 1 対 1 で同じ処理 (同じ乱数の列・同じ判定) を、速く回す版。既定の設定 (N = 64, 0 < GS < N, GPS > 0, NNP > 0) のときだけ使う。
    //   乱数の状態・SH・罰などを局所変数に置き (レジスタに載せる)、256 反復ごとの温度の更新をループの外へ出す。
    //   % 64 は & 63、a == b2 の分岐をなくす、近い手の posB/posR を 1 つの表 posBR に
    static inline int gc7(const u64* x, u64 SH, int W2) {
        u64 D1 = ~(x[3] ^ x[4]), E1 = ~(x[5] ^ x[6]);
        u64 nA = ~((D1 | ~(x[0] ^ x[3])) & (E1 | ~(x[0] ^ x[5])));
        u64 nB = ~(D1 | ~(x[1] ^ x[4]));
        u64 nC = ~(E1 | ~(x[2] ^ x[6]));
        u64 nSH = ~SH;
        return __builtin_popcountll(nA & nSH) + __builtin_popcountll(nA & ~D1 & nSH) + __builtin_popcountll(nA & ~E1 & nSH)
             + 2 * (__builtin_popcountll(nB & nSH) + __builtin_popcountll(nC & nSH)) + W2 * __builtin_popcountll((nA | nB | nC) & SH);
    }
    // 08y: 費用は 7 目標そのものでなく、6 つの xor の組 (P = x3^x4, Q = x5^x6, U = x0^x3, V = x0^x5, R1 = x1^x4, R2 = x2^x6) だけで決まる。
    //   nA = (P&U)|(Q&V), nB = P&R1, nC = Q&R2 (gcostI の式を整理したもの、同じ値)。ブロックごとに 6 つの組 PR を持っておき、
    //   役 r の目標を δ だけ変えると、r を含む組だけが δ だけ変わる (表 PATM[r] の 6 ビット)
    static inline int gcP(u64 P, u64 Q, u64 U, u64 V, u64 R1, u64 R2, u64 SH, int W2) {
        u64 nA = (P & U) | (Q & V), nB = P & R1, nC = Q & R2, nSH = ~SH;
        u64 F = nA & nSH;
        return __builtin_popcountll(F) + __builtin_popcountll(F & P) + __builtin_popcountll(F & Q)
             + 2 * (__builtin_popcountll(nB & nSH) + __builtin_popcountll(nC & nSH)) + W2 * __builtin_popcountll((nA | nB | nC) & SH);
    }
    static inline void mkPR(const u64* x, u64* pr) {
        pr[0] = x[3] ^ x[4]; pr[1] = x[5] ^ x[6]; pr[2] = x[0] ^ x[3]; pr[3] = x[0] ^ x[5]; pr[4] = x[1] ^ x[4]; pr[5] = x[2] ^ x[6]; pr[6] = pr[7] = 0;
    }
    inline int gcPR(int g, u64 SHl, int W2) const { const u64* p = PR[g]; return gcP(p[0], p[1], p[2], p[3], p[4], p[5], SHl, W2); }
    int posBR[P];  // (posB << 3) | posR
    int PT2[8][2], PATM[9], NN4[P][4];
    static const int KTN = 128;
    int KT[KTN];  // KT[d] = 「0.5 d < Tt logU[k]」となる k の数 (logU は減っていくので、そうなる k は 0..KT[d]-1)
    alignas(64) u64 PR[G][8], MK[64][8], SMK[10][8];
    // 08yb (N5t): ブロックごとの形 (08x の「組分けだけで形を変える」版を速い版に)。SHAPED = 0 なら 08y と同じ (inner を使う)。
    //   形を使うときは組 PR[g] の 6 番目 (番号 5) を形ごとに変える: S0 は R2 = x2^x6、S1 は R3 = x1^x6 (S1 では C = 役 2 は費用に入らない)。
    //   PR[g][6] は形のマスク m (S1 なら全ビット 1、S0 なら 0)。役 r を変えると変わる組は PATM[r] ^ (D5[r] & m) (役 1, 2 で R5 の有無が入れ替わる)
    //   run2 の中の gcI は S1 への足し SB を除いた値 (形の手の差にだけ足す。入れ替えの手の差では打ち消し合う)。終わりに足して戻す
    //   SHEX = 1: 08x と同じ乱数の順 (形の手の判定に乱数を 1 個使う)。SHEX = 0: 形の手の判定は部品の手の判定と同じ乱数の別のビット (5〜9 ビット目)
    int SHAPED = 0, SHP = 0, SHB1I = 0, SHEX = 0, SHFX = 0;  // SHFX: 形を S0 に固定する先頭のブロックの数 (08yd: N5x1 の直し役のブロック)
    int shp[G]; long long shTry = 0, shAcc = 0;
    int D5[9], PT2X[8][2];
    // 形つきの費用 (2 × gcost、S1 への足しなし)。S0 (m = 0) では gcP と同じ値。
    //   nA = P&U | Q&V ⊆ P∪Q なので、A の項 |F| + |F∩P| + |F∩Q| = 2|F| + |F∩P∩Q| (F = nA の浅くない窓)。
    //   B = P&R1 | Q&R5 (浅くない窓 Bn)。S0: 2|X| + 2|Y| = 2|X∪Y| + 2|X∩Y| (X = P&R1、Y = Q&R2、X∩Y = Bn∩P∩Q∩R1∩R2)。
    //   S1: nB = B (B は D と E の両方の下) で B ⊆ P∪Q なので 2|Bn| + |Bn∩P∩Q|、nC = 0。
    //   → 2|F| + |F∩PQ| + 2|Bn| + c |Bn∩PQ∩(R1&R5 | m)|、c = 2 (S0) / 1 (S1)。浅い窓は nA∪B (S0 の nA∪nB∪nC、S1 の nA∪nB)
    static inline int gcS(u64 P, u64 Q, u64 U, u64 V, u64 R1, u64 R5, u64 m, u64 SH, int W2) {
        const u64 nSH = ~SH;
        const u64 nA = (P & U) | (Q & V), B = (P & R1) | (Q & R5);
        const u64 F = nA & nSH, Bn = B & nSH, PQ = P & Q;
        const u64 Z = Bn & PQ & ((R1 & R5) | m);
        return 2 * (__builtin_popcountll(F) + __builtin_popcountll(Bn)) + __builtin_popcountll(F & PQ)
             + (2 + (int)m) * __builtin_popcountll(Z) + W2 * __builtin_popcountll((nA | B) & SH);
    }
    static inline u64 r5Of(const u64* x, u64 m) { return x[6] ^ (x[2] ^ ((x[1] ^ x[2]) & m)); }
    static inline void mkPRS(const u64* x, u64* pr, u64 m) {
        pr[0] = x[3] ^ x[4]; pr[1] = x[5] ^ x[6]; pr[2] = x[0] ^ x[3]; pr[3] = x[0] ^ x[5]; pr[4] = x[1] ^ x[4]; pr[5] = r5Of(x, m); pr[6] = m; pr[7] = 0;
    }
    inline int gcPRS(int g, u64 SHl, int W2) const { const u64* p = PR[g]; return gcS(p[0], p[1], p[2], p[3], p[4], p[5], p[6], SHl, W2); }
    // 乱数は先に作って表 rb に置く (同じ xorshift の列)。rb[rp] が次に使う値、rb[wp - 1] が作った最後の値、gx はその状態、lastx は最後に使った値。
    //   64 反復ずつ回し、その間は 1 反復に GENK 個ずつ作る (使うのは平均 6.7〜7.1 個、1 反復に最大 10 個、最小 3 個)。
    //   先行 (wp − rp) が 300 未満なら GENK = 7、520 未満なら 6、それ以上なら 3。始めに先行を RBL = 260 以上に足す。
    //   → 先行は常に 44 以上 (1 反復の不足は 10 − GENK まで)、712 未満 (GENK = 3 では増えない)。
    //   rp が 256 以上になったら、残り [rp, wp) を表の先頭へ移す。→ wp は 256 + 712 + 7 × 64 < RBN に収まり、表の端で折り返さない
    static const unsigned RBN = 16384, RBL = 260;  // 08yg: 1536 -> 16384 (innerG は先行を 600 以上に保ち、詰め直しを減らすため表を長く。run2 の使い方は同じ)
    alignas(64) u64 rb[RBN];
    unsigned rp, wp; u64 gx, lastx;
    typedef unsigned __attribute__((may_alias)) ua32;
    inline void rbPrep() {
        if (rp >= 256) { lastx = rb[rp - 1]; memmove(rb, rb + rp, (wp - rp) * sizeof(u64)); wp -= rp; rp = 0; }
        while (wp - rp < RBL) { gx ^= gx << 13; gx ^= gx >> 7; gx ^= gx << 17; rb[wp++] = gx; }
    }
    // 08yg: 乱数の列を nK 歩先へ飛ばす (innerG の鎖 B の始め)。xorshift の 1 歩は GF(2) の線形写像なので、S 歩も線形:
    //   f^S(x) = (x の各ビット b について f^S(1 << b) の xor)。4 ビットずつ 16 枚の表 JT にしておく (S = 256, 192, 64 = 64 反復 × K)
    u64 JT[3][16][16];
    bool jtOK = false;
    static inline u64 xsStep(u64 x, int S) { for (int k = 0; k < S; k++) { x ^= x << 13; x ^= x >> 7; x ^= x << 17; } return x; }
    void mkJT() {
        static const int S[3] = {256, 192, 64};
        for (int t = 0; t < 3; t++) {
            u64 col[64];
            for (int b = 0; b < 64; b++) col[b] = xsStep(1ULL << b, S[t]);
            for (int i = 0; i < 16; i++) for (int v = 0; v < 16; v++) { u64 y = 0; for (int b = 0; b < 4; b++) if (v >> b & 1) y ^= col[4 * i + b]; JT[t][i][v] = y; }
        }
        // 確かめ: 表で飛ばした値が 1 歩ずつ回した値と同じか (違えば innerG を使わない)
        jtOK = true;
        u64 x = 0x9E3779B97F4A7C15ULL;
        for (int k = 0; k < 8 && jtOK; k++) { for (int t = 0; t < 3; t++) jtOK &= jump(t, x) == xsStep(x, S[t]); x = xsStep(x, 7) ^ (x << 1); }
    }
    inline u64 jump(int t, u64 x) const { u64 y = 0; for (int i = 0; i < 16; i++) y ^= JT[t][i][(x >> (4 * i)) & 15]; return y; }
    static inline u64 jumpSlow(u64 x, int S) { return xsStep(x, S); }  // n < 64 のとき (固定反復で IT1 が 64 の倍数でない終わりだけ)
    // rbPrep の innerG 用: 先行を need 以上に。詰め直しは表の後ろに 2048 個の余裕がなくなったときだけ (innerG は 1 回に最大 2 × 64 × 4 = 512 個書く)
    inline void rbPrep2(unsigned need) {
        if (wp + 2048 > RBN && rp > 0) { lastx = rb[rp - 1]; memmove(rb, rb + rp, (wp - rp) * sizeof(u64)); wp -= rp; rp = 0; }
        while (wp - rp < need) { gx ^= gx << 13; gx ^= gx >> 7; gx ^= gx << 17; rb[wp++] = gx; }
    }
    // 浅い窓の手 (まれ)。関数を分けて、本体のループのレジスタを空ける。rb[rp] は浅い窓の手かを決めた乱数の次
    __attribute__((noinline)) void shMove(double Tt) {
        unsigned p = rp;
        int i = (int)(rb[p++] >> 32) & 63, j = (int)(rb[p++] >> 32) & 63;  // % N (N = 64)
        if (((SH >> i) & 1) != ((SH >> j) & 1)) {
            u64 old = SH; SH ^= (1ULL << i) | (1ULL << j);
            int ngI[G]; int ntI = 0, totI = 0;
            for (int g = 0; g < G; g++) { ngI[g] = SHAPED ? gcPRS(g, SH, WSH2) : gcPR(g, SH, WSH2); ntI += ngI[g]; totI += gcI[g]; }
            if (ntI <= totI || exp(0.5 * (totI - ntI) / Tt) > (rb[p++] >> 11) * (1.0 / 9007199254740992.0)) { for (int g = 0; g < G; g++) gcI[g] = ngI[g]; } else SH = old;
        }
        rp = p;
    }
    // n 反復を回す (温度 Tt・罰 WSH2 はこの間一定)。関数の呼び出しを含まないので、状態をレジスタに置ける
    template <int GENK> __attribute__((noinline)) void inner(int n) {
        static const int PSET[10][4] = {{3, 4, -1, -1}, {5, 6, -1, -1}, {1, 4, -1, -1}, {2, 6, -1, -1}, {0, 3, 5, -1}, {1, 3, 4, -1},
                                        {2, 5, 6, -1}, {0, 1, 3, 4}, {0, 2, 5, 6}, {0, 3, -1, -1}};
        const u64* rd = rb + rp; u64* wr = rb + wp; u64 gg = gx;
#define NXH(j) (((const ua32*)rd)[2 * (j) + 1])  // rd[j] の上 32 ビット (= XR64::u32() の値)
        // 受理の判定。d > 0 のときだけ乱数を 1 個使う。分岐にしておく (rd を d に依らせると、次の反復の読みが d の計算を待つ)
#define ACC(d, acc) bool acc = true; if (__builtin_expect((d) > 0, 1)) { asm volatile(""); acc = (int)(NXH(0) & 4095) < KT[(d) < KTN ? (d) : KTN - 1]; rd++; }
        u64 SHl = SH; const int W2 = WSH2;
        const int SHSWl = SHSW, GPSl = GPS, NNPl = NNP, NNKl = NNK, npl = npsel;
        for (int k = 0; k < n; k++) {
#define GEN1(j) (gg ^= gg << 13, gg ^= gg >> 7, gg ^= gg << 17, wr[j] = gg)
            GEN1(0); GEN1(1); GEN1(2);
            if (GENK >= 6) { GEN1(3); GEN1(4); GEN1(5); }
            if (GENK >= 7) GEN1(6);
            wr += GENK;
#undef GEN1
            if ((int)(NXH(0) & 1023) < SHSWl) { rp = (unsigned)(rd - rb) + 1; shMove(Tt); rd = rb + rp; SHl = SH; continue; }
            if ((int)(NXH(1) & 31) < GPSl) {
                int a = (int)(NXH(2) >> 27), b2 = (int)(NXH(3) >> 27);
                if (a == b2) { rd += 4; continue; }
                const int pk = psel[(((u64)NXH(4) * (unsigned)npl) >> 32)];
                rd += 5;
                const u64* SM = SMK[pk];  // 入れ替える役なら全ビット 1
                u64* A = bmk[a]; u64* B = bmk[b2];
                u64 X[8], Y[8];
                for (int i = 0; i < 7; i++) { u64 t = (A[i] ^ B[i]) & SM[i]; X[i] = A[i] ^ t; Y[i] = B[i] ^ t; }
                int na = gcP(X[3] ^ X[4], X[5] ^ X[6], X[0] ^ X[3], X[0] ^ X[5], X[1] ^ X[4], X[2] ^ X[6], SHl, W2);
                int nb = gcP(Y[3] ^ Y[4], Y[5] ^ Y[6], Y[0] ^ Y[3], Y[0] ^ Y[5], Y[1] ^ Y[4], Y[2] ^ Y[6], SHl, W2);
                int d = na + nb - gcI[a] - gcI[b2];
                gpsTry++;
                ACC(d, acc);
                if (acc) {
                    gcI[a] = na; gcI[b2] = nb;
                    const int* ps = PSET[pk];
                    for (int i = 0; i < 4 && ps[i] >= 0; i++) { swap(bmk[a][ps[i]], bmk[b2][ps[i]]); swap(grp[a][ps[i]], grp[b2][ps[i]]); posBR[grp[a][ps[i]]] = a << 3 | ps[i]; posBR[grp[b2][ps[i]]] = b2 << 3 | ps[i]; }
                    mkPR(bmk[a], PR[a]); mkPR(bmk[b2], PR[b2]);
                    gpsAcc++;
                }
                continue;
            }
            int a, b2, r, q; bool nn = false;
            if ((int)(NXH(2) & 31) < NNPl) {
                int a1 = (int)(NXH(3) >> 27);
                unsigned rq = NXH(4);
                int r1 = rq % 7;
                int y = grp[a1][PT2[r1][(rq >> 8) & 1]];
                int xx = NN4[y][((u64)NXH(5) * (unsigned)NNKl) >> 32];
                int br = posBR[xx];
                if (br == (a1 << 3 | r1)) { rd += 6; continue; }
                rd += 9;  // 普通の手の a, b2, rq の 3 個は引いて捨てる
                a = a1; r = r1; b2 = br >> 3; q = br & 7; nn = true; nnTry++;
            } else {
                a = (int)(NXH(3) >> 27); b2 = (int)(NXH(4) >> 27);
                unsigned rq = NXH(5);
                r = rq & 7; q = (rq >> 3) & 7;
                rd += 6;
                if (a == b2 && r == q) continue;
            }
            // 入れ替えた後の 2 ブロックの費用を、メモリに書かずに組 PR の差分で計算する
            const bool same = a == b2;
            const u64 va = bmk[a][r], vb = bmk[b2][q], dl = va ^ vb;
            const int pq = PATM[q], pa = PATM[r] ^ (same ? pq : 0), pb = same ? 0 : pq;
            const u64 *MA = MK[pa], *MB = MK[pb], *PA = PR[a], *PB = PR[b2];
            int na = gcP(PA[0] ^ (dl & MA[0]), PA[1] ^ (dl & MA[1]), PA[2] ^ (dl & MA[2]), PA[3] ^ (dl & MA[3]), PA[4] ^ (dl & MA[4]), PA[5] ^ (dl & MA[5]), SHl, W2);
            int nb = gcP(PB[0] ^ (dl & MB[0]), PB[1] ^ (dl & MB[1]), PB[2] ^ (dl & MB[2]), PB[3] ^ (dl & MB[3]), PB[4] ^ (dl & MB[4]), PB[5] ^ (dl & MB[5]), SHl, W2);
            int d = na - gcI[a] + (same ? 0 : nb - gcI[b2]);
            ACC(d, acc);
            if (acc) {
                gcI[b2] = nb; gcI[a] = na;
                bmk[a][r] = vb; bmk[b2][q] = va;
                for (int j = 0; j < 6; j++) PR[b2][j] ^= dl & MB[j];
                for (int j = 0; j < 6; j++) PR[a][j] ^= dl & MA[j];
                int ya = grp[b2][q], yb = grp[a][r];
                grp[a][r] = ya; grp[b2][q] = yb;
                posBR[ya] = a << 3 | r; posBR[yb] = b2 << 3 | q;
                if (nn) nnAcc++;
            }
        }
#undef ACC
#undef NXH
        rp = (unsigned)(rd - rb); wp = (unsigned)(wr - rb); gx = gg;
    }
    // 08yb: inner の形つき版。EX = 1 なら 08x の designSkew の中のループ (形の手は部品の手の後・近い手の前、判定に乱数 1 個) と同じ乱数の順。
    //   EX = 0 なら形の手の判定に部品の手の判定と同じ乱数の 5〜9 ビット目を使う (乱数を 1 個節約。それ以外の順は EX = 1 から 1 個ずれるだけ)
    template <int GENK, int EX> __attribute__((noinline)) void innerS(int n) {
        static const int PSET[10][4] = {{3, 4, -1, -1}, {5, 6, -1, -1}, {1, 4, -1, -1}, {2, 6, -1, -1}, {0, 3, 5, -1}, {1, 3, 4, -1},
                                        {2, 5, 6, -1}, {0, 1, 3, 4}, {0, 2, 5, 6}, {0, 3, -1, -1}};
        const u64* rd = rb + rp; u64* wr = rb + wp; u64 gg = gx;
#define NXH(j) (((const ua32*)rd)[2 * (j) + 1])
#define ACC(d, acc) bool acc = true; if (__builtin_expect((d) > 0, 1)) { asm volatile(""); acc = (int)(NXH(0) & 4095) < KT[(d) < KTN ? (d) : KTN - 1]; rd++; }
        u64 SHl = SH; const int W2 = WSH2;
        const int SHSWl = SHSW, GPSl = GPS, NNPl = NNP, NNKl = NNK, npl = npsel, SHPl = SHP;
        for (int k = 0; k < n; k++) {
#define GEN1(j) (gg ^= gg << 13, gg ^= gg >> 7, gg ^= gg << 17, wr[j] = gg)
            GEN1(0); GEN1(1); GEN1(2);
            if (GENK >= 6) { GEN1(3); GEN1(4); GEN1(5); }
            if (GENK >= 7) GEN1(6);
            if (GENK >= 8) GEN1(7);
            if (GENK >= 9) GEN1(8);
            wr += GENK;
#undef GEN1
            if ((int)(NXH(0) & 1023) < SHSWl) { rp = (unsigned)(rd - rb) + 1; shMove(Tt); rd = rb + rp; SHl = SH; continue; }
            if ((int)(NXH(1) & 31) < GPSl) {
                int a = (int)(NXH(2) >> 27), b2 = (int)(NXH(3) >> 27);
                if (a == b2) { rd += 4; continue; }
                const int pk = psel[(((u64)NXH(4) * (unsigned)npl) >> 32)];
                rd += 5;
                const u64* SM = SMK[pk];
                u64* A = bmk[a]; u64* B = bmk[b2];
                const u64 ma = PR[a][6], mb = PR[b2][6];
                u64 X[8], Y[8];
                for (int i = 0; i < 7; i++) { u64 t = (A[i] ^ B[i]) & SM[i]; X[i] = A[i] ^ t; Y[i] = B[i] ^ t; }
                int na = gcS(X[3] ^ X[4], X[5] ^ X[6], X[0] ^ X[3], X[0] ^ X[5], X[1] ^ X[4], r5Of(X, ma), ma, SHl, W2);
                int nb = gcS(Y[3] ^ Y[4], Y[5] ^ Y[6], Y[0] ^ Y[3], Y[0] ^ Y[5], Y[1] ^ Y[4], r5Of(Y, mb), mb, SHl, W2);
                int d = na + nb - gcI[a] - gcI[b2];
                gpsTry++;
                ACC(d, acc);
                if (acc) {
                    gcI[a] = na; gcI[b2] = nb;
                    const int* ps = PSET[pk];
                    for (int i = 0; i < 4 && ps[i] >= 0; i++) { swap(bmk[a][ps[i]], bmk[b2][ps[i]]); swap(grp[a][ps[i]], grp[b2][ps[i]]); posBR[grp[a][ps[i]]] = a << 3 | ps[i]; posBR[grp[b2][ps[i]]] = b2 << 3 | ps[i]; }
                    mkPRS(bmk[a], PR[a], ma); mkPRS(bmk[b2], PR[b2], mb);
                    gpsAcc++;
                }
                continue;
            }
            // 形の手: ブロック a の形を S0 ↔ S1 に (組 R5 とマスクだけが変わる)。差に S1 への足し SB を入れる (S1 になるなら +、S0 になるなら −)
            if (EX ? (int)(NXH(2) & 31) < SHPl : (int)((NXH(1) >> 5) & 31) < SHPl) {
                const int a = (int)(NXH(2 + EX) >> 27);
                rd += 3 + EX;
                u64* p = PR[a];
                const u64 m2 = ~p[6], r5 = r5Of(bmk[a], m2);
                int na = gcS(p[0], p[1], p[2], p[3], p[4], r5, m2, SHl, W2);
                int d = na - gcI[a] + (((int)m2 & (2 * SHB1I)) - SHB1I);
                shTry++;
                ACC(d, acc);
                if (acc) { gcI[a] = na; p[5] = r5; p[6] = m2; shp[a] ^= 1; shAcc++; }
                continue;
            }
            int a, b2, r, q; bool nn = false;
            if ((int)(NXH(2 + EX) & 31) < NNPl) {
                int a1 = (int)(NXH(3 + EX) >> 27);
                unsigned rq = NXH(4 + EX);
                int r1 = rq % 7;
                const int bb = (rq >> 8) & 1;
                const int pt = PT2[r1][bb] ^ (PT2X[r1][bb] & (int)PR[a1][6]);  // 形ごとの相手 (S1 の役 2 は -1)
                if (pt < 0) { rd += 5 + EX; continue; }  // S1 の役 2 (C) は相手がいない (08x と同じく、近い目標の乱数を引く前にやめる)
                int y = grp[a1][pt];
                int xx = NN4[y][((u64)NXH(5 + EX) * (unsigned)NNKl) >> 32];
                int br = posBR[xx];
                if (br == (a1 << 3 | r1)) { rd += 6 + EX; continue; }
                rd += 9 + EX;
                a = a1; r = r1; b2 = br >> 3; q = br & 7; nn = true; nnTry++;
            } else {
                a = (int)(NXH(3 + EX) >> 27); b2 = (int)(NXH(4 + EX) >> 27);
                unsigned rq = NXH(5 + EX);
                r = rq & 7; q = (rq >> 3) & 7;
                rd += 6 + EX;
                if (a == b2 && r == q) continue;
            }
            const bool same = a == b2;
            const u64 va = bmk[a][r], vb = bmk[b2][q], dl = va ^ vb;
            const u64 *PA = PR[a], *PB = PR[b2];
            const int pq = PATM[q] ^ (D5[q] & (int)PB[6]), pa = PATM[r] ^ (D5[r] & (int)PA[6]) ^ (same ? pq : 0), pb = same ? 0 : pq;
            const u64 *MA = MK[pa], *MB = MK[pb];
            int na = gcS(PA[0] ^ (dl & MA[0]), PA[1] ^ (dl & MA[1]), PA[2] ^ (dl & MA[2]), PA[3] ^ (dl & MA[3]), PA[4] ^ (dl & MA[4]), PA[5] ^ (dl & MA[5]), PA[6], SHl, W2);
            int nb = gcS(PB[0] ^ (dl & MB[0]), PB[1] ^ (dl & MB[1]), PB[2] ^ (dl & MB[2]), PB[3] ^ (dl & MB[3]), PB[4] ^ (dl & MB[4]), PB[5] ^ (dl & MB[5]), PB[6], SHl, W2);
            int d = na - gcI[a] + (same ? 0 : nb - gcI[b2]);
            ACC(d, acc);
            if (acc) {
                gcI[b2] = nb; gcI[a] = na;
                bmk[a][r] = vb; bmk[b2][q] = va;
                for (int j = 0; j < 6; j++) PR[b2][j] ^= dl & MB[j];
                for (int j = 0; j < 6; j++) PR[a][j] ^= dl & MA[j];
                int ya = grp[b2][q], yb = grp[a][r];
                grp[a][r] = ya; grp[b2][q] = yb;
                posBR[ya] = a << 3 | r; posBR[yb] = b2 << 3 | q;
                if (nn) nnAcc++;
            }
        }
#undef ACC
#undef NXH
        rp = (unsigned)(rd - rb); wp = (unsigned)(wr - rb); gx = gg;
    }
    // run と 1 対 1 で同じ処理 (同じ乱数の列・同じ判定)。既定の設定 (N = 64, 0 < GS < N, GPS > 0, NNP > 0, NNK <= 4, 温度 < 7) のときだけ使う
    void run2(XR64& rgo, bool DTIME, long long IT1, double tG0, double tG1) {
        static const int PARTN[8] = {2, 1, 1, 2, 2, 2, 2, 0};
        static const int PARTL[8][2] = {{3, 5}, {4, -1}, {6, -1}, {4, 0}, {3, 1}, {6, 0}, {5, 2}, {-1, -1}};
        static const int PSET[10][4] = {{3, 4, -1, -1}, {5, 6, -1, -1}, {1, 4, -1, -1}, {2, 6, -1, -1}, {0, 3, 5, -1}, {1, 3, 4, -1},
                                        {2, 5, 6, -1}, {0, 1, 3, 4}, {0, 2, 5, 6}, {0, 3, -1, -1}};
        for (int r = 0; r < 8; r++) for (int b = 0; b < 2; b++) PT2[r][b] = PARTL[r][PARTN[r] == 2 ? b : 0];
        // 役 r を変えると変わる組: 0:U,V 1:R1 2:R2 3:P,U 4:P,R1 5:Q,V 6:Q,R2 7:なし (組の番号 P0 Q1 U2 V3 R1=4 R2=5)
        static const int PAT0[9] = {1 << 2 | 1 << 3, 1 << 4, 1 << 5, 1 << 0 | 1 << 2, 1 << 0 | 1 << 4, 1 << 1 | 1 << 3, 1 << 1 | 1 << 5, 0, 0};
        for (int r = 0; r < 9; r++) PATM[r] = PAT0[r];
        for (int m = 0; m < 64; m++) for (int j = 0; j < 8; j++) MK[m][j] = (j < 6 && (m >> j & 1)) ? ~0ULL : 0ULL;
        for (int k = 0; k < 10; k++) { for (int i = 0; i < 8; i++) SMK[k][i] = 0; for (int i = 0; i < 4 && PSET[k][i] >= 0; i++) SMK[k][PSET[k][i]] = ~0ULL; }
        for (int g = 0; g < G; g++) mkPR(bmk[g], PR[g]);
        if (SHAPED) {
            // 08yb: 役の相手 (形ごと、08x の PARTNS/PARTLS)。相手のない役は -1。S1 の相手 = PT2 ^ (PT2X & m)
            static const int PARTNS[2][8] = {{2, 1, 1, 2, 2, 2, 2, 0}, {2, 2, 0, 2, 2, 2, 2, 0}};
            static const int PARTLS[2][8][2] = {{{3, 5}, {4, -1}, {6, -1}, {4, 0}, {3, 1}, {6, 0}, {5, 2}, {-1, -1}},
                                                {{3, 5}, {4, 6}, {-1, -1}, {4, 0}, {3, 1}, {6, 0}, {5, 1}, {-1, -1}}};
            int T2[2][8][2];
            for (int sh = 0; sh < 2; sh++) for (int r = 0; r < 8; r++) for (int b = 0; b < 2; b++) T2[sh][r][b] = PARTNS[sh][r] == 0 ? -1 : PARTLS[sh][r][PARTNS[sh][r] == 2 ? b : 0];
            for (int r = 0; r < 8; r++) for (int b = 0; b < 2; b++) { if (T2[0][r][b] != PT2[r][b]) cerr << "GF2 PT2 bad" << endl; PT2X[r][b] = T2[0][r][b] ^ T2[1][r][b]; }
            // S1 で役 r を変えると変わる組: 0:U,V 1:R1,R3 2:なし 3:P,U 4:P,R1 5:Q,V 6:Q,R3 7:なし (R3 は番号 5 に置く)。S0 との差は役 1, 2 の番号 5 だけ
            static const int PAT1[9] = {1 << 2 | 1 << 3, 1 << 4 | 1 << 5, 0, 1 << 0 | 1 << 2, 1 << 0 | 1 << 4, 1 << 1 | 1 << 3, 1 << 1 | 1 << 5, 0, 0};
            for (int r = 0; r < 9; r++) D5[r] = PAT0[r] ^ PAT1[r];
            for (int g = 0; g < G; g++) mkPRS(bmk[g], PR[g], shp[g] ? ~0ULL : 0ULL);
            for (int g = 0; g < G; g++) {
                if (gcPRS(g, SH, WSH2) + SHB1I * shp[g] != gcI[g]) { static int nb = 0; if (nb++ < 5) cerr << "GF2 shape cost mismatch g=" << g << endl; }
                gcI[g] -= SHB1I * shp[g];  // run2 の中は足しなし
            }
        }
        for (int y = 0; y < P; y++) { posBR[y] = posB[y] << 3 | posR[y]; for (int i = 0; i < 4; i++) NN4[y][i] = i < NNK ? NNL[y][i] : 0; }
        auto since0 = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - PROG_T0).count(); };
        lastx = gx = rgo.x; rp = wp = 0;
        const bool GFCHK = getenv("AHC_GFCHK") != nullptr;
        double Tt = this->Tt;
        long long it = 0;
        for (;;) {
            if (!DTIME && it >= IT1) break;
            double prog;
            if (DTIME) { prog = (since0() - tG0) / (tG1 - tG0); if (prog >= 1) break; }
            else prog = (double)it / IT1;
            Tt = T0g * pow(T1g / T0g, prog);
            if (WSH0 > 0) {
                double wc = prog >= WSHP ? WSH : WSH0 * pow(WSH / WSH0, prog / WSHP);
                int w2 = (int)lround(2 * wc);
                if (w2 != WSH2) { WSH2 = w2; for (int g = 0; g < G; g++) gcI[g] = SHAPED ? gcPRS(g, SH, WSH2) : gcPR(g, SH, WSH2); }
            }
            this->Tt = Tt;
            // 受理の判定 0.5 d < Tt logU[k] は logU が k について減るので、d ごとの k の境 KT[d] を 2 分探索で作る (式は run と同じ)
            KT[0] = 4096;
            for (int d = 1; d < KTN; d++) {
                int lo = 0, hi = KT[d - 1];  // 0.5 d < Tt logU[k] が真の k は [0, KT[d]) 、KT[d] <= KT[d-1]
                while (lo < hi) { int m = (lo + hi) >> 1; if (0.5 * d < Tt * logU[m]) lo = m + 1; else hi = m; }
                KT[d] = lo;
            }
            long long end = it + 256;
            if (!DTIME && end > IT1) end = IT1;
            for (long long i0 = it; i0 < end; i0 += 64) {
                int n = (int)min(64LL, end - i0);
                rbPrep();
                unsigned lead = wp - rp;
                // 08yb: SHEX = 1 は 1 反復に乱数を最大 11 個 (近い手)、平均 約 8 個使うので 9 / 8 / 3 個ずつ作る。
                //   先行は 64 × (11 − 9) = 128 ≤ RBL、64 × (11 − 8) = 192 ≤ 300、64 × (11 − 3) = 512 ≤ 520 で足り、
                //   上は 300 + 64 × 6 < 520 + 64 × 5 = 840 (GENK = 3 では増えない)。wp < 256 + 840 + 192 < RBN
                //   SHEX = 0 の使い方は 08y と同じ範囲 (最大 10、最小 3) なので 7 / 6 / 3
                if (!SHAPED) { if (lead < 300) inner<7>(n); else if (lead < 520) inner<6>(n); else inner<3>(n); }
                else if (SHEX) { if (lead < 300) innerS<9, 1>(n); else if (lead < 520) innerS<8, 1>(n); else innerS<3, 1>(n); }
                else { if (lead < 300) innerS<7, 0>(n); else if (lead < 520) innerS<6, 0>(n); else innerS<3, 0>(n); }
                if (GFCHK && SHAPED) {  // 08yb: 検査 (AHC_GFCHK=1)。組 PR・形のマスク・費用 gcI が bmk と shp から作り直した値と同じか
                    for (int g = 0; g < G; g++) {
                        u64 t[8]; mkPRS(bmk[g], t, shp[g] ? ~0ULL : 0ULL);
                        bool bad = gcPRS(g, SH, WSH2) != gcI[g];
                        for (int j = 0; j < 7; j++) bad |= t[j] != PR[g][j];
                        if (bad) { static int nb = 0; if (nb++ < 5) cerr << "GF2 check bad g=" << g << " it=" << i0 << endl; }
                    }
                    for (int y = 0; y < P; y++) if (grp[posBR[y] >> 3][posBR[y] & 7] != y) { static int nb = 0; if (nb++ < 5) cerr << "GF2 posBR bad" << endl; }
                }
            }
            it = end;
        }
        if (it > 0) itG = it - 1;
        if (SHAPED) for (int g = 0; g < G; g++) gcI[g] += SHB1I * shp[g];
        for (int y = 0; y < P; y++) { posB[y] = posBR[y] >> 3; posR[y] = posBR[y] & 7; }
        rgo.x = rp > 0 ? rb[rp - 1] : lastx;  // 最後に使った乱数の状態 (先に作った分は捨てる)
    }    // ---- 08ya: run3 の速い版 (run2 と同じ作り。乱数の使い方・判定は run3 と 1 対 1 で同じ) ----
    //   gcI[g] = 費用 (直し役の固定を入れた gcP) + 罰 penI[g]。罰は計算が重いので、
    //   「罰がすべて消えても受理されない」と分かる手 (下限 lb で KT を引く) は罰を計算せずに捨てる (同じ乱数で同じ判定)
    alignas(64) u64 PMK[G], QMK[G];  // 直し役のブロックの深い窓 (P, Q を 1 にする窓)。他のブロックは 0
    int penI[G], FXR[G], PenTot, ngP[G], ngB[G], RSM[10];  // FXR[g]: 直し役の色を変える役のビット、RSM[k]: 部品 k の役のビット
    long long fxSlowN = 0, fxLbRej = 0, fxExN = 0;
    uint32_t holeM = 0;  // 浅い穴を持つブロックの集合 (罰が 0 でありうるのはこれ以外)
    alignas(64) u64 HM[G];  // 08yn: ブロック g の穴のビットの和集合 (先頭 GS 個の中)。holeM のビット g = (HM[g] != 0)。innerG の道で保つ
    bool YN = true;  // 08yn: AHC_YN (既定 1)。0 で 08ym の道
    int YNV = 1;
    static inline u64 holeMk(u64 P, u64 Q, u64 U, u64 V, u64 R1, u64 R2, u64 SHl) { return ((P & (U | R1)) | (Q & (V | R2))) & SHl; }
    inline u64 holeMkG(int g) const { const u64* x = PR[g]; return holeMk(x[0] | PMK[g], x[1] | QMK[g], x[2], x[3], x[4], x[5], SH); }
    inline void setHM(int g, u64 h) { HM[g] = h; holeM = (holeM & ~(1u << g)) | (uint32_t)(h != 0) << g; }
    // ======== 08yn: 罰を「目標の組」ごとに持つ ========
    //   ブロックの罰は目標ごとの項の和 (目標の項 = c2 ab + w1d a + w1e b。a = D で直せない、b = E で直せない、c2 = WF2 - w1d - w1e。penS の和と同じ値)。
    //   7 目標を 3 つの組に分ける: A 組 = t0, t3, t5 (穴 hA)、B 組 = t1, t4 (穴 X。形 S1 なら t6 も)、C 組 = t2, t6 (穴 Y。S1 では t2 の穴はなく 0)。
    //   役 r の目標を変えて変わる組は決まっている (AFF)。直し役の色が変わらない手では、変わらない組の罰は今のまま → 正確な差の下限に足せる。
    //   pG[g] = A | B << 8 | C << 16 (組ごとの罰。GOK のとき各 256 未満、和 = penI[g])
    alignas(64) unsigned pG[G], ngG[G];
    unsigned KEEPM[2][8], KEEPP[2][10];  // [形][役] / [形][部品] で変わらない組のバイトが 0xff のマスク
    // E だけが変わる手の下限 (fxSlow9 の説明): LBT[v] = w1d ceil(v / WF2) (EOK でなければ 0)、LBtot = Σ LBT[penI[g]]
    int LBT[256], LBtot = 0;
    int FXRD[G];  // D の色を変える役のビット (FXR のうち直し役 D の分)
    bool GOK = false;
    long long ynRej = 0, ynRej2 = 0;
    static inline int bs3(unsigned v) { return (int)(((v * 0x010101u) >> 16) & 255u); }  // 3 つの組の罰の和 (各組と途中の和が 256 未満)
    inline void setPG(int g, unsigned v) { pG[g] = v; }
    bool ES = true;  // 08yi: 08yg で足した「途中で打ち切る」を使ってよいか (罰の重み WF2・sW1D・sW1E がどれも 0 以上なら、罰は 0 以上で途中の和は下限)
    static inline bool hasHole(u64 P, u64 Q, u64 U, u64 V, u64 R1, u64 R2, u64 SHl) { return (((P & (U | R1)) | (Q & (V | R2))) & SHl) != 0; }
    inline bool hasHoleG(int g) const { const u64* x = PR[g]; return hasHole(x[0], x[1], x[2], x[3], x[4], x[5], SH); }
    static inline int penX(u64 x0, u64 x1, u64 x2, u64 P, u64 Q, u64 U, u64 V, u64 R1, u64 R2, u64 SHl, const u64* M, int wf2) {
        u64 hA = ((P & U) | (Q & V)) & SHl, hB = P & R1 & SHl, hC = Q & R2 & SHl;
        if (!(hA | hB | hC)) return 0;
        const u64 D0 = M[0], DX = M[0] ^ M[1], E0 = M[2], EX = M[2] ^ M[3];
        if (__builtin_expect(sW1D | sW1E, 0)) {  // 08yh: 片方だけの罰。fa = D で直せない目標、fb = E で直せない目標、f2 = どちらでも直せない目標
#define FA(h, xc) ((int)(((h) & (D0 ^ ((xc) & DX))) != 0))
#define FB(h, xc) ((int)(((h) & (E0 ^ ((xc) & EX))) != 0))
#define FT(h, xc) { const int a_ = FA(h, xc), b_ = FB(h, xc); f2 += a_ & b_; fa += a_; fb += b_; }
            int f2 = 0, fa = 0, fb = 0;
            FT(hA, x0) FT(hA & P, x0 ^ U) FT(hA & Q, x0 ^ V) FT(hB, x1) FT(hB, x1 ^ R1) FT(hC, x2) FT(hC, x2 ^ R2)
            return wf2 * f2 + sW1D * (fa - f2) + sW1E * (fb - f2);
        }
#define FL(h, xc) ((int)((((h) & (D0 ^ ((xc) & DX))) != 0) & (((h) & (E0 ^ ((xc) & EX))) != 0)))
        int f = FL(hA, x0) + FL(hA & P, x0 ^ U) + FL(hA & Q, x0 ^ V) + FL(hB, x1) + FL(hB, x1 ^ R1) + FL(hC, x2) + FL(hC, x2 ^ R2);
#undef FL
        return wf2 * f;
    }
    inline int penOf(const u64* x, int g, u64 SHl, const u64* M) const {  // 7 目標のビット列 x から
        u64 P = (x[3] ^ x[4]) | PMK[g], Q = (x[5] ^ x[6]) | QMK[g];
        return penX(x[0], x[1], x[2], P, Q, x[0] ^ x[3], x[0] ^ x[5], x[1] ^ x[4], x[2] ^ x[6], SHl, M, WF2);
    }
    // 08yd: penX の形つき版 (R5 は組の番号 5 = S0 で x2^x6、S1 で x1^x6、m は形のマスク)。S0 (m = 0) では penX と同じ値。
    //   浅い穴: A の穴 hA (t0, t3 は hA∩P, t5 は hA∩Q) は形によらない。X = P&R1、Y = Q&R5 (浅い窓だけ) として
    //   S0: t1, t4 の穴 = X、t2, t6 の穴 = Y (C は E の下)。
    //   S1: B が D と E の両方の下なので B の穴 = X∪Y で、t1 = X∪Y、t4 = (X∪Y)∩P = X ∪ (Y∩P)、t6 = (X∪Y)∩Q = Y ∪ (X∩Q)。C (t2) は単独の紙で穴なし。
    //   色: t4 = x1^R1、t6 = (S0: x2、S1: x1) ^ R5
    static inline int penS(u64 x0, u64 x1, u64 x2, u64 P, u64 Q, u64 U, u64 V, u64 R1, u64 R5, u64 m, u64 SHl, const u64* M, int wf2) {
        const u64 hA = ((P & U) | (Q & V)) & SHl, X = P & R1 & SHl, Y = Q & R5 & SHl;
        if (!(hA | X | Y)) return 0;
        const u64 D0 = M[0], DX = M[0] ^ M[1], E0 = M[2], EX = M[2] ^ M[3];
        const u64 Ym = Y & m;
        const u64 h1 = X | Ym, h4 = X | (Ym & P), h2 = Y & ~m, h6 = Y | (X & Q & m);
        const u64 x6 = (x2 ^ ((x1 ^ x2) & m)) ^ R5;
        if (__builtin_expect(sW1D | sW1E, 0)) {  // 08yh: 片方だけの罰 (penX と同じ)
            int f2 = 0, fa = 0, fb = 0;
            FT(hA, x0) FT(hA & P, x0 ^ U) FT(hA & Q, x0 ^ V) FT(h1, x1) FT(h4, x1 ^ R1) FT(h2, x2) FT(h6, x6)
            return wf2 * f2 + sW1D * (fa - f2) + sW1E * (fb - f2);
        }
#undef FT
#undef FB
#undef FA
#define FL(h, xc) ((int)((((h) & (D0 ^ ((xc) & DX))) != 0) & (((h) & (E0 ^ ((xc) & EX))) != 0)))
        int f = FL(hA, x0) + FL(hA & P, x0 ^ U) + FL(hA & Q, x0 ^ V) + FL(h1, x1) + FL(h4, x1 ^ R1) + FL(h2, x2) + FL(h6, x6);
#undef FL
        return wf2 * f;
    }
    inline int penOfS(const u64* x, int g, u64 SHl, const u64* M, int wf2) const {  // ブロック g の形 (PR[g][6]) で
        const u64 m = PR[g][6];
        u64 P = (x[3] ^ x[4]) | PMK[g], Q = (x[5] ^ x[6]) | QMK[g];
        return penS(x[0], x[1], x[2], P, Q, x[0] ^ x[3], x[0] ^ x[5], x[1] ^ x[4], r5Of(x, m), m, SHl, M, wf2);
    }
    inline int penG(const u64* x, int g, u64 SHl, const u64* M) const { return SHAPED ? penOfS(x, g, SHl, M, WF2) : penOf(x, g, SHl, M); }
    inline int baseG(int g, u64 SHl, int W2) const {  // 費用 (直し役の固定つき、罰なし、S1 への足しなし)
        const u64* x = PR[g];
        return SHAPED ? gcS(x[0] | PMK[g], x[1] | QMK[g], x[2], x[3], x[4], x[5], x[6], SHl, W2) : gcP(x[0] | PMK[g], x[1] | QMK[g], x[2], x[3], x[4], x[5], SHl, W2);
    }
    static inline void fxMk2(const u64* d, const u64* e, u64 SHl, u64* m) {
        u64 SD = SHl & ~(d[3] ^ d[4]), cD = d[3];
        u64 SE = SHl & ~(e[5] ^ e[6]), cE = e[5];
        m[0] = SHl & ~(SD & ~cD); m[1] = SHl & ~(SD & cD); m[2] = SHl & ~(SE & ~cE); m[3] = SHl & ~(SE & cE);
    }
    // 直し役の色が変わる手: ブロック a, b2 の新しい 7 目標 Xa, Xb (b2 < 0 なら a だけ) で、全ブロックの罰を数え直す (ngP に)。罰の和を返す
    __attribute__((noinline)) int fxSlow(int a, const u64* Xa, int b2, const u64* Xb, u64* nM) {
        fxSlowN++;
        auto bp = [&](int g) -> const u64* { return g == a ? Xa : (g == b2 ? Xb : bmk[g]); };
        fxMk2(bp(fxg0), bp(fxg1), SH, nM);
        int s = 0;
        memset(ngP, 0, sizeof(ngP));
        uint32_t m = holeM | (1u << a) | (b2 >= 0 ? 1u << b2 : 0u);
        while (m) { int g = __builtin_ctz(m); m &= m - 1; ngP[g] = penG(bp(g), g, SH, nM); s += ngP[g]; }
        return s;
    }
    // 08yg: fxSlow と同じ値 (ngP、罰の和、nM) を速く。a, b2 は新しい中身から、ほかの穴のあるブロックは組 PR から penS の式をその場で数える
    //   (fxSlow はブロックごとに目標から組を作り直し、どの中身を使うかを分岐で選んでいた。D0..EX はブロックによらないので外へ)。
    //   さらに途中で捨てる: 罰の和 s を足していく途中で、d の下限 lb0 + s (lb0 = dB - PenTot、まだのブロックの罰は 0 とみる) が
    //   正で、受理の乱数 kr が KT[lb0 + s] 以上なら、最後まで数えても捨てる (d >= lb0 + s、KT は d について減る) ので -1 を返す (このとき d > 0 なので乱数は使う)。
    //   最後まで数えたときの値 (ngP、和、nM) は fxSlow と同じ
    __attribute__((noinline)) int fxSlow8(int a, const u64* Xa, int b2, const u64* Xb, u64* nM, int lb0, int kr) {
        fxSlowN++;
        fxMk2(fxg0 == a ? Xa : (fxg0 == b2 ? Xb : bmk[fxg0]), fxg1 == a ? Xa : (fxg1 == b2 ? Xb : bmk[fxg1]), SH, nM);
        const u64 SHl = SH;
        int s = penOfS(Xa, a, SHl, nM, WF2);
        uint32_t m = holeM & ~(1u << a);
        int pb = 0;
        if (b2 >= 0) { pb = penOfS(Xb, b2, SHl, nM, WF2); s += pb; m &= ~(1u << b2); }
        // 捨てる境: lb0 + s >= LB (LB = KT[d] <= kr となる最小の d >= 1。なければ捨てない)
        int LB = 1; while (LB < KTN && KT[LB] > kr) LB++;
        const int lim = LB < KTN && ES ? LB - lb0 : 1 << 30;  // s >= lim なら捨てる (08yi: 罰の重みが負なら打ち切らない)
        if (s >= lim) return -1;
        memset(ngP, 0, sizeof(ngP));
        ngP[a] = s - pb; if (b2 >= 0) ngP[b2] = pb;
        const u64 D0 = nM[0], DX = nM[0] ^ nM[1], E0 = nM[2], EX = nM[2] ^ nM[3];
        const int wf2 = WF2, w1d = sW1D, w1e = sW1E; const bool w1 = (w1d | w1e) != 0;
        while (m) {
            const int g = __builtin_ctz(m); m &= m - 1;
            const u64* p = PR[g]; const u64* x = bmk[g];
            const u64 P = p[0] | PMK[g], Q = p[1] | QMK[g], U = p[2], V = p[3], R1 = p[4], R5 = p[5], mm = p[6];
            const u64 x0 = x[0], x1 = x[1], x2 = x[2];
            const u64 hA = ((P & U) | (Q & V)) & SHl, X = P & R1 & SHl, Y = Q & R5 & SHl;
            const u64 Ym = Y & mm;
            const u64 h1 = X | Ym, h4 = X | (Ym & P), h2 = Y & ~mm, h6 = Y | (X & Q & mm);
            const u64 x6 = (x2 ^ ((x1 ^ x2) & mm)) ^ R5;
            int v;
            if (w1) {  // 08yi: 片方だけの罰 (penS と同じ式)。fa = D で直せない目標、fb = E で直せない目標、f2 = どちらでも直せない目標。どの項も 0 以上
#define FT(h, xc) { const int a_ = (int)(((h) & (D0 ^ ((xc) & DX))) != 0), b_ = (int)(((h) & (E0 ^ ((xc) & EX))) != 0); f2 += a_ & b_; fa += a_; fb += b_; }
                int f2 = 0, fa = 0, fb = 0;
                FT(hA, x0) FT(hA & P, x0 ^ U) FT(hA & Q, x0 ^ V) FT(h1, x1) FT(h4, x1 ^ R1) FT(h2, x2) FT(h6, x6)
#undef FT
                v = wf2 * f2 + w1d * (fa - f2) + w1e * (fb - f2);
            } else {
#define FL(h, xc) ((int)((((h) & (D0 ^ ((xc) & DX))) != 0) & (((h) & (E0 ^ ((xc) & EX))) != 0)))
                const int f = FL(hA, x0) + FL(hA & P, x0 ^ U) + FL(hA & Q, x0 ^ V) + FL(h1, x1) + FL(h4, x1 ^ R1) + FL(h2, x2) + FL(h6, x6);
#undef FL
                v = wf2 * f;
            }
            ngP[g] = v; s += v;
            if (s >= lim) return -1;
        }
        return s;
    }
    // 08yn: ブロックの組ごとの罰 (penS と同じ式を組に分けたもの。和は penS と同じ)。M は (D0, DX, E0, EX)
    static inline __attribute__((always_inline)) unsigned grpS(u64 x0, u64 x1, u64 x2, u64 P, u64 Q, u64 U, u64 V, u64 R1, u64 R5, u64 m, u64 SHl, u64 D0, u64 DX, u64 E0, u64 EX, int wf2) {
        const u64 hA = ((P & U) | (Q & V)) & SHl, X = P & R1 & SHl, Y = Q & R5 & SHl;
        const u64 Ym = Y & m;
        const u64 h1 = X | Ym, h4 = X | (Ym & P), h2 = Y & ~m, h6 = Y | (X & Q & m);
        const u64 x6 = (x2 ^ ((x1 ^ x2) & m)) ^ R5;
        const int w1d = sW1D, w1e = sW1E;
        unsigned nab = 0, na = 0, nb = 0;  // 組ごとの数 (バイトごと)
#define GT(h, xc, sh) { const unsigned a_ = (unsigned)(((h) & (D0 ^ ((xc) & DX))) != 0), b_ = (unsigned)(((h) & (E0 ^ ((xc) & EX))) != 0); nab += (a_ & b_) << (sh); na += a_ << (sh); nb += b_ << (sh); }
        const unsigned s6 = 16u - ((unsigned)m & 8u);  // t6: S0 なら C 組、S1 なら B 組
        GT(hA, x0, 0) GT(hA & P, x0 ^ U, 0) GT(hA & Q, x0 ^ V, 0) GT(h1, x1, 8) GT(h4, x1 ^ R1, 8) GT(h2, x2, 16) GT(h6, x6, s6)
#undef GT
        return (unsigned)(wf2 - w1d - w1e) * nab + (unsigned)w1d * na + (unsigned)w1e * nb;  // 組ごとの値は 0 以上 256 未満なので、符号なしの掛け算の和がそのまま詰めた値
    }
    inline unsigned grpOfX(const u64* x, int g, u64 SHl, const u64* M) const {  // 7 目標 x (ブロック g の形)
        const u64 m = PR[g][6];
        const u64 P = (x[3] ^ x[4]) | PMK[g], Q = (x[5] ^ x[6]) | QMK[g];
        return grpS(x[0], x[1], x[2], P, Q, x[0] ^ x[3], x[0] ^ x[5], x[1] ^ x[4], r5Of(x, m), m, SHl, M[0], M[0] ^ M[1], M[2], M[2] ^ M[3], WF2);
    }
    inline unsigned grpBlk(int g, u64 SHl, u64 D0, u64 DX, u64 E0, u64 EX) const {  // 今の中身 (bmk[g]、組 PR[g])
        const u64* p = PR[g]; const u64* x = bmk[g];
        return grpS(x[0], x[1], x[2], p[0] | PMK[g], p[1] | QMK[g], p[2], p[3], p[4], p[5], p[6], SHl, D0, DX, E0, EX, WF2);
    }
    // 08yn: fxSlow8 と同じ値 (受理なら ngP・罰の和・nM が同じ、捨てるなら -1)。組ごとの罰 ngG も出す。
    //   eOnly (直し役 E だけの色が変わる手、D の色の出し方 nM[0], nM[1] は同じ): ほかのブロックのどの目標も「D で直せない」(a) は変わらない。
    //   w1e = 0 なら罰 v = (WF2 - w1d) f2 + w1d fa (fa = a の数、f2 = a かつ b の数) なので、新しい罰 >= w1d fa、今の罰 v0 <= WF2 fa から
    //   fa >= ceil(v0 / WF2)。よって新しい罰 >= LBT[v0] = w1d ceil(v0 / WF2) を、まだ数えていないブロックの下限に使う (打ち切りが早くなる)
    __attribute__((noinline)) int fxSlow9(int a, const u64* Xa, int b2, const u64* Xb, u64* nM, int lb0, int kr, bool eOnly) {
        fxSlowN++;
        fxMk2(fxg0 == a ? Xa : (fxg0 == b2 ? Xb : bmk[fxg0]), fxg1 == a ? Xa : (fxg1 == b2 ? Xb : bmk[fxg1]), SH, nM);
        const u64 SHl = SH;
        const unsigned ga = grpOfX(Xa, a, SHl, nM);
        int s = bs3(ga);
        uint32_t m = holeM & ~(1u << a);
        unsigned gb = 0;
        if (b2 >= 0) { gb = grpOfX(Xb, b2, SHl, nM); s += bs3(gb); m &= ~(1u << b2); }
        int LB = 1; while (LB < KTN && KT[LB] > kr) LB++;
        const int lim = LB < KTN && ES ? LB - lb0 : 1 << 30;
        if (s >= lim) return -1;
        if (eOnly) { s += LBtot - LBT[penI[a]] - (b2 >= 0 ? LBT[penI[b2]] : 0); if (s >= lim) return -1; }
        memcpy(ngP, penI, sizeof(ngP)); memcpy(ngG, pG, sizeof(ngG));  // 穴のないブロックは罰 0 のまま (penI = 0)
        ngP[a] = bs3(ga); ngG[a] = ga; if (b2 >= 0) { ngP[b2] = bs3(gb); ngG[b2] = gb; }
        const u64 D0 = nM[0], DX = nM[0] ^ nM[1], E0 = nM[2], EX = nM[2] ^ nM[3];
        // 直し役の色の出し方が変わったビット Dl に穴が掛からないブロックは、罰が今のまま (ngP・ngG は写したまま)
        const u64 Dl = (nM[0] ^ fxM[0]) | (nM[1] ^ fxM[1]) | (nM[2] ^ fxM[2]) | (nM[3] ^ fxM[3]);
        uint32_t cm = 0;  // 数えるブロック (分岐なしで先に分ける)
        for (uint32_t t = m; t; t &= t - 1) { const int g = __builtin_ctz(t); cm |= (uint32_t)((HM[g] & Dl) != 0) << g; }
        if (eOnly) {
            for (uint32_t t = m & ~cm; t; t &= t - 1) { const int g = __builtin_ctz(t); s += penI[g] - LBT[penI[g]]; }
            if (s >= lim) return -1;
            for (uint32_t t = cm; t; t &= t - 1) {
                const int g = __builtin_ctz(t);
                const unsigned v = grpBlk(g, SHl, D0, DX, E0, EX); const int pv = bs3(v);
                ngP[g] = pv; ngG[g] = v; s += pv - LBT[penI[g]];
                if (s >= lim) return -1;
            }
        } else {
            for (uint32_t t = m & ~cm; t; t &= t - 1) { const int g = __builtin_ctz(t); s += penI[g]; }
            if (s >= lim) return -1;
            for (uint32_t t = cm; t; t &= t - 1) {
                const int g = __builtin_ctz(t);
                const unsigned v = grpBlk(g, SHl, D0, DX, E0, EX); const int pv = bs3(v);
                ngP[g] = pv; ngG[g] = v; s += pv;
                if (s >= lim) return -1;
            }
        }
        return s;
    }
    // 08yn: 直し役の色が変わる手を受理したときの更新 (全ブロックの罰・組ごとの罰・LBtot)
    inline void takeAll(const u64* nM, int nPT) {
        for (int i = 0; i < 4; i++) fxM[i] = nM[i];
        LBtot = 0;
        for (int g = 0; g < G; g++) { gcI[g] += ngP[g] - penI[g]; penI[g] = ngP[g]; setPG(g, ngG[g]); LBtot += LBT[ngP[g]]; }
        PenTot = nPT;
    }
    __attribute__((noinline)) void shMove4(double Tt) {
        unsigned p = rp;
        int i = (int)(rb[p++] >> 32) & 63, j = (int)(rb[p++] >> 32) & 63;
        if (((SH >> i) & 1) != ((SH >> j) & 1)) {
            const u64 old = SH; SH ^= (1ULL << i) | (1ULL << j);
            const u64 nSH = ~SH;
            const u64 pm0 = PMK[fxg0], qm1 = QMK[fxg1];
            PMK[fxg0] = nSH; QMK[fxg1] = nSH;
            int ntB = 0, totI = 0;
            for (int g = 0; g < G; g++) { ngB[g] = baseG(g, SH, WSH2); ntB += ngB[g]; totI += gcI[g]; }
            bool acc; u64 nM[4]; bool exact = false; int nt = 0;
            auto calc = [&]() { fxMk2(bmk[fxg0], bmk[fxg1], SH, nM); int s = 0; for (int g = 0; g < G; g++) { ngP[g] = penG(bmk[g], g, SH, nM); s += ngP[g]; } nt = ntB + s; exact = true; };
            if (ntB > totI) {
                double u = (rb[p++] >> 11) * (1.0 / 9007199254740992.0);
                if (!(exp(0.5 * (totI - ntB) / Tt) > u)) acc = false;
                else { calc(); acc = exp(0.5 * (totI - nt) / Tt) > u; }
            } else {
                calc();
                if (nt <= totI) acc = true;
                else { double u = (rb[p++] >> 11) * (1.0 / 9007199254740992.0); acc = exp(0.5 * (totI - nt) / Tt) > u; }
            }
            if (acc) {
                (void)exact;
                for (int k = 0; k < 4; k++) fxM[k] = nM[k];
                PenTot = 0; for (int g = 0; g < G; g++) { penI[g] = ngP[g]; gcI[g] = ngB[g] + ngP[g]; PenTot += ngP[g]; }
                holeM = 0; for (int g = 0; g < G; g++) if (hasHoleG(g)) holeM |= 1u << g;
            } else { SH = old; PMK[fxg0] = pm0; QMK[fxg1] = qm1; }
        }
        rp = p;
    }
    // 08yg: shMove4 と同じ処理・同じ判定。罰の数え直し (calc) を、penS を呼ばずにその場で数え、受理されないと分かった所で打ち切る。
    //   受理の判定 exp(0.5 (totI - nt) / Tt) > u は nt について (整数の nt では) 狭義に減る (隣の nt で指数の引数が 0.5 / Tt 以上違う) ので、
    //   「nt >= N なら受理されない」境 N を exp で確かめて求め、罰の和を足す途中で ntB + s >= N になったら捨てる。最後まで数えたら元と同じ式で判定する
    __attribute__((noinline)) void shMove6(double Tt) {
        unsigned p = rp;
        int i = (int)(rb[p++] >> 32) & 63, j = (int)(rb[p++] >> 32) & 63;
        if (((SH >> i) & 1) != ((SH >> j) & 1)) {
            const u64 old = SH; SH ^= (1ULL << i) | (1ULL << j);
            const u64 nSH = ~SH, SHl = SH;
            const u64 pm0 = PMK[fxg0], qm1 = QMK[fxg1];
            PMK[fxg0] = nSH; QMK[fxg1] = nSH;
            int ntB = 0, totI = 0;
            for (int g = 0; g < G; g++) { ngB[g] = baseG(g, SHl, WSH2); ntB += ngB[g]; totI += gcI[g]; }
            u64 nM[4];
            // 全ブロックの罰を数える。和が lim 以上になったら打ち切って -1
            auto calc = [&](int lim) -> int {
                fxMk2(bmk[fxg0], bmk[fxg1], SHl, nM);
                const u64 D0 = nM[0], DX = nM[0] ^ nM[1], E0 = nM[2], EX = nM[2] ^ nM[3];
                const int wf2 = WF2, w1d = sW1D, w1e = sW1E; const bool w1 = (w1d | w1e) != 0;
                int s = 0;
                for (int g = 0; g < G; g++) {
                    const u64* pr = PR[g]; const u64* x = bmk[g];
                    const u64 P = pr[0] | PMK[g], Q = pr[1] | QMK[g], U = pr[2], V = pr[3], R1 = pr[4], R5 = pr[5], mm = pr[6];
                    const u64 x0 = x[0], x1 = x[1], x2 = x[2];
                    const u64 hA = ((P & U) | (Q & V)) & SHl, X = P & R1 & SHl, Y = Q & R5 & SHl;
                    const u64 Ym = Y & mm;
                    const u64 h1 = X | Ym, h4 = X | (Ym & P), h2 = Y & ~mm, h6 = Y | (X & Q & mm);
                    const u64 x6 = (x2 ^ ((x1 ^ x2) & mm)) ^ R5;
                    int v;
                    if (w1) {  // 08yi: 片方だけの罰 (penS と同じ式)。fa = D で直せない目標、fb = E で直せない目標、f2 = どちらでも直せない目標。どの項も 0 以上
#define FT(h, xc) { const int a_ = (int)(((h) & (D0 ^ ((xc) & DX))) != 0), b_ = (int)(((h) & (E0 ^ ((xc) & EX))) != 0); f2 += a_ & b_; fa += a_; fb += b_; }
                        int f2 = 0, fa = 0, fb = 0;
                        FT(hA, x0) FT(hA & P, x0 ^ U) FT(hA & Q, x0 ^ V) FT(h1, x1) FT(h4, x1 ^ R1) FT(h2, x2) FT(h6, x6)
#undef FT
                        v = wf2 * f2 + w1d * (fa - f2) + w1e * (fb - f2);
                    } else {
#define FL(h, xc) ((int)((((h) & (D0 ^ ((xc) & DX))) != 0) & (((h) & (E0 ^ ((xc) & EX))) != 0)))
                        const int f = FL(hA, x0) + FL(hA & P, x0 ^ U) + FL(hA & Q, x0 ^ V) + FL(h1, x1) + FL(h4, x1 ^ R1) + FL(h2, x2) + FL(h6, x6);
#undef FL
                        v = wf2 * f;
                    }
                    ngP[g] = v; s += v;
                    if (s >= lim) return -1;
                }
                return s;
            };
            bool acc;
            if (ntB > totI) {
                const double u = (rb[p++] >> 11) * (1.0 / 9007199254740992.0);
                if (!(exp(0.5 * (totI - ntB) / Tt) > u)) acc = false;
                else {
                    // 境 N: ok(n) = exp(0.5 (totI - n) / Tt) > u が偽になる最小の n (> ntB)。u = 0 なら打ち切らない
                    int lim = 1 << 30;
                    if (u > 0 && ES) {  // 08yi: 罰の重みが負なら打ち切らない
                        auto ok = [&](long long n) { return exp(0.5 * (double)(totI - n) / Tt) > u; };
                        const double est = totI - 2.0 * Tt * log(u);
                        long long N = est < 1e9 ? (long long)ceil(est) : (long long)1e9;
                        if (N <= ntB) N = ntB + 1;
                        if (ok(N)) { while (ok(N)) N++; }
                        else { while (N - 1 > ntB && !ok(N - 1)) N--; }
                        if (N - ntB < (1 << 30)) lim = (int)(N - ntB);
                    }
                    const int s = calc(lim);
                    acc = s >= 0 && exp(0.5 * (totI - (ntB + s)) / Tt) > u;
                }
            } else {
                const int s = calc(1 << 30), nt = ntB + s;
                if (nt <= totI) acc = true;
                else { double u = (rb[p++] >> 11) * (1.0 / 9007199254740992.0); acc = exp(0.5 * (totI - nt) / Tt) > u; }
            }
            if (acc) {
                for (int k = 0; k < 4; k++) fxM[k] = nM[k];
                PenTot = 0; for (int g = 0; g < G; g++) { penI[g] = ngP[g]; gcI[g] = ngB[g] + ngP[g]; PenTot += ngP[g]; }
                holeM = 0; for (int g = 0; g < G; g++) if (hasHoleG(g)) holeM |= 1u << g;
            } else { SH = old; PMK[fxg0] = pm0; QMK[fxg1] = qm1; }
        }
        rp = p;
    }
    // 08yn: shMove6 と同じ処理・同じ判定・同じ乱数の使い方。違いは:
    //   (1) 費用の和が下がる側 (ntB <= totI) でも、受理の乱数 u (罰の和が増えて nt > totI になったときだけ使う) を先に見て、
    //       「nt >= N なら受理されない」境 N (> totI) を求め、罰の和を足す途中で ntB + s >= N になったら打ち切る (このとき nt > totI なので u は使う)。
    //       08ym では罰の和 PenTot が大きく、ほとんどの手がこちら側で、32 ブロックを全部数えていた
    //   (2) 罰を数えるブロックの順: 今の罰が正のブロックを先に (打ち切りの境に早く届く)。最後まで数えたときの値は同じ。組ごとの罰 ngG も出す
    //   (3) 下の Hf の説明: i, j に関わらないブロックは費用も罰も数えない
    __attribute__((noinline)) void shMove7(double Tt) {
        unsigned p = rp;
        int i = (int)(rb[p++] >> 32) & 63, j = (int)(rb[p++] >> 32) & 63;
        if (((SH >> i) & 1) != ((SH >> j) & 1)) {
            const u64 old = SH; SH ^= (1ULL << i) | (1ULL << j);
            const u64 nSH = ~SH, SHl = SH;
            const u64 pm0 = PMK[fxg0], qm1 = QMK[fxg1];
            PMK[fxg0] = nSH; QMK[fxg1] = nSH;
            // (3) 変わるビット i, j が、ブロックの「穴か覆えないビット」の和 Hf = nA | B (先頭 GS 個に限らない) に入らないブロックは、
            //     費用 (gcS の項はどれも Hf の中のビットの数) も罰 (穴 ⊆ Hf、直し役の色の出し方は i, j 以外で同じ) も今のまま。数えずに今の値を使う。
            //     直し役のブロック (PMK・QMK が先頭 GS 個で変わる) はいつも数える
            const u64 ij = (1ULL << i) | (1ULL << j);
            int ntB = 0, totI = 0, su = 0; uint32_t aff = (1u << fxg0) | (1u << fxg1);
            for (int g = 0; g < G; g++) {
                totI += gcI[g];
                const u64* x = PR[g];
                const u64 Hf = (x[0] & (x[2] | x[4])) | (x[1] & (x[3] | x[5]));
                aff |= (uint32_t)((Hf & ij) != 0) << g;
            }
            for (uint32_t t = aff; t; t &= t - 1) { const int g = __builtin_ctz(t); ngB[g] = baseG(g, SHl, WSH2); ntB += ngB[g]; }
            for (uint32_t t = ~aff; t; t &= t - 1) { const int g = __builtin_ctz(t); ngB[g] = gcI[g] - penI[g]; ngP[g] = penI[g]; ngG[g] = pG[g]; su += penI[g]; ntB += ngB[g]; }
            u64 nM[4];
            uint32_t pm = 0; for (int g = 0; g < G; g++) pm |= (uint32_t)(penI[g] > 0) << g;
            pm &= aff;
            auto calc = [&](int lim) -> int {  // 数えるブロックの罰 (今の罰が正のブロックから) と、数えないブロックの今の罰の和 su。和が lim 以上になったら打ち切って -1
                fxMk2(bmk[fxg0], bmk[fxg1], SHl, nM);
                const u64 D0 = nM[0], DX = nM[0] ^ nM[1], E0 = nM[2], EX = nM[2] ^ nM[3];
                int s = su;
                if (s >= lim) return -1;
                for (uint32_t t = pm; t; t &= t - 1) {
                    const int g = __builtin_ctz(t);
                    const unsigned v = grpBlk(g, SHl, D0, DX, E0, EX); const int pv = bs3(v);
                    ngP[g] = pv; ngG[g] = v; s += pv;
                    if (s >= lim) return -1;
                }
                for (uint32_t t = aff & ~pm; t; t &= t - 1) {
                    const int g = __builtin_ctz(t);
                    const unsigned v = grpBlk(g, SHl, D0, DX, E0, EX); const int pv = bs3(v);
                    ngP[g] = pv; ngG[g] = v; s += pv;
                    if (s >= lim) return -1;
                }
                return s;
            };
            // 境 N: ok(n) = exp(0.5 (totI - n) / Tt) > u が偽になる最小の n (> lo、ok(lo) は真と分かっている)。打ち切らないなら 1 << 30
            auto limOf = [&](double u, long long lo) -> int {
                if (!(u > 0 && ES)) return 1 << 30;
                auto ok = [&](long long n) { return exp(0.5 * (double)(totI - n) / Tt) > u; };
                const double est = totI - 2.0 * Tt * log(u);
                long long N = est < 1e9 ? (long long)ceil(est) : (long long)1e9;
                if (N <= lo) N = lo + 1;
                if (ok(N)) { while (ok(N)) N++; }
                else { while (N - 1 > lo && !ok(N - 1)) N--; }
                return N - ntB < (1 << 30) ? (int)(N - ntB) : 1 << 30;
            };
            bool acc;
            if (ntB > totI) {
                const double u = (rb[p++] >> 11) * (1.0 / 9007199254740992.0);
                if (!(exp(0.5 * (totI - ntB) / Tt) > u)) acc = false;
                else {
                    const int s = calc(limOf(u, ntB));
                    acc = s >= 0 && exp(0.5 * (totI - (ntB + s)) / Tt) > u;
                }
            } else {
                // u はまだ使わない (rb[p] を見るだけ)。nt <= totI なら使わずに受理、nt > totI なら使う
                const double u = (rb[p] >> 11) * (1.0 / 9007199254740992.0);
                const int s = calc(limOf(u, totI));
                if (s < 0) { p++; acc = false; }  // 打ち切り: nt >= N > totI
                else {
                    const int nt = ntB + s;
                    if (nt <= totI) acc = true;
                    else { p++; acc = exp(0.5 * (totI - nt) / Tt) > u; }
                }
            }
            if (acc) {
                for (int k = 0; k < 4; k++) fxM[k] = nM[k];
                PenTot = 0; LBtot = 0;
                for (int g = 0; g < G; g++) { penI[g] = ngP[g]; setPG(g, ngG[g]); gcI[g] = ngB[g] + ngP[g]; PenTot += ngP[g]; LBtot += LBT[ngP[g]]; }
                holeM = 0; for (int g = 0; g < G; g++) setHM(g, holeMkG(g));
            } else { SH = old; PMK[fxg0] = pm0; QMK[fxg1] = qm1; }
        }
        rp = p;
    }
    template <int GENK> __attribute__((noinline)) void inner4(int n) {
        static const int PSET[10][4] = {{3, 4, -1, -1}, {5, 6, -1, -1}, {1, 4, -1, -1}, {2, 6, -1, -1}, {0, 3, 5, -1}, {1, 3, 4, -1},
                                        {2, 5, 6, -1}, {0, 1, 3, 4}, {0, 2, 5, 6}, {0, 3, -1, -1}};
        const u64* rd = rb + rp; u64* wr = rb + wp; u64 gg = gx;
#define NXH(j) (((const ua32*)rd)[2 * (j) + 1])
#define ACC(d, acc) bool acc = true; if (__builtin_expect((d) > 0, 1)) { asm volatile(""); acc = (int)(NXH(0) & 4095) < KT[(d) < KTN ? (d) : KTN - 1]; rd++; }
        u64 SHl = SH; const int W2 = WSH2;
        const int SHSWl = SHSW, GPSl = GPS, NNPl = NNP, NNKl = NNK, npl = npsel;
        for (int k = 0; k < n; k++) {
#define GEN1(j) (gg ^= gg << 13, gg ^= gg >> 7, gg ^= gg << 17, wr[j] = gg)
            GEN1(0); GEN1(1); GEN1(2);
            if (GENK >= 6) { GEN1(3); GEN1(4); GEN1(5); }
            if (GENK >= 7) GEN1(6);
            wr += GENK;
#undef GEN1
            if ((int)(NXH(0) & 1023) < SHSWl) { rp = (unsigned)(rd - rb) + 1; shMove4(Tt); rd = rb + rp; SHl = SH; continue; }
            if ((int)(NXH(1) & 31) < GPSl) {
                int a = (int)(NXH(2) >> 27), b2 = (int)(NXH(3) >> 27);
                if (a == b2) { rd += 4; continue; }
                const int pk = psel[(((u64)NXH(4) * (unsigned)npl) >> 32)];
                rd += 5;
                const u64* SM = SMK[pk];
                u64* A = bmk[a]; u64* B = bmk[b2];
                u64 X[8], Y[8];
                for (int i = 0; i < 7; i++) { u64 t = (A[i] ^ B[i]) & SM[i]; X[i] = A[i] ^ t; Y[i] = B[i] ^ t; }
                const u64 XP = (X[3] ^ X[4]) | PMK[a], XQ = (X[5] ^ X[6]) | QMK[a], YP = (Y[3] ^ Y[4]) | PMK[b2], YQ = (Y[5] ^ Y[6]) | QMK[b2];
                int na = gcP(XP, XQ, X[0] ^ X[3], X[0] ^ X[5], X[1] ^ X[4], X[2] ^ X[6], SHl, W2);
                int nb = gcP(YP, YQ, Y[0] ^ Y[3], Y[0] ^ Y[5], Y[1] ^ Y[4], Y[2] ^ Y[6], SHl, W2);
                const int pa0 = penI[a], pb0 = penI[b2];
                const int dB = na + nb - (gcI[a] - pa0) - (gcI[b2] - pb0);
                const bool touched = ((FXR[a] | FXR[b2]) & RSM[pk]) != 0;
                const int lb = touched ? dB - PenTot : dB - pa0 - pb0;
                gpsTry++;
                int pan = 0, pbn = 0, nPT = 0; u64 nM[4];
                bool acc;
                auto exact = [&]() -> int {
                    if (touched) { nPT = fxSlow(a, X, b2, Y, nM); return dB + nPT - PenTot; }
                    pan = penX(X[0], X[1], X[2], XP, XQ, X[0] ^ X[3], X[0] ^ X[5], X[1] ^ X[4], X[2] ^ X[6], SHl, fxM, WF2);
                    pbn = penX(Y[0], Y[1], Y[2], YP, YQ, Y[0] ^ Y[3], Y[0] ^ Y[5], Y[1] ^ Y[4], Y[2] ^ Y[6], SHl, fxM, WF2);
                    return dB + pan - pa0 + pbn - pb0;
                };
                if (lb > 0) {
                    const int kr = (int)(NXH(0) & 4095); rd++;
                    if (kr >= KT[lb < KTN ? lb : KTN - 1]) { acc = false; fxLbRej++; }
                    else { int d = exact(); acc = kr < KT[d < KTN ? d : KTN - 1]; }
                } else { int d = exact(); ACC(d, ac2); acc = ac2; }
                if (acc) {
                    if (touched) {
                        for (int i = 0; i < 4; i++) fxM[i] = nM[i];
                        for (int g = 0; g < G; g++) { gcI[g] += ngP[g] - penI[g]; penI[g] = ngP[g]; }
                        gcI[a] = na + ngP[a]; gcI[b2] = nb + ngP[b2]; PenTot = nPT;
                    } else { gcI[a] = na + pan; gcI[b2] = nb + pbn; penI[a] = pan; penI[b2] = pbn; PenTot += pan - pa0 + pbn - pb0; }
                    const int* ps = PSET[pk];
                    for (int i = 0; i < 4 && ps[i] >= 0; i++) { swap(bmk[a][ps[i]], bmk[b2][ps[i]]); swap(grp[a][ps[i]], grp[b2][ps[i]]); posBR[grp[a][ps[i]]] = a << 3 | ps[i]; posBR[grp[b2][ps[i]]] = b2 << 3 | ps[i]; }
                    mkPR(bmk[a], PR[a]); mkPR(bmk[b2], PR[b2]);
                    holeM = (holeM & ~(1u << a) & ~(1u << b2)) | (uint32_t)hasHoleG(a) << a | (uint32_t)hasHoleG(b2) << b2;
                    gpsAcc++;
                }
                continue;
            }
            int a, b2, r, q; bool nn = false;
            if ((int)(NXH(2) & 31) < NNPl) {
                int a1 = (int)(NXH(3) >> 27);
                unsigned rq = NXH(4);
                int r1 = rq % 7;
                int y = grp[a1][PT2[r1][(rq >> 8) & 1]];
                int xx = NN4[y][((u64)NXH(5) * (unsigned)NNKl) >> 32];
                int br = posBR[xx];
                if (br == (a1 << 3 | r1)) { rd += 6; continue; }
                rd += 9;
                a = a1; r = r1; b2 = br >> 3; q = br & 7; nn = true; nnTry++;
            } else {
                a = (int)(NXH(3) >> 27); b2 = (int)(NXH(4) >> 27);
                unsigned rq = NXH(5);
                r = rq & 7; q = (rq >> 3) & 7;
                rd += 6;
                if (a == b2 && r == q) continue;
            }
            const bool same = a == b2;
            const u64 va = bmk[a][r], vb = bmk[b2][q], dl = va ^ vb;
            const int pq = PATM[q], pa = PATM[r] ^ (same ? pq : 0), pb = same ? 0 : pq;
            const u64 *MA = MK[pa], *MB = MK[pb], *PA = PR[a], *PB = PR[b2];
            const u64 A0 = (PA[0] ^ (dl & MA[0])) | PMK[a], A1 = (PA[1] ^ (dl & MA[1])) | QMK[a], A2 = PA[2] ^ (dl & MA[2]), A3 = PA[3] ^ (dl & MA[3]), A4 = PA[4] ^ (dl & MA[4]), A5 = PA[5] ^ (dl & MA[5]);
            const u64 B0 = (PB[0] ^ (dl & MB[0])) | PMK[b2], B1 = (PB[1] ^ (dl & MB[1])) | QMK[b2], B2 = PB[2] ^ (dl & MB[2]), B3 = PB[3] ^ (dl & MB[3]), B4 = PB[4] ^ (dl & MB[4]), B5 = PB[5] ^ (dl & MB[5]);
            int na = gcP(A0, A1, A2, A3, A4, A5, SHl, W2);
            int nb = gcP(B0, B1, B2, B3, B4, B5, SHl, W2);
            const int pa0 = penI[a], pb0 = same ? 0 : penI[b2];
            const int dB = na - (gcI[a] - pa0) + (same ? 0 : nb - (gcI[b2] - pb0));
            const bool touched = ((FXR[a] >> r) | (FXR[b2] >> q)) & 1;
            const int lb = touched ? dB - PenTot : dB - pa0 - pb0;
            int pan = 0, pbn = 0, nPT = 0; u64 nM[4];
            auto exact = [&]() -> int {
                fxExN++;
                const int ca = (1 << r) | (same ? 1 << q : 0), cb = 1 << q;
                if (touched) {
                    u64 Xa[8], Xb[8];
                    for (int i = 0; i < 7; i++) Xa[i] = bmk[a][i];
                    if (same) { Xa[r] = vb; Xa[q] = va; nPT = fxSlow(a, Xa, -1, Xa, nM); }
                    else { for (int i = 0; i < 7; i++) Xb[i] = bmk[b2][i]; Xa[r] = vb; Xb[q] = va; nPT = fxSlow(a, Xa, b2, Xb, nM); }
                    return dB + nPT - PenTot;
                }
                const u64* xa = bmk[a];
                pan = penX(xa[0] ^ (dl & (0 - (u64)(ca & 1))), xa[1] ^ (dl & (0 - (u64)((ca >> 1) & 1))), xa[2] ^ (dl & (0 - (u64)((ca >> 2) & 1))), A0, A1, A2, A3, A4, A5, SHl, fxM, WF2);
                if (same) return dB + pan - pa0;
                const u64* xb = bmk[b2];
                pbn = penX(xb[0] ^ (dl & (0 - (u64)(cb & 1))), xb[1] ^ (dl & (0 - (u64)((cb >> 1) & 1))), xb[2] ^ (dl & (0 - (u64)((cb >> 2) & 1))), B0, B1, B2, B3, B4, B5, SHl, fxM, WF2);
                return dB + pan - pa0 + pbn - pb0;
            };
            bool acc;
            if (lb > 0) {
                const int kr = (int)(NXH(0) & 4095); rd++;
                if (kr >= KT[lb < KTN ? lb : KTN - 1]) { acc = false; fxLbRej++; }
                else { int d = exact(); acc = kr < KT[d < KTN ? d : KTN - 1]; }
            } else { int d = exact(); ACC(d, ac2); acc = ac2; }
            if (acc) {
                if (touched) {
                    for (int i = 0; i < 4; i++) fxM[i] = nM[i];
                    for (int g = 0; g < G; g++) { gcI[g] += ngP[g] - penI[g]; penI[g] = ngP[g]; }
                    gcI[b2] = nb + ngP[b2]; gcI[a] = na + ngP[a]; PenTot = nPT;
                } else {
                    if (!same) { gcI[b2] = nb + pbn; penI[b2] = pbn; }
                    gcI[a] = na + pan; penI[a] = pan; PenTot += pan - pa0 + (same ? 0 : pbn - pb0);
                }
                bmk[a][r] = vb; bmk[b2][q] = va;
                for (int j = 0; j < 6; j++) PR[b2][j] ^= dl & MB[j];
                for (int j = 0; j < 6; j++) PR[a][j] ^= dl & MA[j];
                int ya = grp[b2][q], yb = grp[a][r];
                grp[a][r] = ya; grp[b2][q] = yb;
                posBR[ya] = a << 3 | r; posBR[yb] = b2 << 3 | q;
                holeM = (holeM & ~(1u << a) & ~(1u << b2)) | (uint32_t)hasHole(A0, A1, A2, A3, A4, A5, SHl) << a;
                if (!same) holeM |= (uint32_t)hasHole(B0, B1, B2, B3, B4, B5, SHl) << b2;
                if (nn) nnAcc++;
            }
        }
#undef ACC
#undef NXH
        rp = (unsigned)(rd - rb); wp = (unsigned)(wr - rb); gx = gg;
    }
    // 08yd: inner4 の形つき版 (形の手を足し、費用は gcS、罰は penS、組の番号 5・6 は形ごと)。下限で捨てる判定は同じ (罰 ≥ 0 なので、罰を 0 とした差が下限)
    template <int GENK> __attribute__((noinline)) void inner4S(int n) {
        static const int PSET[10][4] = {{3, 4, -1, -1}, {5, 6, -1, -1}, {1, 4, -1, -1}, {2, 6, -1, -1}, {0, 3, 5, -1}, {1, 3, 4, -1},
                                        {2, 5, 6, -1}, {0, 1, 3, 4}, {0, 2, 5, 6}, {0, 3, -1, -1}};
        const u64* rd = rb + rp; u64* wr = rb + wp; u64 gg = gx;
#define NXH(j) (((const ua32*)rd)[2 * (j) + 1])
#define ACC(d, acc) bool acc = true; if (__builtin_expect((d) > 0, 1)) { asm volatile(""); acc = (int)(NXH(0) & 4095) < KT[(d) < KTN ? (d) : KTN - 1]; rd++; }
        u64 SHl = SH; const int W2 = WSH2;
        const int SHSWl = SHSW, GPSl = GPS, NNPl = NNP, NNKl = NNK, npl = npsel, SHPl = SHP, SHFXl = SHFX;
        for (int k = 0; k < n; k++) {
#define GEN1(j) (gg ^= gg << 13, gg ^= gg >> 7, gg ^= gg << 17, wr[j] = gg)
            GEN1(0); GEN1(1); GEN1(2);
            if (GENK >= 6) { GEN1(3); GEN1(4); GEN1(5); }
            if (GENK >= 7) GEN1(6);
            wr += GENK;
#undef GEN1
            if ((int)(NXH(0) & 1023) < SHSWl) { rp = (unsigned)(rd - rb) + 1; shMove4(Tt); rd = rb + rp; SHl = SH; continue; }
            if ((int)(NXH(1) & 31) < GPSl) {
                int a = (int)(NXH(2) >> 27), b2 = (int)(NXH(3) >> 27);
                if (a == b2) { rd += 4; continue; }
                const int pk = psel[(((u64)NXH(4) * (unsigned)npl) >> 32)];
                rd += 5;
                const u64* SM = SMK[pk];
                u64* A = bmk[a]; u64* B = bmk[b2];
                u64 X[8], Y[8];
                for (int i = 0; i < 7; i++) { u64 t = (A[i] ^ B[i]) & SM[i]; X[i] = A[i] ^ t; Y[i] = B[i] ^ t; }
                const u64 XP = (X[3] ^ X[4]) | PMK[a], XQ = (X[5] ^ X[6]) | QMK[a], YP = (Y[3] ^ Y[4]) | PMK[b2], YQ = (Y[5] ^ Y[6]) | QMK[b2];
                const u64 ma = PR[a][6], mb = PR[b2][6], X5 = r5Of(X, ma), Y5 = r5Of(Y, mb);
                int na = gcS(XP, XQ, X[0] ^ X[3], X[0] ^ X[5], X[1] ^ X[4], X5, ma, SHl, W2);
                int nb = gcS(YP, YQ, Y[0] ^ Y[3], Y[0] ^ Y[5], Y[1] ^ Y[4], Y5, mb, SHl, W2);
                const int pa0 = penI[a], pb0 = penI[b2];
                const int dB = na + nb - (gcI[a] - pa0) - (gcI[b2] - pb0);
                const bool touched = ((FXR[a] | FXR[b2]) & RSM[pk]) != 0;
                const int lb = touched ? dB - PenTot : dB - pa0 - pb0;
                gpsTry++;
                int pan = 0, pbn = 0, nPT = 0; u64 nM[4];
                bool acc;
                auto exact = [&]() -> int {
                    if (touched) { nPT = fxSlow(a, X, b2, Y, nM); return dB + nPT - PenTot; }
                    pan = penS(X[0], X[1], X[2], XP, XQ, X[0] ^ X[3], X[0] ^ X[5], X[1] ^ X[4], X5, ma, SHl, fxM, WF2);
                    pbn = penS(Y[0], Y[1], Y[2], YP, YQ, Y[0] ^ Y[3], Y[0] ^ Y[5], Y[1] ^ Y[4], Y5, mb, SHl, fxM, WF2);
                    return dB + pan - pa0 + pbn - pb0;
                };
                if (lb > 0) {
                    const int kr = (int)(NXH(0) & 4095); rd++;
                    if (kr >= KT[lb < KTN ? lb : KTN - 1]) { acc = false; fxLbRej++; }
                    else { int d = exact(); acc = kr < KT[d < KTN ? d : KTN - 1]; }
                } else { int d = exact(); ACC(d, ac2); acc = ac2; }
                if (acc) {
                    if (touched) {
                        for (int i = 0; i < 4; i++) fxM[i] = nM[i];
                        for (int g = 0; g < G; g++) { gcI[g] += ngP[g] - penI[g]; penI[g] = ngP[g]; }
                        gcI[a] = na + ngP[a]; gcI[b2] = nb + ngP[b2]; PenTot = nPT;
                    } else { gcI[a] = na + pan; gcI[b2] = nb + pbn; penI[a] = pan; penI[b2] = pbn; PenTot += pan - pa0 + pbn - pb0; }
                    const int* ps = PSET[pk];
                    for (int i = 0; i < 4 && ps[i] >= 0; i++) { swap(bmk[a][ps[i]], bmk[b2][ps[i]]); swap(grp[a][ps[i]], grp[b2][ps[i]]); posBR[grp[a][ps[i]]] = a << 3 | ps[i]; posBR[grp[b2][ps[i]]] = b2 << 3 | ps[i]; }
                    mkPRS(bmk[a], PR[a], ma); mkPRS(bmk[b2], PR[b2], mb);
                    holeM = (holeM & ~(1u << a) & ~(1u << b2)) | (uint32_t)hasHoleG(a) << a | (uint32_t)hasHoleG(b2) << b2;
                    gpsAcc++;
                }
                continue;
            }
            // 08yd: 形の手 (判定は部品の手と同じ乱数の 5〜9 ビット目)。直し役の色は形によらないので、罰はこのブロックだけ。形を固定したブロック (< SHFX) は選ばない
            if ((int)((NXH(1) >> 5) & 31) < SHPl) {
                const int a = (int)(NXH(2) >> 27);
                rd += 3;
                if (a < SHFXl) continue;
                u64* p = PR[a];
                const u64 m2 = ~p[6], r5 = r5Of(bmk[a], m2), P = p[0] | PMK[a], Q = p[1] | QMK[a];
                const int na = gcS(P, Q, p[2], p[3], p[4], r5, m2, SHl, W2);
                const int pa0 = penI[a], sbd = ((int)m2 & (2 * SHB1I)) - SHB1I;
                const int dB = na - (gcI[a] - pa0) + sbd, lb = dB - pa0;
                shTry++;
                int pan = 0;
                auto exact = [&]() -> int { pan = penS(bmk[a][0], bmk[a][1], bmk[a][2], P, Q, p[2], p[3], p[4], r5, m2, SHl, fxM, WF2); return dB + pan - pa0; };
                bool acc;
                if (lb > 0) {
                    const int kr = (int)(NXH(0) & 4095); rd++;
                    if (kr >= KT[lb < KTN ? lb : KTN - 1]) { acc = false; fxLbRej++; }
                    else { int d = exact(); acc = kr < KT[d < KTN ? d : KTN - 1]; }
                } else { int d = exact(); ACC(d, ac2); acc = ac2; }
                if (acc) {
                    gcI[a] = na + pan; PenTot += pan - pa0; penI[a] = pan;
                    p[5] = r5; p[6] = m2; shp[a] ^= 1; shAcc++;
                    holeM = (holeM & ~(1u << a)) | (uint32_t)hasHole(p[0], p[1], p[2], p[3], p[4], r5, SHl) << a;
                }
                continue;
            }
            int a, b2, r, q; bool nn = false;
            if ((int)(NXH(2) & 31) < NNPl) {
                int a1 = (int)(NXH(3) >> 27);
                unsigned rq = NXH(4);
                int r1 = rq % 7;
                const int bb = (rq >> 8) & 1;
                const int pt = PT2[r1][bb] ^ (PT2X[r1][bb] & (int)PR[a1][6]);  // 形ごとの相手 (S1 の役 2 は -1)
                if (pt < 0) { rd += 5; continue; }
                int y = grp[a1][pt];
                int xx = NN4[y][((u64)NXH(5) * (unsigned)NNKl) >> 32];
                int br = posBR[xx];
                if (br == (a1 << 3 | r1)) { rd += 6; continue; }
                rd += 9;
                a = a1; r = r1; b2 = br >> 3; q = br & 7; nn = true; nnTry++;
            } else {
                a = (int)(NXH(3) >> 27); b2 = (int)(NXH(4) >> 27);
                unsigned rq = NXH(5);
                r = rq & 7; q = (rq >> 3) & 7;
                rd += 6;
                if (a == b2 && r == q) continue;
            }
            const bool same = a == b2;
            const u64 va = bmk[a][r], vb = bmk[b2][q], dl = va ^ vb;
            const u64 *PA = PR[a], *PB = PR[b2];
            const int pq = PATM[q] ^ (D5[q] & (int)PB[6]), pa = PATM[r] ^ (D5[r] & (int)PA[6]) ^ (same ? pq : 0), pb = same ? 0 : pq;
            const u64 *MA = MK[pa], *MB = MK[pb];
            const u64 A0 = (PA[0] ^ (dl & MA[0])) | PMK[a], A1 = (PA[1] ^ (dl & MA[1])) | QMK[a], A2 = PA[2] ^ (dl & MA[2]), A3 = PA[3] ^ (dl & MA[3]), A4 = PA[4] ^ (dl & MA[4]), A5 = PA[5] ^ (dl & MA[5]);
            const u64 B0 = (PB[0] ^ (dl & MB[0])) | PMK[b2], B1 = (PB[1] ^ (dl & MB[1])) | QMK[b2], B2 = PB[2] ^ (dl & MB[2]), B3 = PB[3] ^ (dl & MB[3]), B4 = PB[4] ^ (dl & MB[4]), B5 = PB[5] ^ (dl & MB[5]);
            int na = gcS(A0, A1, A2, A3, A4, A5, PA[6], SHl, W2);
            int nb = gcS(B0, B1, B2, B3, B4, B5, PB[6], SHl, W2);
            const int pa0 = penI[a], pb0 = same ? 0 : penI[b2];
            const int dB = na - (gcI[a] - pa0) + (same ? 0 : nb - (gcI[b2] - pb0));
            const bool touched = ((FXR[a] >> r) | (FXR[b2] >> q)) & 1;
            const int lb = touched ? dB - PenTot : dB - pa0 - pb0;
            int pan = 0, pbn = 0, nPT = 0; u64 nM[4];
            auto exact = [&]() -> int {
                fxExN++;
                const int ca = (1 << r) | (same ? 1 << q : 0), cb = 1 << q;
                if (touched) {
                    u64 Xa[8], Xb[8];
                    for (int i = 0; i < 7; i++) Xa[i] = bmk[a][i];
                    if (same) { Xa[r] = vb; Xa[q] = va; nPT = fxSlow(a, Xa, -1, Xa, nM); }
                    else { for (int i = 0; i < 7; i++) Xb[i] = bmk[b2][i]; Xa[r] = vb; Xb[q] = va; nPT = fxSlow(a, Xa, b2, Xb, nM); }
                    return dB + nPT - PenTot;
                }
                const u64* xa = bmk[a];
                pan = penS(xa[0] ^ (dl & (0 - (u64)(ca & 1))), xa[1] ^ (dl & (0 - (u64)((ca >> 1) & 1))), xa[2] ^ (dl & (0 - (u64)((ca >> 2) & 1))), A0, A1, A2, A3, A4, A5, PA[6], SHl, fxM, WF2);
                if (same) return dB + pan - pa0;
                const u64* xb = bmk[b2];
                pbn = penS(xb[0] ^ (dl & (0 - (u64)(cb & 1))), xb[1] ^ (dl & (0 - (u64)((cb >> 1) & 1))), xb[2] ^ (dl & (0 - (u64)((cb >> 2) & 1))), B0, B1, B2, B3, B4, B5, PB[6], SHl, fxM, WF2);
                return dB + pan - pa0 + pbn - pb0;
            };
            bool acc;
            if (lb > 0) {
                const int kr = (int)(NXH(0) & 4095); rd++;
                if (kr >= KT[lb < KTN ? lb : KTN - 1]) { acc = false; fxLbRej++; }
                else { int d = exact(); acc = kr < KT[d < KTN ? d : KTN - 1]; }
            } else { int d = exact(); ACC(d, ac2); acc = ac2; }
            if (acc) {
                if (touched) {
                    for (int i = 0; i < 4; i++) fxM[i] = nM[i];
                    for (int g = 0; g < G; g++) { gcI[g] += ngP[g] - penI[g]; penI[g] = ngP[g]; }
                    gcI[b2] = nb + ngP[b2]; gcI[a] = na + ngP[a]; PenTot = nPT;
                } else {
                    if (!same) { gcI[b2] = nb + pbn; penI[b2] = pbn; }
                    gcI[a] = na + pan; penI[a] = pan; PenTot += pan - pa0 + (same ? 0 : pbn - pb0);
                }
                bmk[a][r] = vb; bmk[b2][q] = va;
                for (int j = 0; j < 6; j++) PR[b2][j] ^= dl & MB[j];
                for (int j = 0; j < 6; j++) PR[a][j] ^= dl & MA[j];
                int ya = grp[b2][q], yb = grp[a][r];
                grp[a][r] = ya; grp[b2][q] = yb;
                posBR[ya] = a << 3 | r; posBR[yb] = b2 << 3 | q;
                holeM = (holeM & ~(1u << a) & ~(1u << b2)) | (uint32_t)hasHole(A0, A1, A2, A3, A4, A5, SHl) << a;
                if (!same) holeM |= (uint32_t)hasHole(B0, B1, B2, B3, B4, B5, SHl) << b2;
                if (nn) nnAcc++;
            }
        }
#undef ACC
#undef NXH
        rp = (unsigned)(rd - rb); wp = (unsigned)(wr - rb); gx = gg;
    }
    // ---- 08yg: inner4S の速い版 (同じ処理・同じ乱数・同じ判定)。本体は innerG ----
    //   1 反復の大半 (2000 万反復のうち約 1700 万) は「普通の手を作って費用の差の下限を出し、下限で捨てる」だけで終わる。
    //   inner4S は正確な差を lambda にしていて、lambda が参照で掴む値と、捨てなかった手の続きで使う値 (7 目標の組の新しい値など) を、
    //   捨てる手でも毎反復スタックに書いていた (機械語の約 3 割がその出し入れ)。そこで、捨てる手はその場で次の反復へ抜け、
    //   捨てなかった手の続き (正確な差・受理・状態の更新) は別の関数 exact6 で「(a, r, b2, q) から計算し直す」。部品の手・形の手も
    //   別の関数 (gps6, shp6) にする (SHl = SH、W2 = WSH2 は inner の間は変わらないので、関数の中ではメンバーを読む)。
    //   正確な差を出す途中でも、d の下限 (まだ数えていない罰を 0 とみたもの) が正で受理の乱数が KT[下限] 以上なら捨てる (最後まで数えても捨てる)
    static constexpr int PSET6[10][4] = {{3, 4, -1, -1}, {5, 6, -1, -1}, {1, 4, -1, -1}, {2, 6, -1, -1}, {0, 3, 5, -1}, {1, 3, 4, -1},
                                         {2, 5, 6, -1}, {0, 1, 3, 4}, {0, 2, 5, 6}, {0, 3, -1, -1}};
#define NXH6(p, j) (((const ua32*)(p))[2 * (j) + 1])
#define KTC6(d) KT[(d) < KTN ? (d) : KTN - 1]
    // 部品の手。rd は反復の頭 (NXH(1) で部品の手と決まった後)。返り値は次の反復の rd
    __attribute__((noinline)) const u64* gps6(const u64* rd) {
        const int a = (int)(NXH6(rd, 2) >> 27), b2 = (int)(NXH6(rd, 3) >> 27);
        if (a == b2) return rd + 4;
        const int pk = psel[(((u64)NXH6(rd, 4) * (unsigned)npsel) >> 32)];
        rd += 5;
        const u64 SHl = SH; const int W2 = WSH2;
        const u64* SM = SMK[pk];
        const u64* A = bmk[a]; const u64* B = bmk[b2];
        // 入れ替えた後の 7 目標 (配列にするとスタックに置かれるので、変数で持つ。直し役の色が変わる手だけ下で配列にする)
#define XY(i) const u64 t##i = (A[i] ^ B[i]) & SM[i], X##i = A[i] ^ t##i, Y##i = B[i] ^ t##i
        XY(0); XY(1); XY(2); XY(3); XY(4); XY(5); XY(6);
#undef XY
        const u64 XP = (X3 ^ X4) | PMK[a], XQ = (X5 ^ X6) | QMK[a], YP = (Y3 ^ Y4) | PMK[b2], YQ = (Y5 ^ Y6) | QMK[b2];
        const u64 ma = PR[a][6], mb = PR[b2][6], X5r = X6 ^ (X2 ^ ((X1 ^ X2) & ma)), Y5r = Y6 ^ (Y2 ^ ((Y1 ^ Y2) & mb));
        const int na = gcS(XP, XQ, X0 ^ X3, X0 ^ X5, X1 ^ X4, X5r, ma, SHl, W2);
        const int nb = gcS(YP, YQ, Y0 ^ Y3, Y0 ^ Y5, Y1 ^ Y4, Y5r, mb, SHl, W2);
        const int pa0 = penI[a], pb0 = penI[b2];
        const int dB = na + nb - (gcI[a] - pa0) - (gcI[b2] - pb0);
        const bool touched = ((FXR[a] | FXR[b2]) & RSM[pk]) != 0;
        const int lb = touched ? dB - PenTot : dB - pa0 - pb0;
        gpsTry++;
        int kr = -1;
        if (lb > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(lb)) { fxLbRej++; return rd; } }
        int pan = 0, pbn = 0, nPT = 0, d; u64 nM[4];
        // 08yg: 途中で捨てる (d の下限が正で、受理の乱数 kr が KT[下限] 以上なら捨てる。このとき d > 0 なので乱数は使う)
        if (touched) {
            const u64 X[8] = {X0, X1, X2, X3, X4, X5, X6, 0}, Y[8] = {Y0, Y1, Y2, Y3, Y4, Y5, Y6, 0};
            nPT = fxSlow8(a, X, b2, Y, nM, dB - PenTot, kr >= 0 ? kr : (int)(NXH6(rd, 0) & 4095));
            if (nPT < 0) return kr >= 0 ? rd : rd + 1;
            d = dB + nPT - PenTot;
        } else {
            pan = penS(X0, X1, X2, XP, XQ, X0 ^ X3, X0 ^ X5, X1 ^ X4, X5r, ma, SHl, fxM, WF2);
            const int lb2 = lb + pan;
            if (ES && lb2 > 0) { const int k2 = kr >= 0 ? kr : (int)(NXH6(rd, 0) & 4095); if (k2 >= KTC6(lb2)) return kr >= 0 ? rd : rd + 1; }
            pbn = penS(Y0, Y1, Y2, YP, YQ, Y0 ^ Y3, Y0 ^ Y5, Y1 ^ Y4, Y5r, mb, SHl, fxM, WF2);
            d = dB + pan - pa0 + pbn - pb0;
        }
        if (kr < 0) { if (d > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(d)) return rd; } }
        else if (kr >= KTC6(d)) return rd;
        if (touched) {
            for (int i = 0; i < 4; i++) fxM[i] = nM[i];
            for (int g = 0; g < G; g++) { gcI[g] += ngP[g] - penI[g]; penI[g] = ngP[g]; }
            gcI[a] = na + ngP[a]; gcI[b2] = nb + ngP[b2]; PenTot = nPT;
        } else { gcI[a] = na + pan; gcI[b2] = nb + pbn; penI[a] = pan; penI[b2] = pbn; PenTot += pan - pa0 + pbn - pb0; }
        const int* ps = PSET6[pk];
        for (int i = 0; i < 4 && ps[i] >= 0; i++) { swap(bmk[a][ps[i]], bmk[b2][ps[i]]); swap(grp[a][ps[i]], grp[b2][ps[i]]); posBR[grp[a][ps[i]]] = a << 3 | ps[i]; posBR[grp[b2][ps[i]]] = b2 << 3 | ps[i]; }
        mkPRS(bmk[a], PR[a], ma); mkPRS(bmk[b2], PR[b2], mb);
        holeM = (holeM & ~(1u << a) & ~(1u << b2)) | (uint32_t)hasHoleG(a) << a | (uint32_t)hasHoleG(b2) << b2;
        gpsAcc++;
        return rd;
    }
    // 形の手。rd は反復の頭
    __attribute__((noinline)) const u64* shp6(const u64* rd) {
        const int a = (int)(NXH6(rd, 2) >> 27);
        rd += 3;
        if (a < SHFX) return rd;
        const u64 SHl = SH; const int W2 = WSH2;
        u64* p = PR[a];
        const u64 m2 = ~p[6], r5 = r5Of(bmk[a], m2), P = p[0] | PMK[a], Q = p[1] | QMK[a];
        const int na = gcS(P, Q, p[2], p[3], p[4], r5, m2, SHl, W2);
        const int pa0 = penI[a], sbd = ((int)m2 & (2 * SHB1I)) - SHB1I;
        const int dB = na - (gcI[a] - pa0) + sbd, lb = dB - pa0;
        shTry++;
        int kr = -1;
        if (lb > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(lb)) { fxLbRej++; return rd; } }
        const int pan = penS(bmk[a][0], bmk[a][1], bmk[a][2], P, Q, p[2], p[3], p[4], r5, m2, SHl, fxM, WF2);
        const int d = dB + pan - pa0;
        if (kr < 0) { if (d > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(d)) return rd; } }
        else if (kr >= KTC6(d)) return rd;
        gcI[a] = na + pan; PenTot += pan - pa0; penI[a] = pan;
        p[5] = r5; p[6] = m2; shp[a] ^= 1; shAcc++;
        holeM = (holeM & ~(1u << a)) | (uint32_t)hasHole(p[0], p[1], p[2], p[3], p[4], r5, SHl) << a;
        return rd;
    }
    // 普通の手・近い手の続き (下限で捨てなかった手)。rd は受理の乱数の位置 (下限 > 0 ならそれをまだ使っていない状態で渡す)。
    //   (a, r, b2, q) から組の新しい値を作り直し、正確な差 d・受理・更新を inner4S と同じ順で行う。na, nb は費用 (ループで計算済み)
    __attribute__((noinline)) const u64* exact6(const u64* rd, int code, int na, int nb) {
        const int a = code & 31, r = (code >> 5) & 7, b2 = (code >> 8) & 31, q = (code >> 13) & 7;
        const bool nn = (code >> 16) & 1;
        const u64 SHl = SH;
        const bool same = a == b2;
        const u64 va = bmk[a][r], vb = bmk[b2][q], dl = va ^ vb;
        const u64 *PA = PR[a], *PB = PR[b2];
        const int pq = PATM[q] ^ (D5[q] & (int)PB[6]), pa = PATM[r] ^ (D5[r] & (int)PA[6]) ^ (same ? pq : 0), pb = same ? 0 : pq;
        const u64 *MA = MK[pa], *MB = MK[pb];
        const u64 A0 = (PA[0] ^ (dl & MA[0])) | PMK[a], A1 = (PA[1] ^ (dl & MA[1])) | QMK[a], A2 = PA[2] ^ (dl & MA[2]), A3 = PA[3] ^ (dl & MA[3]), A4 = PA[4] ^ (dl & MA[4]), A5 = PA[5] ^ (dl & MA[5]);
        const u64 B0 = (PB[0] ^ (dl & MB[0])) | PMK[b2], B1 = (PB[1] ^ (dl & MB[1])) | QMK[b2], B2 = PB[2] ^ (dl & MB[2]), B3 = PB[3] ^ (dl & MB[3]), B4 = PB[4] ^ (dl & MB[4]), B5 = PB[5] ^ (dl & MB[5]);
        const int pa0 = penI[a], pb0 = same ? 0 : penI[b2];
        const int dB = na - (gcI[a] - pa0) + (same ? 0 : nb - (gcI[b2] - pb0));
        const bool touched = ((FXR[a] >> r) | (FXR[b2] >> q)) & 1;
        const int lb = touched ? dB - PenTot : dB - pa0 - pb0;
        int kr = -1;
        if (lb > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; }  // ループで kr < KT[lb] を確かめ済み (捨てない)
        fxExN++;
        int pan = 0, pbn = 0, nPT = 0, d; u64 nM[4];
        if (touched) {
            u64 Xa[8], Xb[8];
            for (int i = 0; i < 7; i++) Xa[i] = bmk[a][i];
            const int k2 = kr >= 0 ? kr : (int)(NXH6(rd, 0) & 4095);
            if (same) { Xa[r] = vb; Xa[q] = va; nPT = fxSlow8(a, Xa, -1, Xa, nM, dB - PenTot, k2); }
            else { for (int i = 0; i < 7; i++) Xb[i] = bmk[b2][i]; Xa[r] = vb; Xb[q] = va; nPT = fxSlow8(a, Xa, b2, Xb, nM, dB - PenTot, k2); }
            if (nPT < 0) return kr >= 0 ? rd : rd + 1;  // 08yg: 途中で捨てた (d > 0)
            d = dB + nPT - PenTot;
        } else {
            const int ca = (1 << r) | (same ? 1 << q : 0), cb = 1 << q;
            const u64* xa = bmk[a];
            pan = penS(xa[0] ^ (dl & (0 - (u64)(ca & 1))), xa[1] ^ (dl & (0 - (u64)((ca >> 1) & 1))), xa[2] ^ (dl & (0 - (u64)((ca >> 2) & 1))), A0, A1, A2, A3, A4, A5, PA[6], SHl, fxM, WF2);
            if (same) d = dB + pan - pa0;
            else {
                const int lb2 = lb + pan;  // 08yg: pbn の前に捨てられるか
                if (ES && lb2 > 0) { const int k2 = kr >= 0 ? kr : (int)(NXH6(rd, 0) & 4095); if (k2 >= KTC6(lb2)) return kr >= 0 ? rd : rd + 1; }
                const u64* xb = bmk[b2];
                pbn = penS(xb[0] ^ (dl & (0 - (u64)(cb & 1))), xb[1] ^ (dl & (0 - (u64)((cb >> 1) & 1))), xb[2] ^ (dl & (0 - (u64)((cb >> 2) & 1))), B0, B1, B2, B3, B4, B5, PB[6], SHl, fxM, WF2);
                d = dB + pan - pa0 + pbn - pb0;
            }
        }
        if (kr < 0) { if (d > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(d)) return rd; } }
        else if (kr >= KTC6(d)) return rd;
        if (touched) {
            for (int i = 0; i < 4; i++) fxM[i] = nM[i];
            for (int g = 0; g < G; g++) { gcI[g] += ngP[g] - penI[g]; penI[g] = ngP[g]; }
            gcI[b2] = nb + ngP[b2]; gcI[a] = na + ngP[a]; PenTot = nPT;
        } else {
            if (!same) { gcI[b2] = nb + pbn; penI[b2] = pbn; }
            gcI[a] = na + pan; penI[a] = pan; PenTot += pan - pa0 + (same ? 0 : pbn - pb0);
        }
        bmk[a][r] = vb; bmk[b2][q] = va;
        for (int j = 0; j < 6; j++) PR[b2][j] ^= dl & MB[j];
        for (int j = 0; j < 6; j++) PR[a][j] ^= dl & MA[j];
        const int ya = grp[b2][q], yb = grp[a][r];
        grp[a][r] = ya; grp[b2][q] = yb;
        posBR[ya] = a << 3 | r; posBR[yb] = b2 << 3 | q;
        holeM = (holeM & ~(1u << a) & ~(1u << b2)) | (uint32_t)hasHole(A0, A1, A2, A3, A4, A5, SHl) << a;
        if (!same) holeM |= (uint32_t)hasHole(B0, B1, B2, B3, B4, B5, SHl) << b2;
        if (nn) nnAcc++;
        return rd;
    }
    // ---- 08yn: gps6 / shp6 / exact6 と同じ処理・同じ判定・同じ乱数の使い方。下限に「変わらない組の罰」(直し役の色が変わらない手)、
    //   「E だけが変わる手の下限 LBT」(fxSlow9 の説明) を足す。下限が正なら受理の乱数をそこで使う (下限が正なら d も正で、元の道でも使う)。
    //   ブロックの罰は grpS (組ごと) で数え、受理したら pG・LBtot も更新する
    __attribute__((noinline)) const u64* gps7(const u64* rd) {
        // 頭: 下限 (変わらない組の罰・LBT 込み) で捨てるまで。捨てなかった手の続きは gps7t で (a, b2, pk) から計算し直す (頭のレジスタを空ける)
        const int a = (int)(NXH6(rd, 2) >> 27), b2 = (int)(NXH6(rd, 3) >> 27);
        if (a == b2) return rd + 4;
        const int pk = psel[(((u64)NXH6(rd, 4) * (unsigned)npsel) >> 32)];
        rd += 5;
        const u64 SHl = SH; const int W2 = WSH2;
        const u64* SM = SMK[pk];
        const u64* A = bmk[a]; const u64* B = bmk[b2];
#define XY(i) const u64 t##i = (A[i] ^ B[i]) & SM[i], X##i = A[i] ^ t##i, Y##i = B[i] ^ t##i
        XY(0); XY(1); XY(2); XY(3); XY(4); XY(5); XY(6);
#undef XY
        const u64 ma = PR[a][6], mb = PR[b2][6];
        const int na = gcS((X3 ^ X4) | PMK[a], (X5 ^ X6) | QMK[a], X0 ^ X3, X0 ^ X5, X1 ^ X4, X6 ^ (X2 ^ ((X1 ^ X2) & ma)), ma, SHl, W2);
        const int nb = gcS((Y3 ^ Y4) | PMK[b2], (Y5 ^ Y6) | QMK[b2], Y0 ^ Y3, Y0 ^ Y5, Y1 ^ Y4, Y6 ^ (Y2 ^ ((Y1 ^ Y2) & mb)), mb, SHl, W2);
        const int pa0 = penI[a], pb0 = penI[b2];
        const int dB = na + nb - (gcI[a] - pa0) - (gcI[b2] - pb0);
        const bool touched = ((FXR[a] | FXR[b2]) & RSM[pk]) != 0;
        int lbx;
        if (!touched) lbx = dB - pa0 - pb0 + bs3(pG[a] & KEEPP[ma & 1][pk]) + bs3(pG[b2] & KEEPP[mb & 1][pk]);
        else lbx = dB - PenTot + (((FXRD[a] | FXRD[b2]) & RSM[pk]) == 0 ? LBtot - LBT[pa0] - LBT[pb0] : 0);
        gpsTry++;
        int kr = -1;
        if (lbx > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(lbx)) { ynRej2++; return rd; } }
        return gps7t(rd, a, b2, pk, kr, na, nb);
    }
    __attribute__((noinline)) const u64* gps7t(const u64* rd, int a, int b2, int pk, int kr, int na, int nb) {
        const u64 SHl = SH;
        const u64* SM = SMK[pk];
        const u64* A = bmk[a]; const u64* B = bmk[b2];
#define XY(i) const u64 t##i = (A[i] ^ B[i]) & SM[i], X##i = A[i] ^ t##i, Y##i = B[i] ^ t##i
        XY(0); XY(1); XY(2); XY(3); XY(4); XY(5); XY(6);
#undef XY
        const u64 XP = (X3 ^ X4) | PMK[a], XQ = (X5 ^ X6) | QMK[a], YP = (Y3 ^ Y4) | PMK[b2], YQ = (Y5 ^ Y6) | QMK[b2];
        const u64 ma = PR[a][6], mb = PR[b2][6], X5r = X6 ^ (X2 ^ ((X1 ^ X2) & ma)), Y5r = Y6 ^ (Y2 ^ ((Y1 ^ Y2) & mb));
        const int pa0 = penI[a], pb0 = penI[b2];
        const int dB = na + nb - (gcI[a] - pa0) - (gcI[b2] - pb0);
        const bool touched = ((FXR[a] | FXR[b2]) & RSM[pk]) != 0;
        const int lb = touched ? dB - PenTot : dB - pa0 - pb0;
        int pan = 0, pbn = 0, nPT = 0, d; u64 nM[4]; unsigned gan = 0, gbn = 0;
        if (touched) {
            const u64 X[8] = {X0, X1, X2, X3, X4, X5, X6, 0}, Y[8] = {Y0, Y1, Y2, Y3, Y4, Y5, Y6, 0};
            nPT = fxSlow9(a, X, b2, Y, nM, dB - PenTot, kr >= 0 ? kr : (int)(NXH6(rd, 0) & 4095), ((FXRD[a] | FXRD[b2]) & RSM[pk]) == 0);
            if (nPT < 0) return kr >= 0 ? rd : rd + 1;
            d = dB + nPT - PenTot;
        } else {
            const u64 D0 = fxM[0], DX = fxM[0] ^ fxM[1], E0 = fxM[2], EX = fxM[2] ^ fxM[3];
            gan = grpS(X0, X1, X2, XP, XQ, X0 ^ X3, X0 ^ X5, X1 ^ X4, X5r, ma, SHl, D0, DX, E0, EX, WF2); pan = bs3(gan);
            const int lb2 = lb + pan + bs3(pG[b2] & KEEPP[mb & 1][pk]);
            if (lb2 > 0) { const int k2 = kr >= 0 ? kr : (int)(NXH6(rd, 0) & 4095); if (k2 >= KTC6(lb2)) return kr >= 0 ? rd : rd + 1; }
            gbn = grpS(Y0, Y1, Y2, YP, YQ, Y0 ^ Y3, Y0 ^ Y5, Y1 ^ Y4, Y5r, mb, SHl, D0, DX, E0, EX, WF2); pbn = bs3(gbn);
            d = dB + pan - pa0 + pbn - pb0;
        }
        if (kr < 0) { if (d > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(d)) return rd; } }
        else if (kr >= KTC6(d)) return rd;
        if (touched) { takeAll(nM, nPT); gcI[a] = na + ngP[a]; gcI[b2] = nb + ngP[b2]; }
        else {
            gcI[a] = na + pan; gcI[b2] = nb + pbn; LBtot += LBT[pan] - LBT[pa0] + LBT[pbn] - LBT[pb0];
            penI[a] = pan; penI[b2] = pbn; setPG(a, gan); setPG(b2, gbn); PenTot += pan - pa0 + pbn - pb0;
        }
        const int* ps = PSET6[pk];
        for (int i = 0; i < 4 && ps[i] >= 0; i++) { swap(bmk[a][ps[i]], bmk[b2][ps[i]]); swap(grp[a][ps[i]], grp[b2][ps[i]]); posBR[grp[a][ps[i]]] = a << 3 | ps[i]; posBR[grp[b2][ps[i]]] = b2 << 3 | ps[i]; }
        mkPRS(bmk[a], PR[a], ma); mkPRS(bmk[b2], PR[b2], mb);
        setHM(a, holeMkG(a)); setHM(b2, holeMkG(b2));
        gpsAcc++;
        return rd;
    }
    // 形の手: 形を変えても A 組 (穴 hA、色 x0, x3, x5) は変わらない
    __attribute__((noinline)) const u64* shp7(const u64* rd) {
        const int a = (int)(NXH6(rd, 2) >> 27);
        rd += 3;
        if (a < SHFX) return rd;
        const u64 SHl = SH; const int W2 = WSH2;
        u64* p = PR[a];
        const u64 m2 = ~p[6], r5 = r5Of(bmk[a], m2), P = p[0] | PMK[a], Q = p[1] | QMK[a];
        const int na = gcS(P, Q, p[2], p[3], p[4], r5, m2, SHl, W2);
        const int pa0 = penI[a], sbd = ((int)m2 & (2 * SHB1I)) - SHB1I;
        const int dB = na - (gcI[a] - pa0) + sbd, lb = dB - pa0, lbx = lb + (int)(pG[a] & 255u);
        shTry++;
        int kr = -1;
        if (lbx > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(lbx)) { ynRej2++; return rd; } }
        const unsigned gan = grpS(bmk[a][0], bmk[a][1], bmk[a][2], P, Q, p[2], p[3], p[4], r5, m2, SHl, fxM[0], fxM[0] ^ fxM[1], fxM[2], fxM[2] ^ fxM[3], WF2);
        const int pan = bs3(gan);
        const int d = dB + pan - pa0;
        if (kr < 0) { if (d > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(d)) return rd; } }
        else if (kr >= KTC6(d)) return rd;
        gcI[a] = na + pan; PenTot += pan - pa0; LBtot += LBT[pan] - LBT[pa0]; penI[a] = pan;
        p[5] = r5; p[6] = m2; shp[a] ^= 1; shAcc++;
        setPG(a, gan);
        setHM(a, holeMk(P, Q, p[2], p[3], p[4], r5, SHl));
        return rd;
    }
    // 普通の手・近い手の続き。ループで下限 (変わらない組の罰・LBT 込み) で捨てなかった手
    template <int CHK> __attribute__((noinline)) const u64* exact7(const u64* rd, int code, int na, int nb) {
        const int a = code & 31, r = (code >> 5) & 7, b2 = (code >> 8) & 31, q = (code >> 13) & 7;
        const bool nn = (code >> 16) & 1;
        const u64 SHl = SH;
        const bool same = a == b2;
        const u64 va = bmk[a][r], vb = bmk[b2][q], dl = va ^ vb;
        const u64 *PA = PR[a], *PB = PR[b2];
        const int pq = PATM[q] ^ (D5[q] & (int)PB[6]), pa = PATM[r] ^ (D5[r] & (int)PA[6]) ^ (same ? pq : 0), pb = same ? 0 : pq;
        const u64 *MA = MK[pa], *MB = MK[pb];
        const u64 A0 = (PA[0] ^ (dl & MA[0])) | PMK[a], A1 = (PA[1] ^ (dl & MA[1])) | QMK[a], A2 = PA[2] ^ (dl & MA[2]), A3 = PA[3] ^ (dl & MA[3]), A4 = PA[4] ^ (dl & MA[4]), A5 = PA[5] ^ (dl & MA[5]);
        const u64 B0 = (PB[0] ^ (dl & MB[0])) | PMK[b2], B1 = (PB[1] ^ (dl & MB[1])) | QMK[b2], B2 = PB[2] ^ (dl & MB[2]), B3 = PB[3] ^ (dl & MB[3]), B4 = PB[4] ^ (dl & MB[4]), B5 = PB[5] ^ (dl & MB[5]);
        const int pa0 = penI[a], pb0 = same ? 0 : penI[b2];
        const int dB = na - (gcI[a] - pa0) + (same ? 0 : nb - (gcI[b2] - pb0));
        const bool touched = ((FXR[a] >> r) | (FXR[b2] >> q)) & 1;
        const int lb = touched ? dB - PenTot : dB - pa0 - pb0;
        int kr = -1;
        if (CHK) {  // ループでは下限 lb だけを確かめた: ここで変わらない組の罰・LBT を足した下限で確かめる
            int lbx = lb;
            if (!touched) { const int sa = (int)PA[6] & 1; lbx += bs3(pG[a] & KEEPM[sa][r] & (same ? KEEPM[sa][q] : ~0u)) + (same ? 0 : bs3(pG[b2] & KEEPM[(int)PB[6] & 1][q])); }
            else if (!(((FXRD[a] >> r) | (FXRD[b2] >> q)) & 1)) lbx += LBtot - LBT[pa0] - LBT[pb0];
            if (lbx > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(lbx)) { ynRej++; return rd; } }
        } else if (lb > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; }  // ループで kr < KT[下限] を確かめ済み (捨てない)
        fxExN++;
        int pan = 0, pbn = 0, nPT = 0, d; u64 nM[4]; unsigned gan = 0, gbn = 0;
        if (touched) {
            u64 Xa[8], Xb[8];
            for (int i = 0; i < 7; i++) Xa[i] = bmk[a][i];
            const int k2 = kr >= 0 ? kr : (int)(NXH6(rd, 0) & 4095);
            const bool eOnly = !(((FXRD[a] >> r) | (FXRD[b2] >> q)) & 1);
            if (same) { Xa[r] = vb; Xa[q] = va; nPT = fxSlow9(a, Xa, -1, Xa, nM, dB - PenTot, k2, eOnly); }
            else { for (int i = 0; i < 7; i++) Xb[i] = bmk[b2][i]; Xa[r] = vb; Xb[q] = va; nPT = fxSlow9(a, Xa, b2, Xb, nM, dB - PenTot, k2, eOnly); }
            if (nPT < 0) return kr >= 0 ? rd : rd + 1;
            d = dB + nPT - PenTot;
        } else {
            const u64 D0 = fxM[0], DX = fxM[0] ^ fxM[1], E0 = fxM[2], EX = fxM[2] ^ fxM[3];
            const int ca = (1 << r) | (same ? 1 << q : 0), cb = 1 << q;
            const u64* xa = bmk[a];
            gan = grpS(xa[0] ^ (dl & (0 - (u64)(ca & 1))), xa[1] ^ (dl & (0 - (u64)((ca >> 1) & 1))), xa[2] ^ (dl & (0 - (u64)((ca >> 2) & 1))), A0, A1, A2, A3, A4, A5, PA[6], SHl, D0, DX, E0, EX, WF2);
            pan = bs3(gan);
            if (same) d = dB + pan - pa0;
            else {
                const int lb2 = lb + pan + bs3(pG[b2] & KEEPM[PB[6] & 1][q]);  // b2 の変わらない組の罰
                if (lb2 > 0) { const int k2 = kr >= 0 ? kr : (int)(NXH6(rd, 0) & 4095); if (k2 >= KTC6(lb2)) return kr >= 0 ? rd : rd + 1; }
                const u64* xb = bmk[b2];
                gbn = grpS(xb[0] ^ (dl & (0 - (u64)(cb & 1))), xb[1] ^ (dl & (0 - (u64)((cb >> 1) & 1))), xb[2] ^ (dl & (0 - (u64)((cb >> 2) & 1))), B0, B1, B2, B3, B4, B5, PB[6], SHl, D0, DX, E0, EX, WF2);
                pbn = bs3(gbn);
                d = dB + pan - pa0 + pbn - pb0;
            }
        }
        if (kr < 0) { if (d > 0) { kr = (int)(NXH6(rd, 0) & 4095); rd++; if (kr >= KTC6(d)) return rd; } }
        else if (kr >= KTC6(d)) return rd;
        if (touched) { takeAll(nM, nPT); gcI[b2] = nb + ngP[b2]; gcI[a] = na + ngP[a]; }
        else {
            if (!same) { gcI[b2] = nb + pbn; LBtot += LBT[pbn] - LBT[pb0]; penI[b2] = pbn; setPG(b2, gbn); }
            gcI[a] = na + pan; LBtot += LBT[pan] - LBT[pa0]; penI[a] = pan; setPG(a, gan); PenTot += pan - pa0 + (same ? 0 : pbn - pb0);
        }
        bmk[a][r] = vb; bmk[b2][q] = va;
        for (int j = 0; j < 6; j++) PR[b2][j] ^= dl & MB[j];
        for (int j = 0; j < 6; j++) PR[a][j] ^= dl & MA[j];
        const int ya = grp[b2][q], yb = grp[a][r];
        grp[a][r] = ya; grp[b2][q] = yb;
        posBR[ya] = a << 3 | r; posBR[yb] = b2 << 3 | q;
        setHM(a, holeMk(A0, A1, A2, A3, A4, A5, SHl));
        if (!same) setHM(b2, holeMk(B0, B1, B2, B3, B4, B5, SHl));
        if (nn) nnAcc++;
        return rd;
    }
    // 08yg: 組分けの本体 (inner4S と同じ処理・同じ乱数・同じ判定・同じ状態の変化)。n 反復 (n <= 64)、その間 Tt・WSH2 は一定。
    //   乱数: 列の続きを 2 本の鎖で作る (rb に書く値・順は 1 本で作るのと同じ)。鎖 A (SSE2 の欄 0) は [wp, wp + nK) を、鎖 B (欄 1) はその先
    //   [wp + nK, wp + 2nK) を、1 反復に K 個ずつ。B の始めの状態は A の状態から nK 歩先 (jump)。2 本は互いに依らないので直列の鎖が半分になり、
    //   SSE2 の 1 命令で 2 本ぶん進むので命令も約半分。読むのは A の書いた所まで: 1 反復に読むのは最大 10 個、A が作るのは K 個なので、
    //   始めの先行 (wp - rp) が n (10 - K) 以上あれば足りる (run4 で 600 以上にしてから呼ぶ)。終わると列は B の終わりまで続いている
    //   ループに残すのは、普通の手・近い手の下限 lb の計算と下限で捨てる判定、乱数作り、手の種類の分岐だけ。ほかは関数 (gps6, shp6, exact6, shMove6)
    // 欄 1 (上の 64 ビット) を rb に書く (movhps)。asm の出力を u64 にしておくので、コンパイラから見ても u64 の書き込み
    //   (_mm_storeh_pd は double として書くので、u64 として読む所との型の食い違いを避ける)
    static inline void hiStore(u64* p, __m128i v) { asm("movhps %1, %0" : "=m"(*p) : "x"(v)); }
    // 08yn: YNT = 1 で gps7 / shp7 / exact7 / shMove7 と、下限 (変わらない組の罰・LBT 込み) で捨てる判定
    template <int K, int CST, int YNT> __attribute__((noinline)) void innerG(int n) {
        const u64* rd = rb + rp; u64* wr = rb + wp;
        const u64 gA = gx, gB = n == 64 ? jump(K == 4 ? 0 : K == 3 ? 1 : 2, gA) : jumpSlow(gA, n * K);
        u64* wrB = wr + n * K; u64* const wrEnd = wrB;
        __m128i v = _mm_set_epi64x((long long)gB, (long long)gA);  // 欄 0 = 鎖 A、欄 1 = 鎖 B
        const u64 SHl0 = SH; const int W2 = WSH2;
        u64 SHl = SHl0;
        const int SHSWl = CST ? 16 : SHSW, GPSl = CST ? 4 : GPS, NNPl = CST ? 4 : NNP, NNKl = CST ? 4 : NNK, SHPl = CST ? 2 : SHP;
        while (wr != wrEnd) {
#define GEN2(j) (v = _mm_xor_si128(v, _mm_slli_epi64(v, 13)), v = _mm_xor_si128(v, _mm_srli_epi64(v, 7)), v = _mm_xor_si128(v, _mm_slli_epi64(v, 17)), \
                 _mm_storel_epi64((__m128i*)(wr + (j)), v), hiStore(wrB + (j), v))
            GEN2(0);
            if (K >= 3) { GEN2(1); GEN2(2); }
            if (K >= 4) GEN2(3);
            wr += K; wrB += K;
#undef GEN2
            if ((int)(NXH6(rd, 0) & 1023) < SHSWl) { rp = (unsigned)(rd - rb) + 1; if (YNT) shMove7(Tt); else shMove6(Tt); rd = rb + rp; SHl = SH; continue; }
            if ((int)(NXH6(rd, 1) & 31) < GPSl) { rd = YNT ? gps7(rd) : gps6(rd); continue; }
            if ((int)((NXH6(rd, 1) >> 5) & 31) < SHPl) { rd = YNT ? shp7(rd) : shp6(rd); continue; }
            int a, b2, r, q, nn = 0;
            if ((int)(NXH6(rd, 2) & 31) < NNPl) {
                const int a1 = (int)(NXH6(rd, 3) >> 27);
                const unsigned rq = NXH6(rd, 4);
                const int r1 = rq % 7;
                const int bb = (rq >> 8) & 1;
                const int pt = PT2[r1][bb] ^ (PT2X[r1][bb] & (int)PR[a1][6]);  // 形ごとの相手 (S1 の役 2 は -1)
                if (pt < 0) { rd += 5; continue; }
                const int y = grp[a1][pt];
                const int xx = NN4[y][((u64)NXH6(rd, 5) * (unsigned)NNKl) >> 32];
                const int br = posBR[xx];
                if (br == (a1 << 3 | r1)) { rd += 6; continue; }
                rd += 9;
                a = a1; r = r1; b2 = br >> 3; q = br & 7; nn = 1; nnTry++;
            } else {
                a = (int)(NXH6(rd, 3) >> 27); b2 = (int)(NXH6(rd, 4) >> 27);
                const unsigned rq = NXH6(rd, 5);
                r = rq & 7; q = (rq >> 3) & 7;
                rd += 6;
                if (a == b2 && r == q) continue;
            }
            const bool same = a == b2;
            const u64 dl = bmk[a][r] ^ bmk[b2][q];
            const u64 *PA = PR[a], *PB = PR[b2];
            const int pq = PATM[q] ^ (D5[q] & (int)PB[6]), pa = PATM[r] ^ (D5[r] & (int)PA[6]) ^ (same ? pq : 0), pb = same ? 0 : pq;
            const u64 *MA = MK[pa], *MB = MK[pb];
            const int na = gcS((PA[0] ^ (dl & MA[0])) | PMK[a], (PA[1] ^ (dl & MA[1])) | QMK[a], PA[2] ^ (dl & MA[2]), PA[3] ^ (dl & MA[3]), PA[4] ^ (dl & MA[4]), PA[5] ^ (dl & MA[5]), PA[6], SHl, W2);
            const int nb = gcS((PB[0] ^ (dl & MB[0])) | PMK[b2], (PB[1] ^ (dl & MB[1])) | QMK[b2], PB[2] ^ (dl & MB[2]), PB[3] ^ (dl & MB[3]), PB[4] ^ (dl & MB[4]), PB[5] ^ (dl & MB[5]), PB[6], SHl, W2);
            // 下限 lb (exact6 と同じ式): 直し役の色が変わらない手は罰が全部 0 になったとき、変わる手は罰の和 PenTot がすべて消えたとき
            const int pa0 = penI[a], pb0 = same ? 0 : penI[b2];
            const int dB = na - (gcI[a] - pa0) + (same ? 0 : nb - (gcI[b2] - pb0));
            const bool touched = ((FXR[a] >> r) | (FXR[b2] >> q)) & 1;
            const int lb = touched ? dB - PenTot : dB - pa0 - pb0;
            if (YNT == 3) {  // 08yn: 足した下限で 1 回だけ確かめる
                int lbx = lb;
                if (!touched) {
                    const int sa = (int)PA[6] & 1;
                    lbx += bs3(pG[a] & KEEPM[sa][r] & (same ? KEEPM[sa][q] : ~0u)) + (same ? 0 : bs3(pG[b2] & KEEPM[(int)PB[6] & 1][q]));
                } else if (!(((FXRD[a] >> r) | (FXRD[b2] >> q)) & 1)) lbx += LBtot - LBT[pa0] - LBT[pb0];
                if (lbx > 0) { const int kr = (int)(NXH6(rd, 0) & 4095); if (kr >= KTC6(lbx)) { rd++; fxLbRej++; continue; } }
                rd = exact7<0>(rd, a | r << 5 | b2 << 8 | q << 13 | nn << 16, na, nb);
                continue;
            }
            if (lb > 0) { const int kr = (int)(NXH6(rd, 0) & 4095); if (kr >= KTC6(lb)) { rd++; fxLbRej++; continue; } }
            if (YNT == 1) {
                // 08yn: 下限に、直し役の色が変わらない手では a, b2 の変わらない組の罰を、E だけが変わる手では LBT を足す
                int lbx = lb;
                if (!touched) {
                    const int sa = (int)PA[6] & 1;
                    lbx += bs3(pG[a] & KEEPM[sa][r] & (same ? KEEPM[sa][q] : ~0u)) + (same ? 0 : bs3(pG[b2] & KEEPM[(int)PB[6] & 1][q]));
                } else if (!(((FXRD[a] >> r) | (FXRD[b2] >> q)) & 1)) lbx += LBtot - LBT[pa0] - LBT[pb0];
                if (lbx > 0 && lbx > lb) { const int kr = (int)(NXH6(rd, 0) & 4095); if (kr >= KTC6(lbx)) { rd++; ynRej++; continue; } }
                rd = exact7<0>(rd, a | r << 5 | b2 << 8 | q << 13 | nn << 16, na, nb);
                continue;
            }
            if (YNT == 2) { rd = exact7<1>(rd, a | r << 5 | b2 << 8 | q << 13 | nn << 16, na, nb); continue; }  // 下限の足しは exact7 の頭で
            rd = exact6(rd, a | r << 5 | b2 << 8 | q << 13 | nn << 16, na, nb);
        }
        rp = (unsigned)(rd - rb); wp = (unsigned)(wrB - rb);
        gx = (u64)_mm_cvtsi128_si64(_mm_unpackhi_epi64(v, v));  // 列の最後 (鎖 B の最後の値) = 次の状態
    }
#undef KTC6
#undef NXH6
    // run3 と同じ処理 (同じ乱数・同じ判定) を run2 の作りで。既定の設定 (run2 と同じ条件) のときだけ使う
    void run4(XR64& rgo, bool DTIME, long long IT1, double tG0, double tG1) {
        static const int PARTN[8] = {2, 1, 1, 2, 2, 2, 2, 0};
        static const int PARTL[8][2] = {{3, 5}, {4, -1}, {6, -1}, {4, 0}, {3, 1}, {6, 0}, {5, 2}, {-1, -1}};
        static const int PSET[10][4] = {{3, 4, -1, -1}, {5, 6, -1, -1}, {1, 4, -1, -1}, {2, 6, -1, -1}, {0, 3, 5, -1}, {1, 3, 4, -1},
                                        {2, 5, 6, -1}, {0, 1, 3, 4}, {0, 2, 5, 6}, {0, 3, -1, -1}};
        for (int r = 0; r < 8; r++) for (int b = 0; b < 2; b++) PT2[r][b] = PARTL[r][PARTN[r] == 2 ? b : 0];
        static const int PAT0[9] = {1 << 2 | 1 << 3, 1 << 4, 1 << 5, 1 << 0 | 1 << 2, 1 << 0 | 1 << 4, 1 << 1 | 1 << 3, 1 << 1 | 1 << 5, 0, 0};
        for (int r = 0; r < 9; r++) PATM[r] = PAT0[r];
        for (int m = 0; m < 64; m++) for (int j = 0; j < 8; j++) MK[m][j] = (j < 6 && (m >> j & 1)) ? ~0ULL : 0ULL;
        for (int k = 0; k < 10; k++) { RSM[k] = 0; for (int i = 0; i < 8; i++) SMK[k][i] = 0; for (int i = 0; i < 4 && PSET[k][i] >= 0; i++) { SMK[k][PSET[k][i]] = ~0ULL; RSM[k] |= 1 << PSET[k][i]; } }
        for (int g = 0; g < G; g++) mkPR(bmk[g], PR[g]);
        for (int y = 0; y < P; y++) { posBR[y] = posB[y] << 3 | posR[y]; for (int i = 0; i < 4; i++) NN4[y][i] = i < NNK ? NNL[y][i] : 0; }
        for (int g = 0; g < G; g++) { PMK[g] = QMK[g] = 0; FXR[g] = 0; }
        PMK[fxg0] = ~SH; QMK[fxg1] = ~SH; FXR[fxg0] |= 1 << 3 | 1 << 4; FXR[fxg1] |= 1 << 5 | 1 << 6;
        fxMk2(bmk[fxg0], bmk[fxg1], SH, fxM);
        if (SHAPED) {
            // 08yd: 形 (run2 の形つきと同じ準備)。組の番号 5 と 6 を形で、役の相手 PT2X、変わる組の差 D5
            static const int PARTNS[2][8] = {{2, 1, 1, 2, 2, 2, 2, 0}, {2, 2, 0, 2, 2, 2, 2, 0}};
            static const int PARTLS[2][8][2] = {{{3, 5}, {4, -1}, {6, -1}, {4, 0}, {3, 1}, {6, 0}, {5, 2}, {-1, -1}},
                                                {{3, 5}, {4, 6}, {-1, -1}, {4, 0}, {3, 1}, {6, 0}, {5, 1}, {-1, -1}}};
            int T2[2][8][2];
            for (int sh = 0; sh < 2; sh++) for (int r = 0; r < 8; r++) for (int b = 0; b < 2; b++) T2[sh][r][b] = PARTNS[sh][r] == 0 ? -1 : PARTLS[sh][r][PARTNS[sh][r] == 2 ? b : 0];
            for (int r = 0; r < 8; r++) for (int b = 0; b < 2; b++) PT2X[r][b] = T2[0][r][b] ^ T2[1][r][b];
            static const int PAT1[9] = {1 << 2 | 1 << 3, 1 << 4 | 1 << 5, 0, 1 << 0 | 1 << 2, 1 << 0 | 1 << 4, 1 << 1 | 1 << 3, 1 << 1 | 1 << 5, 0, 0};
            for (int r = 0; r < 9; r++) D5[r] = PAT0[r] ^ PAT1[r];
            for (int g = 0; g < G; g++) mkPRS(bmk[g], PR[g], shp[g] ? ~0ULL : 0ULL);
        }
        PenTot = 0;
        for (int g = 0; g < G; g++) { penI[g] = penG(bmk[g], g, SH, fxM); PenTot += penI[g]; gcI[g] = baseG(g, SH, WSH2) + penI[g]; }
        holeM = 0; for (int g = 0; g < G; g++) if (hasHoleG(g)) holeM |= 1u << g;
        auto since0 = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - PROG_T0).count(); };
        lastx = gx = rgo.x; rp = wp = 0;
        const bool GFCHK = getenv("AHC_GFCHK") != nullptr;
        // 08yg: 速い道 (innerG、KT の差分、shMove6・fxSlow8)。AHC_YG=0 で 08ye の道 (inner4S)。形を使わないとき (inner4) は KT の差分だけ
        if (!jtOK) mkJT();
        const bool YG = envd("AHC_YG", 1) != 0 && jtOK;
        ES = WF2 >= 0 && sW1D >= 0 && sW1E >= 0;
        // 08yn: 組ごとの罰の準備。GOK (組ごとの罰が 1 バイトに収まり、罰が 0 以上) でなければ 08ym の道
        HM[0] = 0; for (int g = 0; g < G; g++) setHM(g, holeMkG(g));
        YN = envd("AHC_YN", 1) != 0;
        YNV = (int)envd("AHC_YNV", 3);  // 08yn: 足した下限をどこで確かめるか (1: ループで lb の後にもう 1 回、2: exact7 の頭、3: ループで lb の代わりに 1 回)
        GOK = YN && ES && max(WF2, max(sW1D, sW1E)) <= 36 && SHAPED;
        {
            const bool EOK = sW1E == 0 && WF2 > 0 && WF2 >= sW1D && sW1D >= 0;
            for (int v = 0; v < 256; v++) LBT[v] = EOK ? sW1D * ((v + WF2 - 1) / WF2) : 0;
            for (int g = 0; g < G; g++) FXRD[g] = g == fxg0 ? (1 << 3 | 1 << 4) : 0;
            // 役 r で変わる組 (A = 1, B = 2, C = 4)。形 S0: t0 → A、t1 → B、t2 → C、t3・t4 → A, B、t5・t6 → A, C、t7 → なし。
            //   S1 (B が D と E の両方の下): t1 → B、t2 → なし、t3〜t6 → A, B
            static const unsigned AFF[2][8] = {{1, 2, 4, 3, 3, 5, 5, 0}, {1, 2, 0, 3, 3, 3, 3, 0}};
            auto keep = [](unsigned af) { unsigned k = 0; for (int c = 0; c < 3; c++) if (!(af >> c & 1)) k |= 255u << (8 * c); return k; };
            for (int sh = 0; sh < 2; sh++) {
                for (int r = 0; r < 8; r++) KEEPM[sh][r] = keep(AFF[sh][r]);
                for (int k = 0; k < 10; k++) { unsigned af = 0; for (int i = 0; i < 4 && PSET[k][i] >= 0; i++) af |= AFF[sh][PSET[k][i]]; KEEPP[sh][k] = keep(af); }
            }
            LBtot = 0;
            for (int g = 0; g < G; g++) {
                setPG(g, grpOfX(bmk[g], g, SH, fxM)); LBtot += GOK ? LBT[penI[g]] : 0;
                if (GOK && bs3(pG[g]) != penI[g]) { cerr << "08yn: grp sum mismatch g=" << g << " -> YN off" << endl; GOK = false; }
            }
        }
        const bool CSTOK = SHSW == 16 && GPS == 4 && NNP == 4 && NNK == 4 && SHP == 2 && envd("AHC_GFCST", 1) != 0;  // innerG<., 1> (手の割合が既定の値)
        bool ktOK = false; int ktZ = KTN;  // ktZ: KT[d] (d >= ktZ) は 0
        double Tt = this->Tt;
        long long it = 0;
        for (;;) {
            if (!DTIME && it >= IT1) break;
            double prog;
            if (DTIME) { prog = (since0() - tG0) / (tG1 - tG0); if (prog >= 1) break; }
            else prog = (double)it / IT1;
            Tt = T0g * pow(T1g / T0g, prog);
            if (WSH0 > 0) {
                double wc = prog >= WSHP ? WSH : WSH0 * pow(WSH / WSH0, prog / WSHP);
                int w2 = (int)lround(2 * wc);
                if (w2 != WSH2) { WSH2 = w2; for (int g = 0; g < G; g++) gcI[g] = baseG(g, SH, WSH2) + penI[g]; }
            }
            this->Tt = Tt;
            KT[0] = 4096;
            if (!ktOK) {
                for (int d = 1; d < KTN; d++) {
                    int lo = 0, hi = KT[d - 1];
                    while (lo < hi) { int m = (lo + hi) >> 1; if (0.5 * d < Tt * logU[m]) lo = m + 1; else hi = m; }
                    KT[d] = lo;
                }
                ktOK = YG; ktZ = KTN;
            } else {
                // 08yg: 前の KT[d] から少しずつ動かして同じ境を求める (0.5 d < Tt logU[k] は k について単調なので、境は 1 つ。2 分探索と同じ値)。
                //   KT[d-1] = 0 になったら、その先は前に 0 でなかった所 (ktZ 未満) まで 0 を書くだけ (KT[d] <= KT[d-1])
                int d = 1;
                for (; d < KTN; d++) {
                    const int hi = KT[d - 1];
                    if (hi == 0) break;
                    int b = KT[d] < hi ? KT[d] : hi;
                    while (b > 0 && !(0.5 * d < Tt * logU[b - 1])) b--;
                    while (b < hi && 0.5 * d < Tt * logU[b]) b++;
                    KT[d] = b;
                }
                for (int e = d; e < ktZ; e++) KT[e] = 0;
                ktZ = d;
            }
            long long end = it + 256;
            if (!DTIME && end > IT1) end = IT1;
            for (long long i0 = it; i0 < end; i0 += 64) {
                int n = (int)min(64LL, end - i0);
                if (YG && SHAPED) {
                    // 08yg: 先行を 600 以上に (innerG で K = 4 は 64 (10 - 4) = 384、K = 3 は 448、K = 1 は 576 要る)。
                    //   1 反復に K 個ずつ 2 本 = 2K 個作る (使うのは平均 6.7〜7.1 個): 先行が 700 未満なら K = 4 (増える)、3000 未満なら 3 (減る)、それ以上なら 1
                    rbPrep2(600);
                    const unsigned lead = wp - rp, wp0 = wp;
                    if (GOK && YNV == 1) {
                        if (CSTOK) { if (lead < 700) innerG<4, 1, 1>(n); else if (lead < 3000) innerG<3, 1, 1>(n); else innerG<1, 1, 1>(n); }
                        else { if (lead < 700) innerG<4, 0, 1>(n); else if (lead < 3000) innerG<3, 0, 1>(n); else innerG<1, 0, 1>(n); }
                    } else if (GOK && YNV == 2) {
                        if (CSTOK) { if (lead < 700) innerG<4, 1, 2>(n); else if (lead < 3000) innerG<3, 1, 2>(n); else innerG<1, 1, 2>(n); }
                        else { if (lead < 700) innerG<4, 0, 2>(n); else if (lead < 3000) innerG<3, 0, 2>(n); else innerG<1, 0, 2>(n); }
                    } else if (GOK) {
                        if (CSTOK) { if (lead < 700) innerG<4, 1, 3>(n); else if (lead < 3000) innerG<3, 1, 3>(n); else innerG<1, 1, 3>(n); }
                        else { if (lead < 700) innerG<4, 0, 3>(n); else if (lead < 3000) innerG<3, 0, 3>(n); else innerG<1, 0, 3>(n); }
                    } else {
                        if (CSTOK) { if (lead < 700) innerG<4, 1, 0>(n); else if (lead < 3000) innerG<3, 1, 0>(n); else innerG<1, 1, 0>(n); }
                        else { if (lead < 700) innerG<4, 0, 0>(n); else if (lead < 3000) innerG<3, 0, 0>(n); else innerG<1, 0, 0>(n); }
                    }
                    if (GFCHK) {  // 08yg: 検査。書いた乱数が 1 本の xorshift の列の続きか、読んだ所が書いた所を越えていないか
                        bool bad = rp > wp || gx != rb[wp - 1];
                        for (unsigned k = wp0 > 0 ? wp0 : 1; k < wp; k++) bad |= rb[k] != xsStep(rb[k - 1], 1);
                        if (bad) { static int nb = 0; if (nb++ < 5) cerr << "GFG rng bad it=" << i0 << endl; }
                    }
                } else {
                rbPrep();
                unsigned lead = wp - rp;
                if (!SHAPED) { if (lead < 300) inner4<7>(n); else if (lead < 520) inner4<6>(n); else inner4<3>(n); }
                else { if (lead < 300) inner4S<7>(n); else if (lead < 520) inner4S<6>(n); else inner4S<3>(n); }
                }
                if (GFCHK && SHAPED) {  // 08yd: 検査 (AHC_GFCHK=1)。組・形のマスク・罰・費用が bmk と shp から作り直した値と同じか
                    u64 tM[4]; fxMk2(bmk[fxg0], bmk[fxg1], SH, tM);
                    bool badM = tM[0] != fxM[0] || tM[1] != fxM[1] || tM[2] != fxM[2] || tM[3] != fxM[3];
                    int pt = 0;
                    for (int g = 0; g < G; g++) {
                        u64 t[8]; mkPRS(bmk[g], t, shp[g] ? ~0ULL : 0ULL);
                        bool bad = badM;
                        for (int j = 0; j < 7; j++) bad |= t[j] != PR[g][j];
                        const int pg = penG(bmk[g], g, SH, fxM); pt += pg;
                        bad |= pg != penI[g] || baseG(g, SH, WSH2) + pg != gcI[g] || (((holeM >> g) & 1) != (uint32_t)hasHoleG(g));
                        if (GOK && (HM[g] != holeMkG(g) || pG[g] != grpOfX(bmk[g], g, SH, fxM))) { static int nh = 0; if (nh++ < 5) cerr << "GF4 08yn HM/pG bad g=" << g << " it=" << i0 << endl; }
                        if (bad) { static int nb = 0; if (nb++ < 5) cerr << "GF4 check bad g=" << g << " it=" << i0 << endl; }
                    }
                    if (pt != PenTot) { static int nb = 0; if (nb++ < 5) cerr << "GF4 PenTot bad" << endl; }
                    if (GOK) { int lt = 0; for (int g = 0; g < G; g++) lt += LBT[penI[g]]; if (lt != LBtot) { static int nb = 0; if (nb++ < 5) cerr << "GF4 08yn LBtot bad" << endl; } }
                    for (int y = 0; y < P; y++) if (grp[posBR[y] >> 3][posBR[y] & 7] != y) { static int nb = 0; if (nb++ < 5) cerr << "GF4 posBR bad" << endl; }
                }
            }
            it = end;
        }
        if (it > 0) itG = it - 1;
        for (int y = 0; y < P; y++) { posB[y] = posBR[y] >> 3; posR[y] = posBR[y] & 7; }
        rgo.x = rp > 0 ? rb[rp - 1] : lastx;
        fxFull = fxSlowN;
        if (SHAPED) for (int g = 0; g < G; g++) gcI[g] += SHB1I * shp[g];  // 08yd: S1 への足しを戻す
    }
};

double DENDOVR = -1;  // 08s: 戻す道 (厳密な設計のやり直し) の締め切り
vector<PaperDef> designSkew() {
    using namespace G7;
    auto T0c = chrono::steady_clock::now();
    const float UNCs = (float)envd("AHC_UNC", 0.5);
    const bool SHSOFT = SHX != 0;  // 08s: 浅い穴を許す (費用は普通の穴と同じ、組分けの浅い窓の修復をしない)
    // 08x (N5t): ブロックごとの形 S0/S1。AHC_SHAPE=0 なら全ブロック S0 = 08y と同じ。戻す道 (SHX=0) では使わない
    // 08yb: 既定を 1 に (組分けだけで形を変える: AHC_PSHP の既定を 0 に)
    // 08yd: 形を使えるのは、速い組分け (N5x1 なら run4、なければ run2) を使う設定のときだけ (遅い版 run3 / run / designSkew の中のループは形なしの式なので)
    const bool FXON0 = envd("AHC_N5X1", 1) != 0;
    const bool SHOK = (int)envd("AHC_GS", 20) > 0 && (int)envd("AHC_GS", 20) < N && N == 64 && envd("AHC_SKFAST", 1) != 0 && envd("AHC_GFASTS", 1) != 0
                      && envd("AHC_GPS", 4) > 0 && envd("AHC_NNP", 4) > 0 && envd("AHC_NNK", 4) <= 4 && max(envd("AHC_GT0", 3.0), envd("AHC_GT1", 0.5)) < 7
                      && (FXON0 ? envd("AHC_FX4", 1) != 0 : envd("AHC_GF2", 1) != 0);
    const int SHAPE = SHSOFT && SHOK ? (int)envd("AHC_SHAPE", 1) : 0;
    SK::buildTable(UNCs, SHAPE ? 2 : 1);
    const int TB = SK::TB, MB = SK::MB, P3 = SK::P3;
    const int G = P_ / TB;
    GS = (int)envd("AHC_GS", 20);
    XR64 rg((u64)envd("AHC_SASEED", 2024));
    const double WSH = envd("AHC_WSH", SHSOFT ? 3 : 50);  // 08ym: 5 → 3 (notes_designw.md)
    // 形の手の割合 (組分け /32、駐車 /64)、S1 の組分けの費用への足し (0.5 単位の整数で)、最初の形 (-1 = 交互)
    const int SHP = SHAPE ? (int)envd("AHC_SHP", 2) : 0, PSHP = SHAPE ? (int)envd("AHC_PSHP", 0) : 0;
    const int SHBI[2] = {0, SHAPE ? (int)lround(2 * envd("AHC_SHB1", 0.0)) : 0};  // 08yp: 1 → 0 (S1 の形の組への組分けの足しをなくす。notes_designw2.md)
    vector<int> shp(G, 0);
    if (SHAPE) { int si = (int)envd("AHC_SHINIT", -1); for (int g = 0; g < G; g++) shp[g] = si >= 0 ? si : (g & 1); }
    // 08yd: N5x1 の直し役のブロック (0 の D、1 の E) は S0 に固定する (AHC_SHFIX=0 で固定しない)。形の手でも選ばない
    const int SHFIX0 = SHAPE && FXON0 ? (int)envd("AHC_SHFIX", 2) : 0;
    for (int g = 0; g < SHFIX0 && g < G; g++) shp[g] = 0;
    long long shTry = 0, shAcc = 0, pshTry = 0, pshAcc = 0;
    auto WG = [&](int k) { return SK::WGTS[shp[k / MB]][k % MB]; };
    // ---------- 1) 組分け: 全紙が使えるとしたセルの費用 (閉じた形) + 浅い窓の不可能に罰 ----------
    // D1 = (c3==c4): D が使えるなら t3,t4 を覆う。E1 = (c5==c6)。
    // A を持てる = (D1 か c0==c3) かつ (E1 か c0==c5)。持てなければ t0 と (D1 でなければ t3)、(E1 でなければ t5) が覆えない
    // B を持てる = D1 か c1==c4 (持てなければ t1,t4 で 1)。C を持てる = E1 か c2==c6 (同様)
    u64 SH = 0;
    {
        vector<int> pm(N); iota(pm.begin(), pm.end(), 0);
        for (int i = N - 1; i > 0; i--) swap(pm[i], pm[rg.u32() % (i + 1)]);
        for (int i = 0; i < GS; i++) SH |= 1ULL << pm[i];
    }
    vector<array<int, 8>> grp(G);
    {
        vector<int> pm(P_); iota(pm.begin(), pm.end(), 0);
        for (int i = P_ - 1; i > 0; i--) swap(pm[i], pm[rg.u32() % (i + 1)]);
        for (int g = 0; g < G; g++) for (int r = 0; r < TB; r++) grp[g][r] = pm[TB * g + r];
    }
    // 08x: S1 (t6 = E∘B) では B を持てる = (D1 か c1==c4) かつ (E1 か c1==c6)、C は単独紙なので常に持てる
    auto badMasks = [&](const array<int, 8>& x, int sh, u64& nA, u64& nB, u64& nC, u64& D1, u64& E1) {
        u64 a0 = tgt[x[0]], a1 = tgt[x[1]], a2 = tgt[x[2]], a3 = tgt[x[3]], a4 = tgt[x[4]], a5 = tgt[x[5]], a6 = tgt[x[6]];
        D1 = ~(a3 ^ a4); E1 = ~(a5 ^ a6);
        nA = ~((D1 | ~(a0 ^ a3)) & (E1 | ~(a0 ^ a5)));
        nB = ~(D1 | ~(a1 ^ a4));
        nC = ~(E1 | ~(a2 ^ a6));
        if (sh == 1) { nB = ~((D1 | ~(a1 ^ a4)) & (E1 | ~(a1 ^ a6))); nC = 0; }
    };
    auto gcost = [&](const array<int, 8>& x, int sh) {
        u64 nA, nB, nC, D1, E1;
        badMasks(x, sh, nA, nB, nC, D1, E1);
        u64 nSH = ~SH;
        double c = 0.5 * (__builtin_popcountll(nA & nSH) + __builtin_popcountll(nA & ~D1 & nSH) + __builtin_popcountll(nA & ~E1 & nSH));
        if (sh == 0) c += __builtin_popcountll(nB & nSH) + __builtin_popcountll(nC & nSH);
        else c += 0.5 * (__builtin_popcountll(nB & nSH) + __builtin_popcountll(nB & ~D1 & nSH) + __builtin_popcountll(nB & ~E1 & nSH));
        return c + WSH * __builtin_popcountll((nA | nB | nC) & SH) + 0.5 * SHBI[sh];
    };
    {
        // 表との一致の検算 (UNC=0.5 のとき)
        if (UNCs == 0.5f) {
            int bad = 0;
            for (int i = 0; i < 30; i++) {
                array<int, 8> x; for (int t = 0; t < TB; t++) x[t] = rg.u32() % P_;
                for (int sh = 0; sh < (SHAPE ? 2 : 1); sh++) {
                double c = 0;
                for (int w = 0; w < N; w++) {
                    int pat = sh << 8; for (int t = 0; t < TB; t++) pat |= (int)(tgt[x[t]] >> w & 1) << t;
                    float v = SK::tbl[pat * P3 + SK::ALL1];
                    if (SH >> w & 1) c += v > 0 ? WSH : 0; else c += v;
                }
                if (fabs(c - (gcost(x, sh) - 0.5 * SHBI[sh])) > 1e-6) bad++;
                }
            }
            if (bad) cerr << "SK gcost mismatch " << bad << endl;
        }
    }
    vector<double> gc(G);
    double tot = 0;
    for (int g = 0; g < G; g++) { gc[g] = gcost(grp[g], shp[g]); tot += gc[g]; }
    long long IT1 = (long long)envd("AHC_GIT", 20000000);  // 8 目標のブロックは組分けの収束が遅いので 07 の 2 倍
    // 08 v2: 終わりの温度 0.02 は低すぎて後半の反復が無駄だった (費用は 0.5 刻み)。3.0 → 0.5 で組分けの目的 26.7 → 25.8
    double T0g = envd("AHC_GT0", 3.0), T1g = envd("AHC_GT1", 0.5);
    int SHSW = (int)envd("AHC_SHSW", 16);
    double Tt = T0g;
    static float logU[4096];
    for (int i = 0; i < 4096; i++) logU[i] = (float)-log((i + 0.5) / 4096.0);
    // 時間で決める版 (DTIME=1、既定): 組分けと駐車の焼きなましを開始から DEND 秒までに終える。
    // 組分けに残り時間の GFRAC、駐車に残り。温度は経過時間の割合で下げる。DTIME=0 は v1 (反復回数で決める)
    const bool DTIME = envd("AHC_DTIME", 1) != 0;
    const double DEND = DENDOVR > 0 ? DENDOVR : envd("AHC_DEND", 1.30), GFRAC = envd("AHC_GFRAC", 0.55);  // 08p: 1.35 → 1.30 (計画の見直しの時間)
    auto since0 = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - PROG_T0).count(); };
    const double tG0 = since0(), tG1 = tG0 + GFRAC * max(0.05, DEND - tG0);
    const bool GFAST = envd("AHC_SKFAST", 1) != 0;
    int WSH2 = (int)lround(2 * WSH);
    // 08q: 浅い窓の罰の焼きなまし (ランダム枝探索 第51回 N5w)。罰を AHC_WSH0 から始め、組分けの時間の割合 AHC_WSHP で WSH (50) に戻す。AHC_WSH0=0 なら 08p と同じ
    const double WSH0 = envd("AHC_WSH0", 1), WSHP = envd("AHC_WSHP", 0.3);
    if (WSH0 > 0) WSH2 = (int)lround(2 * WSH0);
    vector<array<u64, 8>> bmk(G);
    for (int g = 0; g < G; g++) for (int t = 0; t < TB; t++) bmk[g][t] = tgt[grp[g][t]];
    auto gcostI0 = [&](const array<u64, 8>& x) -> int {  // 2 × gcost (浅い窓の罰も 2 倍の整数)
        u64 D1 = ~(x[3] ^ x[4]), E1 = ~(x[5] ^ x[6]);
        u64 nA = ~((D1 | ~(x[0] ^ x[3])) & (E1 | ~(x[0] ^ x[5])));
        u64 nB = ~(D1 | ~(x[1] ^ x[4]));
        u64 nC = ~(E1 | ~(x[2] ^ x[6]));
        u64 nSH = ~SH;
        return __builtin_popcountll(nA & nSH) + __builtin_popcountll(nA & ~D1 & nSH) + __builtin_popcountll(nA & ~E1 & nSH)
             + 2 * (__builtin_popcountll(nB & nSH) + __builtin_popcountll(nC & nSH)) + WSH2 * __builtin_popcountll((nA | nB | nC) & SH);
    };
    // 08x: 形つき (分岐なし: m = S1 のとき全ビット 1)。S0 では gcostI0 と同じ値
    auto gcostIS = [&](const array<u64, 8>& x, int sh) -> int {
        const u64 m = -(u64)(sh == 1);
        u64 D1 = ~(x[3] ^ x[4]), E1 = ~(x[5] ^ x[6]);
        u64 nA = ~((D1 | ~(x[0] ^ x[3])) & (E1 | ~(x[0] ^ x[5])));
        u64 nB = ~(D1 | ~(x[1] ^ x[4])) | (~(E1 | ~(x[1] ^ x[6])) & m);
        u64 nC = ~(E1 | ~(x[2] ^ x[6])) & ~m;
        u64 nSH = ~SH;
        return __builtin_popcountll(nA & nSH) + __builtin_popcountll(nA & ~D1 & nSH) + __builtin_popcountll(nA & ~E1 & nSH)
             + __builtin_popcountll(nB & nSH) + __builtin_popcountll(nB & ~D1 & nSH) + __builtin_popcountll(nB & ~E1 & m & nSH)
             + 2 * __builtin_popcountll(nC & nSH) + WSH2 * __builtin_popcountll((nA | nB | nC) & SH) + SHBI[sh];
    };
    // ブロック g の費用 (形 shp[g])。SHAPE=0 なら 08v の式そのもの
    auto gcostI = [&](const array<u64, 8>& x, int sh) -> int { return SHAPE ? gcostIS(x, sh) : gcostI0(x); };
    vector<int> gcI(G);
    for (int g = 0; g < G; g++) gcI[g] = gcostI(bmk[g], shp[g]);
    long long itG = 0;
    const int NNP = (int)envd("AHC_NNP", 4), NNK = (int)envd("AHC_NNK", 4); long long nnTry = 0, nnAcc = 0;
    vector<int> posB(P_), posR(P_);
    for (int g = 0; g < G; g++) for (int t = 0; t < TB; t++) { posB[grp[g][t]] = g; posR[grp[g][t]] = t; }
    vector<vector<int>> NNL(P_);
    if (NNP) {
        for (int y = 0; y < P_; y++) {
            vector<pair<int, int>> v;
            for (int x = 0; x < P_; x++) if (x != y) v.push_back({__builtin_popcountll(tgt[x] ^ tgt[y]), x});
            sort(v.begin(), v.end());
            for (int i = 0; i < NNK; i++) NNL[y].push_back(v[i].second);
        }
    }
    // 役の相手 (形ごと)。S1 では B (役 1) の相手が D∘B・E∘B、C (役 2) は相手なし
    static const int PARTNS[2][8] = {{2, 1, 1, 2, 2, 2, 2, 0}, {2, 2, 0, 2, 2, 2, 2, 0}};
    static const int PARTLS[2][8][2] = {{{3, 5}, {4, -1}, {6, -1}, {4, 0}, {3, 1}, {6, 0}, {5, 2}, {-1, -1}},
                                        {{3, 5}, {4, 6}, {-1, -1}, {4, 0}, {3, 1}, {6, 0}, {5, 1}, {-1, -1}}};
    const int GPS = (int)envd("AHC_GPS", 4), GPSN = (int)envd("AHC_GPSN", 6); long long gpsTry = 0, gpsAcc = 0;
    // 08t: 既定の設定なら、同じ処理を GroupFast (状態を固定長の配列にまとめた構造体) で回す。AHC_GFASTS=0 で designSkew の中のループ
    // 08yb: 速い版 run2 を使える設定か。形を使うとき (SHAPE=1) は run2 / run4 だけが形に対応している (GroupFast::run, run3 は形なし。SHAPE は designSkew の頭で SHOK を見て決める)
    const bool R2OK = N == 64 && GS > 0 && GS < N && GPS > 0 && NNP > 0 && NNK <= 4 && max(T0g, T1g) < 7 && envd("AHC_GF2", 1) != 0;
    const bool GFASTS = GFAST && G == GroupFast::G && P_ == GroupFast::P && TB == GroupFast::TB && NNK <= GroupFast::NNKM && envd("AHC_GFASTS", 1) != 0;
    // 08ya (N5x1): 直し役の 2 枚 (ブロック 0 の D、ブロック 1 の E) を組分けで決め、駐車で rank GS に固定する。AHC_N5X1=0 で 08y と同じ
    const bool FX1 = GFASTS && SHSOFT && GS > 0 && GS < N && envd("AHC_N5X1", 1) != 0;
    const int FXK0 = MB * 0 + 3, FXK1 = MB * 1 + 4;  // 紙の番号 (ブロック × 6 + 紙の種類 A0 B1 C2 D3 E4 F5)
    long long fxPen = -1, fxFullN = 0;
    if (GFASTS) {
        static GroupFast GF;
        GF.N = N; GF.GS = GS; GF.WSH2 = WSH2; GF.NNP = NNP; GF.NNK = NNK; GF.GPS = GPS; GF.SHSW = SHSW;
        GF.npsel = 0; { int mk = (int)envd("AHC_GPMASK", 496); for (int i = 0; i < 10; i++) if (mk >> i & 1) GF.psel[GF.npsel++] = i; }
        GF.WSH = WSH; GF.WSH0 = WSH0; GF.WSHP = WSHP; GF.T0g = T0g; GF.T1g = T1g; GF.Tt = Tt; GF.SH = SH;
        for (int g = 0; g < G; g++) { for (int t = 0; t < TB; t++) { GF.bmk[g][t] = bmk[g][t]; GF.grp[g][t] = grp[g][t]; } GF.gcI[g] = gcI[g]; }
        for (int y = 0; y < P_; y++) { GF.posB[y] = posB[y]; GF.posR[y] = posR[y]; if (NNP) for (int i = 0; i < NNK; i++) GF.NNL[y][i] = NNL[y][i]; }
        GF.logU = logU; GF.itG = itG; GF.nnTry = nnTry; GF.nnAcc = nnAcc; GF.gpsTry = gpsTry; GF.gpsAcc = gpsAcc;
        // 08yb: 形 (SHEX = 1 は 08x と同じ乱数の順。形の手がない SHP = 0 では 08x も乱数を引かないので EX = 0 の道。N5x1 の run4 では SHEX は使わない)
        GF.SHAPED = SHAPE ? 1 : 0; GF.SHP = SHP; GF.SHB1I = SHBI[1]; GF.SHEX = SHAPE && SHP > 0 && envd("AHC_SHEX", 0) != 0;
        for (int g = 0; g < G; g++) GF.shp[g] = shp[g];
        GF.shTry = shTry; GF.shAcc = shAcc; GF.SHFX = SHFIX0;
        {
            // 08y: 既定の設定なら速い版 run2 (run と同じ処理)。AHC_GF2=0 で run
            auto tq0 = chrono::steady_clock::now();
            GF.FXON = FX1; GF.WF2 = FX1 ? (int)envd("AHC_FXW", 4) : 0; GF.fxg0 = 0; GF.fxg1 = 1; GF.fxFull = 0;
            GroupFast::sW1D = FX1 ? (int)envd("AHC_FXW1D", 2) : 0; GroupFast::sW1E = FX1 ? (int)envd("AHC_FXW1E", 0) : 0;  // 08yh (08yh で AHC_FXW の既定も 2 → 4)
            if (FX1) {
                // 08ya: 既定の設定なら速い版 run4 (run3 と同じ処理)。AHC_FX4=0 で run3
                if (N == 64 && GPS > 0 && NNP > 0 && NNK <= 4 && max(T0g, T1g) < 7 && envd("AHC_FX4", 1) != 0) GF.run4(rg, DTIME, IT1, tG0, tG1);
                else GF.run3(rg, DTIME, IT1, tG0, tG1);
                // 終わりの罰の窓の数 (WF2 = 1 として数える)
                fxPen = GF.fxCount(); fxFullN = GF.fxFull;
                if (getenv("AHC_GTIME")) cerr << "FX4 slow=" << GF.fxSlowN << " lbRej=" << GF.fxLbRej << " exact=" << GF.fxExN << " it=" << GF.itG << " ynRej=" << GF.ynRej << " ynRej2=" << GF.ynRej2 << " GOK=" << GF.GOK << endl;
            }
            else if (R2OK) GF.run2(rg, DTIME, IT1, tG0, tG1);
            else GF.run(rg, DTIME, IT1, tG0, tG1);
            double tq = chrono::duration<double>(chrono::steady_clock::now() - tq0).count();
            if (getenv("AHC_GTIME")) cerr << "GTIME " << tq << " it=" << GF.itG + 1 << " ns/it=" << tq / (GF.itG + 1) * 1e9 << endl;
        }
        SH = GF.SH; WSH2 = GF.WSH2; Tt = GF.Tt;
        for (int g = 0; g < G; g++) { for (int t = 0; t < TB; t++) { bmk[g][t] = GF.bmk[g][t]; grp[g][t] = GF.grp[g][t]; } gcI[g] = GF.gcI[g]; }
        for (int y = 0; y < P_; y++) { posB[y] = GF.posB[y]; posR[y] = GF.posR[y]; }
        itG = GF.itG; nnTry = GF.nnTry; nnAcc = GF.nnAcc; gpsTry = GF.gpsTry; gpsAcc = GF.gpsAcc;
        for (int g = 0; g < G; g++) shp[g] = GF.shp[g];
        shTry = GF.shTry; shAcc = GF.shAcc;
        if (FX1 && getenv("AHC_SHPCHK")) {
            // 08yd: 検査。組分けの罰 (直し役のいない目標の数) を、目標ごとの穴の定義から数え直して run4 の値と比べる
            //   穴: t0 = nA、t3 = nA∖D1、t5 = nA∖E1。S0: t1 = t4 = nB、t2 = t6 = nC。S1: t1 = nB、t4 = nB∖D1、t6 = nB∖E1、t2 なし (浅い窓だけ)
            const u64 d3 = tgt[grp[0][3]], d4 = tgt[grp[0][4]], e5 = tgt[grp[1][5]], e6 = tgt[grp[1][6]];
            const u64 Dok = SH & ~(d3 ^ d4), Eok = SH & ~(e5 ^ e6);
            int cnt = 0;
            for (int g = 0; g < G; g++) {
                u64 nA, nB, nC, D1, E1; badMasks(grp[g], shp[g], nA, nB, nC, D1, E1);
                u64 h[7];
                h[0] = nA; h[3] = nA & ~D1; h[5] = nA & ~E1;
                if (shp[g] == 0) { h[1] = h[4] = nB; h[2] = h[6] = nC; } else { h[1] = nB; h[4] = nB & ~D1; h[6] = nB & ~E1; h[2] = 0; }
                for (int t = 0; t < 7; t++) {
                    u64 hh = h[t] & SH; if (!hh) continue;
                    u64 c = tgt[grp[g][t]];
                    bool okD = (hh & ~Dok) == 0 && ((d3 ^ c) & hh) == 0, okE = (hh & ~Eok) == 0 && ((e5 ^ c) & hh) == 0;
                    if (!okD && !okE) cnt++;
                }
            }
            cerr << "SHPCHK grpPen run4=" << fxPen << " recount=" << cnt << (fxPen == cnt ? " ok" : " BAD") << endl;
        }
    }
    for (long long it = 0; !GFASTS && (DTIME || it < IT1); it++) {
        if ((it & 255) == 0) {
            double prog;
            if (DTIME) { prog = (since0() - tG0) / (tG1 - tG0); if (prog >= 1) break; }
            else prog = (double)it / IT1;
            Tt = T0g * pow(T1g / T0g, prog);
            if (WSH0 > 0) {
                double wc = prog >= WSHP ? WSH : WSH0 * pow(WSH / WSH0, prog / WSHP);
                int w2 = (int)lround(2 * wc);
                if (w2 != WSH2) { WSH2 = w2; for (int x = 0; x < G; x++) gcI[x] = gcostI(bmk[x], shp[x]); }
            }
        }
        itG = it;
        if (GS > 0 && GS < N && (int)(rg.u32() & 1023) < SHSW) {
            int i = rg.u32() % N, j = rg.u32() % N;
            if (((SH >> i) & 1) == ((SH >> j) & 1)) continue;
            u64 old = SH; SH ^= (1ULL << i) | (1ULL << j);
            if (GFAST) {
                static int ngI[256]; int ntI = 0, totI = 0;
                for (int x = 0; x < G; x++) { ngI[x] = gcostI(bmk[x], shp[x]); ntI += ngI[x]; totI += gcI[x]; }
                if (ntI <= totI || exp(0.5 * (totI - ntI) / Tt) > rg.d01()) { for (int x = 0; x < G; x++) gcI[x] = ngI[x]; } else SH = old;
                continue;
            }
            double nt = 0;
            static double ng[256];
            for (int x = 0; x < G; x++) { ng[x] = gcost(grp[x], shp[x]); nt += ng[x]; }
            if (nt <= tot || exp((tot - nt) / Tt) > rg.d01()) { tot = nt; for (int x = 0; x < G; x++) gc[x] = ng[x]; } else SH = old;
            continue;
        }
        if (GFAST && GPS && (int)(rg.u32() & 31) < GPS) {
            // 第36回: 2 ブロックの間で、役の組 (部品) をまとめて入れ替える
            // 部品の一覧 (AHC_GPMASK のビットで選ぶ。既定 = 最初の 6 つ)
            static const int PSET[10][4] = {{3, 4, -1, -1}, {5, 6, -1, -1}, {1, 4, -1, -1}, {2, 6, -1, -1}, {0, 3, 5, -1}, {1, 3, 4, -1},
                                            {2, 5, 6, -1}, {0, 1, 3, 4}, {0, 2, 5, 6}, {0, 3, -1, -1}};
            static int psel[10], npsel = -1;
            if (npsel < 0) { npsel = 0; int mk = (int)envd("AHC_GPMASK", 496); for (int i = 0; i < 10; i++) if (mk >> i & 1) psel[npsel++] = i; }
            int a = (int)(((u64)rg.u32() * (unsigned)G) >> 32), b2 = (int)(((u64)rg.u32() * (unsigned)G) >> 32);
            if (a == b2) continue;
            const int* ps = PSET[psel[(((u64)rg.u32() * (unsigned)npsel) >> 32)]];
            for (int i = 0; i < 4 && ps[i] >= 0; i++) swap(bmk[a][ps[i]], bmk[b2][ps[i]]);
            int na = gcostI(bmk[a], shp[a]), nb = gcostI(bmk[b2], shp[b2]);
            int d = na + nb - gcI[a] - gcI[b2];
            gpsTry++;
            if (d <= 0 || 0.5 * d < Tt * logU[rg.u32() & 4095]) { gcI[a] = na; gcI[b2] = nb; for (int i = 0; i < 4 && ps[i] >= 0; i++) { swap(grp[a][ps[i]], grp[b2][ps[i]]); posB[grp[a][ps[i]]] = a; posB[grp[b2][ps[i]]] = b2; } gpsAcc++; }
            else for (int i = 0; i < 4 && ps[i] >= 0; i++) swap(bmk[a][ps[i]], bmk[b2][ps[i]]);
            continue;
        }
        // 08x: ブロックの形を S0 ↔ S1 に変える手
        if (SHP && (int)(rg.u32() & 31) < SHP) {
            int a = (int)(((u64)rg.u32() * (unsigned)G) >> 32), ns = shp[a] ^ 1;
            int na = gcostIS(bmk[a], ns), d = na - gcI[a];
            shTry++;
            if (d <= 0 || 0.5 * d < Tt * logU[rg.u32() & 4095]) { gcI[a] = na; shp[a] = ns; shAcc++; }
            continue;
        }
        int nnA = -1, nnR = -1, nnB = -1, nnQ = -1;
        if (GFAST && NNP && (int)(rg.u32() & 31) < NNP) {
            // 第40回: 役 r の相手の目標に近い目標 x を探し、x と (a, r) を入れ替える
            int a = (int)(((u64)rg.u32() * (unsigned)G) >> 32);
            unsigned rq = rg.u32();
            int r = rq % 7;
            const int* PARTN = PARTNS[shp[a]]; const int (*PARTL)[2] = PARTLS[shp[a]];
            if (PARTN[r] == 0) continue;
            int p = PARTL[r][PARTN[r] == 2 ? (rq >> 8) & 1 : 0];
            int y = grp[a][p];
            int x = NNL[y][((u64)rg.u32() * (unsigned)NNK) >> 32];
            if (posB[x] == a && posR[x] == r) continue;
            nnA = a; nnR = r; nnB = posB[x]; nnQ = posR[x]; nnTry++;
        }
        if (GFAST) {
            // 速い版: ブロックの目標のビット列を直接持ち (間接参照なし)、費用は 0.5 単位の整数で数える
            int a = (int)(((u64)rg.u32() * (unsigned)G) >> 32), b2 = (int)(((u64)rg.u32() * (unsigned)G) >> 32);
            unsigned rq = rg.u32();
            int r = rq & 7, q = (rq >> 3) & 7;
            if (nnA >= 0) { a = nnA; r = nnR; b2 = nnB; q = nnQ; }
            if (a == b2 && r == q) continue;
            swap(bmk[a][r], bmk[b2][q]);
            int na = gcostI(bmk[a], shp[a]), nb = a == b2 ? na : gcostI(bmk[b2], shp[b2]);
            int d = na + (a == b2 ? 0 : nb) - gcI[a] - (a == b2 ? 0 : gcI[b2]);
            if (d <= 0 || 0.5 * d < Tt * logU[rg.u32() & 4095]) { gcI[a] = na; if (a != b2) gcI[b2] = nb; swap(grp[a][r], grp[b2][q]); posB[grp[a][r]] = a; posR[grp[a][r]] = r; posB[grp[b2][q]] = b2; posR[grp[b2][q]] = q; if (nnA >= 0) nnAcc++; }
            else swap(bmk[a][r], bmk[b2][q]);
            continue;
        }
        int a = rg.u32() % G, b2 = rg.u32() % G, r = rg.u32() % TB, q = rg.u32() % TB;
        if (a == b2 && r == q) continue;
        swap(grp[a][r], grp[b2][q]);
        double na = gcost(grp[a], shp[a]), nb = a == b2 ? na : gcost(grp[b2], shp[b2]);
        double d = na + (a == b2 ? 0 : nb) - gc[a] - (a == b2 ? 0 : gc[b2]);
        if (d <= 0 || d < Tt * logU[rg.u32() & 4095]) { gc[a] = na; if (a != b2) gc[b2] = nb; tot += d; }
        else swap(grp[a][r], grp[b2][q]);
    }
    if (getenv("AHC_SKSTAT")) cerr << "SK nn " << nnAcc << "/" << nnTry << endl;
    if (getenv("AHC_SKSTAT")) cerr << "SK group it=" << itG << " gps " << gpsAcc << "/" << gpsTry << " cost=" << [&]{ double t2 = 0; for (int g = 0; g < G; g++) t2 += gcost(grp[g], shp[g]); return t2; }() << endl;
    if (GFAST) { tot = 0; for (int g = 0; g < G; g++) { gc[g] = gcost(grp[g], shp[g]); tot += gc[g]; if (!FX1 && fabs(gc[g] - 0.5 * gcI[g]) > 1e-9) cerr << "SK gcostI mismatch" << endl; } }
    // 修復: 浅い窓で表示できないブロックを、目標の入れ替え 1 回で直す。だめなら浅い窓を深い側へ移す
    {
        auto shBad = [&](int g) { if (SHSOFT) return (u64)0; u64 nA, nB, nC, D1, E1; badMasks(grp[g], shp[g], nA, nB, nC, D1, E1); return (nA | nB | nC) & SH; };
        int nrep = 0;
        for (int guard = 0; guard < 64; guard++) {
            int bad = -1;
            for (int g = 0; g < G; g++) if (shBad(g)) { bad = g; break; }
            if (bad < 0) break;
            double bestd = 1e18; int b1 = -1, bb = -1, b3 = -1;
            for (int ra = 0; ra < TB; ra++) for (int gb = 0; gb < G; gb++) for (int rb = 0; rb < TB; rb++) {
                if (gb == bad && rb <= ra) continue;
                swap(grp[bad][ra], grp[gb][rb]);
                if (!shBad(bad) && !shBad(gb)) {
                    double d = gcost(grp[bad], shp[bad]) + (gb != bad ? gcost(grp[gb], shp[gb]) : 0) - gc[bad] - (gb != bad ? gc[gb] : 0);
                    if (d < bestd) { bestd = d; b1 = ra; bb = gb; b3 = rb; }
                }
                swap(grp[bad][ra], grp[gb][rb]);
            }
            if (b1 < 0) break;
            swap(grp[bad][b1], grp[bb][b3]);
            nrep++;
            tot = 0;
            for (int g = 0; g < G; g++) { gc[g] = gcost(grp[g], shp[g]); tot += gc[g]; }
        }
        int dropped = 0;
        for (int guard = 0; guard < 64; guard++) {
            u64 bw = 0;
            for (int g = 0; g < G; g++) bw |= shBad(g);
            if (!bw) break;
            int w = __builtin_ctzll(bw);
            SH &= ~(1ULL << w); GS--; dropped++;
        }
        if (getenv("AHC_DBG") || dropped) cerr << "SK shallow repair: swaps=" << nrep << " dropped=" << dropped << " GS=" << GS << endl;
    }
    double tGroupSA = chrono::duration<double>(chrono::steady_clock::now() - T0c).count();
    // ---------- 2) rank・窓の順番を同時に焼きなます ----------
    vector<int> wr(N), rw(N);
    {
        int r = 0;
        for (int w = 0; w < N; w++) if (SH >> w & 1) wr[r++] = w;
        vector<int> deep;
        for (int w = 0; w < N; w++) if (!(SH >> w & 1)) deep.push_back(w);
        for (int i = (int)deep.size() - 1; i > 0; i--) swap(deep[i], deep[rg.u32() % (i + 1)]);
        for (int w : deep) wr[r++] = w;
        for (int i = 0; i < N; i++) rw[wr[i]] = i;
    }
    const int NPp = MB * G;
    vector<int> rk(NPp);
    for (int k = 0; k < NPp; k++) rk[k] = GS + (int)(rg.u32() % (N - GS));
    if (FX1) { rk[FXK0] = GS; rk[FXK1] = GS; }
    vector<vector<int>> mem(N);
    for (int k = 0; k < NPp; k++) mem[rk[k]].push_back(k);
    vector<array<uint16_t, 64>> patC(G);  // 08x: 9 ビット目 (256) が形
    auto setPat = [&](int g) {
        for (int w = 0; w < N; w++) { int p = shp[g] << 8; for (int t = 0; t < TB; t++) p |= (int)(tgt[grp[g][t]] >> w & 1) << t; patC[g][w] = (uint16_t)p; }
    };
    for (int g = 0; g < G; g++) setPat(g);
    // stR[g][r]: rank r の窓での、ブロック g の紙 6 枚の状態 (使えない 0 / 使える 1 / 駐車窓 2) の 3 進数
    vector<array<int16_t, 64>> stR(G);
    auto sOf = [](int rkx, int r) { return rkx > r ? 1 : (rkx == r ? 2 : 0); };
    auto buildSt = [&](int g) {
        for (int r = 0; r < N; r++) {
            int st = 0;
            for (int x = 0; x < MB; x++) st += SK::pw3[x] * sOf(rk[MB * g + x], r);
            stR[g][r] = (int16_t)st;
        }
    };
    for (int g = 0; g < G; g++) buildSt(g);
    const float SHV0 = 0.0f;
    auto valAt = [&](int g, int w, int r, int st) -> float {
        if (r < GS) { float v = SK::tbl[patC[g][w] * P3 + SK::ALL1]; return v > 0 ? (SHSOFT ? v : INFSH) : SHV0; }
        return SK::tbl[patC[g][w] * P3 + st];
    };
    auto cellIdx = [&](int g, int w) -> int {
        int r = rw[w];
        if (r < GS) return patC[g][w] * P3 + SK::ALL1;
        return patC[g][w] * P3 + stR[g][r];
    };
    auto cellVal = [&](int g, int w) -> float { int r = rw[w]; return valAt(g, w, r, stR[g][r]); };
    vector<array<float, 64>> cc(G);
    double sumC = 0;
    for (int g = 0; g < G; g++) for (int w = 0; w < N; w++) { cc[g][w] = cellVal(g, w); sumC += cc[g][w]; }
    // 2 枚の目標の上下の紙は rank が違うこと (同じだと、先に塗った紙がもう 1 枚の駐車窓を覆う)
    auto ordB = [&](int g) { int c = 0; for (auto& pr : SK::PAIRSS[shp[g]]) c += rk[MB * g + pr[0]] == rk[MB * g + pr[1]]; return c; };
    int ordc = 0; for (int g = 0; g < G; g++) ordc += ordB(g);
    // 区間: 重さごとの枚数 (重い順に並べたときの Σ 重さ × 位置。上 2 枚はどちらも 0.5 とみなす)
    int cntW[N][4], hasC[N][2];
    memset(cntW, 0, sizeof(cntW)); memset(hasC, 0, sizeof(hasC));
    // 紙 k の色 (色の元の目標のビット列)。目標の入れ替えで直す
    vector<u64> colK(NPp);
    auto refreshColK = [&](int g) { for (int x = 0; x < MB; x++) colK[MB * g + x] = tgt[grp[g][SK::CSRC[x]]]; };
    for (int g = 0; g < G; g++) refreshColK(g);
    auto colAtPark = [&](int k) { return (int)(colK[k] >> wr[rk[k]] & 1); };
    auto colAtW = [&](int k, int w) { return (int)(colK[k] >> w & 1); };
    const int PAIRE = (int)envd("AHC_SKPAIR", 1);
    auto expoCnt = [&](int n3, int n2, int n1) -> double {
        auto S = [](int a, int b) { return (double)(a + b - 1) * (b - a) / 2.0; };
        int n = n3 + n2 + n1;
        double e = 3 * S(0, n3) + 2 * S(n3, n3 + n2) + 1 * S(n3 + n2, n);
        if (PAIRE && n >= 2) {
            auto wAt = [&](int p) { return p < n3 ? 3 : (p < n3 + n2 ? 2 : 1); };
            e += 0.5 * wAt(0) - 0.5 * wAt(1);
        }
        return e;
    };
    auto expoR = [&](int r) { return expoCnt(cntW[r][3], cntW[r][2], cntW[r][1]); };
    auto missR = [&](int r) { return r < GS ? 0 : (hasC[r][0] == 0) + (hasC[r][1] == 0); };
    for (int k = 0; k < NPp; k++) { cntW[rk[k]][WG(k)]++; hasC[rk[k]][colAtPark(k)]++; }
    double expo = 0; int missing = 0;
    for (int r = 0; r < N; r++) { expo += expoR(r); missing += missR(r); }
    double KAP = envd("AHC_GKAPPA", 1.25), WMISS = envd("AHC_WMISS", 30.0);
    auto objv = [&]() { return sumC + KAP * expo + WMISS * missing + INFC * ordc; };
    double curv = objv();
    // ---- 速い差分 (SKFAST=1、既定): 1 反復が約 140 ns → の大半は deltaMove の表引き (間の rank の数だけ) だった ----
    // Dv[g][x][w]: 窓 w (深い窓) で紙 x の「使える/使えない」を入れ替えたときのセルの費用の変化。
    //   rank の移動の差分は、間の rank の Dv の和 + 両端 2 つの表引きで出る。受理は数 % なので、受理のときだけ Dv を直す
    // blkM[r]: rank r に紙を持つブロックの集合 (窓の入れ替えで状態の変わるブロック = rank a..b に紙を持つブロック)
    const bool SKFAST = envd("AHC_SKFAST", 1) != 0;
    static uint8_t dig[729][6];
    for (int st = 0; st < 729; st++) for (int x = 0; x < MB; x++) dig[st][x] = (uint8_t)(st / SK::pw3[x] % 3);
    // 08t: twoS[st] = 状態 st で駐車窓 (桁 2) の紙の Σ 3^x。IVS の「その rank にいるそのブロックの紙」の和を 1 回の表引きで
    static int16_t twoS[729];
    for (int st = 0; st < 729; st++) { int v = 0; for (int x = 0; x < MB; x++) if (dig[st][x] == 2) v += SK::pw3[x]; twoS[st] = (int16_t)v; }
    // rank ごとの差分 (ブロック g、紙 x、rank r):
    //   Ar: 状態 0/1 なら「使える/使えない」の入れ替え、状態 2 (駐車窓) なら 2 → 0 の費用の変化
    //   Br: 状態 0/1 なら → 2、状態 2 なら 2 → 1 の費用の変化
    //   PA: Ar の rank の累積和 (間の rank の和を 2 回の読み出しで出す)
    // 値は UNC 単位の整数 (不可は SK::INFI)。UNC=0.5 なら INFI × UNC = INFC で、float の版と同じ判定になる
    vector<array<array<int16_t, 64>, 6>> Ar(G), Br(G);
    vector<array<int16_t, 64>> ccI(G);
    const double UNI = UNCs;
    const bool UNC05 = UNCs == 0.5f;
    auto fixRank = [&](int g, int r) {  // rank r のセル (cc, sumC) と Ar/Br を直す
        int w = wr[r];
        int st = stR[g][r], base = patC[g][w] * P3;
        const int16_t* TI = SK::tblI + base + st;
        int vi = TI[0]; ccI[g][w] = (int16_t)vi;
        // 08t: UNC=0.5 では float の表 = 0.5 × 整数の表 (不可は INFC) なので、float の表を引かない
        float v = UNC05 ? (vi == SK::INFI ? INFC : 0.5f * (float)vi) : SK::tbl[base + st];
        sumC += v - cc[g][w]; cc[g][w] = v;
        for (int x = 0; x < MB; x++) {
            int d = dig[st][x], px = SK::pw3[x];
            if (d == 0) { Ar[g][x][r] = (int16_t)(TI[px] - vi); Br[g][x][r] = (int16_t)(TI[2 * px] - vi); }
            else if (d == 1) { Ar[g][x][r] = (int16_t)(TI[-px] - vi); Br[g][x][r] = (int16_t)(TI[px] - vi); }
            else { Ar[g][x][r] = (int16_t)(TI[-2 * px] - vi); Br[g][x][r] = (int16_t)(TI[-px] - vi); }
        }
    };
    // 累積和は受理のたびに作り直すと遅い (直列の足し算) ので、間の和はその場で 4 本に分けて足す (値は 0.5 の倍数なので順序で誤差は出ない)
    auto fixPA = [&](int g, int from) { (void)g; (void)from; };
    auto rangeSum = [&](const int16_t* A, int a, int b) -> int {  // A[a..b-1]
        int s0 = 0, s1 = 0;
        int r = a;
        for (; r + 2 <= b; r += 2) { s0 += A[r]; s1 += A[r + 1]; }
        if (r < b) s0 += A[r];
        return s0 + s1;
    };
    // 2 枚の目標の相手 (上下の rank が同じだと不可)
    int partN[2][6] = {}, partL[2][6][2];  // 08x: 形ごと
    for (int sh = 0; sh < 2; sh++) for (auto& pr : SK::PAIRSS[sh]) { partL[sh][pr[0]][partN[sh][pr[0]]++] = pr[1]; partL[sh][pr[1]][partN[sh][pr[1]]++] = pr[0]; }
    for (int g = 0; g < G; g++) {
        for (int x = 0; x < MB; x++) { Ar[g][x].fill(0); Br[g][x].fill(0); }
        for (int r = GS; r < N; r++) fixRank(g, r);
        fixPA(g, 0);
    }
    uint32_t blkM[64]; uint8_t cntRB[64][32];
    memset(blkM, 0, sizeof(blkM)); memset(cntRB, 0, sizeof(cntRB));
    for (int k = 0; k < NPp; k++) { int r = rk[k], g = k / MB; if (cntRB[r][g]++ == 0) blkM[r] |= 1u << g; }
    static double expT[16][16][16];
    for (int a = 0; a < 16; a++) for (int b = 0; b < 16; b++) for (int c = 0; c < 16; c++) expT[a][b][c] = expoCnt(a, b, c);
    auto expoRf = [&](int r) { int a = cntW[r][3], b = cntW[r][2], c = cntW[r][1]; return (a < 16 && b < 16 && c < 16) ? expT[a][b][c] : expoCnt(a, b, c); };
    auto moveRank = [&](int k, int nr) {
        int g = k / MB, r0 = rk[k], wk = WG(k);
        ordc -= ordB(g);
        expo -= expoR(r0) + (nr != r0 ? expoR(nr) : 0);
        missing -= missR(r0) + (nr != r0 ? missR(nr) : 0);
        cntW[r0][wk]--; hasC[r0][colAtPark(k)]--;
        for (size_t i = 0; i < mem[r0].size(); i++) if (mem[r0][i] == k) { mem[r0][i] = mem[r0].back(); mem[r0].pop_back(); break; }
        rk[k] = nr; mem[nr].push_back(k);
        cntW[nr][wk]++; hasC[nr][colAtPark(k)]++;
        {
            int x = k % MB, lo2 = min(r0, nr), hi2 = max(r0, nr);
            for (int r = lo2; r <= hi2; r++) stR[g][r] += (int16_t)(SK::pw3[x] * (sOf(nr, r) - sOf(r0, r)));
        }
        expo += expoR(r0) + (nr != r0 ? expoR(nr) : 0);
        missing += missR(r0) + (nr != r0 ? missR(nr) : 0);
        ordc += ordB(g);
        if (--cntRB[r0][g] == 0) blkM[r0] &= ~(1u << g);
        if (cntRB[nr][g]++ == 0) blkM[nr] |= 1u << g;
        int lo = min(r0, nr), hi = max(r0, nr);
        if (SKFAST) { for (int r = lo; r <= hi; r++) fixRank(g, r); fixPA(g, lo); }
        else for (int r = lo; r <= hi; r++) { int w = wr[r]; float v = cellVal(g, w); sumC += v - cc[g][w]; cc[g][w] = v; }
    };
    // 書き込みなしの差分 (rank を一時的に変える)
    auto deltaMove = [&](int k, int nr) -> double {
        int g = k / MB, r0 = rk[k], x = k % MB;
        int lo = min(r0, nr), hi = max(r0, nr);
        int o0 = 0, o1 = 0;
        const int sg = shp[g];
        for (int i = 0; i < partN[sg][x]; i++) { int ry = rk[MB * g + partL[sg][x][i]]; o0 += ry == r0; o1 += ry == nr; }
        double d = 0;
        if (SKFAST) {
            // 間の rank は「使える/使えない」の入れ替え、両端は駐車窓 (状態 2) の出入り
            int di = rangeSum(Ar[g][x].data(), lo + 1, hi) + Br[g][x][nr] + (nr > r0 ? Br[g][x][r0] : Ar[g][x][r0]);
            return UNI * di + INFC * (o1 - o0);
        }
        for (int r = max(lo, GS); r <= hi; r++) {
            int w = wr[r];
            int st = stR[g][r] + SK::pw3[x] * (sOf(nr, r) - sOf(r0, r));
            d += SK::tbl[patC[g][w] * P3 + st] - cc[g][w];
        }
        return d + INFC * (o1 - o0);
    };
    vector<int> stampG(G, 0); int stampId = 0;
    vector<int> touched;
    // 窓の入れ替えの差分 (状態は変えない): rank a と b2 で状態の違うブロックだけセルが変わる
    auto deltaSwapWin = [&](int a, int b2) -> double {
        int wa = wr[a], wb = wr[b2];
        double d = 0;
        if (SKFAST) {
            uint32_t m = 0;
            for (int r = a; r <= b2; r++) m |= blkM[r];
            int di = 0;
            while (m) {
                int g = __builtin_ctz(m); m &= m - 1;
                di += SK::tblI[patC[g][wa] * P3 + stR[g][b2]] + SK::tblI[patC[g][wb] * P3 + stR[g][a]] - ccI[g][wa] - ccI[g][wb];
            }
            d = UNI * di;
        } else
        for (int g = 0; g < G; g++) {
            if (stR[g][a] == stR[g][b2]) continue;
            d += SK::tbl[patC[g][wa] * P3 + stR[g][b2]] + SK::tbl[patC[g][wb] * P3 + stR[g][a]] - cc[g][wa] - cc[g][wb];
        }
        // 駐車色の欠け
        int m0 = missR(a) + missR(b2);
        int h[2][2] = {{hasC[a][0], hasC[a][1]}, {hasC[b2][0], hasC[b2][1]}};
        for (int k : mem[a]) { h[0][colAtW(k, wa)]--; h[0][colAtW(k, wb)]++; }
        for (int k : mem[b2]) { h[1][colAtW(k, wb)]--; h[1][colAtW(k, wa)]++; }
        int m1 = (h[0][0] == 0) + (h[0][1] == 0) + (h[1][0] == 0) + (h[1][1] == 0);
        return d + WMISS * (m1 - m0);
    };
    auto swapWin = [&](int a, int b2) {
        int wa = wr[a], wb = wr[b2];
        missing -= missR(a) + missR(b2);
        for (int k : mem[a]) hasC[a][colAtPark(k)]--;
        for (int k : mem[b2]) hasC[b2][colAtPark(k)]--;
        swap(wr[a], wr[b2]); rw[wa] = b2; rw[wb] = a;
        for (int k : mem[a]) hasC[a][colAtPark(k)]++;
        for (int k : mem[b2]) hasC[b2][colAtPark(k)]++;
        missing += missR(a) + missR(b2);
        if (SKFAST) {
            uint32_t m = 0;
            for (int r = a; r <= b2; r++) m |= blkM[r];
            // rank a, b の窓 (模様) が全ブロックで変わる。セルの値が変わるのは m のブロックだけだが、Ar/Br は全ブロックで直す
            // 08t: m にないブロックは rank a と b2 の状態が同じなので、Ar/Br を 2 つの rank で入れ替えるだけ (セルの値は窓についていく)
            for (int g = 0; g < G; g++) {
                if (m >> g & 1) { fixRank(g, a); fixRank(g, b2); continue; }
                for (int x = 0; x < MB; x++) { swap(Ar[g][x][a], Ar[g][x][b2]); swap(Br[g][x][a], Br[g][x][b2]); }
            }
            return;
        }
        for (int g = 0; g < G; g++) {
            if (stR[g][a] == stR[g][b2]) continue;
            for (int w : {wa, wb}) { float v = cellVal(g, w); sumC += v - cc[g][w]; cc[g][w] = v; }
        }
    };
    // 第35回: 隣り合う 2 区間 (rank a, a+1) を窓と紙ごと入れ替える手。変わるのは
    //   窓 wa (a → a+1): rank a+1 の紙 (B) が「使える → 使えない」/ 窓 wb (a+1 → a): rank a の紙 (A) が「使えない → 使える」
    auto ivsSums = [&](int a, int g, int& sA, int& sB) {
        sA = twoS[stR[g][a]]; sB = twoS[stR[g][a + 1]];
    };
    auto deltaIvs = [&](int a) -> double {
        int wa = wr[a], wb = wr[a + 1];
        uint32_t m = blkM[a] | blkM[a + 1];
        int di = 0;
        while (m) {
            int g = __builtin_ctz(m); m &= m - 1;
            int sA, sB; ivsSums(a, g, sA, sB);
            if (sB) di += SK::tblI[patC[g][wa] * P3 + stR[g][a] - sB] - ccI[g][wa];
            if (sA) di += SK::tblI[patC[g][wb] * P3 + stR[g][a + 1] + sA] - ccI[g][wb];
        }
        return UNI * di;
    };
    auto applyIvs = [&](int a) {
        int b = a + 1;
        uint32_t m = blkM[a] | blkM[b];
        while (m) {
            int g = __builtin_ctz(m); m &= m - 1;
            int sA, sB; ivsSums(a, g, sA, sB);
            int16_t oa = stR[g][a], ob = stR[g][b];
            stR[g][a] = (int16_t)(ob + sA); stR[g][b] = (int16_t)(oa - sB);
        }
        int wa = wr[a], wb = wr[b];
        swap(wr[a], wr[b]); rw[wa] = b; rw[wb] = a;
        for (int k : mem[a]) rk[k] = b;
        for (int k : mem[b]) rk[k] = a;
        swap(mem[a], mem[b]);
        for (int i = 0; i < 4; i++) swap(cntW[a][i], cntW[b][i]);
        for (int i = 0; i < 2; i++) swap(hasC[a][i], hasC[b][i]);
        for (int g = 0; g < 32; g++) swap(cntRB[a][g], cntRB[b][g]);
        swap(blkM[a], blkM[b]);
        // 紙を持たないブロックは rank a と b の状態が同じなので、Ar/Br を入れ替えるだけ (セルは窓についていくので不変)
        uint32_t mm = blkM[a] | blkM[b];
        for (int g = 0; g < G; g++) {
            if (mm >> g & 1) { fixRank(g, a); fixRank(g, b); continue; }
            for (int x = 0; x < MB; x++) { swap(Ar[g][x][a], Ar[g][x][b]); swap(Br[g][x][a], Br[g][x][b]); }
        }
    };
    long long ivsTry = 0, ivsAcc = 0;
    // 目標の入れ替えの差分 (状態は変えない): 2 ブロックの全窓のセルと、色の元の目標が変わる紙の駐車色
    auto deltaSwapT = [&](int ga, int ra, int gb, int rb) -> double {
        swap(grp[ga][ra], grp[gb][rb]); refreshColK(ga); refreshColK(gb);
        int gl[2] = {ga, gb}, ng = ga == gb ? 1 : 2;
        double d = 0;
        for (int i = 0; i < ng; i++) {
            int g = gl[i];
            u64 a8[8]; for (int t = 0; t < TB; t++) a8[t] = tgt[grp[g][t]];
            for (int w = 0; w < N; w++) {
                int pt = shp[g] << 8; for (int t = 0; t < TB; t++) pt |= (int)(a8[t] >> w & 1) << t;
                int r = rw[w];
                float v;
                if (r < GS) { float v0 = SK::tbl[pt * P3 + SK::ALL1]; v = v0 > 0 ? (SHSOFT ? v0 : INFSH) : 0.0f; }
                else v = SK::tbl[pt * P3 + stR[g][r]];
                d += v - cc[g][w];
            }
        }
        // 駐車色: 一時的に hasC を書き換えて数える
        int rs[12], nr2 = 0;
        for (int i = 0; i < ng; i++) for (int x = 0; x < MB; x++) { int r = rk[MB * gl[i] + x]; bool f = false; for (int j = 0; j < nr2; j++) if (rs[j] == r) f = true; if (!f) rs[nr2++] = r; }
        int m0 = 0; for (int j = 0; j < nr2; j++) m0 += missR(rs[j]);
        swap(grp[ga][ra], grp[gb][rb]); refreshColK(ga); refreshColK(gb);
        for (int i = 0; i < ng; i++) for (int x = 0; x < MB; x++) hasC[rk[MB * gl[i] + x]][colAtPark(MB * gl[i] + x)]--;
        swap(grp[ga][ra], grp[gb][rb]); refreshColK(ga); refreshColK(gb);
        for (int i = 0; i < ng; i++) for (int x = 0; x < MB; x++) hasC[rk[MB * gl[i] + x]][colAtPark(MB * gl[i] + x)]++;
        int m1 = 0; for (int j = 0; j < nr2; j++) m1 += missR(rs[j]);
        for (int i = 0; i < ng; i++) for (int x = 0; x < MB; x++) hasC[rk[MB * gl[i] + x]][colAtPark(MB * gl[i] + x)]--;
        swap(grp[ga][ra], grp[gb][rb]); refreshColK(ga); refreshColK(gb);
        for (int i = 0; i < ng; i++) for (int x = 0; x < MB; x++) hasC[rk[MB * gl[i] + x]][colAtPark(MB * gl[i] + x)]++;
        return d + WMISS * (m1 - m0);
    };
    auto swapTargetsA = [&](int ga, int ra, int gb, int rb) {
        int gl[2] = {ga, gb}, ng = ga == gb ? 1 : 2;
        for (int i = 0; i < ng; i++) for (int x = 0; x < MB; x++) { int k = MB * gl[i] + x, r = rk[k]; missing -= missR(r); hasC[r][colAtPark(k)]--; missing += missR(r); }
        swap(grp[ga][ra], grp[gb][rb]); refreshColK(ga); refreshColK(gb);
        for (int i = 0; i < ng; i++) setPat(gl[i]);
        for (int i = 0; i < ng; i++) for (int x = 0; x < MB; x++) { int k = MB * gl[i] + x, r = rk[k]; missing -= missR(r); hasC[r][colAtPark(k)]++; missing += missR(r); }
        for (int i = 0; i < ng; i++) for (int w = 0; w < N; w++) { int g = gl[i]; if (SKFAST && rw[w] >= GS) fixRank(g, rw[w]); else { float v = cellVal(g, w); sumC += v - cc[g][w]; cc[g][w] = v; } if (SKFAST && w == N - 1) fixPA(g, 0); }
    };
    // 08x: 駐車の段でブロック g の形を変える手。変わるのは表の行・紙 B, C の重さ・上下の組 (色の元と rank は同じなので駐車色も同じ)
    auto deltaShape = [&](int g, int ns) -> double {
        const int os = shp[g];
        double dc = 0;
        for (int w = 0; w < N; w++) {
            int r = rw[w], pat = (patC[g][w] & 255) | ns << 8;
            float v;
            if (r < GS) { float v0 = SK::tbl[pat * P3 + SK::ALL1]; v = v0 > 0 ? (SHSOFT ? v0 : INFSH) : SHV0; }
            else v = SK::tbl[pat * P3 + stR[g][r]];
            dc += v - cc[g][w];
        }
        const int rB = rk[MB * g + 1], rC = rk[MB * g + 2];
        double e0 = expoR(rB) + (rC != rB ? expoR(rC) : 0);
        cntW[rB][SK::WGTS[os][1]]--; cntW[rB][SK::WGTS[ns][1]]++; cntW[rC][SK::WGTS[os][2]]--; cntW[rC][SK::WGTS[ns][2]]++;
        double e1 = expoR(rB) + (rC != rB ? expoR(rC) : 0);
        cntW[rB][SK::WGTS[ns][1]]--; cntW[rB][SK::WGTS[os][1]]++; cntW[rC][SK::WGTS[ns][2]]--; cntW[rC][SK::WGTS[os][2]]++;
        int o0 = ordB(g); shp[g] = ns; int o1 = ordB(g); shp[g] = os;
        return dc + KAP * (e1 - e0) + INFC * (o1 - o0);
    };
    auto applyShape = [&](int g, int ns) {
        const int os = shp[g];
        const int rB = rk[MB * g + 1], rC = rk[MB * g + 2];
        expo -= expoR(rB) + (rC != rB ? expoR(rC) : 0);
        ordc -= ordB(g);
        cntW[rB][SK::WGTS[os][1]]--; cntW[rB][SK::WGTS[ns][1]]++; cntW[rC][SK::WGTS[os][2]]--; cntW[rC][SK::WGTS[ns][2]]++;
        shp[g] = ns;
        expo += expoR(rB) + (rC != rB ? expoR(rC) : 0);
        ordc += ordB(g);
        setPat(g);
        for (int w = 0; w < N; w++) { int r = rw[w]; if (SKFAST && r >= GS) fixRank(g, r); else { float v = cellVal(g, w); sumC += v - cc[g][w]; cc[g][w] = v; } }
    };
    const bool SHCHK = getenv("AHC_SHCHK") != nullptr;
    int TSW = (int)envd("AHC_TSW", 0);  // /32
    long long IT2 = (long long)envd("AHC_PIT", 4000000);
    double T0 = envd("AHC_PT0", 1.5), T1 = envd("AHC_PT1", 0.1);
    double temp = T0;
    static float logT[65536];
    for (int i = 0; i < 65536; i++) logT[i] = (float)log((i + 0.5) / 65536.0);
    static float logT4[4096];  // L1 に乗る大きさ (65536 個の表は 256KB で L2 から読む)
    for (int i = 0; i < 4096; i++) logT4[i] = (float)log((i + 0.5) / 4096.0);
    int PSW = (int)envd("AHC_PSW", envd("AHC_SKFAST", 1) != 0 ? 12 : 8);  // /32: 窓の入れ替え (v4 は 12、v3 は 8)
    int DEEPN = N - GS;
    double SATL = envd("AHC_PSTOP", 1.15);
    long long it = 0;
    static long long acS[4][2];
    const int SKBENCH = (int)envd("AHC_SKBENCH", 0);
    const int FARW = (int)envd("AHC_FARW", 1);
    const int IVS = (int)envd("AHC_IVS", 4);  // v5: 隣り合う2区間を窓と紙ごと入れ替える手の割合 (/32)
    const double tP0 = since0(), tP1 = max(tP0 + 0.02, DEND);
    // 08t: 既定の設定なら、同じ処理を ParkFast (状態を固定長の配列にまとめた構造体) で回す。AHC_PFAST=0 で designSkew の中のループ
    // 08yb: 駐車で形を変えない (PSHP = 0) なら ParkFast でも形を使える (紙の重さ・上下の組・相手をブロックの形で読む)
    const bool PFAST = (!SHAPE || PSHP == 0) && SKFAST && TSW == 0 && UNC05 && G == ParkFast::G && N == ParkFast::N && NPp == ParkFast::NPp && envd("AHC_PFAST", 1) != 0;
    if (PFAST) {
        static ParkFast PF;
        PF.GS = GS; PF.DEEPN = DEEPN; PF.PAIRE = PAIRE; PF.KAP = KAP; PF.WMISS = WMISS; PF.UNI = UNI;
        PF.init();
        for (int g = 0; g < G; g++) PF.shpB[g] = (uint8_t)shp[g];
        for (int k = 0; k < NPp; k++) PF.wP[k] = WG(k);
        memset(PF.pinM, 0, sizeof(PF.pinM)); PF.pinIvs = 0;
        if (FX1 && envd("AHC_FXPIN", 1) != 0) { PF.pinM[FXK0] = PF.pinM[FXK1] = 1; PF.pinIvs = 1; }
        for (int k = 0; k < NPp; k++) { PF.rk[k] = rk[k]; PF.colK[k] = colK[k]; }
        for (int w = 0; w < N; w++) { PF.wr[w] = wr[w]; PF.rw[w] = rw[w]; }
        for (int r = 0; r < N; r++) { PF.memRow[r] = r; PF.memN[r] = (int)mem[r].size(); for (size_t i = 0; i < mem[r].size(); i++) PF.memK[r][i] = (uint8_t)mem[r][i]; }
        for (int g = 0; g < G; g++) {
            memcpy(PF.stR[g], stR[g].data(), sizeof(PF.stR[g])); for (int w = 0; w < N; w++) PF.pb[g][w] = patC[g][w] * P3;
            memcpy(PF.ccI[g], ccI[g].data(), sizeof(PF.ccI[g])); memcpy(PF.cc[g], cc[g].data(), sizeof(PF.cc[g]));
            for (int x = 0; x < MB; x++) for (int r = 0; r < N; r++) { PF.AB[g][x][r][0] = Ar[g][x][r]; PF.AB[g][x][r][1] = Br[g][x][r]; }
        }
        PF.sumC = sumC; PF.expo = expo; PF.missing = missing; PF.ordc = ordc;
        memcpy(PF.cntW, cntW, sizeof(PF.cntW)); memcpy(PF.hasC, hasC, sizeof(PF.hasC)); memcpy(PF.cntRB, cntRB, sizeof(PF.cntRB)); memcpy(PF.blkM, blkM, sizeof(PF.blkM));
        PF.WFP = 0;
        if (FX1 && PF.pinIvs && envd("AHC_FXWP", 0) != 0) {
            // 08ya: 待機窓の色の条件。駐車の間、rank GS の区間は固定した 2 枚だけ (他の紙は rank > GS) とみなす。
            //   要求 (目標 t、浅い穴 H) を穴で直せる直し役 F_t のうち、待機窓 w で t と同じ色の紙がなく、t の主が w を覆わないなら、w を待機窓にすると落ちる
            PF.WFP = envd("AHC_FXWP", 0);
            for (int w = 0; w < N; w++) PF.fpw[w] = 0;
            auto spSh = [&](int k, int w) { int g = k / MB; return (SK::tblM[patC[g][w] * P3 + SK::ALL1] >> (k % MB)) & 1; };
            int nreq = 0;
            for (int g = 0; g < G; g++) {
                int st = 0; for (int x = 0; x < MB; x++) { int k = MB * g + x; st += SK::pw3[x] * ((k == FXK0 || k == FXK1) ? 2 : 1); }
                for (int t = 0; t < TB; t++) {
                    u64 tg = tgt[grp[g][t]], H = 0;
                    int xs[2] = {SK::STKS[shp[g]][t][0], SK::STKS[shp[g]][t][1]};
                    for (int w = 0; w < N; w++) if (SH >> w & 1) { int m = SK::tblM[patC[g][w] * P3 + SK::ALL1]; bool cv = false; for (int x : xs) if (x >= 0 && (m >> x & 1)) cv = true; if (!cv) H |= 1ULL << w; }
                    if (!H) continue;
                    int fk[2], nf2 = 0;
                    for (int k : {FXK0, FXK1}) {
                        if (k / MB == g && (k % MB == xs[0] || k % MB == xs[1])) continue;
                        bool ok = true; for (int w = 0; w < N && ok; w++) if (H >> w & 1) { if (!spSh(k, w) || ((colK[k] ^ tg) >> w & 1)) ok = false; }
                        if (ok) fk[nf2++] = k;
                    }
                    if (!nf2) continue;
                    nreq++;
                    for (int w = 0; w < N; w++) {
                        if (SH >> w & 1) continue;
                        int m = SK::tblM[patC[g][w] * P3 + st]; bool cv = false; for (int x : xs) if (x >= 0 && (m >> x & 1)) cv = true;
                        if (cv) continue;
                        bool any = false; for (int i = 0; i < nf2; i++) if (!((colK[fk[i]] ^ tg) >> w & 1)) any = true;
                        if (!any) PF.fpw[w]++;
                    }
                }
            }
            if (getenv("AHC_FXDBG")) { cerr << "FXDBG fpw nreq=" << nreq << ":"; for (int w = 0; w < N; w++) if (!(SH >> w & 1)) cerr << " " << PF.fpw[w]; cerr << endl; }
        }
        // 08yl: 色つきの手直しの費用
        PF.KADJ = envd("AHC_KADJ", 1.0);
        memset(PF.cntWC, 0, sizeof(PF.cntWC));
        for (int k = 0; k < NPp; k++) PF.cntWC[PF.rk[k]][PF.wP[k]][PF.colAtPark(k)]++;
        for (int r = 0; r < N; r++) PF.fixAdj(r);
        if (PF.KADJ != 0) { PF.expo = 0; for (int r = 0; r < N; r++) PF.expo += PF.expoR(r); curv = PF.objv() - (PF.WFP != 0 ? PF.WFP * PF.fpw[PF.wr[GS]] : 0.0); }
        PF.logT4 = logT4; PF.curv = curv + (PF.WFP != 0 ? PF.WFP * PF.fpw[PF.wr[GS]] : 0.0); PF.temp = temp; PF.it = it; memcpy(PF.acS, acS, sizeof(acS)); PF.ivsTry = ivsTry; PF.ivsAcc = ivsAcc;
        PF.run(rg, DTIME, IT2, T0, T1, SATL, tP0, tP1, PSW, FARW, IVS, SKBENCH);
        for (int k = 0; k < NPp; k++) rk[k] = PF.rk[k];
        for (int w = 0; w < N; w++) { wr[w] = PF.wr[w]; rw[w] = PF.rw[w]; }
        for (int r = 0; r < N; r++) mem[r].assign(PF.memP(r), PF.memP(r) + PF.memC(r));
        for (int g = 0; g < G; g++) {
            memcpy(stR[g].data(), PF.stR[g], sizeof(PF.stR[g])); memcpy(ccI[g].data(), PF.ccI[g], sizeof(PF.ccI[g])); memcpy(cc[g].data(), PF.cc[g], sizeof(PF.cc[g]));
            for (int x = 0; x < MB; x++) for (int r = 0; r < N; r++) { Ar[g][x][r] = PF.AB[g][x][r][0]; Br[g][x][r] = PF.AB[g][x][r][1]; }
        }
        sumC = PF.sumC; expo = PF.expo; missing = PF.missing; ordc = PF.ordc;
        if (PF.KADJ != 0) {  // 08yl: 焼きなましの後の段 (designSkew の式) と合わせるため、手直しなしの式で数え直す。手直しの費用は表示だけ
            double ad = 0; for (int r = 0; r < N; r++) ad += PF.adjC(PF.cntWC[r]);
            { double chk = 0; for (int r = 0; r < N; r++) chk += PF.expoRfBase(r) + PF.KADJ * PF.adjC(PF.cntWC[r]); if (fabs(chk - PF.expo) > 1e-6 * max(1.0, fabs(chk))) cerr << "08yl expo mismatch incr=" << PF.expo << " full=" << chk << endl; }
            cerr << "08yl: adjCost/target=" << ad / P_ << " KADJ=" << PF.KADJ << endl;
            expo = PF.expo - PF.KADJ * ad;
        }
        memcpy(cntW, PF.cntW, sizeof(PF.cntW)); memcpy(hasC, PF.hasC, sizeof(PF.hasC)); memcpy(cntRB, PF.cntRB, sizeof(PF.cntRB)); memcpy(blkM, PF.blkM, sizeof(PF.blkM));
        curv = PF.curv; temp = PF.temp; it = PF.it; memcpy(acS, PF.acS, sizeof(acS)); ivsTry = PF.ivsTry; ivsAcc = PF.ivsAcc;
    }
    for (; !PFAST && (DTIME || it < IT2); it++) {
        if ((it & 1023) == 0) {
            if (DTIME) {
                double prog = (since0() - tP0) / (tP1 - tP0);
                if (prog >= 1) break;
                temp = T0 * pow(T1 / T0, prog);
            } else {
                temp = T0 * pow(T1 / T0, (double)it / IT2);
                if (since0() > SATL) break;
            }
        }
        // 剰余 (実行時の割り算) を避ける: [0, n) の一様乱数を 32bit の掛け算で (SKFAST のとき)
#define RNGR(n) (SKFAST ? (int)(((u64)rg.u32() * (unsigned)(n)) >> 32) : (int)(rg.u32() % (unsigned)(n)))
        unsigned rr = rg.u32() & 31;
        double thr = SKFAST ? curv - temp * logT4[rg.u32() & 4095] : curv - temp * logT[rg.u32() & 65535];
        if (SKBENCH) thr = -1e18;
        if (IVS && SKFAST && (int)(rg.u32() & 31) < IVS) {
            int a = GS + RNGR(DEEPN - 1);
            double nv = curv + deltaIvs(a);
            ivsTry++;
            if (nv <= thr) { applyIvs(a); curv = objv(); ivsAcc++; }
            continue;
        }
        if (PSHP && (int)(rg.u32() & 63) < PSHP) {
            int g = RNGR(G), ns = shp[g] ^ 1;
            double dv = deltaShape(g, ns), nv = curv + dv;
            pshTry++;
            if (nv <= thr) {
                double before = objv();
                applyShape(g, ns); curv = objv(); pshAcc++;
                if (SHCHK && fabs((curv - before) - dv) > 1e-3) { static int nb = 0; if (nb++ < 10) cerr << "SHAPE delta mismatch pred=" << dv << " real=" << curv - before << endl; }
            }
            continue;
        }
        if ((int)rr >= 32 - TSW) {
            int i1 = rg.u32() % P_, j1 = rg.u32() % P_;
            if (i1 == j1) continue;
            int ga = i1 / TB, ra = i1 % TB, gb = j1 / TB, rb = j1 % TB;
            double nv = curv + deltaSwapT(ga, ra, gb, rb);
            if (nv <= thr) { swapTargetsA(ga, ra, gb, rb); curv = objv(); }
            continue;
        }
        if ((int)rr < PSW) {
            int a = GS + RNGR(DEEPN), b2;
            if ((rg.u32() & 3) >= (unsigned)FARW) { b2 = a + 1 + rg.u32() % 5; if (b2 >= N) continue; } else { b2 = GS + RNGR(DEEPN); if (b2 == a) continue; }
            if (a > b2) swap(a, b2);
            double nv = curv + deltaSwapWin(a, b2);
            acS[0][0]++;
            if (nv <= thr) { swapWin(a, b2); curv = objv(); acS[0][1]++; }
        } else if (rr & 1) {
            int k = RNGR(NPp), r0 = rk[k];
            int nr = (rg.u32() & 1) ? GS + (int)(RNGR(DEEPN)) : r0 + (int)(rg.u32() % 7) - 3;
            if (nr < GS || nr >= N || nr == r0) continue;
            int wk = WG(k);
            int c0 = colAtPark(k), c1 = colAtW(k, wr[nr]);
            // 区間の掘り出しと色の欠けの差分
            double e0 = expoRf(r0) + expoRf(nr);
            cntW[r0][wk]--; cntW[nr][wk]++;
            double e1 = expoRf(r0) + expoRf(nr);
            cntW[r0][wk]++; cntW[nr][wk]--;
            int h00 = hasC[r0][0] - (c0 == 0), h01 = hasC[r0][1] - (c0 == 1);
            int h10 = hasC[nr][0] + (c1 == 0), h11 = hasC[nr][1] + (c1 == 1);
            int dmiss = (h00 == 0) + (h01 == 0) + (h10 == 0) + (h11 == 0) - missR(r0) - missR(nr);
            double nv = curv + deltaMove(k, nr) + KAP * (e1 - e0) + WMISS * dmiss;
            acS[1][0]++; acS[3][0] += abs(nr - r0);
            if (nv <= thr) { moveRank(k, nr); curv = objv(); acS[1][1]++; }
        } else {
            int k1 = RNGR(NPp), k2 = RNGR(NPp);
            int r1 = rk[k1], r2 = rk[k2];
            if (r1 == r2) continue;
            if (k1 / MB == k2 / MB) {
                // 08t: 同じブロックの 2 枚の交換を、動かさずに差分で評価する (08s は 2 回動かして objv、捨てるときに 2 回戻していた)。
                //   値はすべて 0.5 の倍数で丸めがないので、objv() と同じ値になる。mem の並びは 08s の 4 回の moveRank と同じに並べ替える
                const int g = k1 / MB, x1 = k1 % MB, x2 = k2 % MB;
                const int dpw = SK::pw3[x1] - SK::pw3[x2];
                const int lo = min(r1, r2), hi = max(r1, r2);
                int di = 0;
                for (int r = lo; r <= hi; r++) {
                    int w = wr[r];
                    int st = stR[g][r] + dpw * (sOf(r2, r) - sOf(r1, r));
                    di += SK::tblI[patC[g][w] * P3 + st] - ccI[g][w];
                }
                int w1 = WG(k1), w2 = WG(k2);
                double de = 0;
                if (w1 != w2) {
                    double e0 = expoRf(r1) + expoRf(r2);
                    cntW[r1][w1]--; cntW[r1][w2]++; cntW[r2][w2]--; cntW[r2][w1]++;
                    double e1 = expoRf(r1) + expoRf(r2);
                    cntW[r1][w1]++; cntW[r1][w2]--; cntW[r2][w2]++; cntW[r2][w1]--;
                    de = e1 - e0;
                }
                int ca1 = colAtPark(k1), ca2 = colAtPark(k2), cb1 = colAtW(k1, wr[r2]), cb2 = colAtW(k2, wr[r1]);
                int h10 = hasC[r1][0] - (ca1 == 0) + (cb2 == 0), h11 = hasC[r1][1] - (ca1 == 1) + (cb2 == 1);
                int h20 = hasC[r2][0] - (ca2 == 0) + (cb1 == 0), h21 = hasC[r2][1] - (ca2 == 1) + (cb1 == 1);
                int dmiss = (h10 == 0) + (h11 == 0) + (h20 == 0) + (h21 == 0) - missR(r1) - missR(r2);
                int ob0 = ordB(g); rk[k1] = r2; rk[k2] = r1; int ob1 = ordB(g); rk[k1] = r1; rk[k2] = r2;
                double sumC2 = sumC + UNI * di, expo2 = expo + de;
                int miss2 = missing + dmiss, ordc2 = ordc + ob1 - ob0;
                double nv = sumC2 + KAP * expo2 + WMISS * miss2 + INFC * ordc2;
                if (nv <= thr) { moveRank(k1, r2); moveRank(k2, r1); curv = objv(); }
                else {
                    auto memRm = [&](int r, int k) { auto& v = mem[r]; for (size_t i = 0; i < v.size(); i++) if (v[i] == k) { v[i] = v.back(); v.pop_back(); break; } };
                    memRm(r1, k1); mem[r2].push_back(k1);
                    memRm(r2, k2); mem[r1].push_back(k2);
                    memRm(r1, k2); mem[r2].push_back(k2);
                    memRm(r2, k1); mem[r1].push_back(k1);
                }
                continue;
            }
            // 別ブロックの紙どうし: セルの差分は独立。区間の重さと駐車色は 2 つの rank で数え直す
            int w1 = WG(k1), w2 = WG(k2);
            double e0 = expoRf(r1) + expoRf(r2);
            cntW[r1][w1]--; cntW[r1][w2]++; cntW[r2][w2]--; cntW[r2][w1]++;
            double e1 = expoRf(r1) + expoRf(r2);
            cntW[r1][w1]++; cntW[r1][w2]--; cntW[r2][w2]++; cntW[r2][w1]--;
            int ca1 = colAtPark(k1), ca2 = colAtPark(k2), cb1 = colAtW(k1, wr[r2]), cb2 = colAtW(k2, wr[r1]);
            int h10 = hasC[r1][0] - (ca1 == 0) + (cb2 == 0), h11 = hasC[r1][1] - (ca1 == 1) + (cb2 == 1);
            int h20 = hasC[r2][0] - (ca2 == 0) + (cb1 == 0), h21 = hasC[r2][1] - (ca2 == 1) + (cb1 == 1);
            int dmiss = (h10 == 0) + (h11 == 0) + (h20 == 0) + (h21 == 0) - missR(r1) - missR(r2);
            double nv = curv + deltaMove(k1, r2) + deltaMove(k2, r1) + KAP * (e1 - e0) + WMISS * dmiss;
            acS[2][0]++;
            if (nv <= thr) { moveRank(k1, r2); moveRank(k2, r1); curv = objv(); acS[2][1]++; }
        }
    }
    const double tPend = since0();
    if (getenv("AHC_SKCHECK") && SKFAST) {
        int bad = 0;
        for (int g = 0; g < G; g++) {
            for (int r = GS; r < N; r++) {
                int w = wr[r], st = stR[g][r], base = patC[g][w] * P3;
                if (SK::tbl[base + st] != cc[g][w]) bad++;
                int st2 = 0; for (int x = 0; x < MB; x++) st2 += SK::pw3[x] * sOf(rk[MB * g + x], r); if (st2 != st) bad++;
                for (int x = 0; x < MB; x++) {
                    int d = dig[st][x], px = SK::pw3[x]; float v = cc[g][w];
                    (void)v;
                    const int16_t* TI = SK::tblI + base + st; int vi = TI[0];
                    int ea = d == 0 ? TI[px] - vi : d == 1 ? TI[-px] - vi : TI[-2 * px] - vi;
                    int eb = d == 0 ? TI[2 * px] - vi : d == 1 ? TI[px] - vi : TI[-px] - vi;
                    if (ea != Ar[g][x][r] || eb != Br[g][x][r] || vi != ccI[g][w]) bad++;
                }
            }

        }
        for (int r = 0; r < N; r++) { uint32_t m = 0; for (int k = 0; k < NPp; k++) if (rk[k] == r) m |= 1u << (k / MB); if (m != blkM[r]) bad++; }
        cerr << "SK fast check bad=" << bad << endl;
    }
    if (getenv("AHC_SKSTAT")) cerr << "SK ivs " << ivsAcc << "/" << ivsTry << " parkIt=" << it << endl;
    if (getenv("AHC_SKSTAT")) cerr << "SK accept: win " << acS[0][1] << "/" << acS[0][0] << " move " << acS[1][1] << "/" << acS[1][0] << " (avg span " << (double)acS[3][0] / max(1LL, acS[1][0]) << ") swap " << acS[2][1] << "/" << acS[2][0] << endl;
    // 修復: 不可能なセル・rank の重なり・色の欠けが残るなら、紙の rank 変更 / rank 交換 / 目標の入れ替えで直す
    auto badBlock = [&](int g) { double s = 0; for (int w = 0; w < N; w++) s += cc[g][w]; return s >= INFC * 0.5 || ordB(g) > 0; };
    auto swapTargets = [&](int ga, int ra, int gb, int rb) {
        int gl[2] = {ga, gb}, ng = ga == gb ? 1 : 2;
        for (int i = 0; i < ng; i++) for (int x = 0; x < MB; x++) { int k = MB * gl[i] + x, r = rk[k]; missing -= missR(r); hasC[r][colAtPark(k)]--; missing += missR(r); }
        swap(grp[ga][ra], grp[gb][rb]); refreshColK(ga); refreshColK(gb);
        for (int i = 0; i < ng; i++) setPat(gl[i]);
        for (int i = 0; i < ng; i++) for (int x = 0; x < MB; x++) { int k = MB * gl[i] + x, r = rk[k]; missing -= missR(r); hasC[r][colAtPark(k)]++; missing += missR(r); }
        for (int i = 0; i < ng; i++) for (int w = 0; w < N; w++) { int g = gl[i]; if (SKFAST && rw[w] >= GS) fixRank(g, rw[w]); else { float v = cellVal(g, w); sumC += v - cc[g][w]; cc[g][w] = v; } if (SKFAST && w == N - 1) fixPA(g, 0); }
    };
    for (int rep = 0; rep < 100; rep++) {
        int bad = -1;
        for (int g = 0; g < G; g++) if (badBlock(g)) { bad = g; break; }
        if (bad < 0 && missing == 0) break;
        double bestv = objv(); int bt = -1, b1 = -1, b2 = -1, b3 = -1, b4 = -1;
        vector<int> gs;
        if (bad >= 0) gs.push_back(bad); else for (int g = 0; g < G; g++) gs.push_back(g);
        for (int g : gs) {
            if (bad >= 0) {
                for (int ra = 0; ra < TB; ra++) for (int gb = 0; gb < G; gb++) for (int rb = 0; rb < TB; rb++) {
                    if (gb == g && rb == ra) continue;
                    swapTargets(g, ra, gb, rb);
                    double nv = objv();
                    if (nv < bestv - 1e-9) { bestv = nv; bt = 0; b1 = g; b2 = ra; b3 = gb; b4 = rb; }
                    swapTargets(g, ra, gb, rb);
                }
            }
            for (int i = 0; i < MB; i++) {
                int k = MB * g + i, r0 = rk[k];
                for (int nr = GS; nr < N; nr++) {
                    if (nr == r0) continue;
                    moveRank(k, nr);
                    double nv = objv();
                    if (nv < bestv - 1e-9) { bestv = nv; bt = 1; b1 = k; b2 = nr; }
                    moveRank(k, r0);
                }
                if (bad >= 0) for (int k2 = 0; k2 < NPp; k2++) {
                    int r2 = rk[k2];
                    if (r2 == r0) continue;
                    moveRank(k, r2); moveRank(k2, r0);
                    double nv = objv();
                    if (nv < bestv - 1e-9) { bestv = nv; bt = 2; b1 = k; b2 = k2; }
                    moveRank(k2, r2); moveRank(k, r0);
                }
            }
        }
        if (getenv("AHC_DBG")) cerr << "SK repair bad=" << bad << " missing=" << missing << " best=" << bestv << " type=" << bt << endl;
        if (bt < 0) break;
        if (bt == 0) swapTargets(b1, b2, b3, b4);
        else if (bt == 1) moveRank(b1, b2);
        else { int ra = rk[b1], rb = rk[b2]; moveRank(b1, rb); moveRank(b2, ra); }
        curv = objv();
    }
    {
        // 検算: 一から数え直す
        double s = 0; for (int g = 0; g < G; g++) for (int w = 0; w < N; w++) s += cellVal(g, w);
        if (fabs(s - sumC) > 1e-2 * max(1.0, fabs(s))) cerr << "SK sumC mismatch incr=" << sumC << " full=" << s << endl;
    }
    // N5n: 単独紙 F の目標どうしを入れ替えて、覆えない窓の色をそろえる (第32回)。
    // F は自分の目標だけに使うので、入れ替えてもどのセルの費用も変わらない (模様の 7 番目のビットは F の色の元)。
    // 変わるのは「F の rank より深い窓で、その目標が覆えない」ことの色だけ。窓ごとの覆えない目標の数 n と黒の数 W から
    // 色の混ざり Σ 2W(n−W)/(n−1) を減らす入れ替えを、駐車色の欠けを増やさない範囲で山登りする
    long long n5nSwaps = 0; double n5nGain = 0;
    if (envd("AHC_N5N", 1) != 0) {
        int nU[64], wU[64];
        memset(nU, 0, sizeof(nU)); memset(wU, 0, sizeof(wU));
        for (int g = 0; g < G; g++) for (int w = 0; w < N; w++) {
            if (rw[w] < GS) continue;
            int m = SK::tblM[cellIdx(g, w)];
            for (int t = 0; t < TB; t++) {
                bool cov = false;
                for (int i = 0; i < 2; i++) { int x = SK::STKS[shp[g]][t][i]; if (x >= 0 && (m >> x & 1)) cov = true; }
                if (!cov) { nU[w]++; wU[w] += (int)(tgt[grp[g][t]] >> w & 1); }
            }
        }
        auto fmix = [](int n, int W) { return n > 1 ? 2.0 * W * (n - W) / (n - 1) : 0.0; };
        const double sumC0 = sumC;
        for (int pass = 0; pass < 20; pass++) {
            bool imp = false;
            for (int g1 = 0; g1 < G; g1++) for (int g2 = g1 + 1; g2 < G; g2++) {
                int k1 = MB * g1 + 5, k2 = MB * g2 + 5, r1 = rk[k1], r2 = rk[k2];
                int a1 = grp[g1][7], a2 = grp[g2][7];
                // 覆えない窓: rank > r なら F の目標は覆えない。rank が (lo, hi] の窓だけ、浅い側のブロックの目標が覆えない
                int lo = min(r1, r2), hi = max(r1, r2);
                int aLo = r1 < r2 ? a1 : a2, aHi = r1 < r2 ? a2 : a1;  // 今は aLo が覆えない → 入れ替え後は aHi
                double d = 0;
                for (int r = lo + 1; r <= hi; r++) {
                    int w = wr[r];
                    int dW = (int)(tgt[aHi] >> w & 1) - (int)(tgt[aLo] >> w & 1);
                    if (dW) d += fmix(nU[w], wU[w] + dW) - fmix(nU[w], wU[w]);
                }
                if (d > -1e-9) continue;
                // 駐車色の欠け
                int w1 = wr[r1], w2 = wr[r2];
                int c1o = (int)(tgt[a1] >> w1 & 1), c1n = (int)(tgt[a2] >> w1 & 1), c2o = (int)(tgt[a2] >> w2 & 1), c2n = (int)(tgt[a1] >> w2 & 1);
                int m0 = missR(r1) + (r2 != r1 ? missR(r2) : 0);
                hasC[r1][c1o]--; hasC[r1][c1n]++; hasC[r2][c2o]--; hasC[r2][c2n]++;
                int m1 = missR(r1) + (r2 != r1 ? missR(r2) : 0);
                hasC[r1][c1o]++; hasC[r1][c1n]--; hasC[r2][c2o]++; hasC[r2][c2n]--;
                if (m1 > m0) continue;
                for (int r = lo + 1; r <= hi; r++) { int w = wr[r]; wU[w] += (int)(tgt[aHi] >> w & 1) - (int)(tgt[aLo] >> w & 1); }
                swapTargets(g1, 7, g2, 7);
                n5nSwaps++; n5nGain += d; imp = true;
            }
            if (!imp) break;
        }
        if (fabs(sumC - sumC0) > 1e-6) cerr << "SK N5n changed cell cost " << sumC0 << " -> " << sumC << endl;
    }
    // 08s: 浅い穴の直し役の修復。直し役のいない (目標, 区間) を、紙の rank 移動 (直し役になれる紙を区間 r へ /
    // 区間 r の紙を別の rank へ) で減らす。評価 = 駐車の目的 + SHXBIG × 失敗の数
    int shxFail0 = 0, shxFail1 = 0, shxRep = 0, shxRef = 0; double shxCostEnd = 0;
    if (SHSOFT) {
        const double SHXBIG = envd("AHC_SHXBIG", 100);
        const bool FXREP5 = envd("AHC_FXREP5", 1) != 0;
        vector<u64> sp(NPp);
        auto shxSup = [&]() {
            for (int k = 0; k < NPp; k++) sp[k] = 0;
            for (int g = 0; g < G; g++) for (int w = 0; w < N; w++) { int m = SK::tblM[cellIdx(g, w)]; for (int x = 0; x < MB; x++) if (m >> x & 1) sp[MB * g + x] |= 1ULL << w; }
        };
        // 失敗の数。fr があれば最初の失敗 (ブロック, 役, 区間, 穴) を返す
        double shxCostV = 0; int shxCostFr[4] = {-1, -1, -1, -1}; double shxCostMax = 0;
        auto shxFails = [&](int* fr) -> int {
            shxCostV = 0; shxCostMax = 0;
            int r1w[64]; for (int w = 0; w < N; w++) r1w[w] = 1000;
            for (int k = 0; k < NPp; k++) { u64 m = sp[k] & SH; while (m) { int w = __builtin_ctzll(m); m &= m - 1; r1w[w] = min(r1w[w], rk[k]); } }
            int nf = 0;
            for (int g = 0; g < G; g++) for (int t = 0; t < TB; t++) {
                u64 tg = tgt[grp[g][t]], cov = 0;
                for (int i = 0; i < 2; i++) { int x = SK::STKS[shp[g]][t][i]; if (x >= 0) cov |= sp[MB * g + x]; }
                u64 H = SH & ~cov, rem = H;
                while (rem) {
                    int r = r1w[__builtin_ctzll(rem)];
                    u64 Hr = 0; { u64 m = H; while (m) { int w = __builtin_ctzll(m); m &= m - 1; if (r1w[w] == r) Hr |= 1ULL << w; } }
                    rem &= ~Hr;
                    bool ok = false;
                    if (r < N) {
                        int wp = wr[r], nfx = 0, nc = 0;
                        for (int k : mem[r]) {
                            if (k / MB == g && (k % MB == SK::STKS[shp[g]][t][0] || k % MB == SK::STKS[shp[g]][t][1])) continue;
                            nc++;
                            u64 ck = colK[k];
                            if ((sp[k] & Hr) != Hr || ((ck ^ tg) & Hr)) continue;
                            if (!(cov >> wp & 1) && ((ck ^ tg) >> wp & 1)) continue;
                            ok = true; nfx++;
                        }
                        if (ok) { double c = 1.0 - (double)nfx / nc; shxCostV += c; if (c > shxCostMax) { shxCostMax = c; shxCostFr[0] = g; shxCostFr[1] = t; shxCostFr[2] = r; shxCostFr[3] = __builtin_ctzll(Hr); } }
                    }
                    if (!ok) { if (nf == 0 && fr) { fr[0] = g; fr[1] = t; fr[2] = r; fr[3] = __builtin_ctzll(Hr); } nf++; }
                }
            }
            return nf;
        };
        shxSup();
        int fr[4];
        int nf = shxFails(fr);
        shxFail0 = nf;
        const double fxObj0 = objv();
        const int fxAtGS0 = (int)mem[GS].size(); const bool fxPinOk = FX1 && rk[FXK0] == GS && rk[FXK1] == GS;
        if (getenv("AHC_FXDBG")) {
            // 修復の前に直し役のいない要求の内訳: 直し役の区間が GS でない / 待機窓の色だけで落ちる / 穴 2 つ以上 / 穴 1 つ
            int r1w[64]; for (int w = 0; w < N; w++) r1w[w] = 1000;
            for (int k = 0; k < NPp; k++) { u64 m = sp[k] & SH; while (m) { int w = __builtin_ctzll(m); m &= m - 1; r1w[w] = min(r1w[w], rk[k]); } }
            int cR1 = 0, cWp = 0, cMul = 0, cSgl = 0, cAll = 0; const int wp = wr[GS];
            for (int g = 0; g < G; g++) for (int t = 0; t < TB; t++) {
                u64 tg = tgt[grp[g][t]], cov = 0;
                for (int i = 0; i < 2; i++) { int x = SK::STKS[shp[g]][t][i]; if (x >= 0) cov |= sp[MB * g + x]; }
                u64 H = SH & ~cov; if (!H) continue;
                u64 Hr = 0; bool other = false; { u64 m = H; while (m) { int w = __builtin_ctzll(m); m &= m - 1; if (r1w[w] == GS) Hr |= 1ULL << w; else other = true; } }
                if (other) { cR1++; cAll++; continue; }
                bool okNoWp = false, ok = false;
                for (int k : mem[GS]) {
                    if (k / MB == g && (k % MB == SK::STKS[shp[g]][t][0] || k % MB == SK::STKS[shp[g]][t][1])) continue;
                    if ((sp[k] & Hr) != Hr || ((colK[k] ^ tg) & Hr)) continue;
                    okNoWp = true;
                    if (!(cov >> wp & 1) && ((colK[k] ^ tg) >> wp & 1)) continue;
                    ok = true;
                }
                if (ok) continue;
                cAll++;
                if (okNoWp) cWp++; else if (__builtin_popcountll(Hr) >= 2) cMul++; else cSgl++;
            }
            cerr << "FXDBG fails=" << cAll << " r1notGS=" << cR1 << " wpOnly=" << cWp << " multi=" << cMul << " single=" << cSgl << endl;
        }
        auto supG = [&](int g) {
            for (int x = 0; x < MB; x++) sp[MB * g + x] = 0;
            for (int w = 0; w < N; w++) { int m = SK::tblM[cellIdx(g, w)]; for (int x = 0; x < MB; x++) if (m >> x & 1) sp[MB * g + x] |= 1ULL << w; }
        };
        // 08yb: 直し役の修復で失敗が残ったら (このままだと戻す道)、形を使うときだけ「ブロックの形を変える」手を足してもう 1 回 (AHC_SHRESC=1)。
        //   1 回目で直る設計は何も変わらない。戻す道になる 10 seed で試して直ったのは 1 seed だけだったので既定は 0 (なし)
        const int SHRESC = SHAPE ? (int)envd("AHC_SHRESC", 0) : 0; int shxResc = 0;
        for (int pass = 0; pass < 1 + SHRESC && nf > 0; pass++)
        for (int rep = 0; rep < 200 && nf > 0; rep++) {
            if (pass == 1 && rep == 0) shxResc = -1;
            double best = objv() + SHXBIG * nf - 1e-9;
            int bt = -1, b1 = -1, b2 = -1, b3 = -1, b4 = -1;
            int r = fr[2], w0 = fr[3], fg = fr[0], ft = fr[1];
            u64 tg = tgt[grp[fg][ft]];
            const int m0 = missing, o0 = ordc;
            auto consider = [&](int type, int a1, int a2, int a3, int a4) {
                if (missing > m0 || ordc > o0) return;
                double v = objv() + SHXBIG * shxFails(nullptr);
                if (v < best) { best = v; bt = type; b1 = a1; b2 = a2; b3 = a3; b4 = a4; }
            };
            auto mvK = [&](int k, int nr) { moveRank(k, nr); supG(k / MB); };
            // (1) 穴 w0 に正しい色を持つ紙を区間 r へ / (3) その紙と区間 r の紙の rank を入れ替える
            for (int k = 0; k < NPp; k++) {
                if (rk[k] == r || !(sp[k] >> w0 & 1) || ((colK[k] ^ tg) >> w0 & 1)) continue;
                int r0 = rk[k];
                mvK(k, r); consider(0, k, r, -1, -1);
                vector<int> ks = mem[r];
                for (int k2 : ks) { if (k2 == k) continue; mvK(k2, r0); consider(1, k, k2, -1, -1); mvK(k2, r); }
                mvK(k, r0);
            }
            // (2) 区間 r の w0 に色を持つ紙を別の rank へ
            if (r < N) {
                vector<int> ks = mem[r];
                for (int k : ks) { if (!(sp[k] >> w0 & 1)) continue; for (int nr = GS; nr < N; nr++) if (nr != r) { mvK(k, nr); consider(0, k, nr, -1, -1); mvK(k, r); } }
            }
            // (4) 失敗した目標を別の目標と入れ替える
            for (int g2 = 0; g2 < G; g2++) for (int t2 = 0; t2 < TB; t2++) {
                if (g2 == fg && t2 == ft) continue;
                swapTargets(fg, ft, g2, t2); supG(fg); supG(g2);
                consider(2, fg, ft, g2, t2);
                swapTargets(fg, ft, g2, t2); supG(fg); supG(g2);
            }
            // 08ya (5): 区間 r の待機窓を別の rank の窓と入れ替える (直し役の待機窓の色が合わずに落ちる要求のため)
            //   セルの不可能 (INFC) を増やす入れ替えは候補にしない
            if (FX1 && FXREP5 && r >= GS && r < N) { const double ob = objv(); for (int b = GS; b < N; b++) { if (b == r) continue; int lo = min(r, b), hi = max(r, b); swapWin(lo, hi); shxSup(); if (objv() < ob + 0.5 * INFC) consider(3, lo, hi, -1, -1); swapWin(lo, hi); shxSup(); } }
            // (6) 08yb: 2 回目だけ、ブロックの形を変える (表の行・紙 B, C の重さ・上下の組が変わる)。形を固定したブロックは除く
            if (pass == 1) for (int g2 = 0; g2 < G; g2++) {
                if (g2 < SHFIX0) continue;
                applyShape(g2, shp[g2] ^ 1); supG(g2);
                consider(4, g2, -1, -1, -1);
                applyShape(g2, shp[g2] ^ 1); supG(g2);
            }
            if (bt < 0) break;
            if (bt == 0) mvK(b1, b2);
            else if (bt == 1) { int ra = rk[b1], rb = rk[b2]; mvK(b1, rb); mvK(b2, ra); }
            else if (bt == 3) { swapWin(b1, b2); shxSup(); }
            else if (bt == 4) { applyShape(b1, shp[b1] ^ 1); supG(b1); }
            else { swapTargets(b1, b2, b3, b4); supG(b1); supG(b3); }
            shxRep++;
            nf = shxFails(fr);
        }
        // 08s: 期待の直しの費用 (直し役でない紙が区間の一番上にいる割合) を下げる山登り (AHC_SHXREF 回まで)
        const int SHXREF = (int)envd("AHC_SHXREF", 0); const double SHXW = envd("AHC_SHXW", 1.0);
        for (int it = 0; it < SHXREF && nf == 0; it++) {
            nf = shxFails(fr);
            if (shxCostFr[0] < 0 || shxCostMax <= 0) break;
            double best = objv() + SHXW * shxCostV - 1e-9;
            int bt = -1, b1 = -1, b2 = -1;
            int r = shxCostFr[2], w0 = shxCostFr[3];
            u64 tg = tgt[grp[shxCostFr[0]][shxCostFr[1]]];
            const int m0 = missing, o0 = ordc;
            auto consider = [&](int type, int a1, int a2) {
                if (missing > m0 || ordc > o0) return;
                int f2 = shxFails(nullptr);
                if (f2 > 0) return;
                double v = objv() + SHXW * shxCostV;
                if (v < best) { best = v; bt = type; b1 = a1; b2 = a2; }
            };
            auto mvK = [&](int k, int nr) { moveRank(k, nr); supG(k / MB); };
            for (int k = 0; k < NPp; k++) {
                if (rk[k] == r || !(sp[k] >> w0 & 1) || ((colK[k] ^ tg) >> w0 & 1)) continue;
                int r0 = rk[k];
                mvK(k, r); consider(0, k, r);
                vector<int> ks = mem[r];
                for (int k2 : ks) { if (k2 == k) continue; mvK(k2, r0); consider(1, k, k2); mvK(k2, r); }
                mvK(k, r0);
            }
            {
                vector<int> ks = mem[r];
                for (int k : ks) { if (!(sp[k] >> w0 & 1) || !((colK[k] ^ tg) >> w0 & 1)) continue; for (int nr = GS; nr < N; nr++) if (nr != r) { mvK(k, nr); consider(0, k, nr); mvK(k, r); } }
            }
            if (bt < 0) break;
            if (bt == 0) mvK(b1, b2); else { int ra = rk[b1], rb = rk[b2]; mvK(b1, rb); mvK(b2, ra); }
            shxRef++;
            nf = shxFails(fr);
        }
        shxFail1 = nf; shxCostEnd = shxCostV;
        if (shxResc) { shxResc = nf == 0 ? 1 : -1; cerr << "SHX rescue by shape flips: " << (nf == 0 ? "ok" : "failed") << " fails=" << nf << " t=" << since0() << endl; }
        cerr << "N5X1 on=" << FX1 << " grpPen=" << fxPen << " fxFull=" << fxFullN << " pinOk=" << fxPinOk << " gsN0=" << fxAtGS0 << " gsN1=" << mem[GS].size()
             << " fail0=" << shxFail0 << " fail1=" << nf << " rep=" << shxRep << " obj0=" << fxObj0 << " obj1=" << objv() << " repCost/order=" << (objv() - fxObj0) / P_ << endl;
        curv = objv();
        if (nf > 0 || envd("AHC_SHXFORCEFB", 0) != 0) {
            // 戻す道: 直し役のいない穴が残ったら、浅い窓の決まりを守る 08q の設計を短い時間でやり直す (誤り 0 を優先)
            cerr << "SHX fallback: fails=" << nf << " t=" << since0() << endl;
            G7::SHX = 0; DENDOVR = since0() + envd("AHC_SHXFBT", 0.12);
            return designSkew();
        }
    }
    deskFlips = sumC / P_; deskExpo = expo / P_; deskMissing = missing;
    // ---------- 3) 紙の生成 ----------
    vector<u64> sup(NPp, 0), col(NPp, 0);
    deskInf = 0; deskShErr = 0;
    long long uncTot = 0;
    for (int g = 0; g < G; g++) {
        for (int w = 0; w < N; w++) {
            int idx = cellIdx(g, w);
            float v = SK::tbl[idx];
            if (v >= INFC || (rw[w] < GS && v > 0)) { deskInf++; if (rw[w] < GS) deskShErr++; }
            uncTot += SK::tblU[idx];
            int m = SK::tblM[idx];
            for (int x = 0; x < MB; x++) if (m >> x & 1) sup[MB * g + x] |= 1ULL << w;
        }
        for (int x = 0; x < MB; x++) col[MB * g + x] = tgt[grp[g][SK::CSRC[x]]];
    }
    for (int k = 0; k < NPp; k++) col[k] &= sup[k];
    // 08s: 浅い穴の直し役の厳密な検査 (家の状態)。目標 a・区間 r ごとに、r1(w)=r の穴 Hr 全部に正しい色を持ち、
    // 待機窓 wr[r] を主が覆わなければその色も正しい紙 x が区間 r にいること
    if (SHSOFT) {
        int r1w[64]; for (int w = 0; w < N; w++) r1w[w] = 1000;
        for (int k = 0; k < NPp; k++) { u64 m = sup[k] & SH; while (m) { int w = __builtin_ctzll(m); m &= m - 1; r1w[w] = min(r1w[w], rk[k]); } }
        long long nHole = 0, nTgtH = 0, nFail = 0, nMulti = 0;
        long long hReq = 0, hD = 0, hE = 0, hDE = 0;  // 08yh: 要求の数、直し役 D・E で直せる要求の数 (内訳の表示だけ)
        for (int g = 0; g < G; g++) for (int t = 0; t < TB; t++) {
            u64 tg = tgt[grp[g][t]], cov = 0;
            for (int i = 0; i < 2; i++) { int x = SK::STKS[shp[g]][t][i]; if (x >= 0) cov |= sup[MB * g + x]; }
            u64 H = SH & ~cov;
            if (!H) continue;
            nTgtH++; nHole += __builtin_popcountll(H); if (__builtin_popcountll(H) >= 2) nMulti++;
            u64 rem = H;
            while (rem) {
                int w0 = __builtin_ctzll(rem); int r = r1w[w0];
                u64 Hr = 0; { u64 m = H; while (m) { int w = __builtin_ctzll(m); m &= m - 1; if (r1w[w] == r) Hr |= 1ULL << w; } }
                rem &= ~Hr;
                bool ok = false;
                if (r < N) {
                    int wp = wr[r]; bool fD = false, fE = false;
                    for (int k : mem[r]) {
                        if ((sup[k] & Hr) != Hr || ((col[k] ^ tg) & Hr)) continue;
                        if (!(cov >> wp & 1) && ((col[k] ^ tg) >> wp & 1)) continue;
                        ok = true; if (k == FXK0) fD = true; if (k == FXK1) fE = true;
                    }
                    hReq++; hD += fD; hE += fE; hDE += fD && fE;
                }
                if (!ok) nFail++;
            }
        }
        cerr << "08yh: req=" << hReq << " Dfix=" << hD << " Efix=" << hE << " both=" << hDE << " gsN=" << mem[GS].size() << endl;
        cerr << "SHX check: holes=" << nHole << " tgtWithHole=" << nTgtH << " multi=" << nMulti << " fail=" << nFail << " repFail0=" << shxFail0 << " repFail1=" << shxFail1 << " repMoves=" << shxRep << " refMoves=" << shxRef << " expFix=" << shxCostEnd << " t=" << since0() << endl;
    }
    for (int w = 0; w < N; w++) rankOfWin[w] = rw[w];
    // 重ね順: rank GS..63 の区間を浅い順に。区間の中は重い順、同じ重さの中では色を交互に (上 2 枚の色が違うように)
    vector<PaperDef> papers;
    vector<int> physOf(NPp, -1);
    for (int r = GS; r < N; r++) {
        int w = wr[r];
        vector<int> ks = mem[r];
        sort(ks.begin(), ks.end(), [&](int a, int c) { return WG(a) > WG(c); });
        // 上 2 枚の色が同じで、下に違う色があれば、その紙を 2 番目へ上げる
        if (ks.size() >= 3 && ((col[ks[0]] >> w) & 1) == ((col[ks[1]] >> w) & 1)) {
            for (size_t i = 2; i < ks.size(); i++) if (((col[ks[i]] >> w) & 1) != ((col[ks[0]] >> w) & 1)) { int k = ks[i]; ks.erase(ks.begin() + i); ks.insert(ks.begin() + 1, k); break; }
        }
        for (int k : ks) {
            physOf[k] = (int)papers.size();
            SK::wP[papers.size()] = WG(k);
            papers.push_back(PaperDef{sup[k], col[k], false, w});
        }
    }
    mainList.assign(P_, {});
    for (int g = 0; g < G; g++) {
        int ph[6]; for (int x = 0; x < MB; x++) ph[x] = physOf[MB * g + x];
        for (int t = 0; t < TB; t++) {
            int a = grp[g][t];
            const int (*STK)[2] = SK::STKS[shp[g]];
            if (STK[t][1] < 0) mainList[a] = {ph[STK[t][0]]};
            else mainList[a] = {ph[STK[t][1]], ph[STK[t][0]]};  // [下, 上]
            roleOf[a] = t; groupOf[a] = g;
        }
    }
    {
        string rkS;
        for (int r = GS; r < N; r++) rkS += to_string(mem[r].size()) + " ";
        double sS = 0; for (int k = 0; k < NPp; k++) sS += __builtin_popcountll(sup[k]);
        double avR[4] = {0, 0, 0, 0}; int nR[4] = {0, 0, 0, 0};
        for (int k = 0; k < NPp; k++) { avR[WG(k)] += rk[k]; nR[WG(k)]++; }
        if (SHAPE) { int c1 = 0; for (int g = 0; g < G; g++) c1 += shp[g]; cerr << "SK shapes S0/S1=" << G - c1 << "/" << c1 << " groupFlip " << shAcc << "/" << shTry << " parkFlip " << pshAcc << "/" << pshTry << endl; }
        cerr << "SK time: park=" << tPend - tP0 << " nsPerIt=" << (tPend - tP0) / max(1LL, it) * 1e9 << " groupSA=" << tGroupSA << " total=" << chrono::duration<double>(chrono::steady_clock::now() - T0c).count() << endl;
        cerr << "SK design: GS=" << GS << " groupObj=" << tot / G << " groupIt=" << itG << " SAit=" << it << " deskFlips=" << deskFlips << " deskExpo=" << deskExpo
             << " desk=" << deskFlips + deskExpo + 3.0 << " unc/target=" << (double)uncTot / P_ << " missing=" << missing << " inf=" << deskInf << " shErr=" << deskShErr
             << " ordc=" << ordc << " n5nSwaps=" << n5nSwaps << " n5nGain/order=" << n5nGain / P_ << " avgSupp=" << sS / NPp << " avgRank w3/w2/w1=" << avR[3] / max(1, nR[3]) << "/" << avR[2] / max(1, nR[2]) << "/" << avR[1] / max(1, nR[1])
             << " capByRank=" << rkS << endl;
    }
    return papers;
}

// ---- 07: グループ構造の注文ごとの計画 (06 の solvePlan を 1〜2 枚の主に一般化) ----
// 主 ML = [下, 上] (t1/t2 は 1 枚)。covM = 主の支持の和集合 (浅い窓は必ず含む)。
// 1. 外す (LAZY / REPOS)  2. Phase A 範囲塗り (主の駐車窓を覆わない)  3. 主を塗る
//    2 枚: (a) 下を一番上 → 上を露出して一番上 / (b) 上を一番上 → 下を露出して d=1 / (c) 下を上の駐車 rank より深く仮置き
// 4. Phase B  5. 反転
int CHECKVIS = 0; long long statInvis = 0, statUncover = 0;
int DBGR = -1, curR = 0;
int N5I = 0; int lastNeed[64]; long long statN5iTot = 0, statN5iMis = 0, statN5iFlipNeed = 0, statN5iPred = 0, statN5iEndTot = 0, statN5iEndMis = 0;
long long statGA = 0, statGB = 0, statGC = 0, statGFail = 0, statGMainExp = 0, statGMainMoves = 0, statGRem = 0;
// ---- 07b: 計画の候補 (近道) ----
// keepMain: 塗り済みの主の紙を区間へ戻さず、見えたまま使う。もう 1 枚の主の駐車窓を塞ぐときは中間の深さへ仮置き
// fixC: 主の塗り方 (c) で下の紙を「上の駐車 rank+1 の区間の直上」へ必ず置く (07 は上へ動かす場合に一番上へ置いていた)
// cov: 主を塗った後、見えている紙を主の直下〜任意の深さへ上げて、まとめて誤り窓を直す (被せ)
// skipRem: 外す (LAZY) を省き、誤りは被せ・反転で直す。skipA: 範囲塗り Phase A を省く (主を先に)
struct PlanOpt { int keepMain = 0, fixC = 0, cov = 0, skipRem = 0, skipA = 0, preCov = 0, bFirst = 0, freeB = 0, preDupAbort = 0, covExp = 0, flipRepos = 0, finCov = 0, bruteFin = 0, bruteN = 12, flipLA = 0; int skipP[4] = {-1, -1, -1, -1}, skipR[4] = {-1, -1, -1, -1}, midCov = 0, preMain = 0, fhP[2] = {-1, -1}, frP[2] = {-1, -1}; double covTh = 2, l2off = 0; int shLazy = 0; };
void toggleOpt(PlanOpt& o, int f) {
    if (f == 0) o.midCov ^= 1; else if (f == 1) o.cov ^= 1; else if (f == 2) o.bFirst ^= 1; else if (f == 3) o.skipA ^= 1;
    else if (f == 4) o.flipLA ^= 1; else if (f == 5) o.preMain ^= 1; else if (f == 6) o.skipRem ^= 1;
}
// 08p: flipLA = 反転の段の先読み (各手で、ふつうの手・区間へそのまま戻す・被せ1枚 の候補を、残りをふつうの反転で最後まで進めて比べる)
int FLC = 3; long long statFlaTry = 0, statFlaAlt = 0, statFlaCov = 0;
// 08p: skipP = 外す (LAZY) の段で、この紙だけは外さない。remRec = 計画の外す段で外した紙 (LAZY の分) の記録
int remRec[32], nRemRec = 0, rngRec[32], nRngRec = 0, repRec[32], repWas[32], nRepRec = 0; long long statMcov = 0, statMcovGain = 0; int SKIPREF = 0, SKIPRA = 0, SKN = 4, SKV = 1, REFT = 0, SKLOG = 0, REPDEST = 0, REFMARG = 2; long long statRefSkip = 0; long long statSkTry = 0, statSkWin = 0, statSkWinT[16];
struct PlanOpt;
void toggleOpt(PlanOpt& o, int f);
extern double PNU;
long long statCov = 0, statCovGain = 0, statTempPark = 0, statPlanVar[16], statPlanTried = 0, statPlanInvalid = 0, statBadInv = 0;
bool planInvis = false, planDup = false;
long long statBrute = 0;
long long statB0[5], statInvDisp = 0, statInvVis = 0, statInvCons = 0;  // 候補 0 (07) の段ごとの手数: 外す / Phase A / 主 / 被せ+Phase B / 反転
long long statShxMoves = 0, statShxFail = 0, statShxDig = 0, statShxFlip = 0;  // 08s: 直しの段の手 / 失敗 / 掘り出し / 反転の段での浅い穴の直し
u64 shH[256]; int shR1[64]; double SHXPEN = 2.0; int SHXPLAN = 1, SHXLAZY = 1;  // 08s: 目標ごとの浅い穴、窓ごとの一番浅い色の区間 (rank)
long long* const STATP[] = {&statInvis, &statUncover, &statRemove, &statRepos, &statReposGain, &statGRem, &statL2Exp, &statL2A, &statL2B, &statL2Gain,
                            &statL2, &statGMainExp, &statGA, &statGB, &statGC, &statGFail, &statGMainMoves, &statFlipExtra, &statFlipDeep, &statFail,
                            &statCov, &statCovGain, &statTempPark, &statShxMoves, &statShxFail, &statShxDig, &statShxFlip};
const int NSTATP = sizeof(STATP) / sizeof(STATP[0]);
int curVar = 0;
int VERIFY = 0; long long verInvis = 0, verWrong = 0, verOrd = 0;
int FLIPSC = 0, DIGSC = 0; double FSCW = 0, DSCW = 0, FSW = -1, FSU = -1; long long statFlipSc = 0, statDigSc = 0;  // 08yr: 実験 B-1/B-2
int FLIPG = 400;  // 08yc: 反転の段の回数の上限 (08ya は 400 で固定)。AHC_FLIPG で小さくすると候補が使えなくなり、非常手段の試験になる
#ifdef GAPTOOL
#include "tools/gapbeam.inc"
#endif
void planGroup(State& s, u64 T, int b, const PlanOpt& o, vector<pair<int, int>>& ops) {
    ops.clear();
    nRemRec = 0; nRngRec = 0; nRepRec = 0;
    const char* mvTag = "";
    auto mv = [&](int k, int np2) {
        int d = (np2 + 1) / 2 - (2 * s.pos[k] < np2 ? 1 : 0);
        if (d == s.pos[k]) return;
        if (!topMask(s, k)) { planInvis = true; if (CHECKVIS) { statInvis++; if (statInvis < 20) cerr << "INVISIBLE move k=" << k << " tag=" << mvTag << " painted=" << painted[k] << " pos=" << (int)s.pos[k] << endl; } }
        bool wasP = painted[k]; int p0 = s.pos[k];
        applyMove(s, k, np2, T);
#ifdef GAPTOOL
        if (ops.size() < 4096) TAGBUF[ops.size()] = mvTag;
#endif
        ops.push_back({k, d});
        if (curR == DBGR) cerr << "  v" << curVar << " mv[" << mvTag << "] S" << k << " p" << __builtin_popcountll(supp[k]) << " from " << p0 << " d" << d << " painted=" << wasP << " anc=" << anchorWin[k] << " rk=" << (anchorWin[k] >= 0 ? rankOfWin[anchorWin[k]] : -1) << " wrong=" << __builtin_popcountll(s.disp ^ T) << endl;
    };
    auto isHome = [&](int x) { return anchorWin[x] >= 0 && !painted[x]; };
    vector<int> anc;
    auto anchorsAt = [&](int p, vector<int>& out) {
        out.clear();
        for (uint8_t x : anchList_[p]) if (!painted[x]) out.push_back(x);
        sort(out.begin(), out.end(), [&](int a, int c) { return s.pos[a] < s.pos[c]; });
    };
    u64 covM = 0;
    u64 shHo = 0;  // 08s: この注文の浅い穴 (主の外の浅い窓)
    const vector<int>& ML = G7::mainList[b];
    auto inML = [&](int x) { for (int q : ML) if (q == x) return true; return false; };
    // 区間へ戻す位置
    auto homeNp2 = [&](int k) -> int {
        int p = anchorWin[k];
        anchorsAt(p, anc);
        if (anc.empty()) {
            int r = rankOfWin[p], best = 1000;
            for (int x = 0; x < K; x++) if (isHome(x) && supp[x] && rankOfWin[anchorWin[x]] > r) best = min(best, (int)s.pos[x]);
            return best < 1000 ? 2 * best - 1 : BOTTOM2;
        }
        int tp = (T >> p) & 1;
        int best = -1; double bsc = 1e9;
        int L = (int)anc.size();
        // 08: 区間の掘り出しの見込み Σ 重さ × 位置 の増え (k を i 番目に入れると、k は i、下の紙は 1 つずつ下がる)
        static int sufW[200];
        sufW[L] = 0;
        for (int i = L - 1; i >= 0; i--) sufW[i] = sufW[i + 1] + SK::wP[anc[i]];
        for (int i = 0; i <= L; i++) {
            int np2 = (i == 0) ? 2 * s.pos[anc[0]] - 1 : 2 * s.pos[anc[i - 1]] + 1;
            if (np2 <= 2 * s.pos[k]) continue;
            int t, u;
            afterMoveAt(s, k, np2, p, t, u);
            bool cvp = REINSCOV && (covM >> p & 1);
            double sc = (colorAt(t, p) != tp ? (cvp ? 0.0 : 1.0) : 0.0) + (u != 255 && colorAt(u, p) == colorAt(t, p) ? (cvp ? REINSU : REINSU2) : 0.0) + i * (cvp ? REINSC : REINS);
            if (shHo & supp[k]) {  // 08s: 浅い穴を壊す位置に罰
                u64 hm = shHo & supp[k];
                while (hm) { int w = __builtin_ctzll(hm); hm &= hm - 1; int t2, u2; afterMoveAt(s, k, np2, w, t2, u2); if (colorAt(t2, w) != (int)((T >> w) & 1)) sc += SHXPEN; }
            }
            if (RETMODE == 0) sc += WEXP * (SK::wP[k] * i + sufW[i]);
            else {
                // 第24回の厳密解に合わせた数え方: 区間の並び全体の Σ 重さ × 位置の費用 (上 2 枚はどちらも 0.5)
                double e = 0;
                for (int j = 0; j <= L; j++) {
                    int x = (j < i) ? anc[j] : (j == i ? k : anc[j - 1]);
                    e += SK::wP[x] * (j < 2 ? 0.5 : (double)j);
                }
                sc += WEXP * e;
            }
            if (sc < bsc) { bsc = sc; best = np2; }
        }
        if (best < 0) best = 2 * s.pos[anc.back()] + 1;
        return best;
    };
    auto reinsert = [&](int k) {
        mv(k, homeNp2(k));
        painted[k] = false;
        statRemove++;
    };
    // 0. 主: 隠れた塗り済みの主の紙は先に区間へ戻す
    // 塗り済みの主の紙は、一番上 (位置 0/1) で見えているものだけそのまま使う。それ以外は区間へ戻して露出し直す
    // (外す処理や範囲塗りで覆われて動かせなくなるのを防ぐ)
    // 隠れている塗り済みの紙 q を見えるようにする: q の支持窓のうち、q より上で覆う紙が最も少ない窓 j を選び、
    // j の最上位を順に区間へ戻す (q より上で j を覆うのは塗り済みの紙だけ)
    auto uncover = [&](int q) -> bool {
        for (int guard = 0; guard < 40 && !topMask(s, q); guard++) {
            int bj = -1, bc = 1000;
            u64 m = supp[q];
            while (m) {
                int j = __builtin_ctzll(m); m &= m - 1;
                int c = 0; bool ok = true;
                for (uint8_t x : column_[j]) if (s.pos[x] < s.pos[q]) { c++; if (!painted[x]) ok = false; }
                if (ok && c < bc) { bc = c; bj = j; }
            }
            if (bj < 0) return false;
            int t = s.c0[bj];
            if (t == q || !painted[t]) return false;
            reinsert(t);
            statUncover++;
        }
        return topMask(s, q) != 0;
    };
    if (curR == DBGR) {
        cerr << "ORDER r=" << curR << " b=" << b << " role=" << G7::roleOf[b] << " wrong0=" << __builtin_popcountll(s.disp ^ T) << " ML=";
        for (int q : ML) cerr << " S" << q << "(painted=" << painted[q] << " pos=" << (int)s.pos[q] << " vis=" << __builtin_popcountll(topMask(s, q)) << " anc=" << anchorWin[q] << " rk=" << rankOfWin[anchorWin[q]] << " supp=" << __builtin_popcountll(supp[q]) << ")";
        cerr << endl << " painted:";
        for (int i = 0; i < K; i++) { int x = s.ord[i]; if (!painted[x]) continue; u64 tm = topMask(s, x); cerr << " S" << x << "@" << i << "(vis=" << __builtin_popcountll(tm) << ",bad=" << __builtin_popcountll(tm & (s.disp ^ T)) << ",rk=" << rankOfWin[anchorWin[x]] << ")"; }
        cerr << endl;
    }
    mvTag = "main0";
    for (int q : ML) if (painted[q] && (s.pos[q] > 1 || !topMask(s, q))) {
        if (o.keepMain && topMask(s, q)) continue;
        if (uncover(q)) reinsert(q);
    }
    for (int q : ML) covM |= supp[q];
    if (G7::SHX && SHXPLAN) shHo = shH[b] & ~covM;
    // N5i: 主に覆われない深い窓で、区間の一番上の色が「最後にその窓を必要とした注文の色」と違う頻度
    auto regionTopColor = [&](int w) -> int {
        int best = -1, bp = 1000;
        for (uint8_t x : column_[w]) if (anchorWin[x] == w && !painted[x] && s.pos[x] < bp) { bp = s.pos[x]; best = x; }
        return best < 0 ? -1 : colorAt(best, w);
    };
    if (N5I) {
        for (int w = 0; w < N; w++) {
            if (rankOfWin[w] < G7::GS || (covM >> w & 1) || lastNeed[w] < 0) continue;
            int c = regionTopColor(w);
            statN5iTot++;
            if (c != lastNeed[w]) statN5iMis++;
            if (c != (int)((T >> w) & 1)) statN5iFlipNeed++;
            if (lastNeed[w] != (int)((T >> w) & 1)) statN5iPred++;
        }
    }
    u64 avoidW = 0;  // 露出が必要な主の紙の駐車窓
    for (int q : ML) if (!painted[q]) avoidW |= 1ULL << anchorWin[q];
    auto avoidOK = [&](int j, int t) { return !(avoidW >> j & 1) || isHome(t) || (anchorWin[t] == j && inML(t) && !painted[t]); };
    // REPOS
    auto evalMoveBad = [&](int f, int np2, int& nbad, bool& ok) {
        nbad = 0; ok = true;
        u64 m = supp[f];
        while (m) {
            int j = __builtin_ctzll(m); m &= m - 1;
            int t, u;
            afterMoveAt(s, f, np2, j, t, u);
            if (!avoidOK(j, t)) { ok = false; return; }
            if (covM >> j & 1) continue;
            if (colorAt(t, j) != (int)((T >> j) & 1)) {
                if (painted[t]) { ok = false; return; }
                nbad++;
            }
        }
    };
    int regTop[N + 1];
    static int tauOfPos[K];
    auto prepRegions = [&]() {
        for (int r = 0; r <= N; r++) regTop[r] = 1000;
        for (int x = 0; x < K; x++) {
            if (!isHome(x) || !supp[x]) continue;
            int r = rankOfWin[anchorWin[x]];
            regTop[r] = min(regTop[r], (int)s.pos[x]);
        }
        for (int r = N - 1; r >= 0; r--) regTop[r] = min(regTop[r], regTop[r + 1]);
        int th = -1;
        for (int ps = 0; ps < K; ps++) {
            while (th + 1 < N && regTop[th + 1] <= ps) th++;
            tauOfPos[ps] = th;
        }
    };
    const int LB0 = G7::GS;
    auto tryRepos = [&](int f) -> bool {
        if (f == o.fhP[0] || f == o.fhP[1]) return false;
        int p = anchorWin[f];
        int homeNp = homeNp2(f);
        int hb; bool hok;
        evalMoveBad(f, homeNp, hb, hok);
        if (!hok) hb += 2;
        prepRegions();
        int rp = rankOfWin[p];
        double best = (f == o.frP[0] || f == o.frP[1]) ? -1e9 : REPTH; int bnp = -1;
        for (int th = rp - 1; th >= LB0; th--) {
            if (regTop[th] >= 1000) continue;
            int q = s.ord[regTop[th]];
            if (q == f) continue;
            int np2 = 2 * regTop[th] - 1;
            if (np2 <= 2 * s.pos[f]) continue;
            int nb; bool ok;
            evalMoveBad(f, np2, nb, ok);
            if (!ok) continue;
            double v = (hb - nb) - REM;
            if (v > best) { best = v; bnp = np2; }
        }
        if (bnp < 0) return false;
        mv(f, bnp);
        statRepos++;
        statReposGain += (long long)(best + REM);
        return true;
    };
    // 先の被せ (preCov): 主を塗る前に、見えている紙 k を一番上 (d=0) へ。主が後で上に乗るので、最後は主の直下になり
    // supp(k) \ covM で見える。露出する主の駐車窓 (avoidW) は覆わないこと、supp(k) \ covM で k の色がすべて正しいことを要求
    if (o.preCov) {
        mvTag = "pcov";
        size_t nb0 = ops.size();
        for (int it = 0; it < 4; it++) {
            u64 bad = (s.disp ^ T) & ~covM;
            if (!bad) break;
            int bk = -1, bg = (int)ceil(o.covTh - 1e-9) - 1;
            for (int k = 0; k < K; k++) {
                if (!supp[k] || anchorWin[k] < 0 || inML(k)) continue;
                u64 sk = supp[k] & ~covM;
                if ((supp[k] & avoidW) || ((colr[k] ^ T) & sk)) continue;
                int g = __builtin_popcountll(sk & bad);
                if (g <= bg || !topMask(s, k)) continue;
                bg = g; bk = k;
            }
            if (bk < 0) break;
            u64 before = (s.disp ^ T) & ~covM;
            mv(bk, -1);
            painted[bk] = true;
            statCov++;
            statCovGain += __builtin_popcountll(before & ~(s.disp ^ T));
        }
        if (o.preDupAbort && ops.size() == nb0) { planDup = true; return; }
    }
    // 1. 外す
    mvTag = "rem";
    size_t ops0 = ops.size();
    // keepMain: 塗り済みの主の紙 q が、露出する主の駐車窓を塞ぐとき、区間へ戻さず
    // 「塞いでいる駐車窓のうち最も深い rank + 1 の区間」の直上へ仮置きする (見えたままなら採用)
    auto tempPark = [&](int q) -> bool {
        int rw = -1;
        u64 m = avoidW;
        while (m) { int j = __builtin_ctzll(m); m &= m - 1; if (s.c0[j] == q) rw = max(rw, rankOfWin[j]); }
        if (rw < 0 || rw + 1 >= N) return false;
        prepRegions();
        int ip = regTop[rw + 1];
        if (ip >= 1000) return false;
        State sv = s; size_t no = ops.size();
        mv(q, 2 * ip - 1);
        bool ok = topMask(s, q) != 0;
        u64 m2 = avoidW;
        while (m2 && ok) { int j = __builtin_ctzll(m2); m2 &= m2 - 1; if (!avoidOK(j, s.c0[j])) ok = false; }
        if (!ok) { s = sv; ops.resize(no); return false; }
        statTempPark++;
        return true;
    };
    for (int guard = 0; guard < 300; guard++) {
        int found = -1;
        u64 bad = (s.disp ^ T) & (LAZY ? ~covM : ~0ULL);
        bool lazyF = false;
        while (bad && !o.skipRem) {
            int j = __builtin_ctzll(bad); bad &= bad - 1;
            int t = s.c0[j];
            if (painted[t] && !inML(t) && t != o.skipP[0] && t != o.skipP[1] && t != o.skipP[2] && t != o.skipP[3]) { found = t; lazyF = true; break; }
        }
        if (lazyF && nRemRec < 32) remRec[nRemRec++] = found;
        if (found < 0) {
            u64 m = avoidW;
            while (m) {
                int j = __builtin_ctzll(m); m &= m - 1;
                int t = s.c0[j];
                if (!avoidOK(j, t)) { found = t; break; }
            }
        }
        if (found < 0) break;
        if (painted[found] && !inML(found) && REPOS) {
            bool rp = tryRepos(found);
            if (nRepRec < 32) { repRec[nRepRec] = found; repWas[nRepRec++] = rp; }
            if (rp) continue;
        }
        if (o.keepMain && painted[found] && inML(found) && tempPark(found)) continue;
        reinsert(found);
        if (inML(found)) avoidW |= 1ULL << anchorWin[found];
    }
    statGRem += ops.size() - ops0;
    // 08s: 直しの段。浅い穴のある区間 r (一番浅い色の区間) ごとに、直し役 (r1=r の穴に正しい色を全部持ち、
    // 主が待機窓を覆わなければ待機窓の色も正しい区間 r の紙) を区間の一番上へ。lazy: 今の表示が合っていれば動かさない
    auto shxFixInterval = [&](int r, u64 Hr, bool lazy) -> bool {
        int wp = winOfRank[r];
        bool needWp = !(covM >> wp & 1);
        int tp = (int)((T >> wp) & 1);
        auto isFixer = [&](int x) { return (supp[x] & Hr) == Hr && !((colr[x] ^ T) & Hr) && (!needWp || colorAt(x, wp) == tp); };
        for (int guard = 0; guard < 24; guard++) {
            int top = -1, tpos = 1000;
            for (uint8_t x : column_[wp]) if (anchorWin[x] == wp && !painted[x] && !inML(x) && s.pos[x] < tpos) { tpos = s.pos[x]; top = x; }
            if (top < 0) return false;
            if (isFixer(top)) return true;
            if (lazy && !((s.disp ^ T) & Hr) && (!needWp || !(((s.disp ^ T) >> wp) & 1))) return true;
            int bx = -1;
            for (uint8_t x : column_[wp]) if (anchorWin[x] == wp && !inML(x) && isFixer(x) && topMask(s, x)) { bx = x; break; }
            if (bx >= 0) { mv(bx, 2 * tpos - 1); painted[bx] = false; statShxMoves++; continue; }
            int dx = -1, dpos = 1000;
            for (uint8_t x : column_[wp]) if (anchorWin[x] == wp && !painted[x] && !inML(x) && isFixer(x) && s.pos[x] < dpos) { dpos = s.pos[x]; dx = x; }
            if (dx < 0 || !topMask(s, top)) return false;
            mv(top, 2 * dpos + 1); statShxMoves++; statShxDig++;
        }
        return false;
    };
    auto shxGroup = [&](int r) { u64 Hr = 0, m = shHo; while (m) { int w = __builtin_ctzll(m); m &= m - 1; if (shR1[w] == r) Hr |= 1ULL << w; } return Hr; };
    if (shHo) {
        const char* tg = mvTag; mvTag = "shx";
        u64 done = 0;
        for (u64 m = shHo; m; m &= m - 1) {
            int w = __builtin_ctzll(m);
            if (done >> w & 1) continue;
            int r = shR1[w];
            u64 Hr = shxGroup(r);
            done |= Hr;
            if (r >= G7::GS && r < N && !shxFixInterval(r, Hr, o.shLazy)) { statShxFail++; planInvis = true; }
        }
        mvTag = tg;
    }
    // 範囲塗り
    struct RCand { double net; int k, th; };
    static double bval[N];
    static bool binf[N];
    u64 badNowE = 0;
    auto evalOne = [&](int k, double cut, int& bth) -> double {
        const double NG = -1e18;
        if (!supp[k] || anchorWin[k] < 0 || inML(k) || painted[k]) return NG;
        if (k == o.skipR[0] || k == o.skipR[1] || k == o.skipR[2] || k == o.skipR[3]) return NG;
        int p = anchorWin[k], rp = rankOfWin[p];
        if (avoidW >> p & 1) return NG;
        int t0p = s.c0[p];
        if (t0p != k && !isHome(t0p)) return NG;
        int ub = __builtin_popcountll(badNowE & supp[k] & ~covM);
        if (ub - 1 - REM <= cut) return NG;
        anchorsAt(p, anc);
        if ((int)anc.size() <= 1) return NG;
        int blockers = 0;
        for (int x : anc) { if (x == k) break; blockers++; }
        if (ub - blockers - 1 - REM <= cut) return NG;
        int lb = LB0;
        u64 av = avoidW & supp[k];
        while (av) { int j = __builtin_ctzll(av); av &= av - 1; lb = max(lb, rankOfWin[j] + 1); }
        if (lb >= rp) return NG;
        for (int r = 0; r <= rp; r++) { bval[r] = 0; binf[r] = false; }
        u64 m = supp[k] & ~covM;
        while (m) {
            int j = __builtin_ctzll(m); m &= m - 1;
            int t0 = s.c0[j];
            int e = (t0 == k) ? rp : (rankOfWin[j] < LB0 ? tauOfPos[s.pos[t0]] : min(rankOfWin[j], tauOfPos[s.pos[t0]]));  // 08s: 浅い穴は rank の頭打ちなし
            if (e < 0) continue;
            int tj = (T >> j) & 1, kc = colorAt(k, j), cc = colorAt(t0, j);
            if (kc == tj) bval[e] += (cc != tj);
            else binf[e] = true;
        }
        double v = bval[rp];
        bool inf = binf[rp];
        double bestV = -1e9; int bestTh = -1;
        for (int th = rp - 1; th >= lb; th--) {
            v += bval[th]; inf = inf || binf[th];
            if (inf) break;
            if (v > bestV) { bestV = v; bestTh = th; }
        }
        if (bestTh < 0) return NG;
        bth = bestTh;
        return bestV - blockers - 1 - REM;
    };
    auto evalCands = [&](double thr, int topn, vector<RCand>& out) {
        out.clear();
        prepRegions();
        badNowE = (s.disp ^ T) & ~covM;
        double cut = thr;
        for (int k = 0; k < K; k++) {
            int th;
            double net = evalOne(k, cut, th);
            if (net <= cut) continue;
            out.push_back({net, k, th});
            sort(out.begin(), out.end(), [](const RCand& a, const RCand& c) { return a.net > c.net; });
            if ((int)out.size() > topn) out.pop_back();
            if ((int)out.size() == topn) cut = max(thr, out.back().net);
        }
    };
    auto applyCand = [&](int bk, int bth, bool phaseA) -> bool {
        prepRegions();
        int p = anchorWin[bk];
        int qins = -1, pq = 1000;
        for (int x = 0; x < K; x++) {
            if (!isHome(x) || !supp[x] || rankOfWin[anchorWin[x]] < bth) continue;
            if (s.pos[x] < pq) { pq = s.pos[x]; qins = x; }
        }
        if (qins < 0) return false;
        int last = bk;
        for (int g2 = 0; g2 < 64 && s.c0[p] != bk; g2++) {
            int t = s.c0[p];
            mv(t, 2 * s.pos[last] + 1);
            last = t;
            statL2Exp++;
        }
        u64 before = s.disp ^ T;
        mv(bk, 2 * s.pos[qins] - 1);
        painted[bk] = true;
        if (phaseA) statL2A++; else statL2B++;
        statL2++;
        statL2Gain += __builtin_popcountll(before & ~(s.disp ^ T) & ~covM);
        return true;
    };
    vector<RCand> cands, cands2;
    auto rangeLoop = [&](bool phaseA) {
        double thr = (phaseA ? L2TH : L2THB) + o.l2off;
        for (int it = 0; it < L2MAX; it++) {
            evalCands(thr, LA > 0 ? LA : 1, cands);
            if (cands.empty()) break;
            int pick = 0;
            if (LA > 1 && cands.size() > 1) {
                State s0 = s;
                static bool pt0[K];
                memcpy(pt0, painted, sizeof(painted));
                size_t nops = ops.size();
                long long st[5] = {statL2Exp, statL2A, statL2B, statL2Gain, statL2};
                double bestTot = -1e18;
                for (int i = 0; i < (int)cands.size(); i++) {
                    applyCand(cands[i].k, cands[i].th, phaseA);
                    evalCands(thr, 1, cands2);
                    double tot = cands[i].net + (cands2.empty() ? 0.0 : LAW * (cands2[0].net - thr));
                    if (tot > bestTot + 1e-9) { bestTot = tot; pick = i; }
                    s = s0; memcpy(painted, pt0, sizeof(painted));
                    ops.resize(nops);
                    statL2Exp = st[0]; statL2A = st[1]; statL2B = st[2]; statL2Gain = st[3]; statL2 = st[4];
                }
            }
            if (!applyCand(cands[pick].k, cands[pick].th, phaseA)) break;
            if (nRngRec < 32) rngRec[nRngRec++] = cands[pick].k;
        }
    };
    size_t opsRem = ops.size();
    mvTag = "A";
    if (PHASEA && avoidW && !o.skipA) rangeLoop(true);
    size_t opsA = ops.size();
    // 2. 主を塗る
    // 露出: q を駐車窓の最上位にする (上にある home の紙を q の直下へ)。失敗 (塗り済みの主の紙が覆う) なら false
    auto expose = [&](int q) -> bool {
        if (painted[q]) return topMask(s, q) != 0;
        int p = anchorWin[q], last = q;
        for (int g2 = 0; g2 < 80 && s.c0[p] != q; g2++) {
            int t = s.c0[p];
            if (painted[t]) { if (inML(t)) return false; reinsert(t); continue; }
            if (DIGSC && anchorWin[t] == p) {
                // 08yr (実験 B-2): どかした紙を q のすぐ下 (順を保つ) に決め打ちせず、q より下の束の中の位置から
                //   「Σ 重さ × 位置」の増えが最小の所へ (q は後で上へ出るので、q の分は数えない)
                anchorsAt(p, anc);
                int L = (int)anc.size(), it = -1, iq = -1, il = -1;
                for (int i = 0; i < L; i++) { if (anc[i] == t) it = i; if (anc[i] == q) iq = i; if (anc[i] == last) il = i; }
                if (it == 0 && iq > 0 && il >= iq) {
                    // どかした紙どうしの順は保つ (前にどかした紙 last より下だけを候補にする)
                    double best = 1e18, cum = 0; int bi = il;
                    for (int i = 1; i < L; i++) {
                        if (anc[i] != q) cum += SK::wP[anc[i]];
                        if (i < il) continue;
                        double sc = SK::wP[t] * i - cum + DSCW * i;
                        if (sc < best - 1e-12) { best = sc; bi = i; }
                    }
                    int np2 = 2 * s.pos[anc[bi]] + 1;
                    if (anc[bi] != last) statDigSc++;
                    mv(t, np2);
                    last = t;
                    statGMainExp++;
                    continue;
                }
            }
            mv(t, 2 * s.pos[last] + 1);
            last = t;
            statGMainExp++;
        }
        return s.c0[p] == q;
    };
    // 08p: 主の間の被せ (midCov / preMain): まだ置いていない主 q の駐車窓を覆わない深さに、見えている紙 k を上げる。
    // 主を置くと隠れて動かせなくなる紙も使える。条件は被せ (cov) と同じ: 主の外で k が見える窓はすべて k の色が正しい
    static pair<int, int> wlm[64];
    auto midCover = [&](int q) {
        if (painted[q]) return;
        int pq = anchorWin[q];
        u64 av = 1ULL << pq;
        const char* tg = mvTag; mvTag = "mcov";
        for (int it = 0; it < 8; it++) {
            u64 bad = (s.disp ^ T) & ~covM;
            if (!bad) break;
            int bk = -1, bref = -1;
            double bv = o.covTh - 1e-9;
            for (int k = 0; k < K; k++) {
                if (!supp[k] || anchorWin[k] < 0 || inML(k) || anchorWin[k] == pq) continue;
                u64 sk = supp[k] & ~covM;
                if (!(sk & bad)) continue;
                u64 tm = topMask(s, k);
                if (!tm || (tm & av)) continue;
                u64 wrongK = (colr[k] ^ T) & sk;
                if (wrongK & tm) continue;
                if (__builtin_popcountll(sk & bad & ~wrongK & ~tm) <= bv) continue;
                int plim = (supp[k] & av) ? (int)s.pos[s.c0[pq]] : -1;
                int nw = 0;
                u64 mm = sk & ~tm;
                while (mm) { int j = __builtin_ctzll(mm); mm &= mm - 1; wlm[nw++] = {s.pos[s.c0[j]], j}; }
                sort(wlm, wlm + nw, [](const pair<int, int>& a, const pair<int, int>& c) { return a.first > c.first; });
                int g = 0;
                for (int i = 0; i < nw;) {
                    if (wlm[i].first <= plim) break;
                    int i2 = i, gg = 0; bool wr = false;
                    while (i2 < nw && wlm[i2].first == wlm[i].first) { int j = wlm[i2].second; if (wrongK >> j & 1) wr = true; if (bad >> j & 1) gg++; i2++; }
                    if (wr) break;
                    g += gg;
                    if (gg > 0 && g > bv) { bv = g; bk = k; bref = s.ord[wlm[i].first]; }
                    i = i2;
                }
            }
            if (bk < 0) break;
            State sv = s; size_t no = ops.size();
            int wb = __builtin_popcountll((s.disp ^ T) & ~covM);
            mv(bk, 2 * s.pos[bref] - 1);
            int wa = __builtin_popcountll((s.disp ^ T) & ~covM);
            if (wa >= wb || ((colr[bk] ^ T) & topMask(s, bk) & ~covM) || (topMask(s, bk) & av)) { s = sv; ops.resize(no); break; }
            painted[bk] = true;
            statMcov++;
            statMcovGain += wb - wa;
        }
        mvTag = tg;
    };
    mvTag = "main";
    if (ML.size() == 1) {
        int q = ML[0];
        if (o.preMain) midCover(q);
        expose(q);
        if (topMask(s, q)) { mv(q, -1); painted[q] = true; }
        else statGFail++;
    } else if (ML.size() == 2) {
        int L = ML[0], U = ML[1];
        State s0 = s;
        static bool pt0[K];
        memcpy(pt0, painted, sizeof(painted));
        size_t nops = ops.size();
        long long sr = statRemove, se = statGMainExp;
        auto restore = [&]() { s = s0; memcpy(painted, pt0, sizeof(painted)); ops.resize(nops); statRemove = sr; statGMainExp = se; };
        bool ok = false;
        auto tryA = [&]() {
            // (a) 下 → 上
            if (expose(L) && topMask(s, L)) {
                mv(L, -1); painted[L] = true;
                if (o.midCov) midCover(U);
                if (expose(U) && topMask(s, U)) { mv(U, -1); painted[U] = true; ok = true; statGA++; }
            }
        };
        auto tryB = [&]() {
            // (b) 上 → 下を d=1
            if (expose(U) && topMask(s, U)) {
                mv(U, -1); painted[U] = true;
                if (o.midCov) midCover(L);
                if (expose(L) && topMask(s, L)) { mv(L, 2 * s.pos[U] + 1); painted[L] = true; ok = (s.pos[U] == 0 && s.pos[L] == 1); if (ok) statGB++; }
            }
        };
        if (o.bFirst) { tryB(); if (!ok) { restore(); tryA(); } }
        else { tryA(); if (!ok) { restore(); tryB(); } }
        if (!ok) {
            restore();
            // (c) 下を「上の駐車 rank より深い区間」の直上に仮置き → 上を露出して一番上 → 下を d=1
            int ru = rankOfWin[anchorWin[U]], rl = rankOfWin[anchorWin[L]];
            if (ru < rl && expose(L) && topMask(s, L)) {
                painted[L] = true;
                prepRegions();
                int ip = regTop[ru + 1];
                if (ip < 1000 && (o.fixC || ip > s.pos[L])) mv(L, 2 * ip - 1); else mv(L, -1);
                if (expose(U) && topMask(s, U)) {
                    mv(U, -1); painted[U] = true;
                    if (topMask(s, L)) { mv(L, 2 * s.pos[U] + 1); ok = (s.pos[U] == 0 && s.pos[L] == 1); if (ok) statGC++; }
                }
            }
        }
        if (!ok) {
            statGFail++;
            if (getenv("AHC_DBG")) {
                restore();
                int pL = anchorWin[L], pU = anchorWin[U];
                cerr << "gFail L=" << L << " U=" << U << " rL=" << rankOfWin[pL] << " rU=" << rankOfWin[pU] << " pU_in_L=" << (supp[L] >> pU & 1)
                     << " pL_in_U=" << (supp[U] >> pL & 1) << " paintedL=" << painted[L] << " paintedU=" << painted[U]
                     << " topAt_pL=" << (int)s.c0[pL] << " topAt_pU=" << (int)s.c0[pU] << " visL=" << (topMask(s, L) != 0) << " visU=" << (topMask(s, U) != 0) << endl;
            }
        }
    }
    statGMainMoves += ops.size() - opsA;
    size_t opsMain = ops.size();
    // 被せ (cov): 主が一番上 (位置 0..m-1) にあるとき、見えている紙 k を上へ動かして、主に覆われない誤り窓をまとめて直す。
    // k を位置 P の紙の直上へ差し込むと、k は「一番上の紙の位置 >= P」の窓で見える。見える窓すべてで k の色が正しいことを要求
    // (誤った窓が残ると反転の段で k が区間へ戻され、被せが崩れる)。利得 = 直る誤り窓の数 >= covTh で貪欲に採用
    auto coverLoop = [&]() {
        int m = (int)ML.size();
        bool topOK = (m == 1) ? (s.pos[ML[0]] == 0) : (s.pos[ML[1]] == 0 && s.pos[ML[0]] == 1);
        static pair<int, int> wl[64];
        for (int it = 0; topOK && it < 8; it++) {
            u64 bad = (s.disp ^ T) & ~covM;
            if (!bad) break;
            int bk = -1, bref = -1, bblk = 0;
            double bv = o.covTh - 1e-9;
            for (int k = 0; k < K; k++) {
                if (!supp[k] || anchorWin[k] < 0 || inML(k)) continue;
                u64 sk = supp[k] & ~covM;
                if (!(sk & bad)) continue;
                u64 tm = topMask(s, k);
                int blk = 0, g0 = 0;
                if (!tm) {
                    // 露出つき: 区間 p で k の上にある区間の紙を k の直下へ動かしてから上げる
                    if (!o.covExp || painted[k]) continue;
                    int p = anchorWin[k];
                    if (covM >> p & 1) continue;
                    int t0 = s.c0[p];
                    if (!isHome(t0) || anchorWin[t0] != p) continue;
                    for (uint8_t x : column_[p]) if (anchorWin[x] == p && isHome(x) && s.pos[x] < s.pos[k]) blk++;
                    tm = 1ULL << p;
                    g0 = (int)(bad >> p & 1);
                }
                u64 wrongK = (colr[k] ^ T) & sk;
                if (wrongK & tm) continue;
                if (g0 + __builtin_popcountll(sk & bad & ~wrongK & ~tm) - blk <= bv) continue;
                int nw = 0;
                u64 mm = sk & ~tm;
                while (mm) { int j = __builtin_ctzll(mm); mm &= mm - 1; wl[nw++] = {s.pos[s.c0[j]], j}; }
                sort(wl, wl + nw, [](const pair<int, int>& a, const pair<int, int>& c) { return a.first > c.first; });
                int g = g0;
                for (int i = 0; i < nw;) {
                    // 同じ位置 (同じ一番上の紙) の窓はまとめて見えるので、組ごとに数える
                    int i2 = i, gg = 0; bool wr = false;
                    while (i2 < nw && wl[i2].first == wl[i].first) { int j = wl[i2].second; if (wrongK >> j & 1) wr = true; if (bad >> j & 1) gg++; i2++; }
                    if (wr) break;
                    g += gg;
                    if (gg > 0 && g - blk > bv) { bv = g - blk; bk = k; bref = s.ord[wl[i].first]; bblk = blk; }
                    i = i2;
                }
            }
            if (bk < 0) break;
            State sv = s; size_t no = ops.size();
            int wb = __builtin_popcountll((s.disp ^ T) & ~covM);
            if (bblk > 0) {
                int p = anchorWin[bk], last = bk;
                for (int g2 = 0; g2 < 64 && s.c0[p] != bk; g2++) { int t = s.c0[p]; mv(t, 2 * s.pos[last] + 1); last = t; }
            }
            mv(bk, 2 * s.pos[bref] - 1);
            int wa = __builtin_popcountll((s.disp ^ T) & ~covM);
            if (wa >= wb || ((colr[bk] ^ T) & topMask(s, bk) & ~covM)) { s = sv; ops.resize(no); break; }  // 想定外 (念のため元に戻す)
            painted[bk] = true;
            statCov++;
            statCovGain += wb - wa;
        }
    };
    if (o.cov) { mvTag = "cov"; coverLoop(); }
    mvTag = "B";
    if (o.freeB) avoidW = 0;  // 主を塗った後は、主の駐車窓は主が覆うので避ける必要がない
    rangeLoop(false);
    // 最後の被せ (finCov): 反転の直前に、もう一度 被せ / 範囲塗り を探す
    if (o.finCov) { mvTag = "fcov"; coverLoop(); }
    size_t opsB = ops.size();
    // 3. 反転
    // 反転の 1 手 (ふつうの手)。進めなければ false
    auto flipStep = [&]() -> bool {
        u64 bad = s.disp ^ T;
        if (!bad) return false;
        int j = __builtin_ctzll(bad);
        int t = s.c0[j];
        if (painted[t]) {
            bool rp = o.flipRepos && !inML(t) && tryRepos(t);
            if (o.flipRepos && !inML(t) && nRepRec < 32) { repRec[nRepRec] = t; repWas[nRepRec++] = rp; }
            if (!rp) reinsert(t);
            return true;
        }
        int tj = (T >> j) & 1;
        int q = -1, pq = 1000;
        for (uint8_t x : column_[j]) {
            if (anchorWin[x] != j || painted[x]) continue;
            int px = s.pos[x];
            if (px > s.pos[t] && px < pq && colorAt(x, j) == tj) { pq = px; q = x; }
        }
        if (q < 0 && rankOfWin[j] < G7::GS && (shHo >> j & 1) && anchorWin[t] >= 0) {
            // 08s: 浅い穴の反転。一番上の紙 t の区間で直し役を一番上へ。だめなら t を区間の中の色の合う紙の下へ
            int r = rankOfWin[anchorWin[t]];
            size_t n0 = ops.size();
            if (shxFixInterval(r, shxGroup(r) | (1ULL << j), false) && ops.size() > n0) { statShxFlip++; return true; }
            int wp = anchorWin[t];
            for (uint8_t x : column_[j]) {
                if (anchorWin[x] != wp || painted[x]) continue;
                int px = s.pos[x];
                if (px > s.pos[t] && px < pq && colorAt(x, j) == tj) { pq = px; q = x; }
            }
            if (q < 0) return false;
            mv(t, 2 * pq + 1); statShxFlip++;
            return true;
        }
        if (q < 0) return false;
        if (q != s.c1[j]) statFlipExtra++;
        if (FLIPSC && anchorWin[t] == j) {
            // 08yr (実験 B-1): 沈める先を q のすぐ下に決め打ちせず、q より下の束の中の位置から点で選ぶ
            //   点 = WEXP × (Σ 重さ × 位置 の増え) + REINSU2 × (q の直下が q と同じ色) + FSCW × 位置
            anchorsAt(j, anc);
            int L = (int)anc.size(), it = -1, iq = -1;
            for (int i = 0; i < L; i++) { if (anc[i] == t) it = i; if (anc[i] == q) iq = i; }
            if (it == 0 && iq > 0) {
                double best = 1e18, cum = 0; int bnp = 2 * pq + 1;
                for (int i = 1; i < L; i++) {
                    cum += SK::wP[anc[i]];
                    if (i < iq) continue;
                    double sc = (FSW >= 0 ? FSW : WEXP) * (SK::wP[t] * i - cum) + FSCW * i;
                    int u = (i == iq) ? t : (iq + 1 < L ? anc[iq + 1] : -1);
                    if (u >= 0 && u != t && colorAt(u, j) == tj) sc += (FSU >= 0 ? FSU : REINSU2);
                    if (sc < best - 1e-12) { best = sc; bnp = 2 * s.pos[anc[i]] + 1; }
                }
                if (bnp != 2 * pq + 1) statFlipSc++;
                mv(t, bnp);
                statFlipDeep++;
                return true;
            }
        }
        mv(t, 2 * pq + 1);
        statFlipDeep++;
        return true;
    };
    auto flipLoopG = [&]() { for (int guard = 0; guard < FLIPG; guard++) if (!flipStep()) break; };  // 08yc: FLIPG (既定 400) は試験用に小さくできる
    auto countPaintedNM = [&]() { int c = 0; for (int x = 0; x < K; x++) if (painted[x] && supp[x] && !inML(x)) c++; return c; };
    // 08p: 先読みつきの反転。一番浅い番号の誤り窓 j について
    //   0: ふつうの手 / 1: 塗り済みの一番上をそのまま区間へ戻す / 2..: j で色が正しい見えている紙 k を、j の一番上の紙の直上へ上げる (被せ 1 枚)
    // の候補を、それぞれ残りをふつうの反転で最後まで進めて「手数 + PNU × 塗り済みの枚数」で比べ、最良の 1 手だけ進める
    auto flipLoopLA = [&]() {
        static bool ptS[K];
        static long long stS[NSTATP];
        struct FO { int kind, k, np2, dh; };
        FO opt[24];
        for (int guard = 0; guard < 400; guard++) {
            u64 bad = s.disp ^ T;
            if (!bad) break;
            int j = __builtin_ctzll(bad);
            int t = s.c0[j];
            int tj = (T >> j) & 1;
            int no = 0;
            opt[no++] = {0, -1, 0, 0};
            if (painted[t] && !inML(t) && o.flipRepos) opt[no++] = {1, t, 0, 0};
            {
                int np2 = 2 * s.pos[t] - 1;
                int nc = 0;
                FO cv[64];
                for (uint8_t k : column_[j]) {
                    if (k == t || inML(k) || anchorWin[k] < 0 || colorAt(k, j) != tj || s.pos[k] <= s.pos[t]) continue;
                    if (!topMask(s, k)) continue;
                    int dh = 0;
                    u64 m = supp[k];
                    while (m) {
                        int w = __builtin_ctzll(m); m &= m - 1;
                        int t2, u2;
                        afterMoveAt(s, k, np2, w, t2, u2);
                        int tw = (T >> w) & 1;
                        dh += (colorAt(t2, w) != tw) - (colorAt(s.c0[w], w) != tw);
                    }
                    if (dh >= 0) continue;
                    if (nc < 64) cv[nc++] = {2, k, np2, dh};
                }
                int take = min(nc, FLC);
                if (nc > take) partial_sort(cv, cv + take, cv + nc, [](const FO& a, const FO& c) { return a.dh < c.dh; });
                for (int i = 0; i < take; i++) opt[no++] = cv[i];
            }
            if (no == 1) { if (!flipStep()) break; continue; }
            statFlaTry++;
            State sv = s; size_t n0 = ops.size();
            memcpy(ptS, painted, sizeof(painted));
            for (int i2 = 0; i2 < NSTATP; i2++) stS[i2] = *STATP[i2];
            bool pinv = planInvis;
            double bestSc = 1e18; int bi = 0;
            for (int c = 0; c < no; c++) {
                if (c > 0) { s = sv; ops.resize(n0); memcpy(painted, ptS, sizeof(painted)); planInvis = pinv; }
                bool okStep = true;
                if (opt[c].kind == 0) okStep = flipStep();
                else if (opt[c].kind == 1) reinsert(t);
                else { mv(opt[c].k, opt[c].np2); painted[opt[c].k] = true; }
                if (!okStep) { bestSc = -1; bi = 0; break; }
                flipLoopG();
                double sc = (s.disp == T && !planInvis) ? (double)(ops.size() - n0) + PNU * countPaintedNM() : 1e9;
                if (sc < bestSc - 1e-9) { bestSc = sc; bi = c; }
            }
            s = sv; ops.resize(n0); memcpy(painted, ptS, sizeof(painted)); planInvis = pinv;
            for (int i2 = 0; i2 < NSTATP; i2++) *STATP[i2] = stS[i2];
            if (bestSc < 0) break;
            if (bi == 0) { if (!flipStep()) break; continue; }
            statFlaAlt++;
            if (opt[bi].kind == 1) reinsert(t);
            else { mv(opt[bi].k, opt[bi].np2); painted[opt[bi].k] = true; statFlaCov++; }
        }
    };
    auto flipLoop = [&]() { if (o.flipLA) flipLoopLA(); else flipLoopG(); };
    // 総当たりの最後の 1 手 (bruteFin): 反転の直前に、見えている紙 k を任意の深さへ上げる 1 手を、
    // 誤り窓の増減で上位 BRN 個に絞ってから、その後の反転まで実際に計算し、最も短くなるものを採る
    if (o.bruteFin && (s.disp ^ T)) {
        mvTag = "brute";
        struct BC { int d, k, ref; };
        static BC bc[4096];
        int nbc = 0;
        u64 bad = s.disp ^ T;
        static pair<int, int> wl2[64];
        for (int k = 0; k < K; k++) {
            if (!supp[k] || anchorWin[k] < 0 || inML(k)) continue;
            u64 sk = supp[k] & ~covM;
            if (!(sk & bad)) continue;
            u64 tm = topMask(s, k);
            if (!tm) continue;
            u64 wrongK = (colr[k] ^ T) & sk;
            int nw = 0;
            u64 mm = sk & ~tm;
            while (mm) { int j = __builtin_ctzll(mm); mm &= mm - 1; wl2[nw++] = {s.pos[s.c0[j]], j}; }
            sort(wl2, wl2 + nw, [](const pair<int, int>& a, const pair<int, int>& c) { return a.first > c.first; });
            int dlt = 0;
            for (int i2 = 0; i2 < nw;) {
                int i3 = i2;
                while (i3 < nw && wl2[i3].first == wl2[i2].first) {
                    int j = wl2[i3].second;
                    bool kb = wrongK >> j & 1, bb = bad >> j & 1;
                    dlt += (bb && !kb) - (!bb && kb);
                    i3++;
                }
                if (dlt >= 1 && nbc < 4096) bc[nbc++] = {dlt, k, s.ord[wl2[i2].first]};
                i2 = i3;
            }
        }
        int BRN = o.bruteN;
        if (nbc > BRN) { nth_element(bc, bc + BRN, bc + nbc, [](const BC& a, const BC& c) { return a.d > c.d; }); nbc = BRN; }
        if (nbc > 0) {
            State sv = s; size_t no = ops.size();
            static bool ptS[K];
            memcpy(ptS, painted, sizeof(painted));
            static long long stS[NSTATP];
            for (int i2 = 0; i2 < NSTATP; i2++) stS[i2] = *STATP[i2];
            bool pinv = planInvis;
            flipLoop();
            int bestL = (s.disp == T && !planInvis) ? (int)(ops.size() - no) : 1 << 20, bi = -1;
            for (int c = 0; c < nbc; c++) {
                s = sv; ops.resize(no); memcpy(painted, ptS, sizeof(painted)); planInvis = pinv;
                mv(bc[c].k, 2 * s.pos[bc[c].ref] - 1);
                painted[bc[c].k] = true;
                flipLoop();
                int L = (s.disp == T && !planInvis) ? (int)(ops.size() - no) : 1 << 20;
                if (L < bestL) { bestL = L; bi = c; }
            }
            s = sv; ops.resize(no); memcpy(painted, ptS, sizeof(painted)); planInvis = pinv;
            for (int i2 = 0; i2 < NSTATP; i2++) *STATP[i2] = stS[i2];
            if (bi >= 0) {
                mv(bc[bi].k, 2 * s.pos[bc[bi].ref] - 1);
                painted[bc[bi].k] = true;
                statBrute++;
            }
        }
    }
    mvTag = "flip";
    flipLoop();
    if (s.disp != T) {
        statFail++;
        if (getenv("AHC_DBG")) cerr << "group policy failed role=" << G7::roleOf[b] << " bad=" << __builtin_popcountll(s.disp ^ T) << endl;
    }
    if (N5I) {
        for (int w = 0; w < N; w++) {
            if (rankOfWin[w] < G7::GS || (covM >> w & 1)) continue;
            lastNeed[w] = (int)((T >> w) & 1);
            int c = regionTopColor(w);
            statN5iEndTot++;
            if (c != lastNeed[w]) statN5iEndMis++;
        }
    }
    if (DBG_TRACE) {
        cerr << "TR rem=" << opsRem << " A=" << (opsA - opsRem) << " main=" << (opsMain - opsA)
             << " B=" << (opsB - opsMain) << " flips=" << (ops.size() - opsB) << " tot=" << ops.size() << " role=" << G7::roleOf[b]
             << " cov=" << __builtin_popcountll(covM) << endl;
    }
    if (curVar == 0) { statB0[0] += opsRem; statB0[1] += opsA - opsRem; statB0[2] += opsMain - opsA; statB0[3] += opsB - opsMain; statB0[4] += ops.size() - opsB; }
}

// 帳簿の整合: (1) 区間にいる紙 (painted=false) は重ね順で rank の昇順 (2) 塗り済みの紙は自分の区間の一番上より上
bool consistentState(const State& s) {
    static int regTopE[N];
    for (int r = 0; r < N; r++) regTopE[r] = 1000;
    int maxR = -1;
    for (int i = 0; i < K; i++) {
        int x = s.ord[i];
        if (!supp[x] || anchorWin[x] < 0 || painted[x]) continue;
        int r = rankOfWin[anchorWin[x]];
        if (r < maxR) return false;
        maxR = r;
        if (regTopE[r] == 1000) regTopE[r] = i;
    }
    for (int x = 0; x < K; x++)
        if (supp[x] && anchorWin[x] >= 0 && painted[x] && regTopE[rankOfWin[anchorWin[x]]] < s.pos[x]) return false;
    return true;
}

vector<PlanOpt> VARS;
int NVARUSE = 1 << 30;  // 時間が足りないときは候補 0 だけにする (main で設定)
long long statGuard = 0;
int LAS = 0; double LAWT = 1.0;  // 先読み: 次の注文の目標を LAS 個引き、07 の計画の平均手数 × LAWT を候補の評価に足す
mt19937 laRng(777);
int FOLLOW0 = 0;
double PMU = 0, PNU = 0;  // 候補の比較: 手数 + PMU × (見えている塗り済みの紙 (主以外) の数) + PNU × (塗り済みの紙 (主以外) の数)
long long statEndPV = 0, statEndP = 0, statBaseLen = 0;
double PFC = 0, PHID = 0, PFH = 0;  // 08yr: PFH = 助けのビット 1 個あたりの得（PFC の中で引く）
  // 手数 + PFC × (次の注文で外す見込みの和) + PHID × (隠れた塗り済みの紙の数)
u64 covT[256];
static inline void paintedCounts(const State& s, int b, int& pv, int& pn, double& fc) {
    pv = 0; pn = 0; fc = 0;
    const vector<int>& ML = G7::mainList[b];
    for (int x = 0; x < K; x++) {
        if (!painted[x] || !supp[x]) continue;
        bool m = false;
        for (int q : ML) if (q == x) m = true;
        if (m) continue;
        pn++;
        u64 V = topMask(s, x);
        if (V) {
            pv++;
            if (PFC != 0) {
                int c = 0, h = 0;
                for (int t = 0; t < P_; t++) {
                    u64 Vt = V & ~covT[t];
                    if ((colr[x] ^ tgt[t]) & Vt) c++;
                    else if (PFH != 0) h += __builtin_popcountll(Vt);  // 08yr (実験 B-4): 次の目標で、主の外のビットを正しい色で見せる助け
                }
                fc += ((double)c - PFH * h) / P_;
            }
        }
    }
}  // 1: 常に候補 0 (07) で進め、他の候補の手数だけ数える (軌跡を変えずに近道の余地を測る)
long long statVarSave[16], statVarShorter[16], statVarValid[16], statVarLonger[16], statAllSave = 0, statAllShorter = 0;
// ==== 08yc: 非常手段 (fallback) ====
// 計画の候補がどれも使えない注文 (表示が目標と違う / 見えない紙を動かした / 帳簿が崩れた / 2K 手を超えた) でだけ動く。
//  作り直し (FBMASK bit1、先に試す): 注文の始めの状態から FB::rebuild
//     (1) 見えている塗り済みの紙を区間の一番上へ戻す (見えなくなるまで) (2) 区間ごとの要求の窓 D[r] に合う紙を区間の一番上へ掘り出す (浅い区間から)
//     (3) 主を一番上へ (2 枚なら rank の大小で順を決める) (4) まだ誤り窓があれば直しの探索
//  候補の直し (FBMASK bit0): 候補を計画し直し、手がすべて見えている紙で帳簿が整った終わりの状態のうち誤り窓の少ない FBNSET 個から
//     「直しの探索」FB::settle で残りの誤り窓を直す (手の試しは合計 FBEVAL 回まで)
//  使える計画 (表示が目標・帳簿が整う・2K 手以下・手はすべて見えている紙) の中で「手数 + PNU × 塗り済みの枚数」が最小のものを採る。
//  どれもだめなら手数 0 の計画 (誤り 1 回。出力の形は正しく、状態は注文の始めのまま)
// 呼び出しは solveGroup の最後 (statPlanVar[bestV]++ の直前) の 1 か所。外から使うのは fbRescue と FB::legal だけ
int FBON = 1, FBMASK = 3, FBSHADOW = 0, FBSTEPS = 24, FBNSET = 3, FBEVAL = 1000;
double FBFORCE = 0, FBSHXOFF = 0;
bool fbForceNow = false;
long long statFbFlagOnly = 0, statFbTrig = 0, statFbForced = 0, statFbWin1 = 0, statFbWin2 = 0, statFbNone = 0, statFbMoves = 0, statFbMaxMoves = 0, statFbOrigLen = 0, statFbOrigBad = 0, statFbOrigOver = 0;
long long statFbShTry = 0, statFbShOk = 0, statFbShMoves = 0, statFbShMax = 0, statFbShFailStep[5];
double statFbTime = 0, statFbMaxTime = 0;
namespace FB {
vector<int> regMem[N];  // rank r の区間の紙 (待機窓の rank が r の紙)
bool inited = false;
int f1Bad = 0;  // 待機窓に色がない紙 / 待機窓より深い窓に色がある紙の数 (0 のはず。注に書いた議論の前提)
int lastFailStep = 0;
// nSettleUsed: 作り直しで (1)〜(3) の後に誤り窓が残り、直しの探索を使った回数 / nEval: 直しの探索で試した手の数 (時間の上限に使う) /
// nFixImperfect: 作り直し (2) で、要求の窓を全部は合わせられる紙が区間になかった回数
long long nSettleUsed = 0, nEval = 0, nFixImperfect = 0;
void init() {
    if (inited) return;
    inited = true;
    for (int x = 0; x < K; x++) {
        if (!supp[x] || anchorWin[x] < 0) continue;
        int r = rankOfWin[anchorWin[x]];
        regMem[r].push_back(x);
        bool bad = !(supp[x] >> anchorWin[x] & 1);
        for (u64 m = supp[x]; m; m &= m - 1) if (rankOfWin[__builtin_ctzll(m)] > r) bad = true;
        f1Bad += bad;
    }
}
inline int rk(int x) { return rankOfWin[anchorWin[x]]; }
inline bool homeP(int x) { return supp[x] && anchorWin[x] >= 0 && !painted[x]; }
// 区間 r の一番上 (k を除く) の直上。区間が空なら、より深い区間の一番上の直上 (なければ一番下)
int topNp2(const State& s, int k, int r) {
    int best = 1000;
    for (int x : regMem[r]) if (x != k && !painted[x] && s.pos[x] < best) best = s.pos[x];
    if (best < 1000) return 2 * best - 1;
    for (int r2 = r + 1; r2 < N; r2++) for (int x : regMem[r2]) if (x != k && !painted[x] && s.pos[x] < best) best = s.pos[x];
    return best < 1000 ? 2 * best - 1 : BOTTOM2;
}
// 区間 r の一番下 (k を除く) の直下。区間が空なら topNp2
int botNp2(const State& s, int k, int r) {
    int best = -1;
    for (int x : regMem[r]) if (x != k && !painted[x] && s.pos[x] > best) best = s.pos[x];
    return best >= 0 ? 2 * best + 1 : topNp2(s, k, r);
}
// 1 手。動かない手は数えない。見えない紙・2K 手を超える手は打たずに false
bool fmv(State& s, vector<pair<int, int>>& ops, u64 T, int k, int np2) {
    int d = (np2 + 1) / 2 - (2 * s.pos[k] < np2 ? 1 : 0);
    if (d == s.pos[k]) return true;
    if (!topMask(s, k) || (int)ops.size() >= 2 * K) return false;
    applyMove(s, k, np2, T);
    ops.push_back({k, d});
    return true;
}
// 手の列を s0 から素朴にたどり、動かす紙がどれも見えているか
bool legal(const State& s0, const vector<pair<int, int>>& ops, u64 T) {
    static State s;
    s = s0;
    for (auto [k, d] : ops) {
        if (!topMask(s, k)) return false;
        applyMove(s, k, d <= s.pos[k] ? 2 * d - 1 : 2 * d + 1, T);
    }
    return true;
}
// 帳簿の直し (手は使わない): 自分の区間の一番上より下にいる塗り済みの紙で、その位置が rank の順に収まるものを「区間にいる」扱いにする
void fixBook(const State& s) {
    for (int it = 0; it < 4; it++) {
        int regTopE[N];
        for (int r = 0; r < N; r++) regTopE[r] = 1000;
        for (int i = 0; i < K; i++) { int x = s.ord[i]; if (homeP(x) && regTopE[rk(x)] == 1000) regTopE[rk(x)] = i; }
        bool ch = false;
        for (int x = 0; x < K; x++) {
            if (!supp[x] || anchorWin[x] < 0 || !painted[x]) continue;
            int r = rk(x);
            if (regTopE[r] >= s.pos[x]) continue;
            int maxA = -1, minB = 1000;
            for (int i = 0; i < K; i++) {
                int y = s.ord[i];
                if (y == x || !homeP(y)) continue;
                if (i < s.pos[x]) maxA = max(maxA, rk(y)); else minB = min(minB, rk(y));
            }
            if (maxA <= r && r <= minB) { painted[x] = false; ch = true; }
        }
        if (!ch) break;
    }
}
u64 ordHash(const State& s) {
    u64 h = 1469598103934665603ULL;
    for (int i = 0; i < K; i++) { h ^= s.ord[i]; h *= 1099511628211ULL; }
    return h;
}
bool isMainOf(int b, int x) { for (int q : G7::mainList[b]) if (q == x) return true; return false; }
// 直しの探索: 誤り窓 (番号の小さい順に 3 つまで) の一番上の紙 t について、次の「まとまりの手」を状態の写しで試し、
// (誤り窓の数, 手数) が最小のものを 1 つ進める。誤り窓が減らないときは同じ状態に戻らないものだけを 6 回まで許す
//   t が塗り済み: t を区間の各位置へ戻す / 範囲の位置 (浅い区間 θ の一番上の直上、塗り済みのまま) へ移す
//   t が区間にいる: t を同じ区間のより下の紙の直下へ / 窓 j で色が正しい同じ区間の紙 x が一番上になるまで掘る (順を保つ)
//   被せ: 窓 j で色が正しい見えている紙 k を t の直上へ (塗り済みに)
// 帳簿が整わない手 (fixBook で直らないもの) は採らない
bool settle(State& s, u64 T, int b, vector<pair<int, int>>& ops, int maxSteps, long long evalCap) {
    const long long evalEnd = nEval + evalCap;
    struct C { int kind, k, np2, pflag, j; };
    static C cs[4096];
    static State sv, bs;
    static bool ptv[K], ptb[K];
    static vector<pair<int, int>> bops;
    u64 seen[80]; int nseen = 0;
    seen[nseen++] = ordHash(s);
    int nonImp = 0;
    for (int step = 0; step < maxSteps; step++) {
        u64 bad = s.disp ^ T;
        int w0 = __builtin_popcountll(bad);
        if (!w0) return true;
        if (nEval >= evalEnd) return false;  // 手の試しの回数の上限 (時間を抑える)
        int nc = 0, nj = 0;
        for (u64 m = bad; m && nj < 3 && nc < 3500; m &= m - 1, nj++) {
            int j = __builtin_ctzll(m), t = s.c0[j], tj = (T >> j) & 1;
            if (t == 255 || anchorWin[t] < 0) continue;
            int r = rk(t);
            if (painted[t]) {
                for (int x : regMem[r]) if (x != t && !painted[x]) cs[nc++] = {0, t, 2 * s.pos[x] - 1, 0, j};
                cs[nc++] = {0, t, botNp2(s, t, r), 0, j};
                for (int th = G7::GS; th < r; th++) {
                    int best = 1000;
                    for (int x : regMem[th]) if (!painted[x] && s.pos[x] < best) best = s.pos[x];
                    if (best < 1000 && best > s.pos[t]) cs[nc++] = {0, t, 2 * best - 1, 1, j};
                }
            } else {
                for (int x : regMem[r]) {
                    if (x == t || painted[x] || s.pos[x] < s.pos[t]) continue;
                    cs[nc++] = {0, t, 2 * s.pos[x] + 1, 0, j};
                    if ((supp[x] >> j & 1) && colorAt(x, j) == tj) cs[nc++] = {1, x, 0, 0, j};
                }
            }
            for (uint8_t k : column_[j]) {
                if (k == t || colorAt(k, j) != tj || anchorWin[k] < 0 || isMainOf(b, k) || !topMask(s, k)) continue;
                cs[nc++] = {0, k, 2 * s.pos[t] - 1, 1, j};
            }
        }
        sv = s; memcpy(ptv, painted, sizeof(ptv));
        size_t n0 = ops.size();
        int bw = 1 << 20, bm = 1 << 20; bool found = false; u64 bh = 0;
        nEval += nc;
        for (int i = 0; i < nc; i++) {
            const C& c = cs[i];
            bool ok = true;
            if (c.kind == 0) { ok = fmv(s, ops, T, c.k, c.np2); if (ok) painted[c.k] = c.pflag; }
            else {
                int x = c.k, last = x;
                for (int g = 0; g < 64 && ok && s.c0[c.j] != x; g++) {
                    int t = s.c0[c.j];
                    if (t == 255 || painted[t] || anchorWin[t] < 0 || rk(t) != rk(x) || s.pos[t] > s.pos[x]) break;
                    ok = fmv(s, ops, T, t, 2 * s.pos[last] + 1);
                    last = t;
                }
            }
            if (ok && ops.size() > n0) {
                if (!consistentState(s)) { fixBook(s); ok = consistentState(s); }
                if (ok) {
                    int w = __builtin_popcountll(s.disp ^ T), mvs = (int)(ops.size() - n0);
                    if (w < bw || (w == bw && mvs < bm)) {
                        u64 h = ordHash(s);
                        bool rep = false;
                        for (int q = 0; q < nseen; q++) if (seen[q] == h) rep = true;
                        if (!rep) { bw = w; bm = mvs; bs = s; memcpy(ptb, painted, sizeof(ptb)); bops.assign(ops.begin() + n0, ops.end()); found = true; bh = h; }
                    }
                }
            }
            s = sv; memcpy(painted, ptv, sizeof(ptv)); ops.resize(n0);
        }
        if (!found) return false;
        if (bw >= w0 && ++nonImp > 6) return false;
        s = bs; memcpy(painted, ptb, sizeof(ptb));
        ops.insert(ops.end(), bops.begin(), bops.end());
        if (nseen < 80) seen[nseen++] = bh;
    }
    return s.disp == T;
}
// 注文の始めの状態からの作り直し。途中で前提が崩れたら false (lastFailStep に段の番号)
bool rebuild(State& s, u64 T, int b, vector<pair<int, int>>& ops) {
    const vector<int>& ML = G7::mainList[b];
    u64 covM = 0;
    for (int q : ML) covM |= supp[q];
    // (1) 見えている塗り済みの紙を、見えなくなるまで区間の一番上へ戻す (主も)
    lastFailStep = 1;
    for (int g = 0; g < 2 * K; g++) {
        int f = -1;
        for (int i = 0; i < K && f < 0; i++) { int x = s.ord[i]; if (painted[x] && supp[x] && anchorWin[x] >= 0 && topMask(s, x)) f = x; }
        if (f < 0) break;
        if (!fmv(s, ops, T, f, topNp2(s, f, rk(f)))) return false;
        painted[f] = false;
    }
    // (2) 主の外の窓 w の要求を、主以外の区間にいる紙で w に色を持つものの一番浅い区間 r に割り当てる (D[r])。
    //     浅い区間から順に、D[r] の誤りが最も少ない (同じなら掘る枚数が最も少ない) 紙を区間の一番上へ掘り出す
    lastFailStep = 2;
    static u64 D[N];
    for (int r = 0; r < N; r++) D[r] = 0;
    for (int w = 0; w < N; w++) {
        if (covM >> w & 1) continue;
        int best = 1000;
        for (uint8_t x : column_[w]) if (homeP(x) && !isMainOf(b, x)) best = min(best, rk(x));
        if (best < N) D[best] |= 1ULL << w;
    }
    for (int r = 0; r < N; r++) {
        if (!D[r]) continue;
        static int L[64]; int nL = 0;
        for (int x : regMem[r]) if (homeP(x) && !isMainOf(b, x) && nL < 64) L[nL++] = x;
        sort(L, L + nL, [&](int a, int c) { return s.pos[a] < s.pos[c]; });
        int bx = -1, bw = 1 << 20, bc = 1 << 20;
        for (int i = 0; i < nL; i++) {
            int x = L[i], w = 0;
            for (u64 m = D[r]; m; m &= m - 1) {
                int ww = __builtin_ctzll(m), tw = (T >> ww) & 1;
                if (supp[x] >> ww & 1) { w += colorAt(x, ww) != tw; continue; }
                int y = -1;
                for (int i2 = 0; i2 < nL && y < 0; i2++) if (i2 != i && (supp[L[i2]] >> ww & 1)) y = L[i2];
                w += (y < 0 || colorAt(y, ww) != tw);
            }
            int c = 0;
            for (int y : regMem[r]) if (homeP(y) && s.pos[y] < s.pos[x]) c++;
            if (w < bw || (w == bw && c < bc)) { bw = w; bc = c; bx = x; }
        }
        if (bx < 0) continue;
        if (bw > 0) nFixImperfect++;
        int wp = winOfRank[r];
        if (!(supp[bx] >> wp & 1)) continue;
        int last = bx;
        for (int g = 0; g < 4 * K && s.c0[wp] != bx; g++) {
            int t = s.c0[wp];
            if (t == 255) return false;
            if (painted[t]) { if (anchorWin[t] < 0 || !fmv(s, ops, T, t, topNp2(s, t, rk(t)))) return false; painted[t] = false; continue; }
            if (anchorWin[t] < 0 || rk(t) != r) return false;
            if (!fmv(s, ops, T, t, 2 * s.pos[last] + 1)) return false;
            last = t;
        }
        if (s.c0[wp] != bx) return false;
    }
    // (3) 主: 待機窓で一番上になるまで同じ区間の上の紙を自分の直下へ (順を保つ)。2 枚なら、浅い rank の紙が深い方の待機窓を覆わないことを使う
    lastFailStep = 3;
    auto expose = [&](int q) -> bool {
        if (painted[q]) return false;
        int p = anchorWin[q], last = q;
        for (int g = 0; g < 4 * K && s.c0[p] != q; g++) {
            int t = s.c0[p];
            if (t == 255) return false;
            if (painted[t]) { if (isMainOf(b, t) || anchorWin[t] < 0 || !fmv(s, ops, T, t, botNp2(s, t, rk(t)))) return false; painted[t] = false; continue; }
            if (anchorWin[t] < 0 || rk(t) != rk(q)) return false;
            if (!fmv(s, ops, T, t, 2 * s.pos[last] + 1)) return false;
            last = t;
        }
        return s.c0[p] == q;
    };
    if (ML.size() == 1) {
        int q = ML[0];
        if (!expose(q) || !fmv(s, ops, T, q, -1)) return false;
        painted[q] = true;
    } else if (ML.size() == 2) {
        int Lq = ML[0], U = ML[1];
        if (rk(U) > rk(Lq)) {
            if (!expose(Lq) || !fmv(s, ops, T, Lq, -1)) return false;
            painted[Lq] = true;
            if (!expose(U) || !fmv(s, ops, T, U, -1)) return false;
            painted[U] = true;
        } else if (rk(U) < rk(Lq)) {
            if (!expose(U) || !fmv(s, ops, T, U, -1)) return false;
            painted[U] = true;
            if (!expose(Lq) || !fmv(s, ops, T, Lq, 2 * s.pos[U] + 1)) return false;
            painted[Lq] = true;
        } else return false;
    } else return false;
    // (4) 残りを直しの探索で
    lastFailStep = 4;
    if (!consistentState(s)) fixBook(s);
    if (s.disp != T) { nSettleUsed++; if (!settle(s, T, b, ops, FBSTEPS, FBEVAL)) return false; }
    lastFailStep = 0;
    return s.disp == T && consistentState(s) && (int)ops.size() <= 2 * K;
}
}  // namespace FB
// s0, pt0 = 注文の始めの状態と塗り済みの表。使える計画が見つかれば true で outOps/outS/ptOut に入れる。
// 見つからなければ false で、手数 0 の計画 (outS = s0, ptOut = pt0) を入れる。終わったとき painted[] は不定 (呼び出し側で ptOut を写す)
bool fbRescue(const State& s0, const bool* pt0, u64 T, int b, vector<pair<int, int>>& outOps, State& outS, bool* ptOut, int& layer) {
    FB::init();
    auto tq0 = chrono::steady_clock::now();
    static long long stS[NSTATP];
    for (int i = 0; i < NSTATP; i++) stS[i] = *STATP[i];
    int cvSave = curVar; curVar = 13;
    double bestSc = 1e18; bool have = false; layer = 0;
    static State bS;
    static bool bP[K];
    static vector<pair<int, int>> bO;
    auto consider = [&](const State& s, const vector<pair<int, int>>& ops, int ly) {
        if (s.disp != T || (int)ops.size() > 2 * K || !consistentState(s)) return;
        int pv, pn; double fc;
        paintedCounts(s, b, pv, pn, fc);
        double sc = (double)ops.size() + PNU * pn;
        if (sc < bestSc - 1e-9) { bestSc = sc; bS = s; memcpy(bP, painted, sizeof(bP)); bO = ops; have = true; layer = ly; }
    };
    if (FBMASK & 2) {
        memcpy(painted, pt0, sizeof(painted));
        State s = s0;
        vector<pair<int, int>> ops;
        if (FB::rebuild(s, T, b, ops)) consider(s, ops, 2);
    }
    if (FBMASK & 1) {
        static State es[16];
        static bool ep[16][K];
        static vector<pair<int, int>> eo[16];
        int ne = 0, nv = (int)VARS.size();
        bool hasPM = false;
        for (int q : G7::mainList[b]) if (pt0[q]) hasPM = true;
        bool twoL = G7::SHX && SHXPLAN && SHXLAZY && (shH[b] & ~covT[b]);
        for (int v = 0; v < (twoL ? 2 : 1) * nv && ne < 16; v++) {
            PlanOpt o = VARS[v % nv];
            if (v >= nv) o.shLazy = 1;
            if (!hasPM) o.keepMain = o.fixC = 0;
            o.preDupAbort = 0;
            memcpy(painted, pt0, sizeof(painted));
            planInvis = false; planDup = false;
            State s = s0;
            vector<pair<int, int>> ops;
            planGroup(s, T, b, o, ops);
            if (planDup || (int)ops.size() > 2 * K || !FB::legal(s0, ops, T)) continue;
            if (!consistentState(s)) { FB::fixBook(s); if (!consistentState(s)) continue; }
            consider(s, ops, 1);
            es[ne] = s; memcpy(ep[ne], painted, sizeof(painted)); eo[ne] = ops; ne++;
        }
        int idx[16];
        for (int i = 0; i < ne; i++) idx[i] = i;
        sort(idx, idx + ne, [&](int a, int c) {
            int wa = __builtin_popcountll(es[a].disp ^ T), wc = __builtin_popcountll(es[c].disp ^ T);
            return wa != wc ? wa < wc : eo[a].size() < eo[c].size();
        });
        const long long evEnd = FB::nEval + FBEVAL;  // 層 1 の直しの探索で使う手の試しの回数 (合計)
        for (int ii = 0, nset = 0; ii < ne && nset < FBNSET && FB::nEval < evEnd; ii++) {
            int i = idx[ii];
            if (es[i].disp == T || __builtin_popcountll(es[i].disp ^ T) > 6) continue;
            nset++;
            State s = es[i];
            memcpy(painted, ep[i], sizeof(painted));
            vector<pair<int, int>> ops = eo[i];
            if (FB::settle(s, T, b, ops, FBSTEPS, evEnd - FB::nEval)) consider(s, ops, 1);
        }
    }
    for (int i = 0; i < NSTATP; i++) *STATP[i] = stS[i];
    curVar = cvSave;
    if (have) { outOps = bO; outS = bS; memcpy(ptOut, bP, sizeof(bP)); }
    else { outOps.clear(); outS = s0; memcpy(ptOut, pt0, sizeof(bool) * K); }
    double dt = chrono::duration<double>(chrono::steady_clock::now() - tq0).count();
    statFbTime += dt; statFbMaxTime = max(statFbMaxTime, dt);
    return have;
}
// 08yk: 手の詰め (notes_plangap.md)。CMP=1: 終わりの重ね順が同じものだけ / CMPL=1: 2 回動かす紙で、表示が目標で帳簿が整えば重ね順が違っても (効果なし) / CMPL=2: それに加えて 1 回だけ動かす紙も (最後の計画だけ)
int CMP = 1, CMPL = 2, CMPR = 4, CMPP = 0, CMPA = 1, CMPF = 1;  // CMPF: CMPL=2 の速い下見
//  // CMPA: 候補を比べる前に各候補を詰める / CMPP: 紙 1 枚の手を全部抜く (出して戻すだけの紙、効果なし)
long long statCmpOrd = 0, statCmpSave = 0, statCmpTry = 0, statCmpLen = 0, statCmpL2 = 0;
// 手 i の基準 = 手の後に k の直上にある紙 (一番上なら -1)
static void cmpAnchors(const State& s0, const vector<pair<int, int>>& ops, vector<int>& anc, u64 T) {
    static State s; s = s0;
    anc.resize(ops.size());
    for (size_t i = 0; i < ops.size(); i++) {
        auto [k, d] = ops[i];
        applyMove(s, k, d <= s.pos[k] ? 2 * d - 1 : 2 * d + 1, T);
        anc[i] = d > 0 ? s.ord[d - 1] : -1;
    }
}
// 手 skip を抜いて、残りの手を基準の紙の直下へ差し込み直す。動かす紙が見えていなければ false。動かない手は落とす
static bool cmpReplay(const State& s0, const vector<pair<int, int>>& ops, const vector<int>& anc, int skip, vector<pair<int, int>>& out, State& so, u64 T, int skipK = -1) {
    so = s0; out.clear();
    for (int i = 0; i < (int)ops.size(); i++) {
        if (i == skip || ops[i].first == skipK) continue;
        int k = ops[i].first;
        if (!topMask(so, k)) return false;
        int d = 0;
        if (anc[i] >= 0) { int pa = so.pos[anc[i]]; d = pa < so.pos[k] ? pa + 1 : pa; }
        if (d == so.pos[k]) continue;
        applyMove(so, k, d <= so.pos[k] ? 2 * d - 1 : 2 * d + 1, T);
        out.push_back({k, d});
    }
    return true;
}
// ops (s0 から、終わりは fin) を詰める。painted[] は終わりの帳簿 (CMPL の検査に使う)
static void compactPlan(const State& s0, u64 T, vector<pair<int, int>>& ops, State& fin, const bool* pt0 = nullptr) {
    if (CMPL != 2 || !pt0) {  // 2 回以上動かす紙がなければ詰める手はない (速さのため先に見る。CMPL=2 は最後の計画だけ)
        bool tw = false;
        for (size_t i = 0; i < ops.size() && !tw; i++) for (size_t j = i + 1; j < ops.size(); j++) if (ops[j].first == ops[i].first) { tw = true; break; }
        if (!tw) return;
    }
    statCmpTry++;
    size_t L0 = ops.size();
    static vector<int> anc;
    static vector<pair<int, int>> o2;
    static State s2;
    for (int round = 0; round < CMPR; round++) {
        cmpAnchors(s0, ops, anc, T);
        bool found = false;
        for (int i = 0; i < (int)ops.size() && !found; i++) {
            bool again = false;
            for (int j = i + 1; j < (int)ops.size(); j++) if (ops[j].first == ops[i].first) { again = true; break; }
            if (!again) continue;
            if (!cmpReplay(s0, ops, anc, i, o2, s2, T) || s2.disp != T) continue;
            if (memcmp(s2.ord, fin.ord, K) == 0) { ops = o2; found = true; }
            else if (CMPL && consistentState(s2)) { ops = o2; fin = s2; found = true; }
        }
        for (int i = 0; i < (int)ops.size() && !found && CMPP; i++) {
            int k = ops[i].first, c = 0;
            bool first = true;
            for (int j = 0; j < (int)ops.size(); j++) if (ops[j].first == k) { c++; if (j < i) first = false; }
            if (c < 2 || !first) continue;
            if (!cmpReplay(s0, ops, anc, -1, o2, s2, T, k) || s2.disp != T) continue;
            if (memcmp(s2.ord, fin.ord, K) == 0) { ops = o2; found = true; }
        }
        // CMPL=2 (試験): 1 回だけ動かす紙の手を抜く。終わりの重ね順は変わるが、表示が目標・帳簿が整い・外の紙が増えないなら採る
        for (int i = 0; i < (int)ops.size() && !found && CMPL == 2 && pt0; i++) {
            int k = ops[i].first, c = 0;
            for (int j = 0; j < (int)ops.size(); j++) if (ops[j].first == k) c++;
            if (c != 1 || (pt0[k] && !painted[k])) continue;
            if (CMPF) {
                // 速い下見: 終わりの状態で k だけを始まりの位置 (始まりで k の直上にあった紙の直下) へ戻した表示が目標でなければ、たどり直さない
                static State sq; sq = fin;
                int pk0 = s0.pos[k], up = pk0 > 0 ? s0.ord[pk0 - 1] : -1;
                int d = 0;
                if (up >= 0) { int pa = sq.pos[up]; d = pa < sq.pos[k] ? pa + 1 : pa; }
                if (d != sq.pos[k]) applyMove(sq, k, d <= sq.pos[k] ? 2 * d - 1 : 2 * d + 1, T);
                if (sq.disp != T) continue;
            }
            if (!cmpReplay(s0, ops, anc, i, o2, s2, T) || s2.disp != T) continue;
            bool pk = painted[k];
            painted[k] = pt0[k];
            if (consistentState(s2)) { ops = o2; fin = s2; found = true; statCmpL2++; }
            else painted[k] = pk;
        }
        if (!found) break;
    }
    if (ops.size() < L0) { statCmpOrd++; statCmpSave += L0 - ops.size(); }
}
vector<pair<int, int>> solveGroup(u64 T, int b) {
    static bool pt0[K], ptBest[K];
    static long long st0[NSTATP], stBest[NSTATP];
    memcpy(pt0, painted, sizeof(painted));
    for (int i = 0; i < NSTATP; i++) st0[i] = *STATP[i];
    State s0 = cur;
    retarget(s0, T);
    vector<pair<int, int>> ops, bestOps;
    State bestS = s0;
    int bestV = -1;
    bool bestValid = false;
    double bestSc = 1e18;
    int bestPV = 0, bestPN = 0;
    size_t minLen = 1 << 30, baseLen0 = 0;
    static int laT[64];
    for (int smp = 0; smp < LAS; smp++) { int t2; do { t2 = laRng() % P_; } while (t2 == b); laT[smp] = t2; }
    static int varLen[16];
    static int bestRem[32]; int bestNR = 0;
    static int varRem[16][32], varNR[16], varRng[16][32], varNG[16], varRep[16][32], varRW[16][32], varNP[16]; static double varSc[16];
    for (int v = 0; v < 16; v++) { varSc[v] = 1e18; varNR[v] = 0; varNG[v] = 0; }
    bool hasPM = false;
    for (int q : G7::mainList[b]) if (painted[q]) hasPM = true;
    static PlanOpt eff[16];
    int nvar = min((int)VARS.size(), NVARUSE);
    // 08s: 浅い穴のある注文では、各候補の「運よく合えば直さない」版 (shLazy) も試す
    int nvarT = nvar;
    if (G7::SHX && SHXPLAN && SHXLAZY && (shH[b] & ~covT[b]) && NVARUSE >= 2 * nvar && 2 * nvar <= 16) nvarT = 2 * nvar;
    for (int v = 0; v < nvarT; v++) {
        curVar = v;
#ifdef GAPTOOL
        VARLENS[v] = -2; NVARL = nvar;
#endif
        // 塗り済みの主がなければ keepMain は効かない
        PlanOpt o = VARS[v % nvar];
        if (v >= nvar) o.shLazy = 1;
        if (!hasPM) o.keepMain = o.fixC = 0;  // fixC 単独では手数が変わらない (dev 100 seed で同一)
        eff[v] = o;
        bool dupv = false;
        for (int u = 0; u < v && !dupv; u++)
            if (eff[u].keepMain == o.keepMain && eff[u].fixC == o.fixC && eff[u].cov == o.cov && eff[u].skipRem == o.skipRem && eff[u].skipA == o.skipA &&
                eff[u].preCov == o.preCov && eff[u].bFirst == o.bFirst && eff[u].freeB == o.freeB && eff[u].l2off == o.l2off && eff[u].covExp == o.covExp && eff[u].flipRepos == o.flipRepos && eff[u].finCov == o.finCov && eff[u].bruteFin == o.bruteFin && eff[u].flipLA == o.flipLA && eff[u].midCov == o.midCov && eff[u].preMain == o.preMain && eff[u].shLazy == o.shLazy) dupv = true;
        if (dupv) { varLen[v] = -2; continue; }
        // 先の被せが 1 枚も置けなければ、同じ設定で先の被せなしの候補と同じ計画になるので打ち切る
        if (o.preCov) {
            for (int u = 0; u < v; u++)
                if (eff[u].keepMain == o.keepMain && eff[u].fixC == o.fixC && eff[u].cov == o.cov && eff[u].skipRem == o.skipRem && eff[u].skipA == o.skipA &&
                    !eff[u].preCov && eff[u].bFirst == o.bFirst && eff[u].freeB == o.freeB && eff[u].l2off == o.l2off && eff[u].covExp == o.covExp && eff[u].flipRepos == o.flipRepos && eff[u].finCov == o.finCov && eff[u].bruteFin == o.bruteFin && eff[u].flipLA == o.flipLA && eff[u].midCov == o.midCov && eff[u].preMain == o.preMain && eff[u].shLazy == o.shLazy) o.preDupAbort = 1;
        }
        memcpy(painted, pt0, sizeof(painted));
        for (int i = 0; i < NSTATP; i++) *STATP[i] = st0[i];
        planInvis = false; planDup = false;
        State s = s0;
        planGroup(s, T, b, o, ops);
        if (planDup) { varLen[v] = -2; continue; }
        bool valid = s.disp == T && !planInvis && consistentState(s);
        if (CMPA && valid && ops.size() >= 2) compactPlan(s0, T, ops, s);  // 08yk
        int pv, pn; double fc;
        paintedCounts(s, b, pv, pn, fc);
        double sc = (double)ops.size() + PMU * pv + PNU * pn + PFC * fc + PHID * (pn - pv);
        if (LAS > 0 && valid && VARS.size() > 1) {
            static bool ptv[K];
            static long long stv[NSTATP];
            static long long b0v[5];
            memcpy(ptv, painted, sizeof(painted));
            for (int i = 0; i < NSTATP; i++) stv[i] = *STATP[i];
            memcpy(b0v, statB0, sizeof(statB0));
            int cv = curVar; curVar = 99;
            double tot = 0;
            vector<pair<int, int>> ops2;
            for (int smp = 0; smp < LAS; smp++) {
                int t2 = laT[smp];
                State s2 = s;
                retarget(s2, tgt[t2]);
                planGroup(s2, tgt[t2], t2, VARS[0], ops2);
                tot += ops2.size();
                memcpy(painted, ptv, sizeof(painted));
            }
            curVar = cv;
            for (int i = 0; i < NSTATP; i++) *STATP[i] = stv[i];
            memcpy(statB0, b0v, sizeof(statB0));
            sc += LAWT * tot / LAS;
        }
        statPlanTried++;
        if (valid) { varSc[v] = sc; varNR[v] = nRemRec; memcpy(varRem[v], remRec, sizeof(int) * nRemRec); varNG[v] = nRngRec; memcpy(varRng[v], rngRec, sizeof(int) * nRngRec); varNP[v] = nRepRec; memcpy(varRep[v], repRec, sizeof(int) * nRepRec); memcpy(varRW[v], repWas, sizeof(int) * nRepRec); }
        if (v == 0) { statBaseLen += ops.size(); baseLen0 = ops.size(); }
        varLen[v] = valid ? (int)ops.size() : -1;
#ifdef GAPTOOL
        VARLENS[v] = varLen[v]; NVARL = nvar;
#endif
        if (valid) minLen = min(minLen, ops.size());
        if (!valid) {
            statPlanInvalid++;
            if (v == 0) statBadInv += consistentState(s) ? 0 : 1;
            if (s.disp != T) statInvDisp++; else if (planInvis) statInvVis++; else statInvCons++;
            if (getenv("AHC_DBGINV")) {
                u64 bd = s.disp ^ T;
                cerr << "INV r=" << curR << " v=" << v << " role=" << G7::roleOf[b] << " bad=" << __builtin_popcountll(bd) << " gFail=" << (*STATP[15] - st0[15]) << " fail=" << (*STATP[19] - st0[19]) << " invis=" << planInvis << " cons=" << consistentState(s);
                while (bd) { int j = __builtin_ctzll(bd); bd &= bd - 1; int t = s.c0[j]; cerr << " [w" << j << " rk" << rankOfWin[j] << " top" << t << (painted[t] ? "P" : "H") << " anc" << anchorWin[t] << "]"; }
                cerr << endl;
            }
        }
        else if (v > 0 && bestV >= 0) {
            statVarValid[v]++;
            long long d = (long long)bestOps.size() - (long long)ops.size();
            if (FOLLOW0) {
                // bestOps は候補 0 のまま
                if (d > 0) { statVarShorter[v]++; statVarSave[v] += d; } else if (d < 0) statVarLonger[v]++;
                continue;
            }
        }
        if (bestV < 0 || (valid && (!bestValid || sc < bestSc - 1e-9))) {
            bestV = v; bestValid = valid; bestOps = ops; bestS = s; bestSc = sc; bestPV = pv; bestPN = pn;
            bestNR = nRemRec; memcpy(bestRem, remRec, sizeof(int) * nRemRec);
#ifdef GAPTOOL
            BESTTAG.assign(TAGBUF, TAGBUF + min((size_t)4096, ops.size())); BESTVAR = v;
#endif
            memcpy(ptBest, painted, sizeof(painted));
            for (int i = 0; i < NSTATP; i++) stBest[i] = *STATP[i];
        }
    }
    // 08p: 採った候補 (点の良い順に SKV 個) の決め事を 1 つだけ変えた計画も試す
    //   SKIPREF: 外す (LAZY) の段で外した紙を 1 枚だけ外さない / SKIPRA: 範囲塗りで使った紙を 1 枚だけ使わない
    if ((SKIPREF || SKIPRA || REFT || REPDEST) && bestValid && !FOLLOW0 && NVARUSE >= (int)VARS.size() + REFMARG) {
        static int vo[16]; int nvo = 0;
        for (int v = 0; v < nvarT; v++) if (varSc[v] < 1e17) vo[nvo++] = v;
        sort(vo, vo + nvo, [&](int a, int c) { return varSc[a] < varSc[c]; });
        for (int vi = 0; vi < min(nvo, SKV); vi++) {
            int bv = vo[vi];
            PlanOpt base = eff[bv]; base.preDupAbort = 0;
            int nR = varNR[bv], nG = varNG[bv];
            static int curRem[32], curRng[32], curRep[32], curRW[32];
            memcpy(curRem, varRem[bv], sizeof(int) * nR); memcpy(curRng, varRng[bv], sizeof(int) * nG);
            int nP = varNP[bv]; memcpy(curRep, varRep[bv], sizeof(int) * nP); memcpy(curRW, varRW[bv], sizeof(int) * nP);
            int nfh = 0, nfr = 0;
            int nskP = 0, nskR = 0, usedT = 0;
            for (int round = 0; round < max(1, SKIPREF + SKIPRA) && nskP < 4 && nskR < 4; round++) {
                static pair<int, int> cand[64]; int nc = 0;  // (種類 0=外さない / 1=範囲塗りに使わない, 紙)
                if (SKIPREF) for (int i = 0; i < min(nR, SKN); i++) { bool dup = false; for (int u = 0; u < nc; u++) if (cand[u] == make_pair(0, curRem[i])) dup = true; if (!dup) cand[nc++] = {0, curRem[i]}; }
                if (SKIPRA) for (int i = 0; i < min(nG, SKN); i++) { bool dup = false; for (int u = 0; u < nc; u++) if (cand[u] == make_pair(1, curRng[i])) dup = true; if (!dup) cand[nc++] = {1, curRng[i]}; }
                // 種類 3: 範囲の位置へ移した外しを区間へ戻す / 4: 区間へ戻した外しを範囲の位置へ (REPDEST)
                if (REPDEST && nfh < 2 && nfr < 2) for (int i = 0; i < min(nP, SKN); i++) {
                    int ty = curRW[i] ? 3 : 4;
                    bool dup = false; for (int u = 0; u < nc; u++) if (cand[u] == make_pair(ty, curRep[i])) dup = true;
                    if (!dup) cand[nc++] = {ty, curRep[i]};
                }
                // 種類 2: 設定の切り替え (REFT のビット: 0=主の間の被せ m, 1=被せ v, 2=上を先に b, 3=主を先に a, 4=反転の先読み F, 5=主の前の被せ M, 6=外すを省く r)
                for (int f = 0; f < 7; f++) {
                    if (!(REFT >> f & 1) || (usedT >> f & 1)) continue;
                    bool two = G7::mainList[b].size() == 2;
                    if ((f == 0 || f == 2) && !two) continue;
                    if (f == 5 && two) continue;
                    cand[nc++] = {2, f};
                }
                int win = -1; static int winRem[32], winRng[32], winRep[32], winRW[32]; int winNR = 0, winNG = 0, winNP = 0;
                for (int i = 0; i < nc; i++) {
                    PlanOpt o = base;
                    if (cand[i].first == 0) o.skipP[nskP] = cand[i].second; else if (cand[i].first == 1) o.skipR[nskR] = cand[i].second;
                    else if (cand[i].first == 3) o.fhP[nfh] = cand[i].second;
                    else if (cand[i].first == 4) o.frP[nfr] = cand[i].second;
                    else toggleOpt(o, cand[i].second);
                    memcpy(painted, pt0, sizeof(painted));
                    for (int q = 0; q < NSTATP; q++) *STATP[q] = st0[q];
                    planInvis = false; planDup = false;
                    State s = s0;
                    curVar = 15;
                    planGroup(s, T, b, o, ops);
                    statSkTry++; statPlanTried++;
                    bool skWon = false;
                    if (planDup) continue;
                    bool valid = s.disp == T && !planInvis && consistentState(s);
                    if (!valid) continue;
                    if (CMPA && ops.size() >= 2) compactPlan(s0, T, ops, s);  // 08yk
                    int pv, pn; double fc;
                    paintedCounts(s, b, pv, pn, fc);
                    double sc = (double)ops.size() + PMU * pv + PNU * pn + PFC * fc + PHID * (pn - pv);
                    double bestScPrev = bestSc;
                    if (sc < bestSc - 1e-9) {
                        statSkWin++; statSkWinT[cand[i].first == 2 ? 2 + cand[i].second : cand[i].first >= 3 ? 6 + cand[i].first : cand[i].first]++; skWon = true;
                        bestOps = ops; bestS = s; bestSc = sc; bestPV = pv; bestPN = pn;
                        memcpy(ptBest, painted, sizeof(painted));
                        for (int q = 0; q < NSTATP; q++) stBest[q] = *STATP[q];
                        win = i; winNR = nRemRec; memcpy(winRem, remRec, sizeof(int) * nRemRec); winNG = nRngRec; memcpy(winRng, rngRec, sizeof(int) * nRngRec);
                        winNP = nRepRec; memcpy(winRep, repRec, sizeof(int) * nRepRec); memcpy(winRW, repWas, sizeof(int) * nRepRec);
                    }
                    if (SKLOG && cand[i].first == 0) {
                        int x = cand[i].second; u64 tm = topMask(s0, x); u64 cm = 0; for (int q : G7::mainList[b]) cm |= supp[q];
                        cerr << "SKL " << skWon << " pos=" << (int)s0.pos[x] << " vis=" << __builtin_popcountll(tm) << " bad=" << __builtin_popcountll(tm & (s0.disp ^ T)) << " badOut=" << __builtin_popcountll(tm & (s0.disp ^ T) & ~cm) << " visOut=" << __builtin_popcountll(tm & ~cm) << " sz=" << __builtin_popcountll(supp[x]) << " nm=" << G7::mainList[b].size() << " var=" << bv << " d=" << (sc - bestScPrev) << endl;
                    }
                }
                if (win < 0) break;
                if (cand[win].first == 0) base.skipP[nskP++] = cand[win].second; else if (cand[win].first == 1) base.skipR[nskR++] = cand[win].second;
                else if (cand[win].first == 3) base.fhP[nfh++] = cand[win].second;
                else if (cand[win].first == 4) base.frP[nfr++] = cand[win].second;
                else { toggleOpt(base, cand[win].second); usedT |= 1 << cand[win].second; }
                nR = winNR; memcpy(curRem, winRem, sizeof(int) * nR); nG = winNG; memcpy(curRng, winRng, sizeof(int) * nG);
                nP = winNP; memcpy(curRep, winRep, sizeof(int) * nP); memcpy(curRW, winRW, sizeof(int) * nP);
            }
        }
    }
    // 08yc: 非常手段。候補がどれも使えない (または 2K 手を超える) ときだけ。AHC_FBFORCE の試験では使える候補があっても通す。
    //   ただし「直しの段の失敗の印 (planInvis) が立っただけで、実際は表示が目標・手はすべて見えている紙・帳簿も整う」計画なら
    //   08ya と同じくそのまま出す (statFbFlagOnly に数える)
    bool fbNeed = FBON && (!bestValid || (int)bestOps.size() > 2 * K || fbForceNow);
    if (fbNeed && !fbForceNow && (int)bestOps.size() <= 2 * K && bestS.disp == T) {
        memcpy(painted, ptBest, sizeof(painted));
        if (consistentState(bestS) && FB::legal(s0, bestOps, T)) { fbNeed = false; statFbFlagOnly++; }
    }
    if (fbNeed) {
        statFbTrig++; statFbForced += fbForceNow;
        statFbOrigLen += bestOps.size(); statFbOrigBad += __builtin_popcountll(bestS.disp ^ T); statFbOrigOver += (int)bestOps.size() > 2 * K;
        int ly = 0;
        size_t len0 = bestOps.size(); int bad0 = __builtin_popcountll(bestS.disp ^ T); bool val0 = bestValid;
        double fbT0 = statFbTime;
        bool ok = fbRescue(s0, pt0, T, b, bestOps, bestS, ptBest, ly);
        bestValid = ok;
        if (ok) { if (ly == 1) statFbWin1++; else statFbWin2++; } else statFbNone++;
        statFbMoves += bestOps.size(); statFbMaxMoves = max(statFbMaxMoves, (long long)bestOps.size());
        if (getenv("AHC_FBLOG")) cerr << "FB r=" << curR << " forced=" << fbForceNow << " orig(valid=" << val0 << " len=" << len0 << " bad=" << bad0 << ") -> ok=" << ok << " layer=" << ly << " len=" << bestOps.size() << " ms=" << (statFbTime - fbT0) * 1e3 << endl;
    }
    if (FBSHADOW) {
        // 08yc: 試験用。毎注文、注文の始めからの作り直し (層 2) だけを影で試す (結果は使わない)
        FB::init();
        memcpy(painted, pt0, sizeof(painted));
        State s = s0;
        vector<pair<int, int>> ops2;
        statFbShTry++;
        if (FB::rebuild(s, T, b, ops2)) { statFbShOk++; statFbShMoves += ops2.size(); statFbShMax = max(statFbShMax, (long long)ops2.size()); }
        else { statFbShFailStep[FB::lastFailStep]++; if (getenv("AHC_FBLOG")) cerr << "FBSH fail r=" << curR << " step=" << FB::lastFailStep << " bad=" << __builtin_popcountll(s.disp ^ T) << " ops=" << ops2.size() << endl; }
    }
    statPlanVar[max(0, bestV)]++;
    if (minLen < baseLen0) { statAllShorter++; statAllSave += baseLen0 - minLen; }
    if (FOLLOW0 >= 2 && curR >= 64 && (curR - 64) % 16 == 0) {
        cerr << "R " << curR << " " << baseLen0 << " " << minLen;
        for (int v = 0; v < (int)VARS.size(); v++) cerr << " " << varLen[v];
        cerr << endl;
    }
    statEndPV += bestPV; statEndP += bestPN;
    memcpy(painted, ptBest, sizeof(painted));
    if (CMP && bestOps.size() >= 2 && bestS.disp == T) compactPlan(s0, T, bestOps, bestS, pt0);  // 08yk: 手の詰め
    for (int i = 0; i < NSTATP; i++) *STATP[i] = stBest[i];
    cur = bestS;
    return bestOps;
}

// 目標グループの一致集合をステンシルにする
vector<pair<u64, u64>> designGroups(int ns, int m, int szmax) {
    vector<bool> usedT(P_, false);
    vector<int> covW(N, 0);
    vector<pair<u64, u64>> res;
    mt19937 rg(4242);
    for (int t = 0; t < ns; t++) {
        int bestSz = -1; u64 bestS = 0; int bestA = -1; vector<int> bestG;
        for (int a = 0; a < P_; a++) {
            if (usedT[a]) continue;
            u64 S = ~0ULL;
            vector<int> g = {a};
            for (int i = 1; i < m; i++) {
                int bb = -1, bs = -1;
                for (int c = 0; c < P_; c++) {
                    if (usedT[c] || find(g.begin(), g.end(), c) != g.end()) continue;
                    int sz = __builtin_popcountll(S & ~(tgt[a] ^ tgt[c]));
                    if (sz > bs) { bs = sz; bb = c; }
                }
                if (bb < 0) break;
                g.push_back(bb);
                S &= ~(tgt[a] ^ tgt[bb]);
            }
            int sz = __builtin_popcountll(S);
            if (sz > bestSz) { bestSz = sz; bestS = S; bestA = a; bestG = g; }
        }
        if (bestA < 0) break;
        for (int c : bestG) usedT[c] = true;
        u64 S = bestS;
        if (__builtin_popcountll(S) > szmax) {
            // 被覆の少ない窓を残す
            vector<pair<double, int>> w;
            for (int j = 0; j < N; j++) if (S >> j & 1) w.push_back({covW[j] + (rg() % 1000) * 1e-4, j});
            sort(w.begin(), w.end());
            S = 0;
            for (int i = 0; i < szmax; i++) S |= 1ULL << w[i].second;
        }
        for (int j = 0; j < N; j++) if (S >> j & 1) covW[j]++;
        res.push_back({S, tgt[bestA] & S});
    }
    return res;
}

// ---- ステンシル設計 ----
vector<pair<u64, u64>> designStencils(int ns, int sz) {
    // bitset: V[j][v] = v を窓 j に持つ目標集合 (256bit = 4 words)
    int PW = (P_ + 63) / 64;
    vector<vector<array<u64, 4>>> V(N, vector<array<u64, 4>>(2));
    for (int j = 0; j < N; j++)
        for (int v = 0; v < 2; v++) {
            V[j][v].fill(0);
            for (int a = 0; a < P_; a++)
                if ((int)((tgt[a] >> j) & 1) == v) V[j][v][a >> 6] |= 1ULL << (a & 63);
        }
    vector<double> usage(N, 0), cov(P_, 0);
    vector<pair<u64, u64>> res;
    mt19937 rg(777);
    for (int t = 0; t < ns; t++) {
        double bestScore = -1e18;
        u64 bestS = 0, bestC = 0;
        for (int a = 0; a < P_; a++) {
            array<u64, 4> B;
            B.fill(0);
            for (int b = 0; b < P_; b++) B[b >> 6] |= 1ULL << (b & 63);
            u64 S = 0;
            for (int step = 0; step < sz; step++) {
                double bs = -1e18; int bj = -1;
                for (int j = 0; j < N; j++) {
                    if (S >> j & 1) continue;
                    int v = (tgt[a] >> j) & 1;
                    int c = 0;
                    for (int w = 0; w < PW; w++) c += __builtin_popcountll(B[w] & V[j][v][w]);
                    double sc = c - BETA * usage[j] + (rg() % 1000) * 1e-4;
                    if (sc > bs) { bs = sc; bj = j; }
                }
                S |= 1ULL << bj;
                int v = (tgt[a] >> bj) & 1;
                for (int w = 0; w < 4; w++) B[w] &= V[bj][v][w];
            }
            double sc = 0;
            for (int b = 0; b < P_; b++) if (B[b >> 6] >> (b & 63) & 1) sc += 1.0 / (1.0 + cov[b]);
            double us = 0;
            for (int j = 0; j < N; j++) if (S >> j & 1) us += usage[j];
            sc -= BETA * us / sz;
            if (sc > bestScore) { bestScore = sc; bestS = S; bestC = tgt[a] & S; }
        }
        res.push_back({bestS, bestC});
        for (int j = 0; j < N; j++) if (bestS >> j & 1) usage[j] += 1;
        for (int b = 0; b < P_; b++) if (((tgt[b] ^ bestC) & bestS) == 0) cov[b] += 1;
    }
    return res;
}

int main() {
    auto t0 = chrono::steady_clock::now();
    PROG_T0 = t0;
    auto elapsed = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); };
    NS = (int)envd("AHC_NS", 64);
    SSZ = (int)envd("AHC_SZ", 6);
    INIT = (int)envd("AHC_INIT", 0);
    BEAMW = (int)envd("AHC_W", 8);
    LAMBDA = envd("AHC_LAMBDA", 0.0);
    MU = envd("AHC_MU", 0.0);
    MUW = envd("AHC_MUW", 0.0);
    SLACK = (int)envd("AHC_SLACK", 2);
    CBLK = (int)envd("AHC_CBLK", 2);
    BETA = envd("AHC_BETA", 0.5);
    LOCAL = (int)envd("AHC_LOCAL", 0);
    G7::SHX = (int)envd("AHC_SHX", 1);
    SINGLE_ALL = (int)envd("AHC_SALL", 0);
    double TLIM = envd("AHC_TL", 1.75);
    double PLANTL = envd("AHC_PLANTL", 1.72);  // 08p: 1.65 → 1.72。07b: 計画をこの時刻 (プログラム開始から) までに終える見込みで候補の数を減らす
    MODE = (int)envd("AHC_MODE", 2);
    GROUPM = (int)envd("AHC_M", 2);
    SZMAX = (int)envd("AHC_SZMAX", 64);
    REM = envd("AHC_REM", 1.0);
    NETTH = envd("AHC_NETTH", 0.0);
    PARK = (int)envd("AHC_PARK", 1);
    L2 = (int)envd("AHC_L2", 1);
    REINS = envd("AHC_REINS", 0.01);
    PREM = (int)envd("AHC_PREM", 0);
    PREMTH = envd("AHC_PREMTH", 0.0);
    L2TH = envd("AHC_L2TH", PLAN_DEFAULT_L2TH);
    PLAN = (int)envd("AHC_PLAN", 1);
    GROUP = (int)envd("AHC_GROUP", 1);
    CHECKVIS = (int)envd("AHC_CHECKVIS", 1);
    DBGR = (int)envd("AHC_DBGR", -1);
    FOLLOW0 = (int)envd("AHC_FOLLOW0", 0);
    VERIFY = (int)envd("AHC_VERIFY", 0);
    FBON = (int)envd("AHC_FB", 1); FBMASK = (int)envd("AHC_FBMASK", 3); FBSHADOW = (int)envd("AHC_FBSHADOW", 0); FBSTEPS = (int)envd("AHC_FBSTEPS", 24); FBEVAL = (int)envd("AHC_FBEVAL", 1000);
    CMP = (int)envd("AHC_CMP", 1); CMPL = (int)envd("AHC_CMPL", 2); CMPR = (int)envd("AHC_CMPR", 4); CMPP = (int)envd("AHC_CMPP", 0); CMPA = (int)envd("AHC_CMPA", 1); CMPF = (int)envd("AHC_CMPF", 1);  // 08yk
    FBNSET = (int)envd("AHC_FBNSET", 3); FBFORCE = envd("AHC_FBFORCE", 0); FBSHXOFF = envd("AHC_FBSHXOFF", 0); FLIPG = (int)envd("AHC_FLIPG", 400);  // 08yc
    LAS = (int)envd("AHC_LAS", 0); LAWT = envd("AHC_LAWT", 1.0);
    PMU = envd("AHC_PMU", 0); PNU = envd("AHC_PNU", 0.7); PFC = envd("AHC_PFC", 0); PFH = envd("AHC_PFH", 0); PHID = envd("AHC_PHID", 0);
    {
        // AHC_VARS: 候補の並び。各候補は文字の組 (k=keepMain, c=fixC, v=cov, r=skipRem, a=skipA, p=preCov)、',' 区切り。先頭は 07 そのもの
        const char* vs = getenv("AHC_VARS");
        string vstr = vs ? vs : "BR,kcBRav,kcBRrv,kcBRp,kcBRrav,kcBRrvm";  // 08p: 6 個目 kcBRrvm (主の間の被せ m)
        double cth = envd("AHC_COVTH", 2);
        stringstream ss(vstr); string tok;
        while (getline(ss, tok, ',')) {
            PlanOpt o; o.covTh = cth; o.bruteN = (int)envd("AHC_BRN", 12);
            for (char ch : tok) {
                if (ch == 'k') o.keepMain = 1; else if (ch == 'c') o.fixC = 1; else if (ch == 'v') o.cov = 1;
                else if (ch == 'r') o.skipRem = 1; else if (ch == 'a') o.skipA = 1; else if (ch == 'p') o.preCov = 1;
                else if (ch == 'b') o.bFirst = 1; else if (ch == 'h') o.l2off += 1; else if (ch == 'l') o.l2off -= 1;
                else if (ch == 'H') o.l2off += 2; else if (ch == 'B') o.freeB = 1; else if (ch == 'e') o.covExp = 1; else if (ch == 'R') o.flipRepos = 1; else if (ch == 'f') o.finCov = 1; else if (ch == 'X') o.bruteFin = 1; else if (ch == 'F') o.flipLA = 1; else if (ch == 'm') o.midCov = 1; else if (ch == 'M') o.preMain = 1;
            }
            VARS.push_back(o);
        }
        if (VARS.empty()) VARS.push_back(PlanOpt());
        if (VARS.size() > 16) VARS.resize(16);
    }
    N5I = (int)envd("AHC_N5I", 0);
    FLIPSC = (int)envd("AHC_FLIPSC", 0); DIGSC = (int)envd("AHC_DIGSC", 0); FSCW = envd("AHC_FSCW", 0.0); FSW = envd("AHC_FSW", -1); FSU = envd("AHC_FSU", -1); DSCW = envd("AHC_DSCW", 0.0);
    FLC = (int)envd("AHC_FLC", 3);
    SKIPREF = (int)envd("AHC_SKIPREF", 1); SKN = (int)envd("AHC_SKN", 10); REFMARG = (int)envd("AHC_REFMARG", 2); SKV = (int)envd("AHC_SKV", 1); SKIPRA = (int)envd("AHC_SKIPRA", 0); REFT = (int)envd("AHC_REFT", 0); REPDEST = (int)envd("AHC_REPDEST", 0); SKLOG = getenv("AHC_SKLOG") != nullptr;
    for (int w = 0; w < 64; w++) lastNeed[w] = -1;
#ifdef GAPTOOL
    gapInit();
#endif
    PHASEA = (int)envd("AHC_PHASEA", 1);
    L2MAX = (int)envd("AHC_L2MAX", 6);
    LAZY = (int)envd("AHC_LAZY", 1);
    FLOATON = (int)envd("AHC_FLOAT", 1);
    MISW = envd("AHC_MISW", 1.5);
    REPOS = (int)envd("AHC_REPOS", 1);
    REPTH = envd("AHC_REPTH", -0.3);  // 07b: 07 は 0.0 (外す紙を範囲の位置へ移すのは、区間へ戻すより誤りが 2 以上減るときだけ)。-0.3 で 1 以上
    L2THB = envd("AHC_L2THB", L2TH);
    LA = (int)envd("AHC_LA", 1);
    LAW = envd("AHC_LAW", 1.0);
    REINSCOV = (int)envd("AHC_REINSCOV", 1);
    REINSC = envd("AHC_REINSC", 0.0);  // 08yo: -0.01 → 0 (取っ手のビットが主に覆われる紙を区間へ戻すとき、同じ点なら上へ。notes_planknob.md)
    REINSU = envd("AHC_REINSU", 0.6);
    REINSU2 = envd("AHC_REINSU2", 0.6);
    DBGLB = (int)envd("AHC_DBGLB", 0);
    DBG_TRACE = getenv("AHC_TRACE") != nullptr;
    DBG_3 = getenv("AHC_DBG3") != nullptr;
    TBV = envd("AHC_TBV", 0.0);
    PAIR = (int)envd("AHC_PAIR", 0);
    PAIRN = (int)envd("AHC_PAIRN", 4);
    PAIRTH = envd("AHC_PAIRTH", 0.0);
    TBW = envd("AHC_TBW", 0.0);
    BPARK = (int)envd("AHC_BPARK", 1);
    HALF = (int)envd("AHC_HALF", 1);  // -1: 旧マクロ方策, 0: 新方策 (半駐車なし), 1: 半駐車あり

    FORM = (int)envd("AHC_FORM", 8);
    WEXP = envd("AHC_WEXP", 0.22);  // 08yo: 0.05 → 0.22 (区間へ戻す位置の Σ 重さ × 位置。notes_planknob.md)
    RETMODE = (int)envd("AHC_RET", 0);  // 8: 8 目標 6 枚 (08)、4: 4 目標 3 枚 (07 の形)
    for (int p = 0; p < K; p++) SK::wP[p] = 2;
    int n_, k_;
    cin >> n_ >> k_ >> P_ >> R_;
    tgt.resize(P_);
    for (int a = 0; a < P_; a++) {
        string s; cin >> s;
        u64 m = 0;
        for (int j = 0; j < N; j++) if (s[j] == '1') m |= 1ULL << j;
        tgt[a] = m;
    }
    // ---- 紙の設計 ----
    if (MODE == 2) {
        int D = (int)envd("AHC_D", 32);
        int NP = (int)envd("AHC_NP", 128);
        // 実験用: AHC_DCACHE=<dir> で設計を保存/読み込み (計画だけを比べるとき、設計のばらつきと時間を除く)
        vector<PaperDef> papers;
        string dcf;
        if (getenv("AHC_DCACHE") && GROUP) {
            u64 h = 1469598103934665603ULL;
            for (u64 t : tgt) { h ^= t; h *= 1099511628211ULL; h ^= h >> 29; }
            h ^= (u64)FORM * 0x9E3779B97F4A7C15ULL;
            char buf[64]; snprintf(buf, sizeof(buf), "/%016llx.txt", (unsigned long long)h);
            dcf = string(getenv("AHC_DCACHE")) + buf;
            ifstream in(dcf);
            if (in) {
                int np; in >> G7::GS >> np;
                for (int w = 0; w < N; w++) in >> rankOfWin[w];
                papers.resize(np);
                for (size_t i = 0; i < papers.size(); i++) { auto& q = papers[i]; int sg; in >> q.supp >> q.colr >> sg >> q.win >> SK::wP[i]; q.single = sg; }
                G7::mainList.assign(P_, {});
                for (int a = 0; a < P_; a++) { int c; in >> G7::roleOf[a] >> G7::groupOf[a] >> c; G7::mainList[a].resize(c); for (auto& x : G7::mainList[a]) in >> x; }
                if (!in) { cerr << "bad dcache" << endl; return 1; }
            }
        }
        if (papers.empty()) {
            papers = GROUP ? (FORM == 8 ? designSkew() : designGroup()) : designAnchor(D, NP, envd("AHC_SA", 1.2), 0);
            if (!dcf.empty()) {
                ofstream out(dcf);
                out << G7::GS << " " << papers.size() << "\n";
                for (int w = 0; w < N; w++) out << rankOfWin[w] << " ";
                out << "\n";
                for (size_t i = 0; i < papers.size(); i++) { auto& q = papers[i]; out << q.supp << " " << q.colr << " " << (int)q.single << " " << q.win << " " << SK::wP[i] << "\n"; }
                for (int a = 0; a < P_; a++) {
                    out << G7::roleOf[a] << " " << G7::groupOf[a] << " " << G7::mainList[a].size();
                    for (int x : G7::mainList[a]) out << " " << x;
                    out << "\n";
                }
            }
        }
        if ((int)papers.size() > K) { cerr << "too many papers " << papers.size() << endl; papers.resize(K); }
        for (int p = 0; p < K; p++) {
            if (p < (int)papers.size()) {
                supp[p] = papers[p].supp; colr[p] = papers[p].colr; isS[p] = papers[p].single; anchorWin[p] = papers[p].win;
            } else { supp[p] = 0; colr[p] = 0; isS[p] = false; anchorWin[p] = -1; }
        }
        cerr << "papers=" << papers.size() << " designTime=" << elapsed() << endl;
    } else {
    int nsingle = 2 * N;
    NS = min(NS, K - nsingle);
    auto st = MODE == 1 ? designGroups(NS, GROUPM, SZMAX) : designStencils(NS, SSZ);
    NS = (int)st.size();
    // 駐車窓の割り当て (AHC_D>0): 深い D 窓 (番号の大きい窓) に容量 ceil(NS/D) ずつ。
    // ステンシル k の支持は A_k ∩ [0, p_k] に制限 → 初期順で p_k の単セルの直下に置けば他の支持窓では必ず隠れる
    int DEEP = (int)envd("AHC_D", 0);
    vector<int> parkW(NS, -1);
    if (DEEP > 0) {
        int cap = (NS + DEEP - 1) / DEEP;
        vector<bool> asg(NS, false);
        for (int p = N - 1; p >= N - DEEP; p--) {
            vector<pair<int, int>> cs;
            u64 pre = (p == 63) ? ~0ULL : ((1ULL << (p + 1)) - 1);
            for (int k = 0; k < NS; k++)
                if (!asg[k] && (st[k].first >> p & 1)) cs.push_back({-__builtin_popcountll(st[k].first & pre), k});
            sort(cs.begin(), cs.end());
            for (int i = 0; i < (int)cs.size() && i < cap; i++) { asg[cs[i].second] = true; parkW[cs[i].second] = p; }
        }
        for (int k = 0; k < NS; k++) {
            if (parkW[k] < 0) {
                // 残り: 支持の中で最も深い未満杯でない窓… 簡単のため支持の最大窓
                parkW[k] = 63 - __builtin_clzll(st[k].first);
            }
            int p = parkW[k];
            u64 pre = (p == 63) ? ~0ULL : ((1ULL << (p + 1)) - 1);
            st[k].first &= pre;
            st[k].second &= pre;
        }
        INIT = 3;
    }
    // 紙番号の割り当て (初期の重ね順 = 番号順)
    vector<int> order;  // order[i] = 論理紙 id (0..2N-1 単セル: 2j=W_j, 2j+1=B_j; 2N.. ステンシル)
    vector<u64> lsupp(K, 0), lcol(K, 0);
    vector<bool> lsingle(K, false);
    vector<int> lpartner(K, -1);
    for (int j = 0; j < N; j++) {
        lsupp[2 * j] = 1ULL << j; lcol[2 * j] = 0; lsingle[2 * j] = true; lpartner[2 * j] = 2 * j + 1;
        lsupp[2 * j + 1] = 1ULL << j; lcol[2 * j + 1] = 1ULL << j; lsingle[2 * j + 1] = true; lpartner[2 * j + 1] = 2 * j;
    }
    for (int t = 0; t < NS; t++) { lsupp[2 * N + t] = st[t].first; lcol[2 * N + t] = st[t].second; }
    int nused = 2 * N + NS;
    // 残りは全面穴 (一番下)
    if (INIT == 0) {
        for (int t = 0; t < NS; t++) order.push_back(2 * N + t);
        for (int i = 0; i < 2 * N; i++) order.push_back(i);
    } else if (INIT == 1) {
        for (int i = 0; i < 2 * N; i++) order.push_back(i);
        for (int t = 0; t < NS; t++) order.push_back(2 * N + t);
    } else if (INIT == 3) {
        for (int j = 0; j < N; j++) {
            order.push_back(2 * j); order.push_back(2 * j + 1);
            for (int t = 0; t < NS; t++) if (parkW[t] == j) order.push_back(2 * N + t);
        }
    } else {
        // W_j 全部, ステンシル, B_j 全部
        for (int j = 0; j < N; j++) order.push_back(2 * j);
        for (int t = 0; t < NS; t++) order.push_back(2 * N + t);
        for (int j = 0; j < N; j++) order.push_back(2 * j + 1);
    }
    for (int i = nused; i < K; i++) order.push_back(i);
    // 物理番号 p = order の index
    vector<int> phys(K);
    for (int p = 0; p < K; p++) phys[order[p]] = p;
    for (int p = 0; p < K; p++) {
        int l = order[p];
        supp[p] = lsupp[l]; colr[p] = lcol[l]; isS[p] = lsingle[l];
        partner_[p] = lsingle[l] ? phys[lpartner[l]] : -1;
    }
    for (int j = 0; j < N; j++) { singleOf[j][0] = phys[2 * j]; singleOf[j][1] = phys[2 * j + 1]; }
    }
    // 全面穴の紙は isS=false 扱いだが supp=0 なので出てこない
    for (int p = 0; p < K; p++)
        for (int j = 0; j < N; j++)
            if (supp[p] >> j & 1) column_[j].push_back(p);
    for (int p = 0; p < K; p++) if (supp[p] && anchorWin[p] >= 0 && (supp[p] >> anchorWin[p] & 1)) anchList_[anchorWin[p]].push_back(p);
    mt19937_64 zr(99);
    for (int j = 0; j < N; j++)
        for (int k = 0; k < 256; k++) { Z0[j][k] = zr(); Z1[j][k] = zr(); }
    // Z の index 255 用
    // (c1 が 255 になることは単セル2枚があるので無い)
    if (!LOCAL) {
        string out;
        for (int p = 0; p < K; p++) {
            string s(N, '.');
            for (int j = 0; j < N; j++) if (supp[p] >> j & 1) s[j] = (colr[p] >> j & 1) ? '1' : '0';
            out += s; out += '\n';
        }
        cout << out;
        cout.flush();
    }
    if (MODE == 2) {
        for (int j = 0; j < N; j++) winOfRank[rankOfWin[j]] = j;
        for (int p = 0; p < K; p++) otherSingle[p] = -1;
        for (int j = 0; j < N; j++) {
            vector<int> sg; int nst = 0;
            for (int p = 0; p < K; p++) if (anchorWin[p] == j && supp[p]) { if (isS[p]) sg.push_back(p); else nst++; }
            pureSingle[j] = (nst == 0 && sg.size() == 2 && colorAt(sg[0], j) != colorAt(sg[1], j));
            if (sg.size() == 2) { otherSingle[sg[0]] = sg[1]; otherSingle[sg[1]] = sg[0]; }
        }
    }
    matchList.assign(P_, {});
    for (int a = 0; a < P_; a++)
        for (int p = 0; p < K; p++)
            if (!isS[p] && supp[p] && ((tgt[a] ^ colr[p]) & supp[p]) == 0) matchList[a].push_back(p);
    for (int p = 0; p < K; p++) { cur.ord[p] = p; cur.pos[p] = p; }
    fullCalc(cur, 0);
    if (MODE == 2 && GROUP) for (int a = 0; a < P_; a++) { covT[a] = 0; for (int q : G7::mainList[a]) covT[a] |= supp[q]; }
    long long statShxHoleOrd = 0, statShxHoles = 0;
    if (MODE == 2 && GROUP && G7::SHX) {
        // 08s: 浅い穴 (主の外の浅い窓) と、窓ごとの一番浅い色の区間
        u64 SHm = 0; for (int j = 0; j < N; j++) if (rankOfWin[j] < G7::GS) SHm |= 1ULL << j;
        for (int a = 0; a < P_; a++) shH[a] = SHm & ~covT[a];
        for (int j = 0; j < N; j++) { shR1[j] = 1000; for (int p = 0; p < K; p++) if ((supp[p] >> j & 1) && anchorWin[p] >= 0) shR1[j] = min(shR1[j], rankOfWin[anchorWin[p]]); }
        SHXPEN = envd("AHC_SHXPEN", 2.0); SHXPLAN = (int)envd("AHC_SHXPLAN", 1); SHXLAZY = (int)envd("AHC_SHXLAZY", 1);
    }

    int SHXPLAN0 = SHXPLAN;  // 08yc
    long long T = 0;
    int E = 0;
    vector<int> orders;
    if (LOCAL) {
        orders.resize(R_);
        for (auto& a : orders) cin >> a;
        if (getenv("AHC_ORDSEED")) {
            mt19937 og((unsigned)envd("AHC_ORDSEED", 1));
            for (int r = 0; r < R_; r++) {
                int a;
                do { a = og() % P_; } while (r > 0 && a == orders[r - 1]);
                orders[r] = a;
            }
        }
    }
    double tsearch = 0;
    int W = BEAMW;
    for (int r = 0; r < R_; r++) {
        int a;
        if (LOCAL) a = orders[r];
        else {
            if (!(cin >> a) || a < 0) return 0;
        }
        u64 Tm = tgt[a];
        if (MODE == 2 && GROUP && r > 0) retarget(cur, Tm); else fullCalc(cur, Tm);
        double ts = elapsed();
        // 時間に応じてビーム幅を調整
        double remain = TLIM - ts;
        double per = remain / (R_ - r);
        int Wc = W;
        if (r > 0) {
            double avgPer = tsearch / r;
            if (avgPer > per * 1.05) Wc = max(1, (int)(W * per / avgPer));
        }
        if (remain < 0.05) Wc = 1;
        curR = r;
        // 08yc: 試験用の強制。AHC_FBFORCE = この割合の注文で非常手段を通す / AHC_FBSHXOFF = この割合の注文で直しの段 (浅い穴) を止める
        if (FBFORCE > 0) fbForceNow = (((u64)(r + 1) * 0x9E3779B97F4A7C15ULL) >> 40) % 1000000 < FBFORCE * 1e6;
        if (FBSHXOFF > 0) SHXPLAN = (((u64)(r + 7) * 0xD1B54A32D192ED03ULL) >> 40) % 1000000 < FBSHXOFF * 1e6 ? 0 : SHXPLAN0;
        static vector<int> vord;
        if (VERIFY) { vord.assign(cur.ord, cur.ord + K); }
        if (MODE == 2 && GROUP && r > 0) {
            // 残り時間を残りの注文で割り、計画 1 回の平均時間から使える候補の数を決める (負荷が高いときだけ減る)
            double perPlan = tsearch / max(1LL, statPlanTried);
            double budget = (PLANTL - ts) / (R_ - r);
            NVARUSE = max(1, (int)(budget / max(1e-7, perPlan)));
            if (NVARUSE < (int)VARS.size()) statGuard++;
            if (NVARUSE < (int)VARS.size() + REFMARG) statRefSkip++;
        }
#ifdef GAPTOOL
        State gpre = cur; static bool gpp[K]; memcpy(gpp, painted, sizeof(painted));
#endif
        auto ops = MODE == 2 ? (GROUP ? solveGroup(Tm, a) : PLAN ? solvePlan(Tm, a) : solveAnchor(Tm, a)) : MODE == 1 ? (HALF >= 0 ? solveMacro2(Tm, a) : solveMacro(Tm, a)) : solve(Tm, Wc);
        tsearch += elapsed() - ts;
#ifdef GAPTOOL
        gapHook(r, a, gpre, gpp, ops, Tm);
#endif
        if (VERIFY) {
            // 素朴な再生: 各手で動かす紙が少なくとも 1 窓で一番上の非穴か、最後の表示が目標か (増分計算とは独立に確かめる)
            auto topAt = [&](int j) { for (int i = 0; i < K; i++) if (supp[vord[i]] >> j & 1) return vord[i]; return -1; };
            for (auto [k, d] : ops) {
                bool vis = false;
                for (int j = 0; j < N && !vis; j++) if (topAt(j) == k) vis = true;
                if (!vis) verInvis++;
                int pk = find(vord.begin(), vord.end(), k) - vord.begin();
                vord.erase(vord.begin() + pk);
                vord.insert(vord.begin() + d, k);
            }
            u64 dsp = 0;
            for (int j = 0; j < N; j++) { int t = topAt(j); if (t >= 0 && (colr[t] >> j & 1)) dsp |= 1ULL << j; }
            if (dsp != Tm) verWrong++;
            for (int i = 0; i < K; i++) if (vord[i] != cur.ord[i]) { verOrd++; break; }
        }
        if (MODE == 2 && GROUP && G7::SHX && shH[a]) { statShxHoleOrd++; statShxHoles += __builtin_popcountll(shH[a]); }
        // 検証
        if (cur.disp != Tm) E++;
        for (auto [k, d] : ops) if (!isS[k]) statStencilMoves++;
        statVisSum += visibleStencils(cur);
        statPenSum += cur.pen;
        T += ops.size();
        statMaxOps = max(statMaxOps, (long long)ops.size());
        if ((int)ops.size() > 2 * K) { cerr << "too many ops" << endl; }
        if (!LOCAL) {
            string out = to_string(ops.size()) + "\n";
            for (auto [k, d] : ops) { out += to_string(k); out += ' '; out += to_string(d); out += '\n'; }
            cout << out;
            cout.flush();
        }
    }
    cerr << "stencilMoves/order=" << (double)statStencilMoves / R_ << " fallback=" << statFallback
         << " visStencil=" << (double)statVisSum / R_ << " stencilTopWin=" << (double)statPenSum / R_
         << " uses/order=" << (double)statUses / R_ << " expose/order=" << (double)statExpose / R_
         << " remove/order=" << (double)statRemove / R_ << " gain/use=" << (double)statGain / max(1LL, statUses)
         << " flipExtra/order=" << (double)statFlipExtra / R_ << " maxOps=" << statMaxOps
         << " prem/order=" << (double)statPrem / R_ << " L2/order=" << (double)statL2 / R_ << " L2gain/use=" << (double)statL2Gain / max(1LL, statL2) << " L2exp/order=" << (double)statL2Exp / R_
         << " L2A/order=" << (double)statL2A / R_ << " L2B/order=" << (double)statL2B / R_ << " float/order=" << (double)statFloat / R_
         << " repos/order=" << (double)statRepos / R_ << " reposGain/use=" << (double)statReposGain / max(1LL, statRepos)
         << " n5iMis=" << (double)statN5iMis / max(1LL, statN5iTot) << " n5iFlipNeed=" << (double)statN5iFlipNeed / max(1LL, statN5iTot)
         << " n5iPred=" << (double)statN5iPred / max(1LL, statN5iTot) << " n5iEndMis=" << (double)statN5iEndMis / max(1LL, statN5iEndTot) << " n5iPerOrder=" << (double)statN5iTot / R_
         << " invis=" << statInvis << " uncover=" << statUncover << " gA=" << statGA << " gB=" << statGB << " gC=" << statGC << " gFail=" << statGFail << " gMainExp/order=" << (double)statGMainExp / R_
         << " gMainMoves/order=" << (double)statGMainMoves / R_ << " gRem/order=" << (double)statGRem / R_
         << " fixPure/order=" << (double)statFixPure / R_ << " fixDeep/order=" << (double)statFixDeep / R_ << " flipPure/order=" << (double)statFlipPure / R_ << " flipDeep/order=" << (double)statFlipDeep / R_ << " pair/order=" << (double)statPair / R_ << " lbHit=" << statLbHit << " lbLoss=" << statLbLoss << " lbLossV=" << statLbLossV
         << " mainSkip=" << statMainSkip << " mainHidden=" << statMainHidden << " mainLast=" << statMainLast << " fail=" << statFail
         << " time=" << elapsed() << endl;
    cerr << "08p: refSkipOrders=" << statRefSkip << " mcov/order=" << (double)statMcov / R_ << " mcovGain/use=" << (double)statMcovGain / max(1LL, statMcov) << " skTry/order=" << (double)statSkTry / R_ << " skWin/order=" << (double)statSkWin / R_ <<  " skWinRem/order=" << (double)statSkWinT[0] / R_ << " skWinRng/order=" << (double)statSkWinT[1] / R_ << " skWinT(m,v,b,a,F,M,r)=" << statSkWinT[2] << "," << statSkWinT[3] << "," << statSkWinT[4] << "," << statSkWinT[5] << "," << statSkWinT[6] << "," << statSkWinT[7] << "," << statSkWinT[8] << " skWinHome/order=" << (double)statSkWinT[9] / R_ << " skWinRepos/order=" << (double)statSkWinT[10] / R_ << " flaTry/order=" << (double)statFlaTry / R_ << " flaAlt/order=" << (double)statFlaAlt / R_ << " flaCov/order=" << (double)statFlaCov / R_ << endl;
    cerr << "07b: cov/order=" << (double)statCov / R_ << " covGain/use=" << (double)statCovGain / max(1LL, statCov) << " tempPark/order=" << (double)statTempPark / R_
         << " planTried/order=" << (double)statPlanTried / R_ << " planInvalid/order=" << (double)statPlanInvalid / R_ << " baseInconsistent=" << statBadInv << " invDisp=" << statInvDisp << " invVis=" << statInvVis << " invCons=" << statInvCons << " verInvis=" << verInvis << " verWrong=" << verWrong << " verOrd=" << verOrd << " guardOrders=" << statGuard << " brute/order=" << (double)statBrute / R_ << " endPaintedVis=" << (double)statEndPV / R_ << " endPainted=" << (double)statEndP / R_ << " baseLen=" << (double)statBaseLen / R_ << " b0rem=" << (double)statB0[0] / R_ << " b0A=" << (double)statB0[1] / R_ << " b0main=" << (double)statB0[2] / R_ << " b0B=" << (double)statB0[3] / R_ << " b0flip=" << (double)statB0[4] / R_ << " pick=";
    for (int v = 0; v < (int)VARS.size(); v++) cerr << statPlanVar[v] << (v + 1 < (int)VARS.size() ? "/" : "");
    cerr << endl;
    if (FOLLOW0) {
        cerr << "07b follow0 all: shorter/order=" << (double)statAllShorter / R_ << " save/order=" << (double)statAllSave / R_ << endl;
        for (int v = 1; v < (int)VARS.size(); v++)
            cerr << "07b follow0 var" << v << ": valid/order=" << (double)statVarValid[v] / R_ << " shorter/order=" << (double)statVarShorter[v] / R_
                 << " longer/order=" << (double)statVarLonger[v] / R_ << " save/order=" << (double)statVarSave[v] / R_ << endl;
    }
    if (G7::SHX) cerr << "08s: holeOrders=" << statShxHoleOrd << " holes=" << statShxHoles << " fixMoves=" << statShxMoves << " fixMoves/hole=" << (double)statShxMoves / max(1LL, statShxHoles) << " dig=" << statShxDig << " fixFail=" << statShxFail << " holeFlips=" << statShxFlip << endl;
    FB::init();
    cerr << "08yc: flagOnly=" << statFbFlagOnly << " fbTrig=" << statFbTrig << " forced=" << statFbForced << " win1=" << statFbWin1 << " win2=" << statFbWin2 << " none=" << statFbNone
         << " fbMoves=" << statFbMoves << " fbMax=" << statFbMaxMoves << " origLen=" << statFbOrigLen << " origBad=" << statFbOrigBad << " origOver=" << statFbOrigOver
         << " fbTime=" << statFbTime << " fbMaxTime=" << statFbMaxTime << " f1Bad=" << FB::f1Bad << " evals=" << FB::nEval;
    if (FBSHADOW) cerr << " shTry=" << statFbShTry << " shOk=" << statFbShOk << " shMoves/ok=" << (double)statFbShMoves / max(1LL, statFbShOk) << " shMax=" << statFbShMax
                       << " shFail(1,2,3,4)=" << statFbShFailStep[1] << "," << statFbShFailStep[2] << "," << statFbShFailStep[3] << "," << statFbShFailStep[4] << " rbSettle=" << FB::nSettleUsed << " rbFixImperfect=" << FB::nFixImperfect;
    cerr << endl;
    cerr << "08yr: flipSc/order=" << (double)statFlipSc / 1024 << " digSc/order=" << (double)statDigSc / 1024 << endl;
    cerr << "08yk: cmpOrders=" << statCmpOrd << " cmpSave=" << statCmpSave << " cmpTry=" << statCmpTry << " cmpL2=" << statCmpL2 << endl;
    cerr << "E=" << E << " T=" << T << endl;
    return 0;
}

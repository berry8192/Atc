# Haiku 20本のブレインストーム（2026-11-01、ユーザー提案）

ユーザー提案「まっさらな Haiku に方針を20回聞いて、突飛なやり方から知見を拾う」。10本は問題文だけ、10本は今のやり方と内訳も渡し、各本に違うきっかけ（初期の並び、全部穴の紙、補色、順列、符号理論、一括で出し入れ、注文の性質、階層、出題者の意図、物理の直感）を与えた。審査役（Opus）が TREE.md と照らして判定。

## 審査の結果

(A) 一覧（60案を15のまとまりに分けた。判定は 新規 / 変種 / 試行済み）

使う言葉:
- 主の紙: その注文で一番上に置く大きな紙。
- 区間: 同じ窓で待っている紙の束。上の紙から順にしか取り出せない。
- 覆われない窓: 主の紙が色を持たない窓。下の紙の色が見えるので、色が違えば直す。
- 範囲塗り: 紙を途中の深さに差し込み、一部の窓だけに色を見せて直すこと。
- 階段の決まり: 窓に順番を付け、ある窓で待つ紙はその窓とそれより浅い窓にしか色を持てない、という決まり。

1. 【試行済み】少ない紙の上下の並びだけで256目標を表す「順列の符号」（blind-1#2, informed-3#3, informed-4#2, blind-5#1, blind-5#3, informed-5#1, informed-6#3, blind-7#1, blind-8#2, informed-10#1）
   - 該当するノード: N4a（3枚で4目標は表せない）、N5b（深さを変える操作は単調な鎖で、1枚で届く目標は約3個）、第17回の事実1、N7a/N7b。
   - 致命傷: 数え上げで足りない（下の B3 に計算）。
2. 【試行済み】白黒が逆の同じ形の2枚（双子）を入れ替えて、窓の集まりをまとめて反転する／XORトグル（informed-1#1, informed-2#2, blind-4#1, informed-5#3, blind-6#1, informed-6#2, informed-9#1, informed-10#2）
   - 該当するノード: N1、N2（ブロック内の全設計を総当たりして最良26.8）、N2f、深い窓だけに使う版は第62回（得0.13に対し紙代0.54）。
   - 致命傷: 重ねても XOR にはならない。上の紙は決まった模様で上書きするだけなので、s 窓の集まりが目標と一致する確率は 2^(1−s) しかない。
3. 【試行済み】連続した窓を塗る紙・しきい値の紙・2窓だけの紙・一括リセット（blind-1#3, informed-1#2, blind-2#2, blind-5#2, blind-7#3, blind-8#3, blind-9#1）
   - 該当するノード: N1, N2, N3a（32.2）。
   - 致命傷: ランダムな目標の色の切れ目は約33、2目標の差の連続区間は約16ある。しきい値の紙は、上の紙に覆われて動かせなくなる。
4. 【試行済み】穴のない全面紙だけを回す・先頭へ移す・カットする（blind-3#2, blind-4#2, blind-6#2, blind-9#3, blind-10#2）
   - 該当するノード: N4, N5a。一番上の紙しか動かせず、平均で約96手かかる。
5. 【試行済み】1目標を2枚で表す（1の位置だけ黒の紙＋0の位置だけ白の紙、白い床）（blind-2#1, blind-2#3, blind-3#1, informed-3#1）
   - 「白い床」は試して得がなかった。2枚×256目標は512枚で、192枚に収まらない。
6. 【試行済み】待機中の紙どうしの色の範囲を重ならないようにする（引き出し型・順番を気にしない紙）（informed-2#1, informed-3#2）
   - 致命傷: 64窓で重ならない紙は最大64枚で、それは単セル紙（N1）になる。主の紙にもその窓に穴が要るので、覆われない窓が増える。
7. 【試行済み】戻し方を変える（一番上へ・一番下へ・まとめて後で・二段・取っ手付きで底へ）（informed-2#3, informed-4#1, informed-4#3, informed-7#1, informed-9#3, informed-10#3）
   - 該当するもの: notes_09 の案1・案2、N5g、第65回（置いたままの罰0.7は最適の平らな底）、第62回（一番下の紙は二度と見えない）、gap hunt の前提#1・#2（伸びしろ0.05〜0.1以下）。
8. 【試行済み】木・パッチの重ね・一人二役・穴を鍵にするキャッシュ・シャッター木（blind-1#1, blind-6#3, informed-6#1, blind-7#2, blind-8#1, informed-8#1, informed-8#3, blind-9#2）
   - 該当するノード: N5c/N5k（今の8目標6枚がまさに一人二役）、第48回（組の形の自由はほぼ1つのつまみに尽き、8目標6枚はその最良の0.05以内）、第23回（1枚のパッチを3枚以上の土台に重ねると損）、N3d（第2層は不採用）、N7b（二枚被覆）。
   - シャッター木の致命傷: 色のない目隠しはなく、隠すことは自分の色で塗ることと同じ。全部穴の紙は見えないので動かせない。
9. 【試行済み】ランダムな穴あき紙＋探索（ブラインド、貪欲にはがす、型紙の上書き）（blind-4#3, informed-8#2, blind-10#1, blind-10#3）
   - 該当するノード: N7a（32.01）、N7b（理想化しても約20）、N2f、ペアステンシル（17）。
10. 【試行済み】窓をブロックに分けた被覆符号（informed-5#2）。N2 で厳密に解いた（g=4 で 26.8）。
11. 【変種】まとめ直し専用の紙（補正層）（informed-9#2）。N3i（範囲塗り）と N7d（gap hunt #8）の変種。B1 で詳しく書く。
12. 【試行済み】ハミング距離の近い目標どうしで紙を共有（informed-7#2）。N5s で採用済み（−0.06〜−0.10）。
13. 【試行済み】どの紙も自分だけが見える窓を持つ（informed-7#3）。これは階段の構造そのもの（N3c）。
14. 【試行済み】最初の並び順の自由（informed-1#3）。第13回で0.01手未満と測った。戻す深さの選び方は実装済み（第24回）。
15. 【新規だが中身なし】表示の黒の数を32に保ちながら進む（blind-3#3）。途中の表示は採点されず（第59回）、得は0。

(B) 生き残った案

厳しく見ると、生き残りは2つだけで、どちらも天井がすでに測られている。3つ目は番外として、唯一「別物」の1番を机上の数え上げで確かめた結果を載せる。

B1. まとめ直し専用の紙（informed-9#2、N3i/N7d の変種）
- やさしい説明: 主の紙が色を持てない窓は1目標あたり約17あり、その半分は色が違う。今は1窓ずつ反転するか、たまたま色の合う紙を途中に差し込んで直している（範囲塗り。1回で約2.6窓）。案は、これをまとめて直す専用の紙を用意すること。
- 規則との照合:
  - 専用紙も深い窓に色を持つには、深い窓で待つしかない（階段の決まり）。差し込むと、その紙の色が深い側から続けて出る。
  - 目標の深い側の色はランダムなので、色の一致が続く長さは候補の紙の数の log2 で止まる。gap hunt #8 では、どの目標の紙でも使えるとした上限が8.2〜8.6窓で、今は7.4窓。
  - 色違いを穴で飛ばすには目標ごとの専用紙が要り、紙が足りない。
  - 大きな紙1枚の値打ちは約0.09手/注文（第50回）なので、専用紙を足すと既存の紙を減らす損が出る。
  - 結論として、致命傷ではないが天井が低い。
- 攻める項目: 覆われない窓の直し（約5手。そのうち範囲塗りが約1.3手）。
- 楽観的な見積もり: 最大 −0.3、現実的には −0.1 以下。浅い窓に使う同じ考えは N5x1（未着手。机上で最大 −0.075、現実的には −0.03）。
- 一番安い試し方: tools/gh_helper_run.py を今の 08v（浅い窓18）の設計で回し直し、上限8.2〜8.6窓が動いたかを見る。机上で数分。9窓以上に伸びていなければ打ち切る。

B2. 戻しの先延ばし・同じ土台を上に残す（informed-7#1、informed-8#1 の一部。N5g と第65回の変種）
- やさしい説明: 使い終わった紙をすぐ待機場所へ戻さず上に置いておき、次の注文で同じ紙が要ればそのまま使う（例: D∘A の次が E∘A なら A を使い回す）。
- 規則との照合:
  - 置いたままの紙も、いつかは必ず1手どかすことになる（notes_09 案1）。得が出るのは、次の注文でちょうど同じ紙が要るときだけ。
  - 次の目標は直前以外から一様に選ばれ、主の紙を共有する目標は255中2〜3個なので、その確率は約1%。
  - 今の計画は「置いたままの紙1枚 = 0.7手」の罰ですでに選んでいる。この罰を0にしても +0.047 にしかならず、0.55〜0.85 の間は平ら（第65回）。
- 攻める項目: 戻す（約2.7手）。
- 楽観的な見積もり: −0.03〜−0.05。
- 一番安い試し方: gh_meas の注文ごとの内訳（TRB 行）から、「次の注文の主の紙に、今の注文の主の紙が含まれる割合」を集計スクリプト1本で数える（数分）。2%未満なら打ち切る（見込みは約1%）。

B3（番外）. 順列の符号（1番のまとまり。informed-5 が「唯一の別物」と挙げた案）
- やさしい説明: m 枚の紙の上下の並びだけで表示を決め、256目標に別々の並びを割り当てる。注文ごとに並べ替える。
- 机上の数え上げ（これで止めを刺した）:
  - 並びを決めたあと、1つの窓の色の出方は紙の升の選び方で 2·3^m 通りしかない。256目標ぶんの色の列（256ビット）に合う確率は 2·3^m / 2^256。
  - 並びの割り当て方は (m!)^256 通り。
  - 解の数の期待値 (m!)^256 × (2·3^m/2^256)^64 が1を超えるのは m ≥ 19 のときだけ。m=8（blind-8#2）では約 2^−11600、8ビット立方体（blind-7#1）では約 2^−12400 で、不可能。
  - m=19 では余裕がないので、並びはほぼランダムになる。並べ替えの手数は m −（最長の増える部分列の長さ）≈ 19 − 2√19 ≈ 10.3。これに、全部の紙を見える状態に保つ手が加わる。
  - m をもっと増やすと、問題そのものの言い換えになり、階段の決まり（N5）に戻る。
- 攻める項目: 全部（出す・戻す・掘り出し・直しを並べ替えの手数1つにまとめる）。
- 楽観的な見積もり: 10手以上で、今と大差ない。1目標でも表せなければ注文ごとに384の罰。
- 試し方: 上の計算で済んでいる。実験は不要。

(C) 総評

60案はほぼすべて既存の枝（N1〜N7）に戻り、新規で生き残った案は0だった。誤り方は主に3つで、(1) 重ねを XOR や色のない目隠しとみなす、(2) 深く埋まった紙もすぐ動かせるとみなす、(3) 少ない紙の並びだけで256目標を出せるとみなす、だった。過去の AHC 風の型（キャッシュ、並べ替え、符号、階層）を当てても、この問題では階段の決まりと「目標の色はその目標を写した大きな紙からしか来ない」（第17回）に戻るので、地図の確認としては役立つが、時間は未着手・保留の小さな枝（N5x1、N5t）に使う方がよい。

## 全60案（原文、英語）

### [blind-1] Hole-keyed move-to-front cache (paper number = cache slot)
- きっかけ: Exploit the freedom of the initial order 0..K-1 and of which design gets which paper number.
- 仕組み: Use the 192 initial slots as a cache. Paper i is a full 64-cell target-like string with '.' holes at a chosen set of 'key' windows, so that when it is on top it reveals specific papers underneath at those windows. Papers 0..191 hold 192 of the 256 targets, arranged so that the stack prefix needed for a target is short. On an order for target t, find the paper whose key pattern exposes the needed papers, move the covering papers (each move is one take-out and reinsert, at any depth), and the display matches t. Hits cost a few moves. Misses (the 64 targets not in the deck) need a fallback, such as lifting the 32 mismatched windows one paper at a time.
- 勝てる理由: A single move can change every window a paper covers, not just one, so the cost depends on how many papers must be shuffled rather than on the Hamming distance between targets. Hits could cost 2 to 6 moves.
- 見積もり: Hit cost about 2 to 6 moves (about 3 to 4 papers reordered plus key lookup, which is free). Miss cost about 16 to 32 moves. Expected about 0.75 times 4 plus 0.25 times 24, roughly 9 moves. Main risks: visibility constraint (a paper must be visible at some window to be moved), and whether the 192-paper deck can cover enough prefixes.

### [blind-1] Gray-ladder of nested shutters (paper number = rank in a mask chain)
- きっかけ: Exploit the freedom of the initial order 0..K-1 and of which design gets which paper number.
- 仕組み: Design papers as a chain of nested masks: paper i is opaque white/black except that its hole set grows with i, so the stack acts as a thermometer or binary counter over windows. Each move reinserts one shutter, and consecutive states differ in one paper's position, so the walk over states is Gray-like. An order is served by walking from the current state to the target state, with Gray-code distance as the cost.
- 勝てる理由: The deck is a long, ordered reversible register. The stack carries over between orders, so the walk cost is the distance between consecutive targets only, and that could be small if target states are close in the chain.
- 見積もり: Cost about the number of shutters that change position between states. Random targets are far apart in a Gray ordering (about half the chain changes), so expected cost is about 40 to 90 moves. Likely fails: random targets make Gray distance large and a single chain cannot hold 256 random barcodes.

### [blind-1] Per-window swap pairs with bulk override papers (stack order as bits)
- きっかけ: Exploit the freedom of the initial order 0..K-1 and of which design gets which paper number.
- 仕組み: For each window j, use white and black single-cell papers W_j and B_j plus a cover paper C_j (3 papers per window, 192 total). The colour at j is set by whichever of W_j or B_j sits higher in the stack, provided C_j is below both. Flipping one window means swapping the relative order of one pair, which costs one move. Bulk papers (multi-cell stripes) can be added to flip many windows with a single move when the target differs in a run of cells.
- 勝てる理由: It is the baseline with an ordering trick, so it is easy to verify. Bulk papers could cut the cost when the target Hamming distance from the current display has long runs.
- 見積もり: Single-window fixes cost one move per differing window, about 32 for random targets. Bulk papers help only for runs, which are rare in random 32-of-64 barcodes, so the estimate stays near 20 to 30 moves. Likely fails to beat 12, since random targets have few long runs and the 3-paper-per-window budget leaves little room for bulk designs.

### [informed-1] Complement twin pairs (dual-rail sign code)
- きっかけ: Exploit the freedom of the initial order 0..K-1 and of which design gets which paper number.
- 仕組み: Give papers in pairs (p, q) with the same hole mask M and inverted colours on M (black where the other is white). The colour of every window in M is decided only by whether p is above q, so one move (lifting p under q or the reverse) flips the whole mask region at once, not one window. Use the initial numbering so paper 2i and 2i+1 are twins and the stack starts as a ladder of pairs. Choose the masks as a laminar (nested or disjoint) family over the 64 windows, so each window is decided by its smallest enclosing pair. Per order: compare the target with the current display region by region, and flip only the pairs whose region disagrees. Lifting a pair member to the top and parking it back is the same cost as today, but each move now covers a region rather than a window. Staircase rules still apply: each pair member must be exposed somewhere to stay movable.
- 勝てる理由: It attacks the fix-uncovered-windows term directly. A single move can correct up to a whole mask of windows, so the cost per order scales with the number of region boundaries that disagree, not with the number of wrong windows (about 17 today). Targets with long runs of equal bits benefit most.
- 見積もり: Random 32-ones targets have about 32 bit transitions, so a laminar family of depth 3 to 4 needs roughly 8 to 14 region flips, plus bring-up about 1.5 and put-back about 1 to 2. Total about 10 to 16. Probably no better than 12 unless the masks are optimized per target set (uncertain, and the search for masks may be expensive).

### [informed-1] Threshold ladder: prefix papers that toggle intervals
- きっかけ: Exploit the freedom of the initial order 0..K-1 and of which design gets which paper number.
- 仕組み: Design papers T_k (k = 1..63), where T_k is black on windows k..63 and hole elsewhere, plus a white companion for each. The display at window j is set by the highest-in-stack threshold paper among T_1..T_j. Moving one T_k changes one contiguous interval of windows, not one window. Initial numbering places them in a sorted ladder. Each order: find the boundaries of the target (its runs of equal bits) and move the threshold papers that create those boundaries. Papers are movable because each T_k is exposed at window k.
- 勝てる理由: Targets with few runs become very cheap, since one move can set a whole interval. It is the cleanest example of a single move having global effect along the window axis, which none of the currently tried designs exploit.
- 見積もり: A random 64-bit target with about 32 runs needs about 16 interval moves (each move creates or removes two boundaries), plus overhead. Estimated 16 to 20 moves/order, so likely worse than 12. Fails because the target set is random and dense in runs. Only worth keeping as a component for the few targets with long runs.

### [informed-1] Initial-order freedom is worth almost nothing (honest check of the provocation)
- きっかけ: Exploit the freedom of the initial order 0..K-1 and of which design gets which paper number.
- 仕組み: The score counts all moves over the whole run, with no free setup phase. The only effect of choosing which design sits at which initial depth is on the first order (where a target could be pre-built on the stack at a cost of 0 moves instead of about 32). Across 1024 orders, that saves at most about 32 moves total, or about 0.03 per order. Designing the initial stack to be a 'pre-sorted deck' gives nothing beyond that single order, because orders are random and the stack evolves immediately. The freedom becomes useful only if it is combined with a steady-state rule that recreates a good order after each use, such as inserting a used paper at a depth chosen from its design rather than its old slot.
- 勝てる理由: Not a win by itself. It is included to flag that the provocation's literal freedom is nearly zero value, and to point to the real lever: the rule for where a used paper is put back (depth chosen by design), which is part of the put-back term (about 2.7 moves per order).
- 見積もり: Setup gain about 0.03 per order. Steady-state gain depends on the put-back rule: if put-back can be made free for about 1 of the 2.7 papers, the total drops from about 12 to about 10.5. Uncertain and needs a design that keeps every waiting paper exposed.

### [blind-2] 補完ペア（半分穴の2枚組）で1つの目標を丸ごと表示する
- きっかけ: Use all-hole or almost-empty papers in a surprising way (spacers, lids, markers).
- 仕組み: 目標Tごとに2枚の紙を作る。紙Aは、Tの1の位置だけ黒、他は全部穴。紙Bは、Tの0の位置だけ白、他は全部穴。2枚を重ねると、どの窓でもAかBのどちらか一方が非穴なので、表示は必ずTと一致する。上段にこの対が1組あれば、順序に関係なく正しく表示される。次の目標に切り替えるときは、上段の対の2枚を取り出して底に送る(2手)。すると次の紙が露出し、それが次の対なら2手で表示が完成する。紙の並びを対の列にしておけば、順番に来る目標は2手で済む。
- 勝てる理由: 1組で64窓すべてを一度に決められるので、1枚の動きが多くの窓に効く。窓ごとに1手かける従来法(約32手)とは構造が違う。
- 見積もり: 次の対が並び順で隣にあるなら約2手。目標がランダムに飛ぶ場合は、目標の対を上段まで運ぶ必要がある。下の紙は上の対に全窓で隠れていて動かせないため、途中の対を全部動かす必要があり、平均で数十手になる見込み。主なコストは『目標の対を上げるための手数』。失敗の理由: 可視でない紙は取り出せないので、ランダムアクセスができない。

### [blind-2] ドミノ紙(2窓だけ着色)で2窓を同時に直す
- きっかけ: Use all-hole or almost-empty papers in a surprising way (spacers, lids, markers).
- 仕組み: 各紙は隣接する2窓だけ非穴で、その2窓に同じ色を塗る。他は全部穴。ある目標に向けて、誤っている窓が隣り合って同じ色を要求している場合、そのドミノを最上段に出すと2窓を同時に正せる。使わない紙は、取り出して底に送るだけで下の紙を露出させる。全紙は、初期の段に『どの窓をどの色にするか』の組み合わせで並べておく。
- 勝てる理由: 1手で2窓を直せるので、窓ごとに1手の従来法より半分に近づく可能性がある。単一セル紙より単純で、紙の役割が明確。
- 見積もり: 誤り窓は平均32個。ドミノで2窓同時に直せるのは、誤り窓が隣接し、かつ同じ色を要求する場合だけで、ランダムな目標ではその確率は低い。見込みは約25〜30手で、従来法からの改善はわずか。最も大きなコストは『隣接かつ同色の誤り窓が少ない』こと。失敗の理由: 2窓同時の効果が、ランダムな目標ではほとんど出ない。

### [blind-2] 全幅の単色紙を『一括リセット』に使う2段方式
- きっかけ: Use all-hole or almost-empty papers in a surprising way (spacers, lids, markers).
- 仕組み: 全64窓を覆う白紙と黒紙を用意する。全幅の白紙を最上段に出すと、1手で全窓が白になる(一括リセット)。その後、目標で黒の窓だけ、単一セル紙や半分穴の紙で黒にする。さらに、半分穴の紙を使えば、ある半分の窓だけ一括で決められる。穴だけの紙(全部穴)は、一度も可視にならず動かせないので、置き場としては役に立たないことに注意する。
- 勝てる理由: 1手で多数の窓が決まる点は、補完ペアと同じ発想。リセットのあとは、少数派の色だけ直せばよいので、手数が抑えられる見込み。
- 見積もり: リセット1手+少数派の窓数。目標は重みが32なので、少数派の窓数は平均約32で、単純な形では従来法とほぼ同じになる。半分穴の紙で一部を一括で決める工夫をしても、残りの窓の修正で約20手以上かかると見込む。主なコストは『少数派の窓の修正』。失敗の理由: 目標の重みが32で釣り合っているため、一括リセットが得をしにくい。

### [informed-2] 案1: 引き出し（ドロワー）型。待機紙の台紙を互いに素にし、本体紙の穴を引き出し窓に合わせる
- きっかけ: Use all-hole or almost-empty papers in a surprising way (spacers, lids, markers).
- 仕組み: 設計: 待機紙は、それぞれ色を塗る窓の集合（台紙）が互いに重ならない。本体紙は、待機紙の台紙に当たる窓を必ず穴にする（穴が『引き出しの取っ手の位置』になる）。ルール: 互いに素な紙は上下を入れ替えても表示が変わらないので、待機紙同士の順序を気にしなくてよい。各注文での動作: (1) 必要な本体紙を上に出す（1手）。(2) 本体紙が塗れない窓は、その窓の台紙を持つ待機紙が、どの深さにあっても必ず見えている（他の紙に覆われない）ので、そこから直接取り出せる（掘り起こし0手）。(3) 使い終わった紙は、本体紙の直下など決まった位置に戻すだけでよく、深さの判断が要らない（戻し1手/枚）。
- 勝てる理由: 現行の『掘り起こし約2.8手』と『戻し約2.7手』を、ほぼ0と1手/枚に下げられる可能性がある。階段状の順序制約を、互いに素という構造で消す発想。
- 見積もり: 出し 約1.5 + 戻し 約1.5 + 補正（本体紙が塗れない窓の修正、1窓1手で色が合うのは半分）約5 = 約8〜9手。主なリスク: 待機紙の台紙は窓ごとに固定されるので、同じ窓で黒と白の両方が必要な注文が増えると紙の数が 192 を超える。PLAUSIBLE（未検証、紙の数の収支を要確認）。

### [informed-2] 案2: 双子の紙（同じ窓集合に白と黒の2枚）を『順序だけで色を切り替えるスイッチ』にする
- きっかけ: Use all-hole or almost-empty papers in a surprising way (spacers, lids, markers).
- 仕組み: 設計: ある窓集合 A に対し、黒の紙 B_A と白の紙 W_A を、同じ台紙 A で作る（A の外側は全部穴）。A の色は、上にある方の紙で決まる。動作: A の色を変えたいときは、見えている上の紙を取り出して下に入れ直す（1手）。A の窓が上の別の紙に覆われていなければ、取り出しの掘り起こしも不要。主な補正（現行の『1窓ずつ直す』）を、窓集合単位の1手にまとめる。窓集合は、現行の補正で必要になる窓のまとまりに合わせて、2分木（64→32→16…の区間）で用意する。
- 勝てる理由: 補正（約5手）を、窓のまとまりごとの1手に圧縮できれば、1注文あたりの手数が大きく下がる可能性がある。紙を『色の値』ではなく『順序のビット』として使う点が、既存の手法と違う。
- 見積もり: 出し 約1.5 + 補正（まとまりの色を変える数）約2〜4 + 戻し 約1 = 約5〜7手が理想。ただし、区間の色が注文ごとにランダムに入れ替わるので、変えるべき区間は多くなりやすい。紙の数も、2分木の節の数の2倍（約2×窓数）が必要で、192枚に入らない可能性が高い。見込みは低い（FAILS likely）が、補正の仕組みとしては一番面白い。

### [informed-2] 案3: 使い終わった紙を『墓場』に送らず、最上段に戻す（最近使った順に並ぶキャッシュ）
- きっかけ: Use all-hole or almost-empty papers in a surprising way (spacers, lids, markers).
- 仕組み: 設計: 特別な紙は使わない。使い終わった本体紙は、深さ0（最上段）に戻す。動作: 紙を取り出す手数は、深さに関係なく1手（見えてさえいれば）なので、深さの選択は手数に効かない。ただし最上段に戻すと、その紙が下の待機紙を覆うので、待機紙が取り出せなくなる恐れがある。そこで、全部穴の紙を『蓋』として最上段に常に1枚置く案も考えたが、蓋は動かせず表示にも効かないので、深さの数え方を1つずらすだけ（ほぼ無効）。
- 勝てる理由: 戻しの判断（どこに戻すか）をなくせるので、戻し手数の『判断のコスト』は消える。残るのは1手/枚だけになる。
- 見積もり: 出し 約1.5 + 戻し 約1.5 + 掘り起こし（上に覆いかぶさった待機紙を取り除く）約3〜5 = 約6〜8手と見込むが、最上段に戻すと待機紙の見えている窓が減り、掘り起こしが増える。出題は一様ランダムなので、最近使った紙が再び使われる確率は 1/255 程度で、キャッシュ効果はほぼゼロ。見込みは低い（FAILS likely）。全部穴の紙は動かせず表示に効かないので、『蓋』や『目印』としての効果はない点も注意。

### [blind-3] 案1: 補色ペアの二層紙で T と ~T を往復する
- きっかけ: Treat each target and its complement (also weight 32) together; or exploit that every target has exactly 32 ones.
- 仕組み: 各ターゲット T に対して、紙A(T の1の位置だけ黒、残りは穴)と紙B(T の0の位置だけ白、残りは穴)の2枚を作り、A を B の上に重ねると T が表示される。補色 ~T を出すには、黒と白を入れ替えた別の2枚(A'=T の0の位置が黒、B'=T の1の位置が白)が必要になる。紙の枚数は 192 枚なので、二層ペアは最大 48 組ぶんしか作れない。そこで、表示したいターゲットごとに足りない紙だけを差し替えて再利用する。注文ごとの手順は、現在表示の上にある紙のうち不一致の窓だけを露出している紙を動かし、目的のペアを上に出すこと。補色は全32窓と全64窓の差が出るので、T と ~T の間を1手で移れるのは二層が揃っている場合に限られる。
- 勝てる理由: ターゲットは重み32なので、ある注文先 T' に対して現在の表示 T との不一致は平均32窓である。補色の関係を使うと、『全窓が反転する』遷移を一手で表せる可能性がある。二層が揃っていれば、一手で表示を T から ~T に変えられる。
- 見積もり: 紙の不足で差し替えが頻発すると、1注文あたり約8〜16手と見込む。主なコストは、(a)目的の二層が深い位置にあるため上の紙を何枚も動かす手数、(b)紙の枚数不足による再設計の手数。紙が 256 ターゲットを同時に収容できないため、実際には差し替えが支配的になる見込み。ほぼ失敗すると見る。

### [blind-3] 案2: 全面シートの積み重ねと深さによる回転(穴を使わない極端版)
- きっかけ: Treat each target and its complement (also weight 32) together; or exploit that every target has exactly 32 ones.
- 仕組み: 紙を穴のない全面シートにして、各紙に1つのターゲットを割り当てる。表示は一番上のシートの色そのものになる。目的のシートを上に出すには、その上にあるシートを一枚ずつ動かす必要がある。動かせるのは見えている紙だけなので、上にあるシートを順に、目的のシートの直下へ送り込むことになる。手数は目的のシートの深さに等しい。紙は 192 枚、ターゲットは 256 個なので、全部は収まらず、出現順に積み替える必要がある。
- 勝てる理由: 1注文あたりの表示の変化は1枚の紙の入れ替えだけで済む。直前のターゲットを次に使う場合も含めて、表示そのものは毎回完全に一致するので、不一致の窓による罰則(384点)は発生しない。
- 見積もり: 目的のシートの深さに比例し、ランダムな注文では平均で約 (積み高さの半分) 手、つまり 50 手以上になると見込む。穴がない以上、深い紙は一切見えないので、1手で得られる情報量が小さい。ほぼ失敗すると見る。

### [blind-3] 案3: 重み32の不変量を使い、1手ごとに表示の黒の数を保つ(バランス入れ替え紙)
- きっかけ: Treat each target and its complement (also weight 32) together; or exploit that every target has exactly 32 ones.
- 仕組み: すべてのターゲットは黒が32個なので、表示の黒の数は常に32に保つ設計にする。各紙の見える範囲を、表示が黒から白へ変わる窓と白から黒へ変わる窓が同数になるように作る(例: 見える窓が16個ずつ)。1手で紙を動かすと、その紙が見えていた窓の色が次の層の色に変わる。黒が増える窓と減る窓が釣り合う紙だけを選べば、黒の数は32のまま保たれ、途中経過が有効な形(重み32)を保ったまま目的へ近づける。一方、窓の集合の分割を固定して、各注文を『その分割上の入れ替え』として扱う方法も考えられる。
- 勝てる理由: 途中の状態を『重み32の文字列』に限定すると、探索の候補数が大きく減る。また、1手で見える窓の色を複数同時に変えられるので、窓単位の手数(約32)より少ない手数になる可能性がある。
- 見積もり: 不一致の窓32個を、1手あたり平均で2〜4窓ずつ直すと見て、約8〜16手と見込む。主なコストは、(a)釣り合う紙を選ぶための余分な手、(b)釣り合いを崩さずに目的の窓を直せない場合の迂回。窓の色の釣り合いを保つことを強く求めると、迂回が増えて効果が薄れる恐れがある。

### [informed-3] 補集合の半分ずつ紙（1の位置だけ塗る紙＋白い床）
- きっかけ: Treat each target and its complement (also weight 32) together; or exploit that every target has exactly 32 ones.
- 仕組み: 用語: 「ホール」は透明で下が見える穴。ある目標Tの1の位置集合をO_T、0の位置集合をZ_Tとする。紙a_Tは「O_Tの窓だけ黒、残りはホール」、床は全窓が白の共有紙1枚。a_Tを床の上に置けばTが表示される（Z_Tは床の白が見える）。ここで補集合の観点を使う: T と ~T は O と Z が入れ替わるだけなので、a_T と「Z_T だけ黒」の紙 b_T の二枚で T と ~T の両方を、どちらを上にするかで切り替えられる（上の紙を底へ動かす1手で切替）。注意: 256目標に対し紙は192枚しかないため、少なくとも64目標は紙を共有する必要があり、ここが最大の制約。各注文の手順は、目標の紙を最上段へ持ち上げ（約1手）、既存の紙を底へ戻す（1手/枚）。床が共有なので補修（窓ごとの修正）は原理的に不要。
- 勝てる理由: 現行の『補修約5手』を丸ごと消せる可能性がある。紙1枚で窓全体が決まるので、列ごとの微調整が要らない。補集合のペアを一手で入れ替えられるなら、ペアになる注文が来た時だけ1手で済む。
- 見積もり: 持ち上げ約1.5 + 戻し約1〜2 + 掘り起こし（目標の紙が床の上にない場合）。掘り起こしが支配項になり、ランダム順では約8〜15手と見込む。紙の共有の仕方次第。掘り起こしを抑える設計が無ければ現行(約12)を超えない見込みが高い。

### [informed-3] 交わらない紙は順番を入れ替えても表示が変わらない（可換パッチ）
- きっかけ: Treat each target and its complement (also weight 32) together; or exploit that every target has exactly 32 ones.
- 仕組み: 用語: 「可換」は順番を入れ替えても結果が同じこと。2枚の紙の色のある窓（台紙）が互いに重ならなければ（台紙が交わらなければ）、どちらが上でも表示は同じ。つまり『置く順番の制約』が要らず、どの紙も必ず何窓かで見えるので取り出し不能（表に出ていない紙は動かせない）の問題も起きない。設計: 各窓に『その窓を担当する紙の群』を作り、群内の紙同士の台紙は交わらないように分割する。同じ窓に対する候補色の紙は、ホールで互いに排他的にする（紙Aが白を出す窓では紙Bはホール）。目標を変えるには、各窓の担当紙の中から正しい色を出す紙を選んで上に出す、という分解になる。
- 勝てる理由: 現行の『階段状の置き場』（待機紙を窓の順に積む制約）と『掘り起こし』の両方を無くせる可能性がある。掘り起こし約2.8手と戻し約2.7手が消えれば大きい。
- 見積もり: 各窓の担当紙を最上段へ出す手が窓数ぶん。担当が1枚ずつならおおよそ『違う窓の数』≒32手に戻る。担当を大きな紙（複数窓をまとめて担当）にするとホールの排他制約で紙の数が足りなくなる。現時点の見込みは20〜30手で、現行より悪い可能性が高い。

### [informed-3] 手数の情報量の下限から逆算する『深さを番地にする』方式
- きっかけ: Treat each target and its complement (also weight 32) together; or exploit that every target has exactly 32 ones.
- 仕組み: 用語: 「番地」は、紙を入れる深さの数字で目標を指し示すこと。1手で選べる情報は『どの紙を取るか（約7.6ビット）』と『どの深さに入れるか（約7.6ビット）』で、約15ビット。注文1つは約8ビット（255通り）なので、理屈の上では1手に近い手数で足りる。設計: 紙の集合を『二つ組の深さ番号』で索引付けし、目標の番号を、紙を取り出して入れる深さの列（2〜3手分）として表す。表示は、その列を実行した後の最上段の組み合わせで決まるように紙を作る。例えば、最上段の数枚を『目標ごとに変わる小さな合成』にして、深さの列で合成の順番を変える。
- 勝てる理由: 現行の『一手で紙を持ち上げる』発想の外側にある。理論的な下限が低く、補修・掘り起こし・戻しを全部まとめて一つの置換操作として扱える可能性がある。
- 見積もり: 理論の下限は1〜3手程度。ただし、列の実行後に表示が目標と一致する紙配置を全目標分作るのが難しく、設計が見つからなければ実質的には現行より悪くなる。見積もりは根拠が弱く、紙の配置を探索する小さな実験で先に確かめる必要がある。

### [blind-4] Complementary switch pairs (2-way toggles over fixed masks)
- きっかけ: Think of the stack as a permutation you edit with insert moves; borrow ideas from sorting networks, move-to-front lists, or self-organising lists.
- 仕組み: Use 96 pairs (A_i, B_i) of papers. A_i has holes on a mask H_i and solid colours elsewhere. B_i is solid on H_i and holes elsewhere, so each pair covers all 64 windows once. Keeping each pair's top paper in one of two states gives a switch per mask. Each window's colour comes from whichever pair layer on top covers it. Flipping a switch is one move (pull the visible paper and reinsert it under its partner), and it changes every window in H_i at once. Per order, pick the switch set whose XOR effect turns the current display into the target. The masks H_i are chosen so the 256 targets are sparse in switch space.
- 勝てる理由: One move can change up to |H_i| windows, so it beats the 32-move Hamming-distance floor of the baseline if the masks are large and well chosen. The design fits the basis-of-masks view from the provocation.
- 見積もり: About 8 to 16. Main cost terms: number of switches needed (roughly the number of mask-basis elements needed to express a 32-one target, which is high for random targets) plus repair moves when a switch's partner is buried. Likely failure: random 32-one targets are dense in any small mask basis, so the count stays near 16 to 24 and the scheme may not beat the baseline by much.

### [blind-4] Move-to-front deck of solid papers (self-organising list)
- きっかけ: Think of the stack as a permutation you edit with insert moves; borrow ideas from sorting networks, move-to-front lists, or self-organising lists.
- 仕組み: Use 192 solid full-width papers, each showing one of 192 of the 256 targets. Only the top paper is visible, so the only legal move is to take the top paper and reinsert it at some depth. To surface the paper for target t at depth p, pop the p papers above it and push each one just under t. After serving t, leave it at the top. The orders are uniform random with no locality, so move-to-front gains nothing from recency. The 64 targets without a paper need a fallback, such as a two-paper composition.
- 勝てる理由: It is simple and needs no hole design. The stack carries over between orders, so the cost is only the rotation work, and it could be bounded with a clever insertion depth.
- 見積もり: About 48 to 96 (the expected depth of the target paper under uniform access, about K/2). Likely failure: the uniform access pattern defeats self-organising-list heuristics, and the cost is far above 12. Included as a contrast case, not a candidate.

### [blind-4] Greedy layer peeling with large-coverage top layer (cost counts moves, not windows)
- きっかけ: Think of the stack as a permutation you edit with insert moves; borrow ideas from sorting networks, move-to-front lists, or self-organising lists.
- 仕組み: Each paper is designed to be visible on as many windows as possible at the moment it is moved. Papers are half-hole, half-solid, and stacked in layers so that each layer's visible set is a large block of windows. Per order, pick the single move (out of all visible papers) that fixes the most mismatched windows at once. Repeat greedily until the display matches. Reinsertion depth is chosen so the revealed layer matches the target on its windows and the moved paper stays hidden under later layers.
- 勝てる理由: The score counts moves rather than changed windows. If a move reliably fixes a block of 10 or more windows, the 32-window mismatch falls to a few moves. The information-theoretic floor is far below 12 (about 8 bits per order against roughly 15 bits per move), so the structure, not the information, is the bottleneck.
- 見積もり: About 6 to 12 if the layers have large coherent blocks. Main cost terms: mismatches that are scattered across windows (random targets are not block-structured), and burying moves that spoil already-correct windows. Likely failure: randomly scattered 32-one targets have little block structure, so greedy peeling degenerates toward one move per mismatched window.

### [informed-4] 案1: 先頭へ移動する並べ替え（MTF、自己組織化リスト）＋影の少ない紙
- きっかけ: Think of the stack as a permutation you edit with insert moves; borrow ideas from sorting networks, move-to-front lists, or self-organising lists.
- 仕組み: 各ターゲットの紙を、そのターゲットを出した後に必ずスタックの一番上へ戻す（move-to-front）。紙は『見せたい窓以外は穴』にして、下の紙を隠す範囲（影）を小さくする。注文のたびに、必要な紙が影に隠れている分だけ上の紙を退避させ（1枚1手）、最後に目的の紙を上へ出す。ターゲットは一様ランダムで直前と同じものは出ないので、最近使ったものを上に置く効果（局所性）はほぼ無い。
- 勝てる理由: 過去に出したものの頭出しが速くなる作用が期待できる。戻し作業（putting back）が要らなくなるので、戻しコスト約2.7手を丸ごと削れる可能性がある。
- 見積もり: 見込み: 頭出し（上の紙の退避）が主なコスト。一様ランダムなので、目的の紙の深さは平均でスタック全体の約半分になり得る。影が小さい設計でも数手〜十数手と見込み、現行の12手を上回りそう。失敗の理由: 一様ランダムの要求ではMTFの利点（局所性）が出ない。ただし、紙同士の影の重なりを減らせれば検証の価値はある。

### [informed-4] 案2: 紙の集合から『順番つきの小さな組』を選ぶ（置換を符号とみなす）
- きっかけ: Think of the stack as a permutation you edit with insert moves; borrow ideas from sorting networks, move-to-front lists, or self-organising lists.
- 仕組み: 紙を『ランダムな模様を半分の窓に持ち、残りは穴』の両色シートにする。窓ごとに、その窓を覆う紙が複数ある状態を作る。ターゲットは『各窓で、どの紙が一番上に来るか』の組として表す。1手は1枚の紙を任意の深さへ入れるだけなので、目的の組を作るのに必要な移動は『順番つきの小さな集合を先頭に揃える』問題になる。ターゲットごとに、先頭側に出すべき紙の組を事前に設計しておき、その組を取り出して並べ直す。
- 勝てる理由: 1手で多数の窓を同時に直せる（現行の『窓ごとに直す』より効率が良い）。また、残りの紙を埋める作業（staircase）が不要になる可能性がある。紙が多く重なるので、1手ごとの情報量が大きい（1手あたり約14.6ビット、目標は約8ビット）。
- 見積もり: 見込み: 目的の組の大きさ（約4〜8枚）＋並べ直し（約2〜4手）で約6〜12手。設計（どの紙をどこに置くか）が難しく、紙同士の影が増えると戻しと掘りのコストが再び出る。手計算の見積もりに基づくので、実機での確認が必要。

### [informed-4] 案3: 窓をまたぐ『二段スタック』（一時置き場を決まった深さに固定）
- きっかけ: Think of the stack as a permutation you edit with insert moves; borrow ideas from sorting networks, move-to-front lists, or self-organising lists.
- 仕組み: スタックを二段に分ける。上段は『今の注文で使う紙』だけ、下段は『次に使う可能性のある紙』を置く。下段の順番は『次の注文の候補ごとに並べ直す』ことをせず、直前のターゲットの紙を必ず上段へ戻す。こうすると、掘り（digging）で出てくる紙は必ず上段から出るので、掘るべき深さが常に一定になる。 窓ごとの待機スタックは深さを揃えるため、先頭から k 枚目の紙を毎回同じ深さに固定する。
- 勝てる理由: 掘りのコスト（約2.8手）を、深さが一定であることを利用して減らせる。待機スタックの管理を単純化でき、staircase制約の設計を緩められる可能性がある。
- 見積もり: 見込み: 掘りを約1〜1.5手、戻しを約2手、頭出しを約1.5手。合計約5〜6手に収まれば現行より良い。欠点: 下段の紙が上段へ上がるたびに窓の色が変わるので、正しさを保つための修正（固定窓の補修）が増える可能性がある。現時点では、上段と下段の紙の影が干渉しないことの確認が必要。

### [blind-5] 能動紙の並べ替え（上位m枚の順列だけで目標を表す）
- きっかけ: Coding theory / combinatorics: design papers like a code so that ANY target is a short combination of a few papers.
- 仕組み: 目標はすべて事前に分かっているので、上から m 枚（例: m=12〜16）だけを「能動紙」として並べ、その順列で表示を決める。各窓 j について、j を覆う能動紙のうち先に見える（上にある）紙の色が j の色になるように紙の色とホールを設計する。残りの 176 枚以上は能動紙の下に隠れ、ずっと動かない。1 注文ごとに、現在の順列から目標に対応する順列への並べ替えを、紙 1 枚を抜いて任意の深さに入れ直す操作で行う。コストは「m − 最長増加部分列の長さ」で、ランダムな順列なら平均で数手。
- 勝てる理由: 全体の並べ替えは隠れ紙に触れずに済み、動かせるのは m 枚だけなので、1 注文の手数は m に比例する小さな値に抑えられる。目標ごとに順列を決める設計なので、窓ごとの 1 手補正（約 32 手）より原理的に少ない。
- 見積もり: 並べ替え手数 ≈ m − LIS(平均で m − 2√m 程度)。m=12 なら約 5〜8 手。ただし、256 個のランダムな目標を m 枚の順列だけで実現できるかが最大の問題。窓ごとの「どちらが上か」の制約が互いに矛盾すると（有向閉路が出ると）実現できず、その場合は 384 手の失敗ペナルティが全体を壊す。m を増やすと実現しやすくなるが、並べ替え手数も増える。

### [blind-5] 2 枚 1 組の上下関係反転（窓ごとの勝敗ペア）
- きっかけ: Coding theory / combinatorics: design papers like a code so that ANY target is a short combination of a few papers.
- 仕組み: 各窓 j に白の 1 マス紙 W_j と黒の 1 マス紙 B_j を置く（ホールで他の窓は覆わない）。j の色は「W_j と B_j のうち上にある方」で決まる。目標と違う窓では、上にある方を抜いて下側に入れ直し、上下を反転させる。複数の窓で同じ紙の向きを反転させたい場合は、同じ色の紙が連続して並ぶように束ねて、1 手で複数の窓を同時に反転させる。
- 勝てる理由: 1 手で複数窓を同時に反転できれば、差分が連続した区間に集まっている目標では手数が減る。構造が単純で、実装と検証が容易。
- 見積もり: 反転が必要な窓は平均 32 個（ランダムな差分）。差分は連続区間になりにくく、区間の数は平均約 16。1 区間 1 手と見積もると 約 16〜20 手で、窓ごとの基準（約 32 手）よりは改善するが、12 手は下回りにくい。同じ紙が複数の窓を覆うと上下関係が連動して制御が難しくなる。本案は勝ち筋が弱く、失敗しやすい。

### [blind-5] 先勝ちの決定リスト（ホールを消去マーク、上からの判定列として符号化）
- きっかけ: Coding theory / combinatorics: design papers like a code so that ANY target is a short combination of a few papers.
- 仕組み: 紙をスタック上で「決定リスト」として使う。上の紙ほど先に判定され、ホールの窓は次の紙に判定を回す。目標の 64 ビットを、紙の列が作る決定木の葉として表す。注文のたびに、現在の判定経路と目標の判定経路が分岐する深さだけ、上の紙を抜いて入れ直す。ペア紙の中身を変えずに、判定の順番だけで分岐を切り替える。
- 勝てる理由: 符号理論のような線形結合（XOR）は、紙の重ね合わせ（上が勝つ）では直接実現できない。その代わりに、上から順に判定する決定リストとして符号を作れば、ホールが消去記号の役割を果たす。判定経路の共通部分が長い目標同士では、移動が少なくて済む。
- 見積もり: 分岐の深さの平均 × 1 手。目標同士の判定経路が早く分かれるように設計すれば約 6〜10 手が期待できる。ただし、重ね合わせは XOR を表せないため、符号の表現力は決定リストの大きさに縛られる。256 個の目標を一様に分岐させる設計が見つからなければ、結局 1 注文あたりの手数は窓ごとの基準に近づく。

### [informed-5] 案1: 紙の『重ね順』そのものを符号にする（順列符号）
- きっかけ: Coding theory / combinatorics: design papers like a code so that ANY target is a short combination of a few papers.
- 仕組み: 紙は m 枚だけ用意し、各紙の穴の位置と色は固定する。変えるのは重ね順だけ。窓 j の色は『その窓で穴でない紙のうち、スタック上で最も上にあるもの』の色で決まる。そこで 256 個の目標それぞれに、m 枚の並び順（m! 通りのうち 256 通り）を1対1で割り当てる。注文が来たら、今の並びから目標の並びへ『紙を1枚抜いて好きな深さに入れる』操作を重ねる。1手で任意の位置に動かせるので、必要な手数は並び同士の『抜き差し距離』（m − 最長増加部分列の長さ）に近い。例えば m=10 なら平均 4〜5 手の見込み。

各注文での動き: 目標の並びを読み出し、差分の紙だけ抜き差しする。穴の形は固定なので『戻す』『掘る』『窓の修正』がほぼ発生しない。

リスク（重要）: 窓 j の色は『S_j（穴でない紙の集合）の中で最初の紙』の色しか取れないため、列（256 個の目標の j 番目のビット）は高々 |S_j| 個のクラスで定数でなければならない。目標がランダムだと情報量が足りず、m が小さい案は成立しない見込みが強い。成立しうるのは m を数十に増やし、SAT/ILP で部分問題（例: 8 窓×16 目標）から検証した場合のみ。これは検証に値する唯一の『本当に別物』の案。
- 勝てる理由: 現行の『紙を持ち上げる・戻す・掘る』という3つのコストを、順列の抜き差し回数という1つの指標に置き換える。成立すれば 1 注文あたり 4〜6 手で、現行の 12.1 手を大きく下回る。
- 見積もり: 抜き差し 約4〜6 手（m=10 程度の順列距離）。窓修正・戻し・掘りはほぼゼロ。ただし成立性が未確認のため、現時点の見込みは『不成立の可能性が高い』。

### [informed-5] 案2: 窓をブロックに分け、ブロックごとに『被覆符号』で1手切替する
- きっかけ: Coding theory / combinatorics: design papers like a code so that ANY target is a short combination of a few papers.
- 仕組み: 64 窓を 8 ブロック（各 8 窓）に分ける。各ブロックに、8 ビットのパターンを L 通り（例 L=16）持つ『候補パターン』の集合（符号語）を用意する。各符号語は、そのブロックだけに色を出す紙の重ね順で表す。目標の各ブロックは、少なくとも1つの符号語から Hamming 距離 r 以内に入るように（被覆符号）選ぶ。注文ごとに、各ブロックで符号語を切り替え、残った差（最大 r ビット）を小さな紙で直す。

各注文での動き: 8 ブロックそれぞれで、候補を選び直す（紙の順序の切替）。残った差は窓単位の修正で埋める。

リスク: 符号語の切替が『1手』で済むのは 2 候補の場合だけ。16 候補なら 4 ビット分の並べ替えが必要になり、1ブロックあたり数手かかる。また 8 ブロック全部が毎回変わるため、切替だけで 8 手以上かかる。現行の『窓の修正 約5手』を別の形で払うだけになる見込み。
- 勝てる理由: 現行の『窓の修正』（約5手）を、ブロック単位の符号化によって一括の切替に置き換える。切替が安く、残差が少なければ修正費を大きく削れる。
- 見積もり: ブロック切替 約8〜12 手（L=16 のとき）＋残差修正 約2〜3 手。合計 10〜15 手で、現行の 12.1 手と同程度か悪化。候補数を 2 に絞ると切替は 1 手ずつになるが、被覆半径が大きくなり修正が増える。トレードオフで、単独では勝ちにくい。

### [informed-5] 案3: 線形符号（XOR）による差分トグル（不成立の見込みを数式で示す案）
- きっかけ: Coding theory / combinatorics: design papers like a code so that ANY target is a short combination of a few papers.
- 仕組み: 紙を 2 枚 1 組にし、同じ窓マスクに互いに反転した色を塗る。組の上下を入れ替える 1 手で、マスク内の全窓の色が反転する。k 組を用意すると、表示は『基準パターン ⊕ 選ばれたマスクの総和』となり、2^k 通りの表示は GF(2)^64 の線形符号（次元 k）になる。注文ごとに必要な手数は、今と次の選択ベクトルの差（約 k/2 手）。目標は線形符号の近くにあれば、残った差を窓修正で埋める。

各注文での動き: 選択ベクトルの差分だけ組を反転させ、残りを修正する。

不成立の数式: ランダムな [64,k] 線形符号の被覆半径 r は、2^k · V(r) ≈ 2^64 を満たす。k=8 では r が 25 程度に達し修正が多すぎる。k=20 にすると r ≈ 13、反転数 ≈ 10 で、合計 20 手以上。どの k でも、反転数と修正数の和は 20 を下回らない。ランダムな目標は線形構造を持たないため、この案は現行の『疎な窓だけ色を塗る』方式に負ける。ただし、現行の窓修正の一部（中盤の 46 窓）だけに線形トグルを使う混合案なら、検討の余地がある。
- 勝てる理由: 線形符号の構造で、1 手で多数の窓をまとめて切り替えられる。もし目標の集合が線形符号の近くに収まるなら、窓修正費を大きく削れる。
- 見積もり: 反転 約 k/2 手（k=8 で 4、k=20 で 10）＋被覆半径の修正 約 r 手。合計 20 手以上と見込み、現行より悪い。混合案として中盤の窓だけに使う場合は、窓修正の約 5 手を一部だけ置き換える程度。

### [blind-6] 案1: シャッター束（窓の群ごとに遮蔽板を用意する）
- きっかけ: One move hides or reveals many windows at once: find structures where a single insertion switches a whole group of papers on or off.
- 仕組み: 64窓を g 窓ずつの群に分け、群ごとに「その群を全部白で覆う板」と「全部黒で覆う板」を置く。板は群の窓だけ不透明で、他は穴。どちらの板を上に出すかで群の色が決まる。色を変えるには、今見えている板を一手で下へ入れ、反対色の板を上に出す。1手で群全体が切り替わるので、群の中の全窓が同時に変わる。構成は群数 x 2 枚の板で、192枚に収まるよう g を決める（g=2 なら 32群 x 2 = 64枚、余った板は差し替え用）。
- 勝てる理由: 一手で多数の窓を同時に切り替えられる、という着想そのもの。群内の色が揃っていれば、群が1手で済む。
- 見積もり: ランダムな目標同士は、ハミング距離がおよそ32になる（重み32の2本の列の差）。群内の色が揃う確率は低いため、変わる群は窓数に近い数になる。g=2 で約 24 手、g を大きくしても群内の色が揃わず、ほぼ窓単位の旗替えと同じ。想定 24〜32 手/注文。ランダムな目標では、群単位の切り替えは利かず、ほぼ失敗（ベースライン約32手から大きく改善しない）。

### [blind-6] 案2: 回転盤（山札全体を巡回させ、目標を巡回上の位置として持つ）
- きっかけ: One move hides or reveals many windows at once: find structures where a single insertion switches a whole group of papers on or off.
- 仕組み: 192枚を一つの巡回列として並べる。一手は「一番上の板を取り、一番下へ入れる」で、盤面は山札の窓位置をずらしたものに変わる。256個の目標を、隣り合う状態が一手で移る巡回列に並べられれば、目標へは巡回上の距離だけ手を回せばよい。
- 勝てる理由: 1手で盤面全体が一斉に変わる。同じ列を回すだけで状態を移せるので、板の位置を個別に管理する必要がない。
- 見積もり: 目標は巡回上で一様に散らばるので、平均距離は巡回長の約半分。256状態を一手ずつの列に並べるのは、ランダムな目標では不可能に近い。平均で 60〜100 手/注文と見積もる。遠回りになるため、この案は失敗しやすい。

### [blind-6] 案3: 二枚重ねの合成（目標を上下2枚の板の穴の組み合わせで表す）
- きっかけ: One move hides or reveals many windows at once: find structures where a single insertion switches a whole group of papers on or off.
- 仕組み: 各目標を「上の板 A の不透明部分」と「下の板 B が見える部分」に分ける。A の穴の位置に B の色が見える。板はあらかじめ、多くの目標で共有できるように作る（例: 同じ色の塊を持つ板を複数の目標で使い回す）。注文ごとに必要な板を上へ持ち上げ、穴の位置を合わせて重ねる。
- 勝てる理由: 一枚の板が窓の半分以上を一度に決められるので、目標ごとの切り替えは数枚の板を動かすだけで済む可能性がある。
- 見積もり: 板の出し入れは、目標ごとに 2〜3 枚。板が山の深い位置にあると、上へ持ち上げるために、上にある板を先に出す必要があり、その手数が深さに比例する。板が見えている必要がある制約もあるため、目標の共有が多く取れれば 4〜10 手、取れなければ 20〜30 手。共有の度合いに強く依存し、256目標の共有構造を作れるかどうかが勝負。

### [informed-6] 二分割シャッター木（1回の抜き差しで32窓をまとめて切り替える）
- きっかけ: One move hides or reveals many windows at once: find structures where a single insertion switches a whole group of papers on or off.
- 仕組み: 用語: 「シャッター」＝穴（hole）が多く、上に置くと下の紙を隠したり見せたりする紙。設計: 窓を半分ずつ再帰的に分ける二分木を作り、各節に『その半分だけ穴』のシャッターを置く（深さ1に1枚、深さ2に2枚…、計63枚程度）。葉（8窓の区間）ごとに色パターン紙を1〜2枚置く。1命令の流れ: 目標の各葉について必要なパターンを持つ紙を上に出し、シャッターの上下を入れ替えて『どの葉の紙が見えるか』を決める。1手で32窓（節の半分）の見える紙が丸ごと変わるため、大きな塊の切替えが1手で済む。戻すのは葉紙だけで、シャッターは固定位置に留める。
- 勝てる理由: 『隠す・見せる』を1手で大量の窓に効かせられるので、今の手法で一番高くつく『未カバー窓の修正（約5手）』を、節単位の切替えに置き換えられる可能性がある。シャッターは何度も使い回せ、戻し作業（約2.7手）が減る。
- 見積もり: 葉パターンの取り出し約2〜3手＋シャッター切替え約2〜3手＋戻し約2手で合計約6〜9手と見積もる。ただし葉パターンが32ビットのランダムな組合せを表す必要があり、葉の種類が足りないと葉の作り直しが増える。成功確率は低め（葉紙の数と256目標の対応が最大の壁）。

### [informed-6] 補完ペアの『反転スイッチ』（1手で窓の群れの色を白黒反転）
- きっかけ: One move hides or reveals many windows at once: find structures where a single insertion switches a whole group of papers on or off.
- 仕組み: 用語: 補完ペア＝同じ窓群Gに対し、一方は黒・もう一方は白を置き、Gの外は穴にした2枚組。上から見える方が色を決めるので、2枚の上下を入れ替える1手でGの色が白⇔黒に反転する。窓群は8〜16窓の固定ブロックを複数持ち、各ブロックにペアを1組置く。1命令では、目標と現在表示が食い違うブロックだけを反転する。食い違いは平均でおよそ半分のブロックに出るため、ブロック数を小さくすると反転手数は減る。
- 勝てる理由: 色の反転を1手で一括できるので、目標ごとに窓を1つずつ直す（従来の『未カバー窓の修正』）より、ブロック単位の修正が安くなる。ブロックごとに状態が2値で、表示の差分が反転の候補として明確に分かる。
- 見積もり: 食い違いブロック数（8ブロック構成なら平均約4）＋その後の目標紙の出し入れ約2〜3手で約6〜7手。ただし『前の目標との差分』は均一ランダムの256目標からなるので、差分の期待値は32窓前後のままで、ブロック数を減らすと各ブロックの形が目標に合わなくなる。ブロックを細かくすると反転の回数が増え、粗くすると補正用の紙が必要になる。失敗しやすいのは、ブロック境界で目標の形が合わないケース。

### [informed-6] 『九連環』型の入れ子シャッター（前の目標の紙を次の目標の仕切りに再利用する）
- きっかけ: One move hides or reveals many windows at once: find structures where a single insertion switches a whole group of papers on or off.
- 仕組み: 用語: 入れ子＝紙を上から順に『外側の紙が穴の部分だけ内側の紙が見える』ように重ねた構造。設計: 目標ごとに使う紙の順番をあらかじめ決め、1枚を抜き差しするとその下の紙群の見え方が連鎖的に変わるようにする（紙Aを抜くと紙Bが見え、紙Bの穴の位置で紙Cが見える…）。命令ごとに、現在の入れ子の状態から目標の入れ子の状態へ、隣接する抜き差しを少数回だけ行う。つまり『前の目標の紙』の一部が次の目標の仕切りになる。
- 勝てる理由: 紙を抜いて戻す作業（戻し約2.7手）を、次の目標の仕切りとして再利用することで減らせる。AHC067の九連環の考え方を窓の表示に応用する方向で、『抜いた紙を戻す』という費用項目を直接狙う。
- 見積もり: 入れ子の状態遷移が隣接1手ずつ（距離が小さい目標の並びなら）約4〜6手と見込む。ただし目標は一様ランダムで次の目標が予測できないため、遷移距離は平均でもかなり大きくなりやすい。入れ子の全状態数を目標数（256）より多く用意できないと、どの目標の並びでも距離が大きくなり、現状（約12手）を超えるおそれがある。

### [blind-7] 案1: 八次元の立方体歩行（状態をビット列で持つ）
- きっかけ: Exploit the fact that the next order is never the current one, and that 1024 orders over 256 targets means each target is requested ~4 times.
- 仕組み: 256個の目標を、8個の「切替紙」の上下位置（各紙が上か下か＝1ビット）で表される256状態に1対1で割り当てる。紙を1枚動かすと状態のビットが1つ反転するので、1回の移動で隣の状態に移る。目標Tの状態をs(T)とすると、次の注文への移動数は2つの状態のハミング距離で、8ビットなら期待値は約4手。各窓jの色は「切替紙のビットの関数」として、上にある紙の優先順位（決定リスト）で作る。割り当て s() は、各窓の列が単純な関数（リテラル1個など）になるように探索して決める。
- 勝てる理由: ランダムな目標ならハミング距離の期待値は約4で、12手/注文の目安を大きく下回る可能性がある。移動が状態を『1ビット反転』だけにできれば、注文ごとのコストは状態空間の次元数にほぼ比例する。
- 見積もり: 理想は約4手（ハミング距離の平均）。ただし現実には、全64窓の列を単純な関数にする割り当てが見つかるかが最大の関門。見つからなければ列ごとに紙を追加する必要があり、紙は192枚しかないので失敗する可能性が高い。見込み: 割り当てが作れれば4〜6手、作れなければ破綻。

### [blind-7] 案2: 鍵紙（目標ごとの専用紙）と穴のはしご
- きっかけ: Exploit the fact that the next order is never the current one, and that 1024 orders over 256 targets means each target is requested ~4 times.
- 仕組み: 192枚の紙のうち一部を、特定の目標Tの色を全面に持つ『鍵紙』として設計する。各鍵紙には、下の紙が見えるように穴をあけて、取り出しやすくする（『はしご』）。注文Tが来たら、その鍵紙を最上位へ移動する（1〜2手）。鍵紙が無い目標（256 − 紙の枚数の残り分）は、従来型の窓ごとの白黒紙で数手かけて作る。使い終わった鍵紙は底へ戻さず、次の注文のための準備に使う。
- 勝てる理由: 各目標が約4回ずつ出るという前提を、鍵紙が直接使う。鍵紙で処理できた注文は1〜2手で済むため、平均が12手を下回る可能性がある。
- 見積もり: 鍵紙が使える割合を仮に75%とすると、約0.75×2 + 0.25×32 ≈ 9.5手。ただし、鍵紙を取り出すために上にある紙を片付ける手間や、アクセス制約（見えていない紙は動かせない）による追加コストが数手上乗せされる見込み。見込み: 約9〜13手。12手を切れるかは微妙。

### [blind-7] 案3: 差分マスク（XOR）による区間塗り
- きっかけ: Exploit the fact that the next order is never the current one, and that 1024 orders over 256 targets means each target is requested ~4 times.
- 仕組み: 紙を『差分の塊』として設計する。現在の表示Dと目標Tの差分（窓の集合）を、連続した区間の塊に分け、それぞれを1枚の紙で塗る。紙は、連続する色の区間と穴から成る（非穴部分が区間）。1手で区間1つを塗れる。192枚を、目標どうしのよくある差分区間に合わせて選ぶ。
- 勝てる理由: 1手で複数の窓をまとめて変えられる点が、窓ごとに1手かかる基準解（約32手）との決定的な違い。差分区間が長い目標では効く。
- 見積もり: ランダムな64ビット列の差分は約32ビットで、その区間数は平均約16になる。1区間=1手なら約16手で、12手の目安は超えられない見込み。紙を共有してさらに区間をまとめられても、10〜14手程度が上限と見られる。見込み: 約14〜16手。単独では失敗しやすい案。

### [informed-7] 遅延まとめ戻し（戻す作業を溜めて一度にやる）
- きっかけ: Exploit the fact that the next order is never the current one, and that 1024 orders over 256 targets means each target is requested ~4 times.
- 仕組み: いま使った紙を即座に元の深さへ戻さず、その紙を『使用済みの山』として一時的に表に残す。次の注文では新しい紙をその上に重ね、旧い紙は新しい紙の穴の下に隠れる。隠れて完全に動けなくなった紙は『死に紙』とし、必要になったときだけ上の紙を1枚ずつ外して掘り出す。1注文あたりの平均手数は、戻し（約2.7）が減る一方で掘り出し（約2.8）が増える形になる。紙の設計は現状のステアケースを流用し、戻し先だけを変える。
- 勝てる理由: 戻しの手数を、同じ紙をまとめて戻すか、上に重なる紙を外すかの二択に変えられる。ターゲットは一様に出るので、どの紙も次に必要になるまでの間隔が長く、遅延しても失うものが少ないかもしれない。
- 見積もり: 戻し約1.0〜1.5 + 掘り出し約3.5 + 窓の補正約5 ≒ 10〜11程度を見込む。ただし死に紙が増えると掘り出しが膨らみ、12を超える可能性が高い。見積りは粗い。

### [informed-7] 近傍ターゲット同士で1枚の紙を共有する（ハミング距離の近い組を探す）
- きっかけ: Exploit the fact that the next order is never the current one, and that 1024 orders over 256 targets means each target is requested ~4 times.
- 仕組み: 256個のターゲットの中から、互いのハミング距離（異なる窓の数）が小さいペアを探し、片方の紙をベースにしてもう片方を少数の穴あき小紙で補う。注文ごとに、現在のターゲットとの差分だけを直す。
- 勝てる理由: 差分が小さければ、窓の補正が少なくて済む。
- 見積もり: ただし、64窓・32個の1を持つ256個のランダムな列では、最も近い組でもハミング距離は概ね14〜18程度（全体の差分は平均32窓）と見積もられる。共有で節約できるのは少数の窓だけなので、補正の約5手は大きくは減らない。見込みは11〜12程度で、弱いと考える。

### [informed-7] 窓の補正を『紙を1枚足す』ではなく『既存の紙の1窓だけ穴を開け替える』に限定する
- きっかけ: Exploit the fact that the next order is never the current one, and that 1024 orders over 256 targets means each target is requested ~4 times.
- 仕組み: 各紙は『自分だけが見えている窓』を最低1つ持つように設計する（ステアケースの発展形）。どの紙も完全には隠れないので、常に動かせる。注文の補正は、見えている窓の色を、その窓だけ後段の紙に任せる形で行う。紙の深さは使用時に決め打ちし、掘り出しを減らす。
- 勝てる理由: 動けない紙がなくなるため、掘り出しの分岐がなくなり、手数の見積りが単純になる。
- 見積もり: ほぼ現状と同じ構造で、改善幅は小さいと見込む。掘り出しを減らせても、補正の手数（窓あたり約1手）は残るため、11前後が上限に近い。新規性は低く、現状の延長に近いので、これは『失敗しやすい』案として扱うのが妥当。

### [blind-8] Nearest-neighbour consensus trie (the provoked hierarchy)
- きっかけ: Hierarchical / tree structure: clusters of similar targets sharing papers at several levels (patches on patches on patches).
- 仕組み: Group the 256 targets by Hamming closeness into a binary tree. Each internal node gets one paper whose colour is the bits all targets below it share, with holes wherever they disagree. Each leaf gets a paper that is fully coloured with its target. For one target, stacking its root-to-leaf path with the leaf last shows the right colour everywhere: at any window, the topmost non-hole node has a colour all its members agree on, which equals the target's bit. On an order, move the path papers that differ from the previous target's path (those below the lowest common ancestor) to the top. Cost is roughly 2 moves per tree level below the common ancestor, plus the leaf. Feasibility problems: (a) random 32-ones strings agree on only about half the windows per pair and on almost none at the top, so high-level papers are nearly all holes and carry no information; (b) a full tree needs about 511 papers, far above K=192, so the tree must be cut to pairs or quads, and then the savings shrink; (c) buried papers cannot be picked, so each path paper must be exposed first, adding moves.
- 勝てる理由: Targets that are close in Hamming distance share most of their path, so the switch cost depends on where the two targets diverge rather than on the full 64 bits. This is the only idea here that makes distance between consecutive targets the main cost driver.
- 見積もり: Best case about 4-6 (a few path papers moved, plus leaf exposure). Realistic about 8-14 once budget and exposure costs are included. Likely no better than the 12-move target unless K is spent carefully. Honest verdict: probably fails on budget and on the random-string structure, not on the mechanism.

### [blind-8] Stack order as a codebook (permutation overlay)
- きっかけ: Hierarchical / tree structure: clusters of similar targets sharing papers at several levels (patches on patches on patches).
- 仕組み: Use about 8 papers with sparse, random hole masks and fixed colours. For each window, the displayed colour is the colour of the first paper in stack order that covers it. So the display depends only on the relative order of these 8 papers, which allows up to 8! = 40320 orders, far more than the 256 targets. Design the masks and colours so that each of the 256 targets corresponds to some order (a constraint-satisfaction search offline). On each order, the target's codeword is looked up and the papers are reordered by bubble-sorting toward it, so the move count is the number of adjacent swaps needed (roughly the Kendall distance between consecutive codewords). Spare papers (the other ~184) act as extra masks or are used to make a few papers always visible, so they can be picked.
- 勝てる理由: It uses stack order itself as the information channel, so the state space is huge while the moves stay local. Consecutive random codewords differ by only a few swaps if the code is chosen as a Gray-like ordering. Nothing in the problem forbids papers with holes from covering the same window many times.
- 見積もり: If a 256-codeword design exists: about 3-6 adjacent swaps per order, each swap needing one move plus visibility upkeep. Main cost terms: Kendall distance between consecutive codewords, and extra moves to expose a buried paper. Honest verdict: the existence of a 256-codeword design with the required visibility is unproven, and it may need more than 8 papers; it is the riskiest of the three but has the best upside.

### [blind-8] Sacrificial-shutter bulk flip with one paper pair per window column (no hierarchy)
- きっかけ: Hierarchical / tree structure: clusters of similar targets sharing papers at several levels (patches on patches on patches).
- 仕組み: Use the 192 papers as 3 per window column, not as clusters. In each column j, keep a black single-cell paper and a white single-cell paper, plus one spare paper that is a full-width blanket with holes everywhere except a chosen set S_j. A blanket paper with colour c on S_j flips a whole group of windows in one move. Each order, group the windows that need a change into runs and use the blanket for the largest group. Random 32-ones targets have about 32 runs, so grouping saves little on average; the real gain comes only when the differing windows happen to be contiguous, which random targets rarely are.
- 勝てる理由: It is cheap to build and easy to verify, and it removes the worst case of the baseline, where each wrong window costs one move. It is a useful reference point for whether grouping can beat 32 at all.
- 見積もり: Roughly 25-30 moves per order on random targets, since run-length grouping gives little gain on random strings. Compared with the baseline's 32, it is a small improvement at best. Honest verdict: this idea is probably not competitive; it is included to show that the hierarchy idea fails for the same reason, namely that random 64-bit strings are not compressible by runs.

### [informed-8] Hamming tree with lazy restore (provocation: patches on patches on patches)
- きっかけ: Hierarchical / tree structure: clusters of similar targets sharing papers at several levels (patches on patches on patches).
- 仕組み: Cluster the 256 targets by Hamming distance into a tree (16 clusters x 2 subclusters x 8 leaves). Each cluster has one full-colour base sheet equal to its median string. Each subcluster has a patch sheet that is coloured only on the windows where it differs from the base and holed elsewhere. Each leaf has a small patch (about 10 windows). A target is shown by the path base -> subcluster patch -> leaf patch, stacked so the deepest patch is on top. On each order, compare the new target's path with the current stack path. Keep the shared prefix in place and move only the diverging suffix to the top. Used patches are not returned to their old depth; they are left in the top region, where they stay visible and movable. Put-back is deferred and batched into the next order that needs them. Why it might win: it removes most of the put-back cost (about 2.7) and some digging, because the shared prefix is never disturbed. Why it probably fails: targets are uniform random, so the nearest neighbour of a target among 255 others differs in about 20 of 64 windows (distances concentrate around 32 with std about 4). A same-cluster pair therefore shares only one or two levels, and the leaf patches have to be about 10 to 20 windows wide. Estimated moves/order: about 1 to 2 patch moves to bring the path up, plus about 3 to 4 for the suffix that differs, plus 2 to 3 for deferred put-back, plus digging. Total about 9 to 13, so roughly equal to the current 12.1 and not clearly better.
- 勝てる理由: It attacks put-back and digging together, and it is the only one of the three that changes the structure of the stack rather than the sheet contents. The lazy restore can carry a shared prefix across several orders if the stack is left unsorted.
- 見積もり: path bring-up about 2 to 3, differing suffix about 3 to 4, deferred put-back about 2 to 3, digging about 1 to 2. Total about 9 to 13.

### [informed-8] Stencil-overwrite basis with a windowed set-assign model
- きっかけ: Hierarchical / tree structure: clusters of similar targets sharing papers at several levels (patches on patches on patches).
- 仕組み: Treat each paper as a stencil of one colour on a fixed set S_k of windows, with holes everywhere else. The top visible paper on a window sets that window's colour, so moving a stencil to the top overwrites all of S_k in one move. Choose 192 sets S_k as a covering family with small pairwise overlap (for example, sets of size 6 to 10 that cover the 64 windows several times). Any target is then a sequence of stencil moves: at each step, pick a stencil whose set contains windows that are currently wrong and whose colour matches the target on all of S_k. Keep the stencils that are already correct on top. The design choice is that the stencils never need to go back, because a stencil that agrees with the target can stay on top. Why it could win: the cost is about the number of wrong windows divided by the set size, not the number of windows. Why it probably fails: the current target differs from the previous one on about 32 windows, so with sets of size 8 the count is about 4 to 6 overwrites minimum, but each overwrite must also be consistent with the target on the whole set S_k. That restriction is what breaks it: a stencil on top overwrites the windows of S_k even where the target needs a different colour, so the family must nearly match every target exactly, which needs far more than 192 sets. Estimated moves/order: about 6 to 8 if the family exists, but construction is the bottleneck, and I expect it to fail for the same reason as the earlier 'pair stencils' result.
- 勝てる理由: It removes the separate fixing step entirely (about 5 moves). Each move corrects a whole set, not a single window, and nothing is put back.
- 見積もり: overwrite count about 4 to 6, plus stencils that must be re-placed after being overwritten about 1 to 2. Total about 6 to 8 in theory; the feasibility of the family is the real risk.

### [informed-8] Dual-role sheets: one paper is a base for one target and a patch for another
- きっかけ: Hierarchical / tree structure: clusters of similar targets sharing papers at several levels (patches on patches on patches).
- 仕組み: Build a decision list in which a single paper plays different roles at different depths. Paper X is full colour (a base) for target A when it is on top. The same paper X has holes in a set H that is exactly the difference set between targets A and B. When X sits above a patch P_B, which carries B's colours on H, the display is B. So X and P_B together show B, and the same two papers show A on their own. Cover all 256 targets by a graph in which each target is either a base sheet or a base plus one patch from a pool, with each patch reused by up to 3 or 4 bases. Put-back is then rare, because most moves are a swap of two papers that are already in the top region, and the next target often needs the same pair in the reverse order. Why it could win: it reuses sheets more than the current one-target-per-sheet grouping, so there is less digging and fewer fixing moves, since a patch is a complete correction for its whole difference set rather than for single windows. Why it probably fails: the difference sets between random targets are about 32 windows, so each patch must colour about 32 windows. That makes patches large and rarely reusable across targets, and the reuse hopes depend on luck in the random order. Estimated moves/order: about 2 to 3 base/patch swaps per order, plus about 2 digging moves, plus about 1 put-back. Total about 5 to 8 only if the patch reuse graph is dense, which I doubt with 192 papers.
- 勝てる理由: It targets the fixing cost head-on: a patch corrects its entire difference set in one move, not one window at a time. It also makes the stack behave like a small set of reusable parts, so put-back is replaced by swapping.
- 見積もり: base/patch swaps about 2 to 3, digging about 2, put-back about 1. Total about 5 to 8 if reuse is dense; likely closer to 10 to 12 in practice because of the large difference sets.

### [blind-9] 区間ペイント（連続区間ごとに紙を1枚使う）
- きっかけ: Think like the problem setter: why K=3N and P=4N and R=4P? What intended trick could those ratios point to?
- 仕組み: 各紙を『連続した窓の区間（例: 窓10〜13は黒）だけ塗り、残りは穴』にする。表示は区間の並びで決まるので、目標の差分が連続区間で表せる場合、差が出た区間ごとに1手で塗り替えられる。注文ごとに、現在の表示と目標の差分にある区間数だけ手を使う。紙が足りなければ残りは単一セル紙で補う。見積もり: 目標同士のハミング距離は約32で、区間数は約12〜16。手数 ≈ 差分の区間数 + 埋もれた紙を掘り出す手（約1〜3）。主なコストは区間数。欠点: 256個の目標にはそれぞれ約32区間があり、区間の種類は約8000個。紙は192枚しかないので全目標をカバーできない。これは能力（紙の枚数）の問題であり、部分的に使うと約12手前後で、12手の壁をわずかに越えるかどうか。
- 勝てる理由: 1手で複数の窓を一度に変えられる点が、窓ごとに1手を使うベースラインとの違い。目標の差分が長い区間にまとまっていれば、手数は窓数より少なくなる。
- 見積もり: 差分の区間数(約12〜16) + 掘り出しの手(約1〜3)。全目標を覆えないため、実効は約12〜15の見込み。

### [blind-9] 決定リスト（上から順に優先される2枚の合成）
- きっかけ: Think like the problem setter: why K=3N and P=4N and R=4P? What intended trick could those ratios point to?
- 仕組み: 表示は『上にある紙から順に、穴でない紙の色を採る』ルールなので、各目標を2枚の紙で表す。例: 上に白い紙Aを置き、その下に黒い紙Bを置くと、『B全体から、Aの範囲を引いた集合』が黒になる。目標Tを、T=A∪B（黒の和）またはT=B\A（黒の差）で表せるように紙を設計する。注文ごとに、必要な2枚を上に出す手だけを使う（目標が替わると通常は1〜2枚入れ替え）。見積もり: 手数 ≈ 入れ替える紙の枚数(1〜2) + 埋もれた紙の掘り出し(0〜3)。主な欠点は容量。全目標を2枚の組で表すには約512種類の紙マスクが必要だが、紙は192枚しかなく、32個のランダムな集合は部分集合を共有しにくい。そのため、目標の一部しか表せない。表せない目標が1つでもあると1注文ごとに384点の罰則がかかるため、近似では使えない。
- 勝てる理由: 容量が足りれば、1注文あたり2手前後になり得る。ベースラインの32手や12手の壁を大きく下回る唯一の案。
- 見積もり: 入れ替え(1〜2) + 掘り出し(0〜3)で約2〜5。ただし容量不足のため、全目標を表せないのが現実的な欠点。紙マスクの探索（組合せ最適化）が成立するかが勝負どころ。

### [blind-9] 全面不透明の紙だけを回す（対照実験・失敗例）
- きっかけ: Think like the problem setter: why K=3N and P=4N and R=4P? What intended trick could those ratios point to?
- 仕組み: 全窓を覆う不透明の紙だけを使う。表示は一番上の紙の模様だけで決まる。手を打てるのは一番上の紙だけなので、目標の紙を出すには、その紙の上にある紙を全部順に動かす必要がある。紙を任意の深さに戻せるので、山全体は回転する待ち行列として働く。見積もり: 目標の紙が深さrにあれば約r手。ランダムな注文では平均約96手。
- 勝てる理由: 勝てない。穴のある紙が必要な理由を示すための対照案。穴がなければ、どの紙も一番上に出すまで他の紙を動かす必要があるため、待ち時間が深さに比例する。
- 見積もり: 平均約r≈96手（深さの一様分布）。ベースラインの32手より明らかに悪く、棄却。

### [informed-9] 2色トグル帯（ペアで1ビット群を反転）
- きっかけ: Think like the problem setter: why K=3N and P=4N and R=4P? What intended trick could those ratios point to?
- 仕組み: 紙Xと紙Yを作り、Xは窓集合Sだけ色c、それ以外は穴。Yは同じSで色c'、それ以外は穴（または逆の補集合）。X を最上段から下に入れ替えると、Sの窓の色がcからc'に切り替わる。つまり1手で窓集合Sを一括反転できる。各注文では、現在の表示と目標の差分を、いくつかのトグル集合のXORとして表し、必要なトグルを順に1手ずつ動かす。紙は192枚なので、トグル帯は約90組程度作れる。
- 勝てる理由: 1手で多数の窓を同時に変えられるので、単一セル反転（約32手）より大きく下がりうる。差分がトグル集合の少数の組み合わせで表せれば、注文あたり数手で済む。
- 見積もり: 差分が疎なら約6〜8手。ただし2つの乱数目標の差分は約32ビットの密な集合になりやすく、トグル数が増えて10〜12手程度に落ち着く見込み。ペア・ステンシル（17手）に近い発想なので、新規性は限定的で失敗しやすい。

### [informed-9] 修正紙を層で共有する（補正層）
- きっかけ: Think like the problem setter: why K=3N and P=4N and R=4P? What intended trick could those ratios point to?
- 仕組み: 各窓を3層に分け、最上層を目標の本体紙、中間層を補正紙の共有プールにする。補正紙は『後半の窓に、ある誤りパターンを描く』全幅の紙で、約8〜16枚を用意する。目標ごとの『本体紙が塗れない窓（約17個）』の集合を、少数の補正パターンのどれかに対応づけ、そのパターンの補正紙を1手で上に乗せて一括修正する。窓ごとの回転やスタック操作をやめ、修正の手数を『窓の数』から『補正紙の数』に置き換える。
- 勝てる理由: 現状の『未塗り窓の修正』（約5手、そのうち半分は誤り）を、補正紙1〜2手にまとめられれば、総計を約9〜10手に下げられる。K=3N が『窓あたり3層』を示唆している、という読みにも沿う。
- 見積もり: 本体紙の持ち上げ約1.5 + 補正約2〜3 + 戻し約2 + 掘り出し約1 で約7〜9手。ただし未塗り窓の集合の種類が少数に収まる保証がなく、クラスタ数が多ければ補正が増え、現状並みに戻る。

### [informed-9] 戻さない退避（底に寝かせる使い捨て紙）
- きっかけ: Think like the problem setter: why K=3N and P=4N and R=4P? What intended trick could those ratios point to?
- 仕組み: 使い終わった紙を、階段状の持ち場に戻さず、スタックの底の方に『ハンドル窓』付きで寝かせる。ハンドル窓とは、その紙だけが見える窓で、紙を後から取り出すための目印になる。底の紙は他の紙が穴のときだけ見えるので、取り出し可能性は、上に積まれた紙の穴配置で決まる。定期的に（例えば数十注文ごとに）一括で並べ直す『圧縮』を行い、動かせなくなった紙を救出する。
- 勝てる理由: 現状の『戻す』約2.7手を、1手（底へ送る）に減らせる。階段の制約（待ち紙が手前の窓にだけ色を持つ）を緩められるので、待ち紙を太く積む必要も減る。
- 見積もり: 戻し約1手＋圧縮の償却約1手＋その他（持ち上げ約1.5、掘り出し約2〜3、修正約5）で約10〜11手。圧縮の頻度と、動けなくなる紙の増え方次第。底の紙が見えなくなる速度を見積もれていないので、最も失敗しやすい案。

### [blind-10] ブラインド型: 一枚で多数の窓を同時に切り替える（ベネチアンブラインド）
- きっかけ: Physical intuition: overhead-projector transparencies, Venetian blinds, card shuffling tricks, or a magician dealing cards.
- 仕組み: 各紙を『横長のブラインド』として設計する。紙 i は窓の部分集合 S_i（おおむね半分前後の窓）だけに色を見せ、残りは穴にする。S_i は紙ごとにランダムに選び、192 枚を『上から大きいブラインド、下へ行くほど細かい補正』の順に積む。注文が来たら、現在と目標が食い違う窓の集合に含まれる可視領域を持つ紙を選び、取り出して深い位置に入れる。取り出した紙の下に現れた色が次の食い違いを消す。1 手で複数の窓が同時に変わるのが利点。目標 256 個それぞれについて、積み直しの短い列（ビーム探索で求める）が存在するように S_i と順序を決める。情報量の目安は、1 手あたり『どの紙を・どの深さへ』で約 15 bit、注文 1 個あたりの必要量は約 8 bit（256 通りの目標）なので、理論上は 1〜2 手で足りる余地がある。
- 勝てる理由: ベースライン（1 窓ずつ反転、約 32 手）は 1 手で 1 窓しか変えない。ブラインドは 1 手で |S_i| 個の窓をまとめて動かせるため、食い違いの多い注文でも手数が大きく減る可能性がある。
- 見積もり: 目安 4〜7 手。主な費用は（a）目標に対する積み直し列の長さ（ビーム探索の深さ）、（b）紙 192 枚で 256 目標を表すための共有による手戻り、（c）途中の『後始末』（次の注文を楽にするため紙を戻す手）。課題: 192 枚では 256 目標を別々の最上段状態として持てないので、目標同士で層を共有させる設計が必要で、そこが最大の難所。

### [blind-10] カットの重ね（トランプの切りと Faro シャッフル風）: 1 枚の大きな山を回転させる
- きっかけ: Physical intuition: overhead-projector transparencies, Venetian blinds, card shuffling tricks, or a magician dealing cards.
- 仕組み: 192 枚を 1 つの循環列（親デッキ）として並べ、目標 t を『山のどこで切るか』の位置 c_t に対応させる。上から k 枚を取り出して下へ入れると、切り位置が 1 つずれる（循環シフト）。各 c_t の位置で見える色の並びが目標 t になるように紙を設計する。注文の切り替えは、現在の切り位置から目標の切り位置までの移動で済む。魔術師がカードの山を繰り返し切るように、動作の意味は『位置合わせ』だけ。
- 勝てる理由: 手の動きが極めて単純で、探索も不要。状態が 1 次元の循環にまとまるので、設計の検証と計算が軽い。
- 見積もり: 目安 40〜60 手（失敗見込み）。切り位置の循環距離は、目標 256 個を 192 位置に割り当てると平均でおよそ 1/4 周（約 48 手）になる。目標同士を近い位置に並べる方法は、次の注文がランダムなので全組み合わせを近くすることができず、根本的に不利。一手で 2 点の切り位置を動かす方法も、取り出せる紙が 1 枚ずつなので本質的に効かない。

### [blind-10] ランダム穴紙の重ね + 手数上限内のオンライン探索（穴の多い紙をうまく使う）
- きっかけ: Physical intuition: overhead-projector transparencies, Venetian blinds, card shuffling tricks, or a magician dealing cards.
- 仕組み: 各紙を、各窓に 約 1/2 の確率で穴、残りに白か黒のランダムな色を持つ紙として設計する。山は『上から見て、各窓で最初に穴でない紙』が決まるので、各窓の可視色は『その窓の列で最初に非穴の紙』で決まる。注文ごとに、現在の可視状態と目標の食い違いを見て、食い違いの窓で可視な紙を取り出し、どの深さに入れるかを、手数 384 の枠内で幅優先またはビーム探索で決める。紙を入れる深さを変えると、下の列の状態も変わるので、次の注文用に『後始末』として位置を整える手を入れる。
- 勝てる理由: 設計が単純（乱数）で、探索で手数を減らす方式なので、ブラインド型やカット型より柔軟に、目標ごとに異なる積み直し列を探せる。1 手の情報量が大きいので、探索が当たればすぐに効く。
- 見積もり: 目安 6〜10 手。主な費用は（a）探索の深さと幅（計算時間の上限に縛られる）、（b）紙の入れ直しで下段の状態がずれて将来の注文が悪くなる『副作用』、（c）全目標がおよそ 10 手以内で届くかどうか（届かない目標は 384 手の罰点に近い）。課題: 乱数設計だと、ある目標が一手ずつ近づく道が存在しない場合があり、そのときは手数が跳ね上がる。設計を目標集合に合わせて最適化する必要がある。

### [informed-10] 順序エンコード：画像を『どちらの紙が上か』で表す（カード配りの発想）
- きっかけ: Physical intuition: overhead-projector transparencies, Venetian blinds, card shuffling tricks, or a magician dealing cards.
- 仕組み: 紙の内容で画像を作るのをやめ、窓ごとに『候補の紙2枚のうちどちらが上にあるか』で色を決める。紙Aは白、紙Bは黒の帯状の紙で、ホールを交互に配置し、窓jでは『上にある方の紙の色』が見える。目標の各ビットは、そのペア（A_j,B_j）の上下関係で決まる。1回の移動で、両方が見えている窓のうち、その紙の位置が変わるものが同時に反転する。どの紙を何段目に置くかを前もって決め、256個の目標それぞれについて上下関係の並びを用意しておく。注文ごとに、現在の並びから目標の並びへ移す（隣り合う紙の入れ替え）。
- 勝てる理由: 既存手法の『固定色で窓を塗る』と違い、1手で多数の窓を同時に変えられる。穴の使い方を工夫すれば、窓の補正（不足分の修正）を複数窓まとめて済ませられる可能性がある。
- 見積もり: 目標どうしの上下関係の差は約32窓分ある。1手で直せるのが平均3〜4窓なら約8〜10手。主なコストは『見えない紙を掘り出す手間（掘り起こし）』と『並べ替え手数』。深く埋まった紙は動かせないので、紙の見える場所を十分に確保できるかが鍵。確保できないと12手を超える見込み。

### [informed-10] XORトグル（線形符号・シンドローム復号）：紙の『出し入れ』の組み合わせで目標を作る
- きっかけ: Physical intuition: overhead-projector transparencies, Venetian blinds, card shuffling tricks, or a magician dealing cards.
- 仕組み: 基準になる紙（ベース）の上に、トグル紙を192枚用意する。トグル紙kは、ある窓の集合S_kだけ色を反転させる（ホールは他の窓）。ベースとトグルの重ね順で『有効（上にある）／無効（下にある）』を切り替える。現在の有効集合Xと目標の有効集合Yの差（対称差）の個数が、そのまま移動回数になる。事前に、各目標の画像が『ベース XOR (有効トグルの和)』になる有効集合を計算し、どの2目標間でも対称差が小さくなるように設計する（線形符号の被覆半径の考え方）。
- 勝てる理由: 目標どうしの移動が『集合の差の大きさ』だけで決まるので、オフラインで最適化しやすい。掘り起こしの手間が要らない目標ごとの計算が可能。紙の枚数が192あるので、符号として十分な自由度がある。
- 見積もり: ランダムな符号の場合、目標ペアの差を埋めるのに必要な重みは約8〜11。重要な欠点として、無効にしたトグル紙は下に埋もれ、移動できなくなる。埋もれないようにするには、ベース側に穴を空けて各トグルを見える位置に残す必要があり、ベースが全面を覆えなくなるため、12手を超えるか、既存の『階段状の待ち紙』と同じ問題に戻る見込み。

### [informed-10] 底への戻し＋常時見える『待機レーン』（山の回転）で、戻しと掘り起こしを同時に減らす
- きっかけ: Physical intuition: overhead-projector transparencies, Venetian blinds, card shuffling tricks, or a magician dealing cards.
- 仕組み: 使い終わった紙は、上に戻さず山の一番下（深さ191）に置く。一番下は見えないので、他の紙を乱さず1手で済む（戻しのコストは1手/枚）。使う紙は、山の上側にあるものを順に取り出す。待機紙は、窓ごとに『その窓だけが見える』レーン状に並べ、深く埋まった紙でも直接取り出せるようにする。
- 勝てる理由: 戻しを『底へ落とす』だけにすれば、既存の『戻し約2.7手』を約1手に減らせる。待機紙の配置を山の回転に合わせて固定すれば、掘り起こし（約2.8手）も減る可能性がある。
- 見積もり: 戻しを1手/枚に抑えても、深い位置の紙を取り出すには、その上にある紙を全部どかす必要があり、掘り起こしのコストが増える。深い紙を見えるようにするための『レーン』は既存の階段状の配置とほぼ同じになる。見込みは約11〜12手で、12手を大きく切る改善は期待しにくい。この案は、既存手法の改良として試すのが妥当。

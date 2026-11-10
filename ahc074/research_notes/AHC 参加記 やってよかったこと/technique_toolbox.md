# ヒューリスティックコンテスト(AHC / Topcoder MM)の手法ツールボックスと「良い方針の見つけ方」

注: AHC074 は開催中のため、AHC074 に関する情報は一切調査・記録していない。内容は一般論と過去回のみ。

## Q1. 標準的な手法ファミリーと、それぞれを示唆する問題の特徴

### Takeaway
上位者の共通見解は「まず焼きなまし(SA)とビームサーチの2本柱。インタラクティブはモンテカルロ、推定系はベイズ」。どれを選ぶかは「局所変更で解がどれだけ壊れるか(文脈の強さ)」で判定するのが最も実用的な基準。2024/5 時点の短期AHC 16回の上位方針は、焼きなまし9回・モンテカルロ3回・貪欲2回・ビームサーチ2回で、「迷ったら焼きなまし」が基本方針とされている。

### Cited Findings
- Psyho のTips #3: ヒューリスティックコンテストで「知っておく価値のある一般的な手法は2つだけ: ビームサーチと焼きなまし」。グラフ理論・DP・LP・フローは時々役立つ程度 — [Psyho thread (threadreader)](https://threadreaderapp.com/thread/1605570944537280512.html)
- Psyho #10: SA 以外の局所探索(遺伝的アルゴリズム、タブーサーチ、蟻コロニー等)は「ほぼ常に」SA より弱く、実装も遅い。#11: 山登りに約2行足せば SA になるので山登りから始めてよい — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- Psyho #12–#15(SA の運用): 標準的な指数型温度スケジュールと受理関数が「ほぼ全てのケースで最良の出発点」。受理率が徐々に下がり続けるスケジュールにする(一定で停滞するのは非効率)。局所解からの脱出には高温・複雑な遷移・キック・ソフトリスタート・複数回実行。不正状態が多い問題では衝突ペナルティの重みを 0 から非常に大きな値へ徐々に増やす、または部分解に対する短い高温 SA を多数回 — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- Psyho #19: 評価値が不安定(erratic)だと SA は苦戦する。単純な遷移と複雑な遷移を混ぜる場合は受理関数を分ける必要があることも — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- Shun_PI「短期AHCの方針立てテクニック」: まず「山登り系か貪欲系か」を判定する。山登り系=解の一部を変えても他に影響しにくく操作が可逆、貪欲はあまり強くない。貪欲系=解の一部を変えると他の部分も大きく変わる(文脈が強い)、強い貪欲や盤面評価値を作れる — [Shun_PI slides](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- 同スライドの定量的目安: 「最適解に局所操作を加えたとき、解の何%が最適のまま残るか」を考える。99%以上ならほぼ焼きなまし確定、90%前後が境界、ターン制ゲームは約50%程度にとどまりやすい — [Shun_PI slides](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- 同スライド: インタラクティブ問題はこれまでの短期AHCではモンテカルロ法が安定していた(ただし推定系問題は例外があり得る)。短期AHC16回(2024/5時点)の上位方針集計: 焼きなまし9、貪欲2、ビームサーチ2、モンテカルロ3。「迷ったら焼きなまし」 — [Shun_PI slides](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- 同スライド: 焼きなましを検討する際の確認順: (1) 自主制約なし・高速な近傍とスコア計算で焼けるか (2) 自主制約があれば焼けるか (3) 巨大な近傍(部分破壊再構築)なら焼けるか (4) スコア計算が O(N) でも焼けるか (5) 禁止状態への遷移をペナルティ付きで許容すれば焼けるか。自主制約は序盤で決め打ちしないこと — [Shun_PI slides](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- 同スライド: 貪欲系と分かったら盤面評価値の構築を意識する。「天才貪欲は分かってしまえば単純なことが多い」ので複雑な手順から考えない。軽い貪欲ほどビームサーチやモンテカルロが高速になる — [Shun_PI slides](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- 失敗例(同スライド): AHC021 で天才貪欲を見つけたがビームサーチを検討せず山登りに進んだ→ビームサーチなら本番5位以内が狙えたと振り返り。AHC032 は焼きなまし提出後に順位低下を見て貪欲→ビームサーチへ切替。11周年記念 Team Battle では文脈が強いと誤判断(実際は強い配置パターンがあり文脈は弱かった) — [Shun_PI slides](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- AHC058 公式解説資料(検索スニペットより): ビームサーチは「どれをいつ強化すべきか(タイミング)」の判断に優れるが「どの要素を強化すべきか」の判断が苦手、焼きなましはその逆(選定は得意、先を見越した投資は苦手)。両者を組み合わせた解法が5位 — [AHC058 editorial PDF](https://img.atcoder.jp/ahc058/editorial.pdf) ※PDF本文は未取得、検索結果の要約に基づく
- chokudai サーチ: ビームサーチの変形で、それ以前の実行で探索済みの頂点を無視しながら、保持数 K の小さいビームサーチを繰り返し実行する。K のチューニングが不要になり、似た頂点ばかり探索するのを防ぐ。なお「beam stack search と同一か」は怪しいとして別名記載が削除された経緯あり — [algorithm-encyclopedia PR #141](https://github.com/noshi91/algorithm-encyclopedia/pull/141)
- AHC002 の検証記事: 幅の狭いビームサーチを複数回実行することで多様性を保つ(chokudai サーチ)。ビームサーチ・chokudai サーチともに貪欲・ランダムより明確にスコアが向上 — [Zenn kiyohiro8](https://zenn.dev/kiyohiro8/articles/4f1590c3d3e8d4)
- モンテカルロの適用シグナル: 「事前にわからない情報がある場合、乱数を用いて何度もシミュレーションすることで、わからない情報を補うことができます」。制御不能な入力(将来のキャンディ位置)だけを乱数化し、制御可能な操作は乱数化不要 — [thun-c AHC典型解法シリーズ第1弾 モンテカルロ法](https://qiita.com/thun-c/items/8e7ae0249f1907854763)
- ベイズ推定の適用シグナル: 真の状態が隠れておりノイズ付き観測から推定する必要があり、観測モデルが仕様で与えられていて「得られた占い結果がどの程度の確率で得られるものなのかは計算できる」場合 — [thun-c 第3弾 ベイズ推定](https://qiita.com/thun-c/items/688442aad6a0410545cc)
- thun-c の「AHC典型解法シリーズ」は 第1弾モンテカルロ法 / 第2弾焼きなまし法 / 第3弾ベイズ推定 / 第4弾ビームサーチ / 第5弾MCMC。過去AHC上位解法をまとめたスプレッドシート「AHCまとめ(thunder)」もある — [thun-c 第3弾](https://qiita.com/thun-c/items/688442aad6a0410545cc), [AHCまとめ spreadsheet](https://docs.google.com/spreadsheets/d/16i1Z-151b2c3dmiPqPzkoMJp5_ilR83TJGNi6iioUPo/edit#gid=676011584)
- Psyho #2: 高度な数学はほぼ不要(大抵はシミュレーションを書けばよい)。例外はベイズの定理 — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)

### Inferences
- 序盤の手法判定チェックリスト(上記ソースからの合成):
  1. 局所操作(swap/move/1要素変更)後に最適解の何%が保たれるか見積もる → 99%以上: SA 本命 / 約90%: 境界 / 約50%(ターン制・順序依存): 貪欲+ビームサーチ(多様性が欲しければ chokudai サーチ)。
  2. SA を最上位候補として、Shun_PI の5段階(自主制約なし→自主制約→破壊再構築→O(N)評価→ペナルティ付き不正状態)で「焼けるか」を確認。
  3. 将来入力がランダムで未知(インタラクティブ)→ 制御不能部分だけ乱数化するモンテカルロ。プレイアウト方策は軽量なルールベース貪欲にする。
  4. 隠れ状態+既知のノイズモデル→ ベイズ推定(対数尤度、候補はサンプリング/MCMC/焼きなましで生成)。
  5. 「タイミング」の判断は BS、「選定」の判断は SA が得意(AHC058)なので、両方の要素がある問題では役割分担で組み合わせる。
- ILP/MIP、DP、フローは Psyho の言う「時々役立つ」枠であり、主に部分問題(例: 割当・小規模な厳密化)に使うのが妥当と考えられる。

### Gaps
- ILP/MIP ソルバーを AHC/MM で実用した具体例と、AtCoder ジャッジ環境で利用可能なソルバー(OR-Tools 等の有無)は今回確認できなかった。
- expectimax を明示的に用いた過去AHC上位解法の一次ソースは見つけられなかった。
- AHC058 解説 PDF 本文は直接取得していない(検索スニペットのみ)。
- thun-c シリーズ第2弾(焼きなまし)、第4弾(ビームサーチ)、第5弾(MCMC)の本文は未読。

## Q2. インタラクティブ/オンライン問題(将来クエリ未知・状態持ち越し)のアプローチ、「一度設計して多数クエリに答える」構造の過去回

### Takeaway
未知の将来はモンテカルロ(制御不能部分のみ乱数化+軽量方策プレイアウト)、隠れ状態はベイズ事後分布+相互情報量/コストによるクエリ選択+確信度閾値での回答、が過去AHCで確立した型。「一度設計→多数クエリ」の代表例は AHC016(Graphorean)で、1位 nagiss は「オフラインで設計対象(グラフ集合)をシミュレーション+山登りで最適化し、重い入力非依存計算は事前計算、オンラインは最尤/分類器でデコード」という offline 設計 / online 実行の分離を徹底した。

### Cited Findings
- AHC015(モンテカルロの典型例): 各方向に傾けた後、次のキャンディをランダムに置き、終局までプレイアウトして方向ごとの合計スコアで選ぶ。全方向に同じ乱数サンプル(事前計算テーブル)を共有して比較を公平にする — [thun-c 第1弾](https://qiita.com/thun-c/items/8e7ae0249f1907854763)
- AHC015 の比較結果: 単純モンテカルロ 175位相当(perf 1697)/ 探索側を改善したモンテカルロ(MCTS風含む) 105位相当 / ルールベースのみ 95位相当 / 「ルールベースのプレイアウト+共有サンプル」のモンテカルロ 1位相当(perf 3506)。結論「問題特性をうまく利用することがとても重要」。ルールベース単体は高速すぎて2秒を大量に余らせる — [thun-c 第1弾](https://qiita.com/thun-c/items/8e7ae0249f1907854763)
- Shun_PI の AHC015 の例: 順位表から強い貪欲の存在を推測し、理論値盤面を意識して貪欲を作り、それをモンテカルロ法で実装 — [Shun_PI slides](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- AHC030(ベイズ推定の典型例): 一様事前分布なので事後分布 ∝ 尤度。尤度はクエリごとに掛け合わされるので対数尤度で計算。ノイズ付きカウントの尤度は正規分布の CDF から。配置全列挙は不可能なので、ランダム配置を多数サンプリングし高尤度のものを残してプールを縮小、焼きなましで高尤度候補を生成(焼きなまし途中の状態もプールに残す) — [thun-c 第3弾](https://qiita.com/thun-c/items/688442aad6a0410545cc)
- AHC030 のクエリ選択と回答タイミング: エントロピーで情報量を測り、「相互情報量 / コスト」を山登りで最大化してクエリを選ぶ。最良配置の事後確率が閾値(サンプルでは 0.9)を超えたら回答し、外れた配置は以後尤度を極小にする — [thun-c 第3弾](https://qiita.com/thun-c/items/688442aad6a0410545cc)
- AHC030 の点集合選択について、コンテスト後に「相互情報量を最大化するような選び方をすればよいらしい」と、最終1位 terry_u16 や作問者 wata の言及として紹介されている — [aplysia Qiita](https://qiita.com/aplysia/items/29a4fb4573fc1b8dec79) ※検索スニペットに基づく
- AHC016 の構造: M 個のグラフ(N 頂点、4≤N≤100)を最初に一度だけ出力し、その後 100 クエリで「頂点をシャッフルし辺をノイズ反転したグラフ」がどれ由来かを当てる。誤答でスコアが減衰 — [AHC016 problem](https://atcoder.jp/contests/ahc016/tasks/ahc016_a)
- AHC016 1位 nagiss(offline 設計): 期待スコア ≈ (10^9/N)(0.9+0.1p)^100(p はグラフ当たり正答率)。p の小さな変化でスコアが大きく動くため、N を増やして p を 1 に近づける方が概ね得。N は (M, ε) ごとにチューニングし、未調整ペアは双線形補間 — [nagiss DeNA blog](https://engineering.dena.com/blog/2022/12/httf-2023-qual/)
- nagiss(設計の最適化): 候補グラフごとにノイズ付きサンプルで分類器をシミュレーションして類似度スコア行列を作り、グラフのペア swap の山登りで M=10〜100 平均正答率を最大化。各パス後に末尾20個をランダムな新グラフに入れ替え。最適化で選ばれるグラフは高い対称性を持つ傾向があったため、対称ランダムグラフ生成器を作った — [nagiss DeNA blog](https://engineering.dena.com/blog/2022/12/httf-2023-qual/)
- nagiss(事前計算と online デコード): Python のコンパイル時フック(ONLINE_JUDGE 引数)で入力非依存の重い処理をテスト実行前に済ませた。デコードは注意機構ベースのエンコーダ(辺あり/なしで別の key/value 行列。「辺がないこと」も辺があることと同じだけ情報を持つため)→全体埋め込みで候補を約16に絞りハンガリアン法で照合→後期は 544 クラス分類に変更し、補グラフでの test-time augmentation。重みは base64 で埋め込み NumPy で推論 — [nagiss DeNA blog](https://engineering.dena.com/blog/2022/12/httf-2023-qual/)
- nagiss: (M, ε, N) の訓練データに学習済み NN が必要という鶏と卵問題を「広く学習→N を調整→調整済みタプルで再学習」の反復で解消 — [nagiss DeNA blog](https://engineering.dena.com/blog/2022/12/httf-2023-qual/)
- 作問者 wata の解法(nagiss による紹介): 5頂点グラフを元に N=5D 頂点のグラフを作り、各頂点をクリークのメンバーか孤立点にする。これで 544 個の候補グラフが得られ M≥35 に対応 — [nagiss DeNA blog](https://engineering.dena.com/blog/2022/12/httf-2023-qual/)
- AHC016 の上位参加記リスト(1位 nagiss、3位 ymatsux、6位 yunix、7位 terry_u16、19位 kens 等)と公式解説動画(wata) — [AHC016 editorial page](https://atcoder.jp/contests/ahc016/editorial?lang=ja)

### Inferences
- インタラクティブ問題の型(合成):
  - 将来入力が乱数で、状態が持ち越される → 各候補行動の「行動後状態」を、制御不能部分だけ乱数化した複数のプレイアウトで評価(=事後状態の質をサンプリング評価)。プレイアウト方策は強いルールベース貪欲に、乱数サンプルは候補間で共有(common random numbers)。
  - 隠れ状態推定 → 対数尤度で事後分布、候補はサンプリング+焼きなまし/MCMC で維持、クエリは「期待情報量/コスト」で選択、回答は確信度閾値で。
  - 「一度設計→多数クエリ」 → スコア式を解析して設計パラメータ(AHC016 では N)の最適点を見積もる → 入力非依存部分は事前計算・埋め込み → 設計物は「デコーダをシミュレーションした正答率」を目的関数に山登り/焼きなまし → online は最尤デコード。設計とデコーダが相互依存するなら交互最適化で固定点に持ち込む。
- AHC016 で「最適化された設計が高い対称性を持つ」という観察→構造化された生成器へ切り替え、という流れは、探索結果から構造を読み取って探索空間を絞る一般的手法として再利用可能と考えられる。

### Gaps
- AHC016 の 3位 ymatsux、7位 terry_u16 などの参加記本文は未読(リンクのみ確認)。非 NN の上位解(次数列ベースなど)の詳細は確認できていない。
- expectimax や事前計算方策テーブル(policy table)を明示的に用いた過去AHC上位例の一次ソースは見つけられなかった。
- AHC022(配置設計+ノイズ測定)など、AHC016 以外の「設計→計測」型の過去回は今回調査できていない。

## Q3. 理論上界・情報理論的限界の見積もりで方向性を判断する方法

### Takeaway
上位者は「スコア上限の高い方針から順に検討し、理論値(満点)に近づける形を考える。理論値がなければ制約を緩めて上界・下界を出す」。情報系の問題ではスコア式と最尤デコードの成功確率を直接計算して、どこまで詰める価値があるかを定量化する(AHC016 nagiss)。

### Cited Findings
- Shun_PI: 「スコア上限の高い方針から順に検討する」「最終スコアを理論値に近づける方法を念頭に置く」「難易度は時間に対して適切に調整されているという前提に立ち、最強の解法から考え、無理と分かってから妥協案を探す」 — [Shun_PI slides](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- Shun_PI: 理論値(満点)があると仮定してそれに近づく形を考える。理論値がない問題は制約を緩めて上界・下界を計算する。諦める基準は「十分に考えてから諦める」、無理と判断したら上限を少しずつ下げて再考 — [Shun_PI slides](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- Shun_PI: 初提出時の順位と大方針・中方針が当たっているかには強い相関がある。十分高い順位が出たら方針を固定、大きく落ちたら方針切替の判断材料にする(順位表を外部の上界情報として使う) — [Shun_PI slides](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- nagiss(AHC016): ラベル付きグラフで G→H の遷移確率は ε^k(1−ε)^(C(N,2)−k)。M 個の基底グラフを選んだときの成功確率は最尤デコーダが正しく割り当てる確率質量の平均。例: N=4, M=5, ε=0.1 で最大 0.798。自己同型群 |Aut(G)| を使うと非ラベルグラフのラベル付け数 N!/|Aut(G)| が計算でき、厳密計算を N=8 から N=10 に拡張 — [nagiss DeNA blog](https://engineering.dena.com/blog/2022/12/httf-2023-qual/)
- nagiss: スコア規則上、p=0.8→0.99 で期待スコアが約 0.133×10^9/N → 0.905×10^9/N に変わることが、N を増やす方向の動機になった — [nagiss DeNA blog](https://engineering.dena.com/blog/2022/12/httf-2023-qual/)
- Psyho #50: アプローチは「現実的な一連のステップで良い答えに到達できるか」で判断する。#38: 良い結果に届かない解を磨かない、失敗しても高みを目指す。#28: 高速化に価値があるかは、まず長い時間制限で実行して確かめる — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- AHC030 では「相互情報量 / コスト」でクエリの情報効率を測る(エントロピーを情報量の尺度に) — [thun-c 第3弾](https://qiita.com/thun-c/items/688442aad6a0410545cc)

### Inferences
- 実用的な上界見積もり手順: (1) 制約緩和(容量・順序・干渉を外した理想値)で上界 (2) 「時間制限を10倍にしたら何点か」で探索の伸びしろ(Psyho #28 の応用) (3) スコア式の感度分析(どの変数の改善がスコアに最も効くか、AHC016 の p と N) (4) 情報系なら1クエリ当たりの情報量(エントロピー)と必要情報量の比で最小クエリ数を見積もる。
- 順位表の上位スコアも「現実的に到達可能な上界」の推定値として使える(Shun_PI の初提出順位相関、AHC015 で順位表から強い貪欲の存在を推測した例)。

### Gaps
- 制約緩和による上界計算を AHC の具体回で示した一次ソース(数値付き)は今回見つけられなかった。
- Topcoder MM の match editorial での上界議論は調査できていない。

## Q4. 外部文献(論文・既知の組合せ問題・OEIS・符号理論・パズル)の調べ方と、既知構造の認識が効いた例

### Takeaway
意見は割れている: Psyho は「問題をネットで検索するのは大抵時間の無駄(特定の部分問題を除く)」とする一方、過去回では既知構造の認識が上位に直結した例がある(AHC067 で wightou が「ハノイの塔」と相似な機構を指摘、AHC016 の符号理論的な最尤計算、AHC030 の相互情報量)。実用上は「問題全体」ではなく「部分構造(指数的手数の機構、ノイズ通信路、クエリ設計)」で既知の理論・パズルを当てるのが有効と考えられる。

### Cited Findings
- Psyho #7: 問題をオンラインで検索するのは通常は時間の無駄。特定の部分問題についてはまれに例外がある。#1: 1週間のコンテストなら研究(リサーチ)は全部コンテスト中にやれる — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- AHC067 の wightou 解説「勇者を苦しめる構造3選」: 高得点には勇者に長いパスを約 O(2^k) 回往復させる構造が必要(k はスイッチ種類数)。「ハノイの塔は、解くのに非常に手数がかかる有名な古典パズルです。」とし、ハノイの塔と「相似な機構」をゲートとスイッチで移植する構造を紹介。他に「順次振り分けスイッチ」(奇数回/偶数回訪問で分岐を強制し k 個連鎖で O(2^k))、「再帰的シャトルラン」(各階層で通過回数4倍、自由度高いが実装難)、ハノイ+シャトルランの複合 — [AHC067 editorial (wightou)](https://atcoder.jp/contests/ahc067/editorial/22260)
- 同解説は九連環(Chinese rings)・グレイコード・Baguenaudier には言及していない — [AHC067 editorial (wightou)](https://atcoder.jp/contests/ahc067/editorial/22260)
- AHC067 のその他解説: Kyo25「解法と考察など」、kaede2020 参加記、seven7_2「パスの最も単純な解」等。公式は AHC Radio 配信のみで文章の公式解説なし — [AHC067 editorial page](https://atcoder.jp/contests/ahc067/editorial?lang=ja)
- 九連環の一般的性質: 各環の状態を2進数で表し操作を状態関数として扱える。9環で341手。手順はグレイコードと関係する — [MathWorld Baguenaudier](https://mathworld.wolfram.com/Baguenaudier.html), [chinesepuzzles.org](https://chinesepuzzles.org/nine-linked-rings/), [Academia Sinica 論文](https://www.math.sinica.edu.tw/media/pdf/d383/38302.pdf)
- AHC016 nagiss: グラフを「全頂点間に辺が張られた完全グラフであって、辺の色は白か黒のいずれかであり、ノイズによって色が入れ替わる」と捉え直し(二元対称通信路的な見方)、最尤デコーダの成功確率と自己同型群による厳密計算を行った。また自作 NN が「6頂点のサイクルグラフと三角形2つのグラフを区別することができません」と限界を認識 — [nagiss DeNA blog](https://engineering.dena.com/blog/2022/12/httf-2023-qual/)
- nagiss は首位を失った後、作問者のライブ解説を研究し、544 クラス定式化や5頂点複製のアイデアを取り込んだ(外部知識=作問者解説の吸収) — [nagiss DeNA blog](https://engineering.dena.com/blog/2022/12/httf-2023-qual/)
- Psyho #33: 毎コンテスト後に解説を読む。上位者のコードを読んで理解する — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html), [Psyho tips 翻訳ページ](https://adamstelmaszczyk.github.io/2023/09/06/psyhos-tips-for-programming-contests.html)
- 過去回の上位方針を横断的に引けるリソース: thunder の「AHCまとめ」スプレッドシート — [AHCまとめ spreadsheet](https://docs.google.com/spreadsheets/d/16i1Z-151b2c3dmiPqPzkoMJp5_ilR83TJGNi6iioUPo/edit#gid=676011584)

### Inferences
- 既知構造を探すための具体的な問い(合成): 「操作回数・評価が k に対して指数的に増える機構か(→ハノイの塔、九連環/グレイコード)」「ノイズ付きで情報を送る/識別するか(→符号理論、最尤復号、二元対称通信路)」「クエリで隠れ状態を当てるか(→ベイズ推定、相互情報量最大化、実験計画)」「グラフ識別か(→グラフ同型、自己同型、WL テストの限界 ※nagiss の NN が 6-cycle と 2×triangle を区別できないのは 1-WL の既知の限界と同型)」。
- 小さい N で厳密解・最適構造を全探索し、出てきた数列や構造を OEIS や既知パズルと照合するのは、AHC016 で nagiss が N≤10 の厳密計算から対称性を見出した流れと整合する一般手法と考えられる(OEIS を AHC で使った一次ソースは未確認)。
- ユーザー自身のメモでは AHC067 の想定解を「九連環」としているが、今回確認した wightou の解説ではハノイの塔として説明されている。両者とも指数手数・グレイコード系の再帰構造で近縁だが、公式(AHC Radio)がどちらで説明したかは未確認。

### Gaps
- OEIS や論文検索を AHC/MM 中に使って成果に結びついた一次ソース(参加記)は今回見つけられなかった。
- AHC011(スライディングパズル)など他の「既知パズル型」過去回の参加記は未調査。
- AHC067 公式 AHC Radio の内容(九連環かハノイの塔か)は未確認。

## Q5. よく挙げられる高速化テクニック(bitset、差分評価、再計算回避、時間管理)

### Takeaway
最優先は「差分評価で O(1) 遷移」と「テスト基盤の高速化」。その上で配列の一次元化・番兵・再確保回避・タイムスタンプ配列クリア・時刻取得/乱数/exp のボトルネック確認・SIMD/pragma が定番。高速化の価値は「長い時間制限で回してスコアが伸びるか」で事前に確かめる。

### Cited Findings
- Psyho #17(SA の優先順位): 遷移のプロトタイプ → 評価の高速化 → 温度スケジュール調整(通常3〜4回の実行で足りる)→ 大量テスト → 次へ — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- Psyho #66: 遷移の差分評価を O(1) にする。#68: 競争力のない評価は早期終了 — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- Psyho #16, #67: 評価が非常に速い場合、乱数生成・exp・時刻取得がボトルネックになっていないか確認。時刻取得は高コストなので頻繁に呼ばない — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- Psyho #57, #58, #60, #63–65: N 次元座標を1次元インデックスに。配列は一度だけ確保(ホット関数内の再確保は大幅に遅い)。剰余は遅いので加算+条件付き減算で置換。カウンタ付きの高速クリア配列(タイムスタンプ)を使い全体クリアを避ける。グリッドに番兵の枠を付けて境界判定を省く — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- Psyho #70, #71: クリティカル部分は SIMD で大きく速くなる(自動ベクトル化より intrinsics 直書きの方が確実なことが多い)。GCC では pragma で最適化フラグを指定でき、調整が効くことがある — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- Psyho #56, #69: 性能はジャッジと同じ環境(コンパイラ・OS・CPU)で測る。精密に詰めるならジャッジのコンパイラバージョンに合わせる — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- Psyho #28, #52: 高速化の価値はまず長い時間制限で実行して確かめる。高速化によって反復型手法が必要な反復回数に届き、初めて有効になることがある — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- Psyho #20–#27, #53(テスト基盤): テストはフィードバックループで最も軽視される部分。ローカルテスタ(マルチスレッド+相対スコア必須)を使う。変更が速くなるとテスト速度がボトルネック。テスト実行ごとにソースを保存。結果が不安定ならテスト数を 2〜5K に増やす — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- Psyho #8, #51: 多くの人にとって主な制約はプロトタイピング速度。書き直しではなく小さな差分変更を積み、少なくとも10〜15分ごとにテスト — [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html)
- nagiss(AHC016): 相対スコア下では順位表が不安定なので、ローカルでは mean(ln score) を追跡(0.1 の改善≈相対スコア 1.105 倍)。混同行列を可視化して、チューニングでは見落としていた並び順の欠陥を発見 — [nagiss DeNA blog](https://engineering.dena.com/blog/2022/12/httf-2023-qual/)
- thun-c(AHC030): 時間制限が近づくにつれ候補プールを縮小・反復回数を調整。ローカルとジャッジの時間差に注意 — [thun-c 第3弾](https://qiita.com/thun-c/items/688442aad6a0410545cc)
- Shun_PI(4時間コンテストの時間配分): 考察→実装を2〜3回繰り返し、開始1〜2時間以内に方針確認のためシンプルなコードを提出。60〜120分あたりからパラメータチューニング・定数倍高速化。アイデアが尽きたらビジュアライザを見る — [Shun_PI slides](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku)
- 長期戦の姿勢: Psyho は(2026年の AtCoder World Tour Finals の解説で)有望なものに早めにコミットし残り時間で性能を絞り出す方がよいと述べた、と報じられている — [OfficeChai](https://officechai.com/miscellaneous/after-finishing-2nd-last-year-openai-is-dominating-the-atcoder-coding-competition-2026/) ※二次ソース(ニュース記事)

### Inferences
- bitset 自体を明示的に推すソースは今回の範囲では見つからなかったが、Psyho の SIMD 推奨(#70)と同じ「ワード並列化」の系譜と位置づけられる。
- 早期探索フェーズの時間管理として「1〜2時間(長期なら初日)で単純解を提出→順位で大方針の当否を判定→切替判断」(Shun_PI)と「有望なものに早めにコミット」(Psyho)は整合する。

### Gaps
- bitset を用いた高速化の具体的な AHC 事例の一次ソースは今回取得できなかった。
- 長期 AHC(1〜2週間)向けの時間配分を体系的にまとめた日本語資料は未調査(Shun_PI は短期4時間向け)。
- 書籍『ゲームで学ぶ探索アルゴリズム実践入門』(thunder)の内容要約は直接確認できていない(同著者の Qiita シリーズで代替)。

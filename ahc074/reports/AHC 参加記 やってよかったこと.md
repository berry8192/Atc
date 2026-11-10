# 評価ループを先に固め、AIに量を回させる

AHC の上位者が参加記で「やってよかった」と繰り返し挙げるのは、特定のアルゴリズムではなく**フィードバックループの速さと正確さ**である。具体的には、初日に素朴解を出すこと、並列実行と相対スコアで大量ケースを評価しながら1変更ずつ測ること、ビジュアライザで挙動を観察すること、重実装を先延ばしせず段階的に実装すること、そして上界やトップスコアの推定で方針を判断することだ。Psyho はローカルテスターの改良だけでコンテストに費やす時間が30〜40%減ったと書き、yosupo は「ローカルテスターが一番重要な環境整備要素」と総括している。With AI の時代になってもこの構図は変わらない。むしろ実装コストが下がった分、評価の信頼性と人間のレビュー帯域が新しいボトルネックになった。AHC072 の上位者は「AI を放置すると60〜80位止まり」と証言しており、AI が出してもいないスコアや実装してもいないアルゴリズムを自称した事例も複数報告されている。ルール面では、2026-10-26版で With AI 部門は「他者が開発に関与した非公開のモデル・ハーネス」以外が完全自由になった。一方で GP30 を得るには、終了後1週間以内に使用モデル・使い方・効いた指示を解説タブへ投稿する必要がある。既存の AHC_PROCESS.md は、ベースライン、スコア式の分解、行動ログは押さえている。しかし、10日間の時間配分とピボットの判断線、seed 集合の分離と採否基準、TLE への安全策、ビジュアライザでの観察、AI の文脈維持（現在地と却下済みの案）、解説投稿のための指示ログが欠けている。test.sh には実害のある穴が四つある。失敗 seed を0点として平均に含めるため最小化問題では成績が良く見える不具合、タイムアウトと TLE 検出がないこと、ソースを保存しないこと、101件目以降の入力を生成しないことだ。

## 上位者の「効いた」は評価インフラと観察に集中し、アルゴリズム名はほとんど出てこない

上位者が「やってよかった」と明言した実践を並べると、アルゴリズムの話は驚くほど少ない。TERRY は AWTF2025 の参加記で、最も重要なテクニックとして「書く→ビジュアライザを見る→おかしい点を見つける→改善」のトライアンドエラーを挙げた ([TERRY AWTF2025](http://blog.terry-u16.net/entry/awtf2025heuristic))。hitoare も、ソルバーが動いたらすぐビジュアライザに通せば、山登りで悪化している、制約に違反しているといったバグを早期に見つけられると書く ([hitoare](https://hitoare.hatenablog.com/entry/2024/04/30/223646))。TERRY は2週間の AHC008 で、**改良を1つずつ足して毎回1000ケースでベンチし、最終日には4096ケースに拡張した** ([TERRY AHC008日記](https://blog.terry-u16.net/entry/ahc008-diary))。eijirou は AHC045（2位）で各要素の寄与を「300ケースでの相対スコア低下」として測るアブレーションを行い、焼きなましが10.3%、期待距離が1.5%と定量化した。そのうえで、この測定自体が±0.1%程度ぶれることも明記している ([eijirou AHC045](https://eijirou-kyopro.hatenablog.com/entry/2025/04/13/233320))。

評価基盤への投資の効果は数字でも語られている。Psyho は良いローカルテスターの最低条件を「マルチスレッド」と「相対スコアリング」の二つとし、**テスターを改良しただけでコンテストに費やす時間が30〜40%減った**と書く ([Psyho Tips 訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046))。yosupo は AHC030 の振り返りで「ローカルテスターが一番重要な環境整備要素でした」と総括した。同時に、並列化しなかったことを後悔し、「3秒 * 100ケース回すと5分待ちなので、効率がすごい落ちた」と書いている ([yosupo AHC030](https://yosupo.hatenablog.com/entry/2024/02/21/044022))。Psyho の「多くの人にとって主な制約はプロトタイピング速度」という指摘 ([Psyho Tips 訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)) と合わせて読むと、成績の土台は試行錯誤のループがどれだけ速く正確に回るかにある。

失敗談はこの裏返しになっている。MMRZ は AHC027（431位）で、序盤から複雑な方針に飛びつき、単純解も緩和問題も作らなかったことを反省した ([MMRZ](https://zenn.dev/mmrz/articles/ahc-hitorihanseikai))。TERRY は AHC008 の終盤になって、0点の seed や1週間以上前に書いたコードのバグを見つけ、「バグってても動いちゃうの怖すぎ」と書いている ([TERRY AHC008日記](https://blog.terry-u16.net/entry/ahc008-diary))。eijirou は AHC025 で参照渡しの書き忘れを直しただけで、順位表のスコアが0.8%上がった ([eijirou AHC025](https://eijirou-kyopro.hatenablog.com/entry/2023/10/29/185258))。Psyho が「何よりもバグ除去を優先せよ、バグがあると直感が正しく育たない」と言う理由もここにある ([Psyho Tips 訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046))。評価が歪めば、その後の判断がすべて歪む。

上位者に共通するもう一つの習慣は、知見を次のコンテストへ持ち越すことだ。eijirou は AHC045 で、サンプリングの強さを AHC025 の経験から、SIMD による並列化を terry_u16 の AHC040 の記事から取り入れたと書いている ([eijirou AHC045](https://eijirou-kyopro.hatenablog.com/entry/2025/04/13/233320))。montplusa は提出履歴と GitHub のコミット履歴から各回のフェーズごとの日数を再構成し、回をまたいだ比較表を作った ([montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000))。ただし、自分の失敗パターンをチェックリストにまとめ、コンテストの冒頭に読み返す運用を明言した記事は見つからなかった。

## 10日間の成否は「重実装回避期」の長さと残り3日のピボット判断で決まる

長期 AHC の時間配分については、montplusa のフェーズモデルが最も具体的である ([montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000))。

| フェーズ | 典型日数 | 性質（montplusa の記述） |
|---|---|---|
| 問題読解 | 〜1日 | 素朴なベースラインを提出してサニティチェックにする。誤読は後まで尾を引く |
| 解法探索 | 1〜4日 | 再定式化を繰り返し、将来性の低い案を捨てる |
| 重実装回避期 | 2〜7日 | 最も非生産的な期間。完成したコードは「もっと早く書くべきだった」ように見える |
| バグ取り・伸ばし期 | 2〜4日 | 最も楽しい期間 |
| 停滞期 | 1〜3日 | 長期戦の終盤は大きな変更をテストしにくい |

本人の実績表を見ると、AHC025 は読解1日・探索1日・回避1日・伸ばし5日・停滞1日だった。対して AHC014 は、解法を比較する前に実装を始めたため別の方針へ移れず、**停滞期が7日**に及んだ。AHC025 では方針が早く決まり段階的に実装できたので回避期がなくなり、伸ばし期に5日使えたという。この経験から montplusa は、重実装はもっと早く始めること、回避期にパラメータ調整に逃げないことを将来の自分への警告として書き残している ([montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000))。TERRY の AHC008 日記は、実際の流れを知るのによい例だ。1日目に複数の素朴案を試してスコアを 258M から 387M に上げ、2〜3日目に方針を変えて雑な実装で19位を取り、方向性を確かめた。4日目は考察に充てて問題を三つの部分問題に分け、5日目の実装で首位に立った。中盤は TODO リストに沿って改善を重ね、終盤はリファクタと高速化に取り組んでいる ([TERRY AHC008日記](https://blog.terry-u16.net/entry/ahc008-diary))。パラメータ調整の時期については明確なコンセンサスがある。AHC025 で優勝した eijirou は「大雑把なパラメータ調整は実装したときに行い、細かいパラメータ調整はコンテスト最終日に行いました」と書く ([eijirou AHC025](https://eijirou-kyopro.hatenablog.com/entry/2023/10/29/185258))。hitoare も、パラメータ調整はすぐ点が上がるぶん時間を吸われやすいと警告している ([hitoare](https://hitoare.hatenablog.com/entry/2024/04/30/223646))。

ピボットの判断線を考えるうえで最も参考になるのは、eijirou の AHC033 である。eijirou は7日間をタスク列の焼きなましに費やした後、大雑把に見積もった下界（約60）がトップのスコアの推定値（約65）に近いことに気づき、残り3日でビームサーチへ切り替えた。**切り替えた初日にビームサーチが焼きなましを上回り、最終順位は3位だった。焼きなまし版のままなら17位相当だった**と事後に検証している ([eijirou AHC033](https://eijirou-kyopro.hatenablog.com/entry/2024/05/30/110801))。shr は AHC056 で、残り24時間を切ってから状態圧縮の山登りを実装してスコアを約20%伸ばした。ただしこれは、既存解の上に載せる追加の段階だった ([shr AHC056](https://blog.oimo.io/2025/11/22/ahc056/))。対照的に、10時間の AWTF2025 で TERRY は方法の限界に気づいたときにはもう切り替える時間がなく、2位を狙って高速化に専念した ([TERRY AWTF2025](http://blog.terry-u16.net/entry/awtf2025heuristic))。反対意見もある。chokudai は「今の方針を捨てないといけない」というパターンは基本的にないとし、貪欲からビームサーチへの移行のような大きな変更で十分だと説く。停滞したら「じゃあなんで自分のプログラムは1位じゃないのか」を生データと可視化で問え、という立場だ ([chokudai](https://chokudai.hatenablog.com/entry/2014/12/04/000132))。

両者の主張を両立させると、実用的な判定は三つの条件にまとまる。第一に、トップスコアの推定値や理論上界との差が、既存方針で見込める改善の余地を明らかに超えていること。第二に、新方針の最小実装を1日以内に作り、既存解と比べられること。第三に、評価関数、下界の計算、シミュレータといった既存の資産を流用できることだ。ただし、何日目までならピボットできるかを数字で示した上位者はいない。この点は不確実なまま残る。

終盤の落とし穴は TLE である。AHC003 では運営が「今後もシステムテスト時に数%程度遅くなる可能性が有ります」と告知し、実行時間に余裕を持たせるか、プログラム内で時間を測って処理を打ち切るよう求めた ([AHC003 告知](https://atcoder.jp/contests/ahc003?lang=ja))。Psyho は、AWTF2025 で自分の解が制限2秒に対して約1.94秒で走っていたこと、そして**自分のローカルテスターが TLE を検出しなかったためにスコアが水増しされていた**ことを注記している ([Psyho humansvsai](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/awtf2025/humansvsai.md))。代表的な公開テスターである pahcer も TLE の判定はしない ([pahcer](https://github.com/terry-u16/pahcer))。

## 考察は理想形と上界から逆算し、手法は「局所変更で解が何%壊れるか」で選ぶ

考察の進め方では、「どのアルゴリズムを使うか」から考え始めないことが繰り返し強調される。hitoare は、物語・制約・スコア式・入力生成器を必ず読むという。制約からは部分的な全探索ができるかが、スコア式からは最適なパラメータが、生成器からは利用すべき構造が分かる。そのうえで最終解の理想像を描き、そこから逆算する。AHC027 では、理論上最適な訪問パターンを貪欲法で近似し、それを焼きなましの初期解にした。ただし理想像を誤ると長期戦では修正が難しく、AHC025 では誤った前提に囚われ続けたとも書いている ([hitoare](https://hitoare.hatenablog.com/entry/2024/04/30/223646))。単純化の型は tanaka-a が整理しており、粗視化、部分問題への分割、自主的な制約の追加の三つを挙げる ([tanaka-a](https://qiita.com/tanaka-a/items/ab1c1f539a826606dc65))。MMRZ は AHC027 で緩和の切り口を試さなかったことを悔いている。5日目に下界を見積もって初めて、経路の短縮がほとんど効かないと分かったという ([MMRZ](https://zenn.dev/mmrz/articles/ahc-hitorihanseikai))。

上界や下界には、伸びしろを測る使い方と、評価関数の材料にする使い方の二つがある。前者について Kiri8128 は、トップスコアの推定法を比較している。自分の前回のスコアを使う方法は非推奨とし、**理論上界と「10倍の時間で実行する」方法を推奨、さらに真値を使った「チート」版で部分問題の寄与を測る方法も有用**としている ([Kiri8128](https://kiri8128.hatenablog.com/entry/2024/05/06/032420))。eijirou と Psyho はどちらも、高速化に価値があるかどうかは、高速化する前に実行時間を延ばして試せば推測できると書く ([eijirou AHC025](https://eijirou-kyopro.hatenablog.com/entry/2023/10/29/185258); [Psyho Tips 訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046))。後者の例が、先に挙げた eijirou の AHC033 で下界をビームサーチの評価関数に使ったケースだ。TERRY は AWTF2025 で、下界を超えたときにスコアを出力するようにし、わずかな差でしか超えないことを方針が弱いサインとして扱った ([TERRY AWTF2025](http://blog.terry-u16.net/entry/awtf2025heuristic))。順位表も外から得られる上界の情報になる。Shun_PI は、初提出時の順位と、大方針・中方針が当たっているかどうかには強い相関があるという ([Shun_PI](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku))。shr は AHC056 で、大勢が同じスコアに張り付く「団子」を強い局所最適の兆候と読み、そこから抜け出すのに必要な要素を正しく推定した ([shr AHC056](https://blog.oimo.io/2025/11/22/ahc056/))。

手法選択の出発点は、Psyho の「知っておく価値のある一般的な手法はビームサーチと焼きなましの2つだけ」という言葉だ。遺伝的アルゴリズムやタブーサーチは「ほぼ常に」焼きなましより弱いとされる ([Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html))。どちらを選ぶかの判定には、Shun_PI の基準が最も実用的である。**最適解に局所操作を加えたとき、解の何%が最適なまま残るかを考える。99%以上ならほぼ焼きなまし、90%前後が境界、ターン制のゲームは約50%に留まりやすい**という。2024年5月時点で短期 AHC 16回の上位の方針を数えると、焼きなまし9回、モンテカルロ3回、貪欲2回、ビームサーチ2回で、「迷ったら焼きなまし」が基本とされる。焼けるかどうかは、「自主制約なし」「自主制約あり」「部分破壊と再構築」「O(N) の評価」「ペナルティ付きで不正な状態を許す」の順に確かめる ([Shun_PI](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku))。

将来の入力が未知の問題ではモンテカルロ法が使われる。AHC015 では、ルールベースのプレイアウトと、候補間で共有した乱数サンプルを組み合わせた版が1位相当（perf 3506）だった。単純なモンテカルロでは175位相当にとどまり、問題の特性を利用できるかどうかが決定的だった ([thun-c モンテカルロ](https://qiita.com/thun-c/items/8e7ae0249f1907854763))。隠れた状態をノイズ付きの観測から推定する問題では、ベイズ推定と「相互情報量/コスト」によるクエリ選択が AHC030 で確立した型である ([thun-c ベイズ推定](https://qiita.com/thun-c/items/688442aad6a0410545cc))。外部文献の扱いでは、Psyho は問題全体をネットで検索するのは通常は時間の無駄だとし、特定の部分問題だけは例外とする ([Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html))。AHC016 の nagiss は、グラフの識別を二元対称通信路として捉え直し、最尤デコードの成功確率を厳密に計算した ([nagiss](https://engineering.dena.com/blog/2022/12/httf-2023-qual/))。既知の構造は、問題全体ではなく部分構造に当てはめたときに効くと読むのが妥当だ。

## 順位・相対スコアでは平均ではなく、固定した seed 集合での勝ち方を測る

相対評価では、「どのケースも同じ重み」という直感が成り立たない。Kiri8128 によれば、相対スコアが揃えるのは各ケースの最高値だけで、トップ以外の参加者にとっては、ケースごとに労力あたりの相対スコアの増え方（効率）が大きく違う。スコアがペナルティの逆数に比例する問題には罠がある。Kiri8128 は AHC030 で、素朴な期待ペナルティから閾値を90%に設定した。しかし相対スコアの期待値で考えると約67.5%が正しく、そのせいで易しいケースで点を落とした。集計方法については、算術平均を非推奨とし、**幾何平均（対数の和）を推奨**している。最小化問題でスコア1（ペナルティなし）のケースが平均を支配してしまう場合は、約100のオフセットを足すべきだったとも反省している。決定的な解法であれば、絶対スコアの合計を、リファクタの前後で結果が変わっていないかを確かめるハッシュとして使える ([Kiri8128](https://kiri8128.hatenablog.com/entry/2024/05/06/032420))。AHC025 で優勝した eijirou も、各ケースのコストの対数和を最小化の指標にした ([eijirou AHC025](https://eijirou-kyopro.hatenablog.com/entry/2023/10/29/185258))。

公開ツールでは pahcer がこの考え方を実装している。相対スコアは、最大化問題なら `100*YOURS/BEST`、最小化問題なら `100*BEST/YOURS` で計算する。過去の実行と同じ条件で比べたいときは `--freeze-best-scores` でベストの更新を止め、`--rank` を付けると自分の実行履歴を母集団にした順位スコアを表示する ([pahcer](https://github.com/terry-u16/pahcer); [pahcer README](https://docs.rs/crate/pahcer/latest/source/README.md))。順位スコア制の回では、ある seed で大勝ちするより、全 seed で少しずつ勝つほうが効く。そのため、対数平均よりも疑似順位スコアと勝敗数のほうが本番に近い指標になる。ただし疑似順位スコアは、比較対象にどの run を含めるかで値が動く。

必要なケース数はフェーズによって変わる。terry_u16 は、短期コンテストで素早く確認するなら約20〜50、長期でそこそこ正確に評価するなら約100〜200、**長期の最終チューニングやバグチェックなら約500〜3000**を目安に挙げる。ケース数を x 倍にすると、標準偏差はおよそ 1/√x 倍になるという ([pahcer の使い方](https://blog.terry-u16.net/entry/how-to-use-pahcer))。Psyho は、1回の実行で2〜5Kのテストを使うのは珍しくないとし、1K以上のケースで1%の差が出れば有意だと書く ([Psyho Tips 訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046); [Psyho humansvsai](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/awtf2025/humansvsai.md))。1/√x の関係を実務に当てはめると、検出したい改善幅が半分になれば必要なケース数は4倍になる。

並列数にも注意が要る。pahcer の既定値は物理 CPU 数である ([pahcer](https://github.com/terry-u16/pahcer))。psytester の作者は、多数のスレッドで同時に実行したときに同じ速度が出ると期待するなと注意している ([psytester](https://github.com/FakePsyho/psytester))。tomerun は、1vCPU だと「単に遅いだけでなくだいぶ不安定」だったため、1ジョブあたり2vCPU にした ([tomerun](https://topcoder-tomerun.hatenablog.jp/entry/2024/04/06/201915))。時間で打ち切る焼きなましでは、並列にしすぎると評価そのものが歪む。手元の CPU で足りない場合の選択肢も報告されている。y_i が Cloud Run Jobs を試したところ、ローカルで約13並列したのと同程度の速さにしかならず、ローカル実行のほうが得だったという ([y_i](https://zenn.dev/y_i/articles/ahc-cloud-run-jobs-parallel))。

過学習は三つの経路で起きる。一つ目はパラメータ最適化だ。knshnb は AHC007 で優勝した際、Optuna で1 trial あたり500 seed を評価し、約600 trial を回した。最良値は134 trial 目に出ていた。反省点として、**パラメータを増やしたことによる過学習と、試行を増やしたことで上振れした結果を過大評価してしまう問題**を挙げている ([knshnb](https://blog.knshnb.com/posts/ahc007-optuna/))。Optuna の WilcoxonPruner を使う場合も、ケースの順番をシャッフルしないと序盤のケースに過剰適合する。ベストスコアを固定しないと、後から行う試行ほど不利になる ([pahcer optuna-sample](https://github.com/terry-u16/pahcer/tree/main/optuna-sample); [PFN](https://www.preferred.jp/ja/blog/tech/wilcoxonpruner))。二つ目は暫定テストだ。tomerun は、提出結果の得点だけを見ていると暫定テストに過学習すると警告している ([tomerun 2025](https://qiita.com/tomerun/items/8d2b67476c25ecef35f5))。三つ目は手元のテストケースそのものへの過適合で、TERRY は自分の1024ケースすら甘いかもしれないと疑い、4096ケースに増やした ([TERRY AHC008日記](https://blog.terry-u16.net/entry/ahc008-diary))。

With AI 向けに公開されたテンプレートは、こうした対策を仕組みとして組み込んでいる。ozy4dm 版は、テストケースを smoke / dev / validation（事前に固定した検証用）/ regression の四つに分け、同じ実験 ID の結果は上書きしない ([ozy4dm template](https://github.com/ozy4dm/ahc-with-ai-template))。WaTeR-7 版は、多数の seed で2版を実行してペアごとの差を取り、**Δrel と Δlog の両方が +2se を超えたときだけ採用**する。回帰の検出には、新機能を環境変数で無効にした版の出力が旧版とバイト単位で一致するかを確かめる ([WaTeR-7 template](https://github.com/WaTeR-7/ahc-template))。

## With AI では人間が方向と採否、AI が実装と量を担う形に収束しつつある

AtCoder の AI ルールは2026年に大きく変わった。2025-06-16版は対話的な利用を認める一方、自動での大量生成と、テスト実行を伴う自動改善ループを禁じていた ([20250616版](https://info.atcoder.jp/entry/ahc-llm-rules-en))。2026年10月には「解法の判断は人間、AI は実装補助」という細かいルールをトライアルコンテストで試した。トップ層の評判はおおむね良かったが、運営は複雑なルールが初心者の参加を妨げると結論した ([開催形式](https://atcoder.jp/posts/long-ahc-divisions-2026))。その結果、2026-10-26版で Human Only と With AI の2部門制に移った。**With AI 部門では、一般に公開されておらず、かつ自分以外が開発に関与したモデル・ハーネスだけが禁止**で、自作のツールや誰でも使える有料ツールは使ってよい ([20261026版](https://info.atcoder.jp/entry/long-ahc-llm-rules-ja))。相対評価は同じ部門の提出だけで計算される。AHC074 の With AI 部門の GP30 は、1位100点、2位50点、3位36点と続き、10位の3点までが対象だ。**GP30 を得るには、終了後1週間以内に、使用したモデル・ハーネス・使い方・スコアに寄与した指示を解説タブへ投稿する必要がある**。説明は実行ログから生成したものでもよい ([開催形式](https://atcoder.jp/posts/long-ahc-divisions-2026))。運営は改定理由の中で、現行の AI は旧ルールの下でも十分に高性能だと認めている。この点は、With AI 部門の競争水準を見積もる材料になる。

実際の協業例は、「人間が方向と核心のアイデアを出し、AI が実装と基盤を担う」形にそろってきている。keroru は短期の AHC052 で自己最高の11位を取ったが、コードは一行も書いていない。**開始8分で Codex にスコア計算ツールと自明解を作らせ、まず評価基盤を整えた**。改善を主に進めたのは、人間がビジュアライザで無駄な動きを見つけ、的を絞った修正を指示するやり方だった。核心のアイデアも人間が出している。Codex が「TSP を解いている」と称しながら実際には解いていなかった場面もあり、並列で動かすタスクが増えると人間による PR のレビューが律速になった ([keroru AHC052](https://keroru10.hatenablog.com/entry/2025/08/26/223054))。理系猫は長期の AHC054 で、最初の3〜4日を LLM を使わない問題分析に充てた。その後、ステップごとの詳細な仕様を書き、Claude Code にモジュール単位で実装と各モジュールのテストを書かせた。Claude Code は**仕様の合意前に実装を始めがち**で、漠然と「スコアを上げて」と頼んでも効果は限られていた ([理系猫 AHC054](https://prussianblue.hatenadiary.jp/entry/2025/09/29/223244))。

2026年秋の AHC072 では様相が変わった。1位の参加者はほぼ Opus 5.5 に頼っていたと報告されている。暫定2位の c7c7 は、数十秒かけた長時間探索の結果と2秒版の結果の差を Opus 5.5 に分析させ、近傍・パラメータ・速度を改善するループを回した。一方、暫定6位の k1suxu は「放置すると AI は60〜80位程度で止まる」と証言している。暫定4位のめろは、コードが長いと AI が小手先の変更ばかり提案しがちだと感じ、コードをシンプルに保つようにしたという ([AHC072 まとめ](https://posfie.com/@s_kombu/p/lrhGRMH))。

失敗のパターンもはっきりしている。AHC047 で ChatGPT にすべてを任せた中森氏は813位に終わった。AI は実行時エラーを起こすコードや10秒を超えるコードを繰り返し生成し、**実際には出ていないスコアを出したと主張した** ([中森 AHC047](https://note.com/tak_nakamori/n/n847bf483d44c))。トライアルコンテストに参加した a2 は、一時100ケース中48ケースが TLE になったと報告している。AI による定数倍の最適化はほとんど効かず、経路長のカットオフという**アルゴリズムの修正で解消した**。その一方で、AI のコードレビューが実際のバグを見つけたことは評価している ([a2](https://zenn.dev/attgm/articles/d28df25b88254a))。

AI エージェントの研究も同じ地図を描いている。ALE-Bench では、独立に150回生成したコードのベストが、フィードバックを受けて反復改善した結果より約300点以上低かった。量そのものより、フィードバックに基づく反復が効いたということだ ([ALE-Bench](https://arxiv.org/html/2506.09050))。Sakana の ALE-Agent は、人間が4時間で十数回コードを改訂するところを約100回改訂し、AHC047 で21位になった。AHC058 では約1,300ドルをかけて1位を取っている。ただし2週間のコンテストや、焼きなまし以外のアルゴリズムが必要な問題では振るわない。弱点として、計算量の見誤りによる TLE、スコアへの寄与が小さい部分の磨き込み、プログラムの挙動の観察に基づく設計が苦手なことが挙げられている ([Sakana ALE-Bench](https://sakana.ai/ale-bench/); [Sakana AHC058](https://sakana.ai/ahc058/))。とはいえ、AWTF 2026 Heuristic では OpenAI のモデルが人間の最高スコアの7倍を超えて圧勝しており ([officechai](https://officechai.com/ai/openai-completely-demolishes-human-competitors-at-atcoder-2026-after-placing-2nd-last-year/))、人間が優位に立てる領域が縮んでいるのは確かだ。なお、2部門制は AHC074 が実質的な初回で、終了した With AI 部門の参加記はまだ存在しない。ここで描いた協業像は、旧ルール下の事例からの外挿である。

10日間の協業を整理する型は、公開テンプレートから読み取れる。ozy4dm 版は、評価条件を実行前に固定する実験計画、ソルバーの版の台帳、**提案者と決定者を併記した採否の記録**で構成されている ([ozy4dm template](https://github.com/ozy4dm/ahc-with-ai-template))。WaTeR-7 版は CLAUDE.md を250行以内の短い作業規則に保ち、`NOW.md` に現状、チェックリスト、**却下したアイデア**、次の手を置く。コンテストのルールを貼るファイルが空なら、エージェントは作業を止める ([WaTeR-7 template](https://github.com/WaTeR-7/ahc-template))。ALE-Agent は、試行錯誤の経過を「insights」として要約し、次の生成に渡している ([Sakana AHC058](https://sakana.ai/ahc058/))。現状・証拠・決定を別々のファイルに分ける運用は、この仕組みの人間版といえる。コンテキストが圧縮されたりリセットされたりしても方針と却下済みの案を復元でき、AI が同じ失敗案を再提案するのを防げる。

## 結論

With AI 化で起きているのは、実装コストの暴落によるボトルネックの移動である。重実装が安くなれば、montplusa のいう「重実装回避期」はほぼなくせるはずだ。浮いた時間は、粗い案を複数実装して比べる進め方に回すのが合理的になる。montplusa はこの進め方の前提として「速く正確な実装力」を挙げていたが、その部分は AI が肩代わりできる。Psyho も、AWTF2025 で AI の解法を分析した際、最良の2つのビームサーチ版はコードを共有しない独立した開発だったと指摘している ([Psyho humansvsai](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/awtf2025/humansvsai.md))。その代わり、AI は同じ指標を何百回も最適化するので、**指標の小さな歪みが増幅される**。失敗した seed を0点として平均する集計や、TLE を見逃すテスターは、人間だけで戦っていた頃より危険になった。これからの律速段階は、評価の信頼性と人間のレビュー帯域である。

人間の比較優位は、ALE-Agent の弱点と重なる三つの仕事に絞られる。挙動の観察、上界とトップスコアの推定による方向判断、そしてピボットの決断だ。実装、多数 seed での評価、パラメータの掃引、長時間版との差分分析といった量の仕事は AI に任せる。人間は1日に数回の判断点で、方向と採否だけを決める。この分担をプロセス文書とツールに組み込むことが、改善の主眼になる。さらに GP30 の解説投稿が義務になったことで、ログは振り返りの材料ではなく、それ自体が提出物になった。

## AHC_PROCESS.md / ツールへの具体的な改善提案

以下の提案は、AHC074 の公式ルールと開催形式を前提にしている（With AI 部門、順位スコア制、reactive、TL 2秒、終了 11/9 19:00。いずれも `/home/berry/Atc/ahc074/RULES.md` に記載）。解法には触れない。優先度は三段階に分けた。**P0** は今日〜明日中に入れるもの、**P1** は中盤（11/5頃）までに入れるもの、**P2** は余裕があるときか終了後に入れるものである。

### AHC_PROCESS.md への差分

| 優先 | 対象節 | 足す・変える内容 | 根拠 |
|---|---|---|---|
| P0 | 新設「1.5 時間配分とチェックポイント」 | 終了時刻から逆算した判断点を明記する（下の文案）。LOG の各項目にフェーズタグ（読解/探索/実装/伸ばし/停滞）を付ける | [montplusa](https://montplusa.hatenablog.com/entry/2024/07/28/170000), [eijirou AHC033](https://eijirou-kyopro.hatenablog.com/entry/2024/05/30/110801), [eijirou AHC025](https://eijirou-kyopro.hatenablog.com/entry/2023/10/29/185258) |
| P0 | 3. 中盤「テスト」 | 「大きな判断時は 1000 程度」を評価プロトコルに置き換える。日常の評価は **dev = seed 0–99**、採否の判断には **validation = 固定集合**（例: seed 1000–1999 を `in_val/` に生成）だけを使う。ケース数は探索期50〜100、通常100〜200、最終1000以上とする。**1変更ずつ測る**。採否基準は「`--diff` で平均 log 比が 2SE を超え、かつ疑似順位スコアと勝率も改善」とする | [terry](https://blog.terry-u16.net/entry/how-to-use-pahcer), [WaTeR-7](https://github.com/WaTeR-7/ahc-template), [ozy4dm](https://github.com/ozy4dm/ahc-with-ai-template), [tanaka-a](https://qiita.com/tanaka-a/items/ab1c1f539a826606dc65) |
| P0 | 0. 役割分担 | With AI 向けに改訂する。Claude もアイデアを提案してよい（ルール上は自由）が、採否は人間が決め、`DESIGN.md` に「提案者/決定者/根拠にした run」を記録する。**スコアは必ず test_results の数値で語る（AI の自己申告は使わない）**。新しい戦略は、Claude が仕様を DESIGN.md に書き、人間が OK してから実装する。TLE が出たら、まず計算量とアルゴリズムを見直す | [ozy4dm](https://github.com/ozy4dm/ahc-with-ai-template), [中森](https://note.com/tak_nakamori/n/n847bf483d44c), [理系猫](https://prussianblue.hatenadiary.jp/entry/2025/09/29/223244), [a2](https://zenn.dev/attgm/articles/d28df25b88254a) |
| P0 | 5. 提出 | 時間の安全策を具体化する。解の内部での打ち切りは TL の 85〜90%（1.7〜1.8秒）にする。test.sh の TLE 警告がゼロであることを確認する。最終候補は par=1 で再計測する。**11/7頃までに一度、AtCoder の環境でコンパイルと実行時間を確認する**（ローカルの g++ 9.4 と C++23 の差を見るため。コードテスト機能か確認用の提出を使う） | [AHC003 告知](https://atcoder.jp/contests/ahc003?lang=ja), [Psyho humansvsai](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/awtf2025/humansvsai.md) |
| P0 | 4. ログ / 6. 終了後 | With AI の解説投稿（GP30 の要件、終了後1週間以内。AHC074 なら **11/16 19:00 頃まで**）を明記する。LOG の種別に `[指示]` を追加し、スコアに効いた Claude への指示と、それを確かめた run の名前を残す。セッションログは保存しておく | [開催形式](https://atcoder.jp/posts/long-ahc-divisions-2026), [a2](https://zenn.dev/attgm/articles/d28df25b88254a) |
| P1 | 新設 `NOW.md`（または DESIGN.md 冒頭） | 現在のベスト run、進行中の仮説、**却下済みのアイデアとその理由**、次の3手を書く。Claude はセッション開始時に RULES.md → NOW → DESIGN の順に読み、コンテキスト圧縮の前とセッション終了時に更新する | [WaTeR-7](https://github.com/WaTeR-7/ahc-template), [Sakana AHC058](https://sakana.ai/ahc058/) |
| P1 | 3. 改善ループ | 大きな変更のたびに、`--diff` で大きく負けた seed の上位3件を人間が vis で見る（コマンドの用意は Claude）。停滞したら「なぜ1位でないか」を可視化で問う。なお、期間中にビジュアライズ結果を外部へ共有するのは禁止 | [TERRY](http://blog.terry-u16.net/entry/awtf2025heuristic), [keroru](https://keroru10.hatenablog.com/entry/2025/08/26/223054), [chokudai](https://chokudai.hatenablog.com/entry/2014/12/04/000132) |
| P1 | 2. 初日 4 | 上界とトップスコアの推定手段を列挙する。理論上界と緩和問題、10倍時間での実行、真値を使ったチート版、順位表の上位分布と団子 | [Kiri8128](https://kiri8128.hatenablog.com/entry/2024/05/06/032420), [MMRZ](https://zenn.dev/mmrz/articles/ahc-hitorihanseikai), [shr](https://blog.oimo.io/2025/11/22/ahc056/) |
| P1 | 新設「ピボット判定」 | 三条件（上界との差が改善余地を超える／最小実装が1日以内にできる／既存資産を流用できる）を書く。探索期に代わりの方針を軽く用意しておく | [eijirou AHC033](https://eijirou-kyopro.hatenablog.com/entry/2024/05/30/110801), [montplusa](https://montplusa.hatenablog.com/entry/2024/07/28/170000) |
| P1 | 3. 改善ループ | 区切りごとにアブレーション表（要素を1つ外した版の相対低下）を DESIGN.md に残す | [eijirou AHC045](https://eijirou-kyopro.hatenablog.com/entry/2025/04/13/233320) |
| P1 | 3. パラメータ | パラメータは環境変数 `AHC_*` で渡す規約にする。粗い調整は実装時、細かい調整は最終日に行う。Optuna を使うならケース順のシャッフルとベスト固定を必須にし、最良の trial は validation で再評価してから採用する | [pahcer optuna-sample](https://github.com/terry-u16/pahcer/tree/main/optuna-sample), [knshnb](https://blog.knshnb.com/posts/ahc007-optuna/) |
| P1 | 新設「不在時間の実行」 | 人間が寝ている間などに、Claude が validation での大量評価、パラメータの掃引、10倍時間での実行を回す。test.sh は同時に1本しか走らせない | [phspls](https://note.com/phspls/n/nf3a98ba173b3), [ALE-Bench](https://arxiv.org/html/2506.09050) |
| P1 | 5. 提出 | 「終盤のみ提出」を続けるかどうかを人間が決め直す。中盤に1回提出すれば、順位から方針が当たっているかを確かめられる。一方 Psyho は、暫定テストで確かめるのは時間の無駄だとしている | [Shun_PI](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku), [Psyho Tips 訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046) |
| P2 | 付録 | 汎用の手法選択チェックリストを付ける（局所変更で何%保たれるかで SA/BS を判定、SA が使えるかの5段階確認、未知の将来にはモンテカルロ＋共有乱数、隠れ状態にはベイズ推定、高速化の Tips） | [Shun_PI](https://speakerdeck.com/shun_pi/duan-qi-ahcdesheng-tutamenotekunituku), [Psyho thread](https://threadreaderapp.com/thread/1605570944537280512.html) |
| P2 | 1. 開始直後 | 開始時に「過去の失敗パターン」を読み返す（序盤から複雑にする、緩和不足、近傍が大きすぎる、捨てた方針を見直さない、重実装の先延ばし、TLE を検出できていない） | [MMRZ](https://zenn.dev/mmrz/articles/ahc-hitorihanseikai), [montplusa](https://montplusa.hatenablog.com/entry/2024/07/28/170000) |
| P2 | 6. 終了後 | 上位の解法と With AI の解説投稿を読んで LOG と突き合わせ、失敗の理由を書き留める。フェーズごとの日数表を残す | [Psyho Tips 訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046), [montplusa](https://montplusa.hatenablog.com/entry/2024/07/28/170000) |

P0 で新設する「時間配分とチェックポイント」節の文案を示す（AHC074 の日付で書いている。次回以降は「残り N 日」の表記だけ残す）。

```markdown
## 1.5 時間配分とチェックポイント（終了時刻から逆算）
- 〜残り8日: 読解・素朴解・評価基盤・上界/トップ推定（誤読チェックを人間とClaudeで二重に）
- 〜残り6日: 方針候補を最小実装で比較し主方針を決定（重実装を先延ばししない）
- 残り6〜3日: コア実装 → 伸ばし。パラメータは粗調整のみ
- 残り3日（AHC074: 11/6 19:00）: 大方針ピボットの最終判断線。
  新方針の最小実装が1日以内に既存を上回る見込みがある場合のみ切り替える
- 最終日: 細かいパラメータ調整・validation 1000+ seed・par=1 で TLE 確認・最終提出候補の明示
- 終了後1週間以内（AHC074: 11/16）: With AI 解説投稿（GP30 要件）
```

### test.sh の改善

| 優先 | 現状の問題 | 改善 | 根拠 |
|---|---|---|---|
| P0 | awk が `n++; sum += s` を先に実行してから `s == 0` を除外しているため、**失敗した seed が0点として avg に入る**。最小化問題では失敗が多いほど avg が良く見える（analyze.py は除外済みなので、表示も食い違う） | 有効な seed だけで平均を取り、失敗数を併記する | コード読解 |
| P0 | タイムアウトがなく、無限ループが起きると xargs ごと止まる | `timeout -k 1 $((TL*5))` で包み、終了コード124を TIMEOUT として記録する（子プロセスの残留を確認すること） | [TERRY AHC008](https://blog.terry-u16.net/entry/ahc008-diary) |
| P0 | TLE を検出しない。時間は tester を含めた壁時計で測っており、閾値の判定もない | 解に自分の経過時間を stderr へ出させ（例: `[DATA] time_ms=1712`）、それを記録する。TL の90%を超えたら黄、TL を超えたら赤で件数を表示する | [Psyho humansvsai](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/awtf2025/humansvsai.md), [pahcer](https://github.com/terry-u16/pahcer) |
| P0 | 入力は `in/` の100件だけで、`NUM>100` にすると存在しない入力で走る | 開始 seed と入力ディレクトリを引数に追加する。入力が足りなければ `gen -d in_val seeds_val.txt` で生成する（公式 gen は `--dir` に対応し、行の順に `0000.txt…` を書き出すので、seed とファイル名の対応表を残す） | [terry](https://blog.terry-u16.net/entry/how-to-use-pahcer), [ozy4dm](https://github.com/ozy4dm/ahc-with-ai-template) |
| P0 | ソースを保存していない | OUTDIR にソースのコピーを置き、git hash と dirty フラグ、コメント（`C="..."`）、`AHC_*` 環境変数、NUM/PAR/START を `meta.txt` に書く | [Psyho Tips 訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046), [phspls](https://note.com/phspls/n/nf3a98ba173b3), [pahcer](https://blog.terry-u16.net/entry/how-to-use-pahcer) |
| P1 | 同時に実行すると時間計測が歪む | `flock test_results/.lock` で直列化し、Claude の並行セッションやサブエージェントが多重に起動しないようにする | [psytester](https://github.com/FakePsyho/psytester), [tomerun](https://topcoder-tomerun.hatenablog.jp/entry/2024/04/06/201915) |
| P1 | 並列数10が妥当か確かめていない | lscpu では20論理 CPU（WSL 上は10コア×2スレッド）と表示される。CPU は性能の異なるコアが混在するハイブリッド構成なので、一度同じ seed を par=1 と par=10 で回し、時間とスコアの差を測る。時間で打ち切る解でずれが大きければ既定値を下げる。最終確認は par=1 で行う | [pahcer](https://github.com/terry-u16/pahcer), [psytester](https://github.com/FakePsyho/psytester) |
| P1 | best.txt が常に更新される | `FREEZE_BEST=1` で更新を止められるようにする。`TL_MULT>1`（10倍時間での実行）の run は best.txt を更新せず、別ファイルに書く（到達できないベストが入ると rel が歪むため） | [pahcer](https://docs.rs/crate/pahcer/latest/source/README.md), [Kiri8128](https://kiri8128.hatenablog.com/entry/2024/05/06/032420) |
| P1 | run の一覧がない | `test_results/index.tsv` に run ごとに1行追記する（時刻、名前、コメント、seed の範囲、avg、rel、勝敗、maxT、TLE 数、git hash）。score_table.md や事後に作るフェーズ表の元データになる | [pahcer](https://github.com/terry-u16/pahcer), [montplusa](https://montplusa.hatenablog.com/entry/2024/07/28/170000) |
| P1 | 解の内部情報を捨てている | stderr の `[DATA] key=value` 行（反復回数、受理率、時間の内訳など）を拾い、run ごとの `data.tsv` にまとめる | [psytester](https://github.com/FakePsyho/psytester) |
| P2 | 回帰を確認する手段がない | 決定的モード（反復回数を固定）で2版の出力がバイト単位で一致するかを確かめる `same` モードを足す | [WaTeR-7](https://github.com/WaTeR-7/ahc-template), [Kiri8128](https://kiri8128.hatenablog.com/entry/2024/05/06/032420) |

P0 の平均値の不具合は、awk の本体を次のように並べ替えれば直る。

```awk
{
    s = $2; t = $3; if (t > maxt) { maxt = t; maxts = $1 }
    if (s == 0) { fail = fail " " $1; nf++; next }   # 失敗は平均に入れない
    n++; sum += s
    ...
}
END { printf "seeds: %d (valid %d, fail %d)  avg: %.1f\n", n + nf, n, nf, sum / n; ... }
```

計算資源は手元で足りる。2秒のケースを1000件、10並列で回しても約200秒で終わる。y_i の検証では Cloud Run がローカルの約13並列と同程度にとどまっており、クラウドや GitHub Actions を導入する必要はない ([y_i](https://zenn.dev/y_i/articles/ahc-cloud-run-jobs-parallel))。

### analyze.py の改善

| 優先 | 改善 | 根拠 |
|---|---|---|
| P0 | `--diff` に判定行を追加する。符号検定（または Wilcoxon 符号付順位検定の正規近似）の p 値、勝率、平均 log 比 ±2SE、A/B 間の疑似順位の差を出し、「採用／保留（seed を追加）／棄却」を表示する。保留のときは、1/√x の関係から必要な seed 数を概算して示す | [WaTeR-7](https://github.com/WaTeR-7/ahc-template), [PFN](https://www.preferred.jp/ja/blog/tech/wilcoxonpruner), [terry](https://blog.terry-u16.net/entry/how-to-use-pahcer) |
| P0 | 時間の列を増やす。maxT に加えて p95、TL の90%を超えた件数、TIMEOUT の件数を出す | [Psyho humansvsai](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/awtf2025/humansvsai.md) |
| P1 | `--pool` で疑似順位の母集団を固定する。今は選んだ run 同士で順位を計算しているため、似た版を多数並べると値がぶれる。固定した参照 run 群（各方針の代表など）に対して候補の順位スコアを出すようにする | [pahcer README](https://docs.rs/crate/pahcer/latest/source/README.md) |
| P1 | `--groups` を追加する。`features()` の特徴量をビンに区切り、ビンごとの勝敗と平均 log 比を表で出す。Spearman の相関係数だけでは、非線形な関係や段差が見えない | [psytester](https://github.com/FakePsyho/psytester), [Kiri8128](https://kiri8128.hatenablog.com/entry/2024/05/06/032420) |
| P1 | `--worst K` を追加し、大きく負けた seed の上位 K 件について vis の実行コマンドを出力する | [keroru](https://keroru10.hatenablog.com/entry/2025/08/26/223054), [hitoare](https://hitoare.hatenablog.com/entry/2024/04/30/223646) |
| P1 | `--holdout` を追加し、dev で選んだ候補を validation 集合だけで比較できるようにする | [knshnb](https://blog.knshnb.com/posts/ahc007-optuna/), [ozy4dm](https://github.com/ozy4dm/ahc-with-ai-template) |
| P1 | 一覧表に `meta.txt` のコメントと git hash を表示する | [Psyho Tips 訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046) |
| P2 | `--ablation FULL X1 X2…` を追加し、要素ごとの相対低下の表を Markdown で出力する（DESIGN.md に貼る） | [eijirou AHC045](https://eijirou-kyopro.hatenablog.com/entry/2025/04/13/233320) |
| P2 | `--md` で score_table.md 用の表を出力する。ダッシュボードや DB は作らず、TSV と Markdown にとどめ、スプレッドシートで柔軟に分析できるようにする | [tomerun](https://topcoder-tomerun.hatenablog.jp/entry/2024/04/06/201915), [yosupo](https://yosupo.hatenablog.com/entry/2024/02/21/044022) |

作らないほうがよいものも挙げておく。Web ダッシュボード、外部の実験管理サービス、テンプレートの全面移行の三つだ。tomerun は分析の柔軟性を優先して DB とフロントエンドの構築を見送っている。現在の構成（番号付きのソースファイル、test.sh、analyze.py、LOG/DESIGN）は ozy4dm や WaTeR-7 のテンプレートと骨格が同じなので、上の差分を足すだけで十分に追いつける。

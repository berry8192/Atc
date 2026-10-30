# AHC / Marathon Match のローカルテスト基盤・分析ツール・評価方法論

調査日: 2026-10-31。AHC074（開催中）に関する情報は調べておらず、記録もしていない。対象は一般的なツールと過去コンテストに限る。
出典の日付は分かる範囲で併記した。「(スニペットのみ)」と書いた項目は、検索結果の要約で確認しただけで本文を精読していない。

---

## Q1. 多数のテストケースをどう回すか（並列実行・seed数・クラウド/VM・GitHub Actions）、何ケースあれば十分か

### Takeaway
基本形は「手元PCで物理コア数ぶん並列（pahcer / psytester / xargs -P などの自作スクリプト）」。必要なケース数はフェーズで変わり、短期・試行段階は20〜50、長期の通常評価は100〜200、最終調整は500〜3000が目安とされる。手元のCPUが足りない上位勢は、AWS Batch のスポットインスタンスなどで1000ケース級を安く回している。サーバーレス（Cloud Run Jobs）は起動オーバーヘッドが大きく、ローカル実行に負けたという報告がある。

### Cited Findings
**ケース数の目安**
- terry_u16 による推奨ケース数（2025-07-30）。短期コンテストで素早く確認するなら約20〜50、長期でそこそこ正確に評価するなら約100〜200、長期の最終チューニングやバグチェックなら約500〜3000。実行時間とCPUコア数に強く依存するので参考程度とのこと。「短期コンテストでは評価のばらつきを小さくするより、素早く確認して改善サイクルをたくさん回した方が良いことも多いです」— [TERRYのブログ: AHCテストケース実行ツールpahcerの使い方](https://blog.terry-u16.net/entry/how-to-use-pahcer)
- 同記事の記述（スニペットのみ）。「実行ケース数を x 倍に増やすとスコアのばらつき（標準偏差）はだいたい 1/√x 倍になるため安定しますが、当然実行時間も x 倍になります」— [TERRYのブログ](https://blog.terry-u16.net/entry/how-to-use-pahcer)
- 同記事が挙げる「正しい評価」を妨げる落とし穴は3つ。seed=0 の1ケースだけで判断する、数ケースを手で実行して評価する、AtCoder に提出して評価する — [TERRYのブログ](https://blog.terry-u16.net/entry/how-to-use-pahcer)
- Psyho の Tips #53（2022-12）。結果に一貫性がなければテスト数を増やす。1回の実行で2〜5Kのテストを使うのは珍しくない — [カメヲラボ: Psyhoさんによる無料Tips（日本語訳, 2022-12-22）](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- Psyho の X スレッドでの要約。解が改善するにつれ、テスト精度を保つにはより多くのテストが必要になる — [Psyho on X (2022-12) スレッド起点](https://x.com/FakePsyho/status/1605570944537280512)（検索要約経由）
- pahcer のデフォルト範囲は seed 0〜99 の100ケース（`start_seed`〜`end_seed`、end は含まない）— [GitHub: terry-u16/pahcer](https://github.com/terry-u16/pahcer)
- phspls は3000個の seed を生成して回す例を紹介している（2024-04-11）— [note: AHC向けスクリプト整理（phspls）](https://note.com/phspls/n/nf3a98ba173b3)
- 配布される入力の数はコンテストによって違う。ainem の記事（2022-10）は50個とし、seeds.txt に書いて `cargo run --release --bin gen < seeds.txt` で増やす方法を紹介している — [あいねむの競プロ雑記](https://ainem.hatenablog.com/entry/2022/10/13/121149)。y_i の記事（2025-08）は配布ツールに100ケース同梱としている — [Zenn: y_i](https://zenn.dev/y_i/articles/ahc-cloud-run-jobs-parallel)

**ローカル並列**
- pahcer の `test.threads`。「`0` を指定すると実行しているマシンの物理CPU数と同じ値となります」。並列なので seed の実行順は毎回変わる — [GitHub: terry-u16/pahcer](https://github.com/terry-u16/pahcer)
- psytester はマルチスレッドでバッチ実行し、結果を JSON（.res）で保存する。作者の注意書き: 「Do not expect the same execution speed when running concurrently with multiple threads.」 — [GitHub: FakePsyho/psytester](https://github.com/FakePsyho/psytester)
- phspls の `batch_exec` は `xargs -P` で並列化し、モードを3つ持つ。full（10並列）、middle（6並列）、single（1並列）。single は「寝る前に実行し、起きる頃には完了している、PCのファンは静かな方がいい」ためのモード — [note: phspls](https://note.com/phspls/n/nf3a98ba173b3)
- titan23 の ahclib（PyPI）。`python3 -m ahclib test` で njobs スレッド並列。スレッド数は「(パソコンの最大スレッド数-1)との min」。結果 CSV と実行ソースを `./ahclib_results/` に保存する（スニペットのみ）— [PyPI: ahclib](https://pypi.org/project/ahclib/)
- yosupo の AHC030 振り返り（2024-02-21）。並列化しなかったことを後悔している。「3秒 * 100ケース回すと5分待ちなので、効率がすごい落ちた自覚があります」。終盤は CPU が足りなくなった。「手元のPCが強ければそれが一番良いのは間違いないと思います」 — [よすぽの日記: AHC030 環境構築 振り返り](https://yosupo.hatenablog.com/entry/2024/02/21/044022)
- Psyho Tips #23。テストの速度は制約になりやすく、解のバージョンを試す速度が主なボトルネックになりやすい — [カメヲラボ](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)

**クラウド/VM**
- Psyho Tips #24。素早くテストするために外部 VM を使う。AWS/GCP/Azure のスポットインスタンスなら安く速く回せる — [カメヲラボ](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- tomerun の AWS 評価環境（2024-04-06）。構成は次のとおり — [TopCoderの学習のお時間: 私のスコア問題評価環境](https://topcoder-tomerun.hatenablog.jp/entry/2024/04/06/201915)
  - 共通の Docker イメージ（ECR）を使う。ソース zip とテストケースは S3 に置き、AWS Batch の配列ジョブで投げる
  - c 系のスポットインスタンスで、1ジョブ 2vCPU。「だいたい 100ケース * 10並列 くらい」
  - ジョブ終了を EventBridge で検知し、Slack に通知する
  - 費用は AHC031 で「1000ケース*2秒のテスト実行を165セット行って$5くらい」
  - 2vCPU にした理由: 「1vCPUだと実行時間が単に遅いだけでなくだいぶ不安定」
  - 欠点は EC2 の起動に「数分かかる」こと。また「インスタンスガチャ」として、同じタイプでも結果に優劣が出ることがある
  - Lambda は起動オーバーヘッドが小さく並列度を上げられる。ただし15分制限があり、vCPU時間あたりのコスパも悪いので不採用。それでも「短期コンテストで使用するにはLambdaの方が良さそう」
- y_i の Cloud Run Jobs 検証（2025-08-30）。設定は1000ケース（100タスク×10ケース、1vCPU/2GB、1ケース約2秒）— [Zenn: AHC用にCloud Run Jobsでの並列実行を試したが期待したとおりに動かなかった話](https://zenn.dev/y_i/articles/ahc-cloud-run-jobs-parallel)
  - 「1タスクあたり15秒追加」のオーバーヘッドがあった
  - 同時に動いたのは20〜40タスク程度で、全体で約150秒。ローカル約13並列に相当する
  - 費用は1回20円弱
  - 結論: 「ローカルでの並列実行数を下回ったためローカル実行の方がお得」

**GitHub Actions**
- AHC 用途で GitHub Actions を使った事例は見つからなかった（Gaps 参照）

### Inferences
- seed 数については「フェーズで変える」が共通認識に見える。初期は20〜100ケースで速く回し、差が小さくなる終盤に500〜数千へ増やす。1/√x 則から、改善幅が小さいほど必要なケース数は二乗で増える。
- 並列数を論理コア数ではなく物理コア数に合わせる（pahcer の既定）のは、実行時間のぶれを抑えるためと考えられる。psytester の注意書き、tomerun の「1vCPUは不安定」とも整合する。時間依存の解（焼きなまし）では、並列しすぎると評価そのものが歪む。
- クラウドは、1ケースが長い問題やケース数が多い長期コンテストで元が取れる。数秒×数百ケースなら、手元の多コアPCのほうが手間とオーバーヘッドの面で有利。

### Gaps
- GitHub Actions のマトリクスで AHC のテストを回した具体例は、検索では見つからなかった。
- 「何ケースで有意差が出るか」を検出力の計算として示した AHC 向けの記事は見つからなかった。Psyho の mmstats は、過去 TCO/MM の結果をブートストラップで再標本化して順位分布を出すツール — [GitHub: FakePsyho/mmstats](https://github.com/FakePsyho/mmstats)。ローカル評価向けではない。

---

## Q2. 相対評価（順位ベース）で2つのバージョンをどう比較するか（best正規化、自分の提出間の疑似順位、勝敗数、log比、統計検定）

### Takeaway
最も標準的なのは「ケースごとにローカル既知ベストで割った相対スコアの平均」（pahcer: max問題は `100*YOURS/BEST`、min問題は `100*BEST/YOURS`。psytester も同様）。加えて、log スコア平均や幾何平均、自分の過去実行群の中での順位スコア（pahcer `--rank`）も使われる。統計検定は Optuna の WilcoxonPruner（符号付順位検定）という形で導入されているが、手動比較で検定を回すと明言した参加者の記事は見つからなかった。

### Cited Findings
- Psyho Tips #22。良いローカルテスターの最低条件は「マルチスレッド」と「相対スコアリング」の2つ — [Psyho on X #22 (2022-12)](https://x.com/FakePsyho/status/1605639454600806401); [カメヲラボ](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- pahcer の相対スコア。「`OBJECTIVE = max` のときは `100 * YOURS / BEST`」「`OBJECTIVE = min` のときは `100 * BEST / YOURS`」。ベストは `./pahcer/best_scores.json` に保存され、`pahcer list` を実行した時点の最新ベストで再計算される。過去の実行と同条件で比べたいときは `--freeze-best-scores` で更新を止める — [GitHub: terry-u16/pahcer](https://github.com/terry-u16/pahcer); [TERRYのブログ](https://blog.terry-u16.net/entry/how-to-use-pahcer)
- pahcer `--rank`。「相対スコアの代わりに順位スコアを計算して表示します」「順位スコアはローカルに保存された `./pahcer/json/result_*.json` を履歴として計算されます」。表示は `Avg Rel.` が `Avg Rank` に置き換わる。具体的な計算式は README に書かれていない — [docs.rs: pahcer README](https://docs.rs/crate/pahcer/latest/source/README.md)
- pahcer の実行後サマリには Average Score、Average Score (log10)、Average Relative Score、Accepted、Max Execution Time が並ぶ — [docs.rs: pahcer README](https://docs.rs/crate/pahcer/latest/source/README.md)
- psytester のスコア関数は3種類。max（YOUR/BEST、既定）、min（BEST/YOUR）、raw。設定には「bests / uniques」を表示するトグルもある — [GitHub: FakePsyho/psytester](https://github.com/FakePsyho/psytester)
- Kiri8128「相対スコア AHC の立ち回り」（2024-05-06）の集計論 — [Kiri8128の日記](https://kiri8128.hatenablog.com/entry/2024/05/06/032420)
  - 単純平均: 「相対スコアのコンテストでは相乗平均の下位互換になることが多いので、あまりおすすめしません」
  - 相乗（幾何）平均: 「実装が非常に軽い割に単純平均に比べると使える場面が多いのでおすすめです」
  - 限界: 「トップと自分のスコア比率がケースによって大きく異なる場合は使えません」
  - 最小化問題でスコア1（ノーペナ）が効きすぎる場合は、約100を足して緩和する
  - 提出時の絶対スコア合計は単純平均と同じ性質なので、評価指標には向かない。ただし決定的な解法なら、リファクタ後にスコアが変わっていないかを確かめるハッシュとして使える
- Kiri8128 が挙げる「各ケースのトップ値の推定法」— [Kiri8128の日記](https://kiri8128.hatenablog.com/entry/2024/05/06/032420)
  - 前回の自分のスコアを使う: 「おすすめしません」
  - 自分のベストをトップとみなす: 指数型のケースでは誤解を招く
  - 理論値から推定する
  - 実行時間を伸ばして計測する: 「毎日実行時間10倍程度」で回して伸びしろを測る
  - 「チートプレイ」: 推定部分などの障害を外した版で近似する
- pahcer の Optuna サンプルの方針。評価関数は絶対スコアのままでもよいが、「長期コンテストでは実スコアの大きいケースが過大に評価される可能性があるため」log10 か相対スコアを推奨している — [GitHub: pahcer/optuna-sample](https://github.com/terry-u16/pahcer/tree/main/optuna-sample)
- WilcoxonPruner（Optuna v3.6、PFN ブログ 2024-04-08）— [Preferred Networks: WilcoxonPruner](https://www.preferred.jp/ja/blog/tech/wilcoxonpruner)
  - 共通インスタンス上で、現在の trial と best trial を片側 Wilcoxon 符号付順位検定で比べ、p < `p_threshold` なら枝刈りする
  - 既定は p_threshold=0.1
  - TSP の焼きなましの例では、2500回の評価を1023回に削減した
  - 前提はケースごとの差が独立同分布であること。少数の支配的なケースがあると良い trial を誤って刈ることがある
- yosupo（AHC030、相対評価）。ローカルテスターは絶対スコアと相対スコアの CSV を出力していた。順位表がほかの人の提出で常に変わるため、提出前の順位表スナップショットが欲しかったが、何度か取り損ねた — [よすぽの日記](https://yosupo.hatenablog.com/entry/2024/02/21/044022)
- ikoma_3 の Zenn 記事のテスタ出力には、1ケース平均時間、合計スコア、「対数スコアの平均」が含まれ、result.csv に保存される（スニペットのみ。公式テスタか自作かは未確認）— [Zenn: AHCのローカルテスト環境構築](https://zenn.dev/ikoma_3/articles/5c04ab03935f71)
- AtCoder Clans では、提出ページに得点推移グラフを出す AHC Score Graph や、順位表に平均点を出す AHC Standings Customizer などのユーザースクリプトが紹介されている（スニペットのみ）— [AtCoder Clans: コンテストの成績や関連する統計情報を見る](https://kato-hiro.github.io/AtCoderClans/user_scripts/view_scores/)

### Inferences
- 実際によく使われる比較指標は3つある。
  - (1) ローカル既知ベスト基準の相対スコア平均。相対評価コンテストの本番指標に最も近い
  - (2) log スコア平均または幾何平均。桁の違うケースが混ざる絶対評価で有効
  - (3) 自分の全実行の中での順位スコア。実際の順位表を模した疑似ランキング
- 相対スコアは比較対象を追加すると値が動く。2版を公平に比べるには、best を固定して（`--freeze-best-scores`）同一 seed 集合で評価する必要がある。
- psytester の「bests / uniques」は、ケースごとのベスト獲得数や単独ベスト数を数える指標と読める。勝敗数に近い（README には詳しい定義がないので推測）。
- 統計検定を手動比較に使うなら、同一 seed での対応のある比較（符号検定、Wilcoxon 符号付順位検定）が自然。WilcoxonPruner がその実装例になる。

### Gaps
- 手動のバージョン比較で、勝敗数（win/loss）、log 比の平均、符号検定、t 検定などを使うと明言した AHC 参加者のブログは、今回の検索では見つからなかった。
- pahcer `--rank` の順位スコアの具体的な計算式（AHC の相対順位方式を模しているか）は、README に記載がなく未確認。

---

## Q3. どんな分析ツールを作ったか（seed別比較表、ダッシュボード、入力パラメータ別のスコア、退行検出、スコア履歴）と、公開ツール

### Takeaway
公開ツールで最も普及しているのは terry_u16 の **pahcer**（Rust、AHC専用）。ほかに Psyho の **psytester**（TC/AHC、[DATA] 行によるパラメータ別グルーピングと find 機能）、**ahc-evaluation**、**ahclib** などがある。上位勢でも、分析そのものはスプレッドシートや Jupyter で柔軟にやる派が多い。DB やダッシュボードは「柔軟性が落ちる」として作らない判断も見られる。

### Cited Findings
**pahcer（terry_u16）** — [GitHub](https://github.com/terry-u16/pahcer), [ブログ（v0.3.1, 2025-07-30）](https://blog.terry-u16.net/entry/how-to-use-pahcer)
- 対応言語は C++/Python/Rust/Go。導入は `cargo install pahcer`、初期化は `pahcer init -p <問題名> -o max|min -l <言語> [-i]`
- 実行中はケースごとの seed、スコア、相対スコア、累積平均、実行時間を逐次表示する
- スコアは `score_regex` で stdout/stderr から抽出する。正のスコアなら AC 扱い。TLE 判定はしない
- 結果は `./pahcer/summary.md`（表）、`./pahcer/json/result_*.json`（ケース別詳細）、`best_scores.json` に残る
- `pahcer list` で過去の実行を一覧できる（AC/All、Avg Score、Avg Rel.、Max Time。ベストは緑字）
- 目的として、「『正しい評価』『正しい分析』『高速な実行』が実現できるローカル実行環境の整備は必須」と述べている

**psytester（Psyho）** — [GitHub: FakePsyho/psytester](https://github.com/FakePsyho/psytester)
- 解の出力に `[DATA] X = Y` 行（N や D などの入力特徴）を出しておくと、`--groups N=2 N=3-5 N=6-10` でパラメータ帯ごとの列を出したり、`--filters N=5-10` で絞り込んだりできる。作者はこれを「killer feature」と呼ぶ
- `find` は変数（例: 実行時間）でソートし、TLE 寸前のケースや極端なケースを探す。その出力を `--tests` に渡すと、該当ケースだけ再実行できる
- 前身の mmtester は TC 専用の簡易テスター — [GitHub: FakePsyho/mmtester](https://github.com/FakePsyho/mmtester)

**その他の公開ツール・テンプレート**
- ahc-evaluation（atcoder8、Rust crate）。提出コードとローカルテスターをビルドし、seed ごとに実行してスコアと実行時間を集める。TOML 設定、`{input}`/`{output}` プレースホルダー — [crates.io: ahc-evaluation](https://crates.io/crates/ahc-evaluation)
- ahclib（titan23、Python）。並列テストと Optuna 探索（`python3 -m ahclib opt`）。作者自身が「思わぬバグがあるかもしれない」と注記している（スニペットのみ）— [PyPI: ahclib](https://pypi.org/project/ahclib/)
- toast-uz の並列テスタードライバ（Python gist、vis スコアラー前提）— [gist: toast-uz](https://gist.github.com/toast-uz/3514e45da71a34accb4be27ce7f8f709)
- kmyk/marathon-kit（AHC 用テンプレートリポジトリ）— [GitHub: kmyk/marathon-kit](https://github.com/kmyk/marathon-kit)
- yiwiy9/ahc-rust（pahcer をラップし、逐次実行のフォールバックを持つ Rust ワークスペース）— [GitHub: yiwiy9/ahc-rust](https://github.com/yiwiy9/ahc-rust)
- Mimino666/tc-marathoner（TC MM 用。複数ケースを簡単に回せる）— [GitHub: Mimino666/tc-marathoner](https://github.com/Mimino666/tc-marathoner)
- ozy4dm/ahc-template（長期 AHC の With AI 部門向け。2026年時点）— [GitHub: ozy4dm/ahc-template](https://github.com/ozy4dm/ahc-template)
  - ケース集合を smoke / dev / validation（事前に固定した検証集合）/ regression に分ける
  - `compare_solvers.py` と `show_scoreboard.py` を持つ。順位表に載るのは全ケースが揃った版だけ
  - 「同じ ID の結果は上書きしません」

**自作分析の実例**
- yosupo（AHC030）。ローカルテスターは問題ごとに改造する約100行の Python。絶対/相対スコア CSV、ケース別実行時間、M でのフィルタを持つ。「ローカルテスターが一番重要な環境整備要素でした」 — [よすぽの日記](https://yosupo.hatenablog.com/entry/2024/02/21/044022)
  - Jupyter notebook はパラメータ分布の確認や計算に使い、簡単で有用だった
  - Google Sheets への貼り付けは「最初のほうは快適だった」が、終盤はシートが増えて扱いにくくなった
- tomerun。結果は `aws s3 sync` で落とし、cut などで整形してスプレッドシートで分析する。DB+フロントエンドや Google Sheets への自動投入も検討したが、「分析は…柔軟性を最大化したい」として採用しなかった — [TopCoderの学習のお時間](https://topcoder-tomerun.hatenablog.jp/entry/2024/04/06/201915)
- phspls の `score_check`。提出プログラムが stderr に出した自己計算スコアと vis のスコアを全ケースで突き合わせ、自前のスコア計算にバグがないか検査する — [note: phspls](https://note.com/phspls/n/nf3a98ba173b3)
- tomerun（2025-01）。自分でスコアを計算できるなら stderr に出し、ローカルテスターのスコアと一致するか確認するとよい — [Qiita: AHCに初めて参加する人が読む記事2025](https://qiita.com/tomerun/items/8d2b67476c25ecef35f5)

**やってよかった・効果**
- Psyho Tips #39。ローカルテスターを改良したことで、コンテストに費やす時間が30〜40%ほど減った — [カメヲラボ](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)

### Inferences
- 入力パラメータ別のスコア分析（N や密度などとの相関）は、psytester の [DATA]+groups 方式や、yosupo の「M でフィルタ」のように、テスター側でグルーピングやフィルタを持たせる形が多い。図示は Jupyter かスプレッドシートで済ませる人が多い。
- 退行の検出では、自己計算スコアと公式スコアの一致確認（phspls、tomerun）と、決定的な解なら合計スコアをハッシュ代わりにする方法（Kiri8128）が実用的。
- ダッシュボードを作り込むより、表とスプレッドシートで柔軟に見られることを優先する上位勢（tomerun、yosupo）がいる。ただし yosupo は、終盤にシートが増えてスケールしなくなった点を課題に挙げている。

### Gaps
- AHC 向けに Web ダッシュボード（Streamlit など）でスコア履歴や入力特徴との相関を可視化した事例は見つからなかった。
- 「時系列のスコア履歴グラフ」は、ローカルでは pahcer list / summary.md の表形式程度しか確認できなかった。提出側では AtCoder Clans の AHC Score Graph がある（スニペットのみ）。

---

## Q4. ビジュアライザの効果的な使い方、自作のデバッグ用ビジュアライザ

### Takeaway
公式ビジュアライザ（Web 版、Rust 版 vis）を基本にしつつ、内部状態の表示や、公式とは別の視点での可視化をしたい場合に自作する。自作のやり方は、egui で提出コードに同居させる、公式を改造する、ジャッジコードを流用する、コンソールに ANSI カラーで出す、など。Psyho も、ビジュアライザを眺めることがアイデアの源になると述べている。

### Cited Findings
- Psyho Tips #40。テストを実行し、ビジュアライザ（ボットコンテストならゲーム）を見ることで新しいアイデアが得られる — [カメヲラボ](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- Psyho Tips #30/#31。バグの除去を最優先する。直感に反する結果が出たら、バグか直感の誤りかを必ず調べる — [Psyho on X #31](https://x.com/FakePsyho/status/1605679309523410946); [カメヲラボ](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- tipstar0125「Rustだけでビジュアライザを作ろう！(egui)」（2024-04-17）— [Zenn: tipstar0125](https://zenn.dev/tipstar0125/articles/28c3e7981bb91d)
  - 動機: 「提供されているビジュアライザとは異なる可視化をしたい、コードのデバッグを可視化しながら行いたい」
  - 提出コードと同じ構造体や関数を再利用し、Cargo の feature `vis` で提出物から外す（`cargo run -r --features vis`）
  - 機能はターンスライダー、自動再生速度、Space/矢印キー操作、ホバーで詳細表示、表示モード切替
- 公式の Web ビジュアライザをダウンロードして改造する方法や、簡易にビジュアライザを作る方法の調査（gobi_tk、2023-04）（スニペットのみ）— [gobi_tkの日記](https://gobi-tk.hatenablog.com/entry/2023/04/16/184952)
- AHC のジャッジコードを流用してビジュアライザを作る（tsukammo、2025-03-03、マスターズ予選）（スニペットのみ）— [tsukammoの収穫記](https://tsukammo.hatenablog.com/entry/2025/03/03/011646)
- コンソール上で ANSI エスケープで色付けするだけでも、printf デバッグの視認性が上がる（mooaki、2022-06）（スニペットのみ）— [mooakiのブログ](https://mooaki.hatenablog.com/entry/2022/06/08/225245)
- C# + Blazor で AHC ビジュアライザを作る（2022-06）（スニペットのみ）— [テルの競プロメモ](https://terumiyake.hatenablog.com/entry/2022/06/25/151919)
- AHC030 の初参加記で、ビジュアライザを使わなかったことを反省点に挙げている（スニペットのみ）— [Zenn: tabetai](https://zenn.dev/tabetai/articles/2fa0a862ec6881)
- 公式 Rust 版 `vis` は SVG（out.svg / vis.html）を出力する。CLI で多数のケースを速く処理できる点が Web 版に対する利点 — [あいねむの競プロ雑記](https://ainem.hatenablog.com/entry/2022/10/13/121149)
- phspls は vis の SVG 生成部分を削り、スコア計算専用のバイナリにして大量テストを高速化している。描画は Web 版に任せる — [note: phspls](https://note.com/phspls/n/nf3a98ba173b3)
- tomerun（2025）。Web ビジュアライザ上部の使い方説明を読むと、見落としがちな機能が書いてあることがある — [Qiita: tomerun](https://qiita.com/tomerun/items/8d2b67476c25ecef35f5)

### Inferences
- 「大量評価用（vis をスコア専用に軽量化）」と「1ケースを深く見る用（Web 版や自作の可視化）」を分けるのが効率的。
- 自作ビジュアライザが特に効くのは、内部状態（推定値、焼きなましの遷移、ターンごとの判断）を見たいときと、公式が描かない情報を見たいときと考えられる。

### Gaps
- 自作ビジュアライザの「費用対効果」（作成に何時間かかり、何点伸びたか）を定量的に振り返った記事は見つからなかった。

---

## Q5. パラメータ調整（Optuna、グリッドサーチ、時間ベースのパラメータ）と過学習の回避

### Takeaway
Optuna は AHC007 優勝（knshnb、2021）以来の定番で、pahcer にも公式サンプルがある。WilcoxonPruner と、ケース順のシャッフル、best スコアの固定を組み合わせるのが現在の推奨構成。パラメータは環境変数で渡す（または `-D` でコンパイル時に渡す）のが一般的。過学習の主な原因は、パラメータ数の増やしすぎ、試行数増加による上振れの過大評価、暫定テストへの過適合。

### Cited Findings
- knshnb「Optunaを使ってAtCoder Heuristic Contest 007を優勝する」（2021-12-25）— [knshnbのブログ](https://blog.knshnb.com/posts/ahc007-optuna/)
  - 1 trial = 500 seed の平均スコア。joblib で48並列
  - 4時間弱で約600 trial。最良値は134 trial 目に出ており、早期に収束していた
  - 反省: 「パラメータが増えたことによるデータセットへの過学習・Trialが増えたことで確率的に上振れを引いたときに過剰評価されてしまうの問題などが発生してしまいなかなか難しかったです」
  - Optuna は目的関数を決定的とみなすので、ノイズを考慮したサンプラーが望ましいと指摘している
- pahcer の optuna-sample — [GitHub: pahcer/optuna-sample](https://github.com/terry-u16/pahcer/tree/main/optuna-sample)
  - パラメータは環境変数で渡す（例: `AHC_X`）。「パラメータが環境変数経由で解答プログラムに送られてくるので、それを受け取る処理を書く必要があります」
  - 既定は `timeout=300`
  - `--shuffle` を使う理由: 「テストケースの実行順をシャッフルしない場合、`WilcoxonPruner` の枝刈りにより序盤のインスタンスに過剰適合するおそれがあるため」
  - `--freeze-best-scores` を使う理由: 「試行の度にベスト解を更新すると、後から実行する試行の方が相対スコアを出しにくくなり不利になってしまうため」
  - あわせて `--no-compile`、`--no-result-file`、`--json` を使う
- PFN の WilcoxonPruner 解説（2024-04-08）。焼きなましや GA などのヒューリスティックの平均性能最適化を想定している。注意点は次のとおり — [Preferred Networks](https://www.preferred.jp/ja/blog/tech/wilcoxonpruner)
  - インスタンス順を trial ごとにシャッフルする
  - `trial.report(score, instance_id)` の ID を trial 間で一致させる
  - 枝刈り時は例外ではなく暫定平均を返す
  - 並列評価してもよい
- TERRY の AHC044 解説では、焼きなましの温度、時間配分、近傍選択確率を Optuna で調整したとされる（スニペットのみ）— [TERRYのブログ: AHC044 解説](https://www.terry-u16.net/entry/ahc044)
- tomerun のグリッド評価。`INI_TEMP=1,3,10` のように値ごとにジョブを投げ、run.sh で `-DINI_TEMP=$INI_TEMP` としてコンパイル時に埋め込む。S3 のパスは値ごとに分ける — [TopCoderの学習のお時間](https://topcoder-tomerun.hatenablog.jp/entry/2024/04/06/201915)
- Psyho の時間・パラメータ関連 Tips — [カメヲラボ](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
  - #12: 温度スケジュールは経過時間の割合（0〜1）で決める
  - #16/#67: 時刻取得そのものがボトルネックやコストになりうる
  - #17: 適切な温度を見つけるには、通常3〜4回の実行で十分
  - #69: 5%未満の高速化を狙うより、パラメータ最適化のほうがはるかに簡単
- tomerun（2025）。提出結果の得点だけ見ていると暫定テストに過学習する恐れがある。自分で用意した多数のテストケースで評価すべき — [Qiita: tomerun](https://qiita.com/tomerun/items/8d2b67476c25ecef35f5)
- Kiri8128。影響の大きいパラメータ群だけで試す方法と、解法パターンごとに代表ケースを固定して試す方法を、比較対象の絞り込みとして紹介している — [Kiri8128の日記](https://kiri8128.hatenablog.com/entry/2024/05/06/032420)
- ozy4dm/ahc-template は validation 集合を「事前に固定した検証集合」として dev 集合と分けている（ホールドアウトの考え方）— [GitHub: ozy4dm/ahc-template](https://github.com/ozy4dm/ahc-template)

### Inferences
- 時間依存の解では、パラメータを経過時間比で書いておくと、実行環境の速度差や並列による速度低下に強くなる。チューニング時の並列数も、本番の速度に近づけておくべき（Q1 の速度ぶれの指摘と合わせた推論）。
- 過学習への実務的な対策は次のとおり。
  - (a) 調整に使う seed と最終確認に使う seed を分ける
  - (b) パラメータ数を絞る
  - (c) Optuna の best trial を、別の seed 集合で再評価してから採用する（knshnb の「上振れの過大評価」への対策）
  - (d) 暫定スコアではなくローカルの大量ケースで判断する

### Gaps
- Optuna のベスト値を別 seed で再評価する手順を明示した AHC 記事は見つからなかった。上の (c) は推論。
- 入力特徴（N など）ごとにパラメータを関数として当てはめる手法（回帰でパラメータ表を作るなど）の記事は、今回の調査範囲では確認できなかった。

---

## Q6. インタラクティブ（リアクティブ）問題のローカルテスト

### Takeaway
公式の tester バイナリに解のコマンドを渡す形（`tester <cmd> < in > out`）が標準で、pahcer は `init -i` でこれを設定する。ただし、インタラクティブ用の並列化や高速化を詳しく書いた資料は少なかった。

### Cited Findings
- pahcer では `pahcer init ... -i` でインタラクティブ問題用に設定する（例: `pahcer init -p ahc030 -o min -l python -i`）— [docs.rs: pahcer README](https://docs.rs/crate/pahcer/latest/source/README.md)
- その既定設定では、`tester` にユーザーコードの実行コマンドを渡す処理が設定ファイルに書かれる — [TERRYのブログ](https://blog.terry-u16.net/entry/how-to-use-pahcer)
- y_i の Cloud Run 検証では、インタラクティブ問題用とそれ以外用で Dockerfile を2種類作り分けた — [Zenn: y_i](https://zenn.dev/y_i/articles/ahc-cloud-run-jobs-parallel)
- phspls のスクリプトは非インタラクティブ（AHC031）前提で、インタラクティブ問題では「必要に応じて書き換える必要がある」 — [note: phspls](https://note.com/phspls/n/nf3a98ba173b3)
- tomerun（2025）。インタラクティブ問題の入力ファイル仕様は、自前のテスターを作るのでなければ無視してよい。入出力セクションどおりに実装すればよい — [Qiita: tomerun](https://qiita.com/tomerun/items/8d2b67476c25ecef35f5)
- yosupo は AHC030（インタラクティブかつ相対評価）を、約100行の自作 Python テスターで回していた — [よすぽの日記](https://yosupo.hatenablog.com/entry/2024/02/21/044022)

### Inferences
- インタラクティブ問題は、tester とのパイプ通信のオーバーヘッドと、tester 側の実行時間が加わる。そのため、時間計測を解のプロセスだけに限る設定（pahcer の `measure_time` 指定など）が重要になると考えられる。
- tomerun が「自前のテスターを作るなら」と書いていることから、解のプロセス内にジャッジを埋め込む「自前のローカルシミュレータ」を作る人もいると読める。ただし具体例は未確認。

### Gaps
- インタラクティブ問題でジャッジを解に内蔵して高速化する手法や、tester の並列実行での落とし穴（パイプのバッファ、flush 忘れ、時間計測の歪み）を詳しく書いた参加記は見つからなかった。
- psytester の README にインタラクティブ対応の記述はなかった。

---

## Q7. 実験管理（ファイル命名・バージョン管理、実験記録、git ブランチ/タグ）

### Takeaway
主流は「テスト実行のたびにソースのコピーまたは git タグを残し、結果と紐づける」方式。pahcer の `-t` によるタグ付けと cherry-pick、ahclib や phspls のソース同梱の結果ディレクトリ、tomerun の S3 パス（時刻＋パラメータ）などがある。Psyho は「バージョン管理は悪（プロトタイピングの妨げ）だが、テスト実行時のソース保存だけは別」という立場。

### Cited Findings
- Psyho Tips #26「バージョン管理は悪」。git に頼っているならプロトタイピングのスキルを見直すべき — [カメヲラボ](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- Psyho Tips #27「バージョン管理は悪だがテストを実行するときは別」。テスト時にソースを保存する短いスクリプトを作っておくと、予期せぬ結果のサニティチェックに役立つ — [カメヲラボ](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- pahcer の管理機能 — [TERRYのブログ](https://blog.terry-u16.net/entry/how-to-use-pahcer); [GitHub: terry-u16/pahcer](https://github.com/terry-u16/pahcer)
  - `pahcer run -t` で、その時点のコードに `pahcer/********` 形式の git タグを付ける
  - 良かった実行のコードは `git cherry-pick` で取り込み、不要になったタグは `pahcer prune` で一括削除する（手動のタグは消えない）
  - `-c` で実行にコメントを付けられる。結果は summary.md と JSON 履歴に残る
- phspls の結果管理。`result/yyyyMMdd_HHmmSS/` に out/、err/、ソース（main.rs）のコピーを保存する。`.gitignore` は result だけでよい構成 — [note: phspls](https://note.com/phspls/n/nf3a98ba173b3)
- ahclib は結果 CSV と実行ソースを `./ahclib_results/` に保存する（スニペットのみ）— [PyPI: ahclib](https://pypi.org/project/ahclib/)
- tomerun のソース管理。zip を `$(コンテストID)/$(DDhhmm)/` に置き、パラメータ値ごとにパスを分ける。分単位の ID なので1分に複数回は実行できない、と割り切っている — [TopCoderの学習のお時間](https://topcoder-tomerun.hatenablog.jp/entry/2024/04/06/201915)
- ozy4dm/ahc-template（2026）— [GitHub: ozy4dm/ahc-template](https://github.com/ozy4dm/ahc-template)
  - 実験計画と記録を `docs/experiments/`（TEMPLATE.md を複製し、評価条件を先に記録）に置く
  - 解法の版の台帳は `docs/solutions.md`、採用・棄却の判断ログは `docs/decisions.md`
  - 実験 ID ごとの結果は `reports/experiments/EXP-xxx/` に置き、同じ ID では上書きしない
  - AI エージェント（Claude Code）向けの指示ファイルとスキルを同梱している
- yosupo。スプレッドシートでの結果管理は序盤は快適だったが、終盤は増えすぎて扱いにくくなった。相対評価コンテストでは順位表の定期スナップショットを取るスクリプトが欲しかった（未実装で後悔）— [よすぽの日記](https://yosupo.hatenablog.com/entry/2024/02/21/044022)

### Inferences
- 最小構成でも価値が高いのは「実行1回ごとに、ソース・コメント・全ケースのスコアを1か所に残す」こと。pahcer の `-t -c` を使うか、自作スクリプトで結果ディレクトリにソースをコピーすれば実現できる。
- 相対評価コンテストでは、ローカルの best_scores.json と、本番順位表のスナップショット履歴の両方を残すと振り返りやすい（yosupo の反省からの推論）。
- With AI 部門のように AI が大量に実験を回す場合は、実験 ID、仮説、評価条件、判断を文書として残す ozy4dm 型の台帳管理が向いていると考えられる。

### Gaps
- git ブランチを解法の方針ごとに切る運用を具体的に書いた AHC 参加記は見つからなかった。タグやソースコピー方式の記事が中心だった。
- 実験ログを Notion、W&B、MLflow などの外部ツールで管理した AHC 事例は見つからなかった。

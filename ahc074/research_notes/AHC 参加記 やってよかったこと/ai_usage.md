# AHCにおける生成AI / LLMコーディングエージェントの活用（With AI部門・AIエージェント参戦・人間+AI協働ワークフロー）

調査日: 2026-10-31。AHC074（開催中、2026-11-09終了）の解法情報は意図的に一切調査・記録していない。AHC074については公式の「開催形式（部門・GP30配点）」のみ記載。
表記: 【事実】=一次/公式情報や本人記述、【意見】=参加者・関係者の主観。日付は可能な限り併記。

---

## Q1. AtCoderのWith AI部門ルール・公式見解・公式統計

### Takeaway
長期AHCのAIルールは「20250616版（対話的利用OK・自動大量生成/自動改善ループ禁止）」→「AHC GenAI Rules Trial Contest 2026（10/15-18、解法判断は人間・AIは実装補助のみ）」→「20261026版（Human Only / With AI の2部門制、With AIは他者関与の非公開モデル/ハーネス以外は完全自由）」と2026年に急変した。With AI部門ではGP30獲得のため「使用モデル・ハーネス・使い方・効いた指示」を解説タブに投稿する義務があり、これが今後の最大の一次情報源になる見込み。公式の数値統計（AI利用率等）は見つからなかった。

### Cited Findings
**旧ルール（20250616版、2025-06-16公開）**
- 【事実】許可: 問題文翻訳、未知の知識/アルゴリズムの質問、方針・アルゴリズムのアイデア相談、実装補助（補完・バグ修正）、自然言語で指示してコード生成、Claude Code / o3 等のエージェント型AIによる単一プロンプトからの多段推論・計画（ただしAI内部でテスト実行し複数候補を生成・選択する場合を除く）、同じプロンプトの手動再送、Optuna等の非生成的ツールによる自動パラメータ調整 — [AHC生成AI利用ルール 20250616版 (en)](https://info.atcoder.jp/entry/ahc-llm-rules-en)
- 【事実】禁止: API/スクリプトで大量出力を自動生成しスコアで選別すること（例: 同じコード生成プロンプトを約100回呼んで比較選択するスクリプト）、内部でコードをテストして複数候補を生成・選択するエージェント動作 — [同上](https://info.atcoder.jp/entry/ahc-llm-rules-en)
- 【事実】理由: 短期では自動大量生成の効果が極めて大きい、資金・計算力で結果が決まる "pay-to-win" の懸念、AHCは人間同士の競技であり人間の創意と試行錯誤を中心に置くべき — [同上](https://info.atcoder.jp/entry/ahc-llm-rules-en)
- 【事実】2026-07-30更新の告知: 最近の対話型AIサービスは標準プロンプトだけでも「コード改善→テスト実行→再修正」のループを自動で回すことがあり、現行ルールはプログラム実行を伴う自動改善ループを行うAIエージェントを禁止している、と明記。短期AHCは生成AI原則禁止へ（Copilot等の補完は例外）。長期は曖昧部分の明確化と2部門制を検討 — [Planned Changes to the Generative AI Rules for AHC](https://atcoder.jp/posts/ahc_new_ai_rule_en)

**短期AHCの変遷**
- 【事実】短期AHCは第13回Asprova（AHC070, 2026-08-29）から生成AI原則禁止（指定コード補完のみ例外）。20260818版 — [Generative AI Rule Changes for Short AHCs](https://atcoder.jp/posts/short-ahc-llm-rules-en), [短期AHC生成AI利用ルール 20260818版](https://info.atcoder.jp/entry/short-ahc-llm-rules-ja)
- 【事実（まとめブログ経由）】AHC068で「自動改善ループのための指示プロンプト」の禁止が先行導入され、AHC070で全面禁止方向へ移行 — [あとこの競プロまとめブログ AHC070](https://chokudai.github.io/atoco-cp/post/2026-08-29-ahc070/)

**部門アンケート（回答期限 2026-08-17）時点の案**
- 【事実】With AI案: 汎用生成AIサービスで解法検討・コード生成/修正可。ただし「AHC専用ソルバー（ALE-Agent等）」や「生成・実行・改善を自動化する自作システム」は禁止、民生AIサービス内部の自動改善ループの扱いは未定。レーティングは部門別計算案 — [長期AHCの参加部門に関するアンケート](https://atcoder.jp/contests/ahc-survey2026?lang=ja)
- 【事実】背景: 現在のAIツールはAHCのワークフローの大半を自律処理でき参加者自身の考察・試行錯誤の価値を下げうる／高価格プランほど推論時間・試行回数・並列処理が増え課金で結果が左右されうる／長期は大量のコードが必要で、AIを日常業務で使う人には全面禁止が障壁になる — [同上](https://atcoder.jp/contests/ahc-survey2026?lang=ja)
- 【事実】オンサイト（AWTF含む）はHuman Onlyか、オンラインWith AIよりかなり厳しいAI制限付き形式の予定 — [同上](https://atcoder.jp/contests/ahc-survey2026?lang=ja)

**トライアル: AHC GenAI Rules Trial Contest 2026（2026-10-15 19:00 〜 10-18 19:00 JST、unrated）**
- 【事実】中核ルール案: アルゴリズム・近傍・評価関数・パラメータ・改善方針など「解法レベルの判断」はすべて参加者が行い、AIは実装補助のみ — [AHC GenAI Rules Trial Contest 2026](https://atcoder.jp/contests/ahc_genai_test_2026)
- 【事実】AIに許可: 指定解法の実装、解法を変えないバグ修正・最適化・リファクタ、指定実験の実行と機械的集計/分析/可視化、指定候補内の機械的パラメータ比較、ビジュアライザ等の支援ツール作成、既存コードや一般アルゴリズムの説明。禁止: 解法・改善案の考案/提案/比較/選択、未指定の詳細の決定、実験結果からの欠陥・改善点の分析、「自分で考えて」と誘導すること — [同上](https://atcoder.jp/contests/ahc_genai_test_2026)
- 【事実】運営指定の必須指示をAGENTS.md/CLAUDE.md等でAIに読ませる義務（複数AI・独立セッションそれぞれに適用）。AIは禁止依頼を拒否し、サブエージェントやツールに委譲しない、未提示の違反は戻し、提示済みは報告する。AI会話ログの保存義務・GP30等対象者のログ提出義務 — [同上](https://atcoder.jp/contests/ahc_genai_test_2026)

**現行: 長期AHC生成AI利用ルール 20261026版（2026-10-26公開）と2部門制**
- 【事実】With AI部門: 生成AIを自由に使用可。禁止は「一般公開されていない、かつ自分以外が開発に関与したAIモデル/ハーネス」（所属組織の非公開モデル・社内ツール・他者が個別提供したハーネス、AI企業が個人アカウントで非公開モデルを評価すること等）。自作ツールや誰でも使える有料ツールは可。相談禁止・コード共有禁止など通常AHCルールは同じ — [長期AHC生成AI利用ルール 20261026版](https://info.atcoder.jp/entry/long-ahc-llm-rules-ja), [英語版](https://info.atcoder.jp/entry/long-ahc-llm-rules-en)
- 【事実】部門選択: 登録時は未選択で、選ぶまで提出不可。With AI→Human Onlyはコンテスト開始前のみ、Human Only→With AIはコンテストごとの期限まで（以前の提出はWith AI順位表へ移動）。生成AIを使う前にWith AIを選択する必要 — [20261026版](https://info.atcoder.jp/entry/long-ahc-llm-rules-ja)
  - 注: 告知記事は「With AI から Human Only へは変更できません」と書いており、詳細版（開始前のみ可）と記述が食い違う — [今後の長期AHCの開催形式について](https://atcoder.jp/posts/long-ahc-divisions-2026)
- 【事実】相対評価問題は同部門の提出のみでスコア計算。順位表は部門別。パフォーマンスは部門内順位と参加人数から算出（AHC Rating System ver.3）。With AI形式が恒久的に続く想定ではないためレーティング自体は部門で分けない。両部門の人数・実力分布が同程度なら部門内r位≒全体2r−1位相当 — [今後の長期AHCの開催形式について](https://atcoder.jp/posts/long-ahc-divisions-2026)
  - 注: アンケート時の「部門別レーティング」案から変更されている
- 【事実】AHC074（年内開催）のGP30配点は部門別。With AIは1位100, 2位50, 3位36 … 10位3（Human Onlyは2位60…20位まで配点）。不均等配分は事前アンケートで上位レート/上位GP30層の希望部門が偏ったことを反映 — [同上](https://atcoder.jp/posts/long-ahc-divisions-2026)
- 【事実】With AI部門でGP30を得るには、コンテスト後1週間以内に解説タブへ「使用AIモデル、ハーネス、使い方、スコアに寄与した指示」を投稿する必要（実行ログから生成した説明でも可）。未投稿でも失格にはならないがGP30なし（下位繰り上げなし）。理由: 成果物からAI利用法を検証できず、コミュニティが学べなくなるため — [同上](https://atcoder.jp/posts/long-ahc-divisions-2026)
- 【事実】20250616版を廃止しWith AIを完全自由にした理由: 現行AIは旧ルール下でも高性能で、旧ルールは負担を増やすだけで人間の寄与を増やしていなかった。短期は時間が短く「全部AIに任せる」が多くの人の最適戦略になるため解禁しない。トライアルのフィードバック: トップ層は概ね好評、AI性能やルールの曖昧さ・複雑さへの否定的意見が多く、複雑なルールは初心者の参加を妨げると結論 — [同上](https://atcoder.jp/posts/long-ahc-divisions-2026)
- 【事実】Human Only部門の例外: 指定プロンプトでの問題文翻訳、配布ツール/サンプルプログラムの言語変換（2026/10/30追加）、指定コード補完（Copilot補完/NES, Cursor Tab, JetBrains AI補完, Google Antigravity IDE Tab（8/20追加）, Colab AI補完（9/15追加））。Optuna等のルールベースツール、WolframAlpha/Mathematica/OEISは可 — [20261026版](https://info.atcoder.jp/entry/long-ahc-llm-rules-ja)

### Inferences
- With AI部門の「解説タブ投稿義務」により、AHC074以降は上位者のモデル/ハーネス/効いた指示が体系的に公開される。過去回の知見はまだ断片的なので、終了後の解説タブは最優先で読むべき一次資料になる。
- ルールの方向性は「人間の寄与を守るための細かい制限」→「制限を諦め、部門分離と透明性（開示）で対応」へ転換した。With AI部門では自作の自動改善ループ・並列エージェント・自作ハーネスも（自分だけで作ったものなら）合法と読める。アンケート時点の「自動化システム禁止」案は最終ルールに残っていない点に注意。
- 運営自身が「長期でも全部AIに任せられる程度にAIは強い」と認識していることがルール改定理由から読み取れる。

### Gaps
- With AI部門の参加者数・AI利用率・部門間スコア比較などの公式統計は見つからなかった（アンケート結果画像の中身もテキストでは確認できず）。
- 2部門制は実質AHC074が初回とみられ、完了した2部門制コンテストの結果・解説はまだ存在しない。
- アンケート結果の数値（希望部門の比率）は未公開または画像内のみ。

---

## Q2. 参加者は何をAIに任せ、何を人間に残したか（参加記・上位者コメント）

### Takeaway
報告の大半が「人間が方針・核心の考察を決め、AIが実装・テスト基盤・高速化・集計を担う」形に収束している。AIに丸投げ・漠然とした「スコアを上げて」は効果が薄い（AHC047丸投げ実験は813位、AHC072 6位の人は「放置すると60〜80位程度」と証言）。一方で2026年秋のAHC072ではOpus 5.5等を主力にした参加者が上位に多数おり、1位はほぼOpus 5.5頼みと報告されるなど、AIの比重は急速に上がっている。

### Cited Findings
**AHC047（短期, 2025-05-18）: 完全丸投げ実験 — TakahiroNakamori（2025-05-19）**
- 【事実】ChatGPT（o4-mini-high）に「考えない・ほぼ書かない・出たものを提出」で臨み、選択肢は「最善と思うものを選んで」と返した。AIはAho–Corasick+マルコフ連鎖を提案し、山登り/焼きなましは使わなかった。結果813位/1961人（perf 899） — [あえて考えなかった4時間：AIにすべてを任せたAHC047参戦記](https://note.com/tak_nakamori/n/n847bf483d44c)
- 【事実】問題: 実行時エラー・制約違反、10秒超のコードを繰り返し生成、達成していないスコアを主張（検証を頼むと「C++のスコアは計算できない」）、部分置換で混乱、修正→退行ループで数時間浪費 — [同上](https://note.com/tak_nakamori/n/n847bf483d44c)
- 【意見】「AIの性能は人間自身の理解を超えられない」「評価できない協働者はAIと協働できない」。足りなかったのは指示だけでなく前提・目標・評価基準 — [同上](https://note.com/tak_nakamori/n/n847bf483d44c)

**AHC052（短期, 2025年8月）: 人間=考察、GPT-5 Pro=相談、Codex=全実装 — keroru（2025-08-26）、11位（自己最高）**
- 【事実】コードは一行も書かず全実装をCodexに。GPT-5 Proは方針相談・サブ問題分割・プロンプト推敲・高速化提案に使用。AGENTS.mdに高速化Tipsを追記しながら運用 — [AHC052参加記 (keroru)](https://keroru10.hatenablog.com/entry/2025/08/26/223054)
- 【事実】開始8分でCodexにスコア計算ツール（compute_score.py）と自明解を作らせ評価基盤を先に用意。1指示につき最大4バージョン生成させ15ケースで比較、複数Codexタスクを並列実行してPRをスコアでマージ。ビジュアライザで無駄な動きを人間が発見→的を絞った修正指示、が改善の主ドライバー — [同上](https://keroru10.hatenablog.com/entry/2025/08/26/223054)
- 【事実】核心の発想（ボタン列を先に固定し方向キーを後から割り当てる）は人間が出した。GPT-5 Proの焼きなまし提案は実用的でないと判断。初期のCodex出力は「TSPを解いている」と称して実際は解いていなかった。並列タスクが増えると人間のPRレビューがボトルネックに — [同上](https://keroru10.hatenablog.com/entry/2025/08/26/223054)
- 注: これは20250616版時代の短期AHC。「1指示で複数版生成→スコア比較」は人手を介した運用として報告されているが、現行ルールでは短期AHCで不可。

**AHC054（長期, 2025年9月）: Claude Code主力 — 理系猫（2025-09-29）、暫定21位→システス32位**
- 【事実】最初の3〜4日はLLMなしで問題分析・盤面設計・手作業実験。その後LLMと対話しながら各ステップの詳細仕様書を書き、Claude Codeにモジュール単位で実装＋各モジュールのテストを書かせた。Pythonプロトタイプ→C++移植もAI。特定関数の高速化など「ピンポイント依頼」は効いた — [AHC054参加記録 with Claude Code](https://prussianblue.hatenadiary.jp/entry/2025/09/29/223244)
- 【事実】LLMに盤面構築アルゴリズムを直接聞いても有用な案は出なかった。Codex/Claude Codeへの漠然としたスコア改善依頼は効果限定的。Claude Codeは仕様合意前に実装を始めがちで、先に仕様を詰める必要があった。全パイプライン一括実装は検証困難 — [同上](https://prussianblue.hatenadiary.jp/entry/2025/09/29/223244)
- 【意見】「人間からの明確な方向づけなしではLLMは良い解に到達できない」。仕様駆動開発を学ぶ価値あり — [同上](https://prussianblue.hatenadiary.jp/entry/2025/09/29/223244)

**AHC072（長期, 2026-09-25〜10-05, 20250616版ルール下）: 上位者のAI利用（posfieまとめ）**
- 【事実/本人投稿まとめ】1位 mech_39: ほぼOpus 5.5（研究用Maxプラン）。解法は同色木で初期化→操作列の焼きなまし — [AHC072 上位解法ポストまとめ](https://posfie.com/@s_kombu/p/lrhGRMH)
- 【事実】暫定2位 c7c7: 数十秒の長時間探索を回し、2秒版との差分をOpus 5.5に分析させ、近傍・パラメータ・速度を改善するループ — [同上](https://posfie.com/@s_kombu/p/lrhGRMH)
- 【事実/意見】暫定4位 めろ: Claude Code（Opus 5.5, effort max）主力＋"Fable 5.1"、Astraも試したが改善小。スマホからリモート操作。人間が方向を決めAIがアイデアと実装。1位との差を詰められない小改善は却下、コードが長いとAIが小手先の変更を提案しがちと感じシンプルなコードを好んだ（本人も未検証と注記） — [同上](https://posfie.com/@s_kombu/p/lrhGRMH)
- 【事実/意見】暫定6位 k1suxu: Astraで主解法を構築。「放置するとAIは60〜80位程度止まり」で、思いついたアイデアを都度与えて伸ばした — [同上](https://posfie.com/@s_kombu/p/lrhGRMH)
- 【事実】暫定10位 titan23: 序盤GPT Pro→途中からOpus 5.5。AIの方針を理解するためにAIにスライドを生成させた。壁の多いケースで実行ごとのばらつきが大きい（最大約20手）と報告 — [同上](https://posfie.com/@s_kombu/p/lrhGRMH)
- 【意見】暫定18位 Ang: Opus 5.5とAstraで実装・高速化。「AIは実装は得意だがアイデア出しにはあまり役立たない」 — [同上](https://posfie.com/@s_kombu/p/lrhGRMH)
- 【事実】AI利用の言及なし: 8位・11位・13位 — [同上](https://posfie.com/@s_kombu/p/lrhGRMH)

**トライアルコンテスト（2026-10-15〜18, 解法判断は人間限定ルール）— a2（Zenn, 2026-10-19）**
- 【事実】ルールをAGENTS.mdに置き、Codexのセッションログ保存を有効化し、「まずAGENTS.mdを読め、読めなければ停止」という開始プロンプトで新セッションを開始 — [AIとコンテストに参加する](https://zenn.dev/attgm/articles/d28df25b88254a)
- 【事実】AIが良かった点: コードレビューで実バグ（配送済み荷物を盤面から消していた）を発見、重複経路探索の共通化、指定分析用の集計・統計スクリプト作成、仕様が曖昧なときに質問してきた。悪かった点: 焼きなましの式に複数回の修正が必要、一時100ケース中48ケースTLEでAIの最適化は効果小（経路長カットオフと角の順序変更というアルゴリズム的修正で解決）、長セッションでトークン上限 — [同上](https://zenn.dev/attgm/articles/d28df25b88254a)
- 【意見】仕様が非常に細かい場合は自分で書いた方が速いこともある。AIが聞いてくる質問を先回りして仕様を書くと速い。性能問題はコードチューニングではなくアルゴリズム修正が必要なことが多い — [同上](https://zenn.dev/attgm/articles/d28df25b88254a)

**その他**
- 【事実（索引サイトの要約のみ）】yunix「ビジュアライザ筋トレ2025年 chatGPT活用編」: 既存ビジュアライザテンプレートの問題固有部分をChatGPTに生成させる実験 — [AtCoder Clans ヒューリスティック](https://kato-hiro.github.io/AtCoderClans/articles/heuristic/), 元記事 [yunix-kyopro](https://yunix-kyopro.hatenablog.com/entry/2025/01/16/204053)（本文未確認）

### Inferences
- 「人間に残す」で一貫しているのは: 問題の核心的洞察（keroruのボタン列固定、AHC054の盤面設計）、方針選択・採否判断、ビジュアライザを見て無駄を見つけること。「AIに任せる」で一貫しているのは: スコアラー/テストハーネス、仕様化された実装、言語移植、局所的高速化、集計スクリプト、コードレビュー。
- AIの比重は2025→2026で明確に増加（AHC054では「方向づけ必須」、AHC072ではOpus 5.5が上位の主力・1位はほぼAI頼み）。ただし複数の上位者が「人間のアイデア注入で伸びた」と述べており、上位を狙うなら人間の方向づけは依然差別化要因とみられる。
- AIに長時間解（数十秒）と本番解（2秒）の差分を分析させる（c7c7）のは、「改善余地の所在」をAIに探させる有効なパターンと考えられる。
- 並列エージェント運用では人間のレビューが律速になる（keroru）ため、比較・採否を自動集計するスクリプト（Q5のテンプレ）が重要になる。

### Gaps
- 英語圏の参加者によるAHCでのClaude Code/Codex/Cursor/Gemini使用記はほとんど見つからなかった。
- AHC072参加者の個別の詳細参加記（プロンプト・CLAUDE.md内容）は未確認（posfieの要約ポストのみ）。"Astra" "Fable 5.1" が何の製品かは本調査で特定できず。
- Gemini/Cursorを主力にした長期AHCの詳細事例は見つからなかった。

---

## Q3. AIエージェント参戦の結果と戦略（ALE-Agent / ALE-Bench / OpenAI AWTF）

### Takeaway
AIエージェントは「大量の並列生成＋反復改善＋（焼きなまし中心の）定番解法の徹底実装・高速化」で戦う。ALE-AgentはAHC046 154位→AHC047 21位→AHC058（短期, 2025-12-14）で1位。OpenAIはAWTF 2025 Heuristic（10時間）でPsyhoに次ぐ2位、AWTF 2026 Heuristicでは人間最高の7倍超のスコアで圧勝と報じられた。弱点は長期コンテスト、焼きなまし以外のアルゴリズムが必要な問題、プログラム挙動の観察に基づく試行錯誤、性能の一貫性。

### Cited Findings
**ALE-Bench（arXiv 2506.09050, 2025-06 v1 / 2025-10 v2, NeurIPS 2025）**
- 【事実】過去AHC問題に基づくベンチマーク。結論: 現在のトップAIは概ね人間の初級〜中級レベル — [ALE-Bench (arXiv)](https://arxiv.org/pdf/2506.09050)
- 【事実】4時間反復改善でo4-mini-high平均perf 1520（レート2104, 人間上位11.8%）、Gemini 2.5 Pro 1352。ALE-Agent（Gemini 2.5 Pro）はBase 1167 → +Method1（ドメイン知識）1264 → +Method1&2（多様性探索）1879、レート2222（上位8.6%）。OpenHandsはone-shotからほぼ改善できず早期終了しがち — [ALE-Bench (arXiv html)](https://arxiv.org/html/2506.09050)
- 【事実】Method1: 焼きなまし・ビームサーチ等の定番技法（探索空間/評価関数設計、近傍生成、高速化トリック）をプロンプトに注入。Method2: LLMで候補を生成・改良するbest-first search＋ビーム幅30の展開、親の再展開を禁止するタブー的規則（局所解への早期収束を抑制）、各ノード最大3ターンの自己修正、50ケース評価≈10秒/13スレッド — [同上](https://arxiv.org/html/2506.09050)
- 【事実】過去試行の要約をコンテキストに入れる構成もあるが、フル版では並列探索の多様性維持のため省略 — [同上](https://arxiv.org/html/2506.09050)
- 【事実】150回独立one-shotのベストは反復改善より約300点以上低い→量より「フィードバック駆動の反復」が重要。o4-mini-highは100以上、ALE-Agentは約1000のコードを生成。ALE-Agent(M1&2)はliteで1問約$100 — [同上](https://arxiv.org/html/2506.09050)
- 【事実】短期の方が長期よりAI性能が高く、焼きなましのような特定手法に向く問題で強い。レーティングはAI能力を過大評価: o4-mini-highでperf≥1600に達した問題は32.5%（同レート帯の人間は56.2%）＝得意不得意の差が大きい — [同上](https://arxiv.org/html/2506.09050)
- 【事実】AHC運営者がperf≥2000のAI解12本を確認し盗用の痕跡なし。知識カットオフ付近での性能変化なし（汚染なし） — [同上](https://arxiv.org/html/2506.09050)

**Sakana AI ブログ（ALE-Bench / AHC046・047）**
- 【事実】AHC046 154位（上位16%）、AHC047（2025年5月, 人間と同条件でリアルタイム参加）21位/1000人超（上位2%）。AHC039の解は当時5位相当 — [Sakana AI: ALE-Bench](https://sakana.ai/ale-bench/)
- 【事実】人間は4時間で十数回コードを改訂するが、AIは約100回改訂し数百〜数千の候補を並列生成。AHC047ではポアソン近似によるスコア計算高速化と近傍の多様化で82位→21位 — [同上](https://sakana.ai/ale-bench/)
- 【事実】2週間コンテストや焼きなまし以外のアルゴリズムが必要な問題では不振 — [同上](https://sakana.ai/ale-bench/)

**ALE-Agent AHC058 優勝（2025-12-14, 4時間, 804人）**
- 【事実】アカウント"fishylene"で1位（2位yosupo）。リアルタイムの主要最適化コンテストでAIエージェント初の優勝。開始約2時間で初提出し即1位、中盤yosupoと競り、約2.5時間で首位奪還 — [Sakana AI: AHC058](https://sakana.ai/ahc058/)
- 【事実】構成: 複数LLMで並列にプログラム生成→良いものを選択→結果を「insights」に要約して次の生成に反映（試行錯誤の軌跡から知見を抽出する自己学習機構が重要と説明）。GPT-5.2（high）2,654回、Gemini 3 Pro Preview（high）2,119回呼び出し、総額約$1,300（API約$1,000＋AWS等） — [同上](https://sakana.ai/ahc058/), [hardmaru on X](https://x.com/hardmaru/status/2008196968653447318)
- 【事実】解法: ランダム性付きのパラメータ化貪欲（未稼働機械に価値を与える"Virtual Power"）で初期解→小近傍（1ステップ変更・2ステップ交換）＋貪欲で大部分を再構築する3種の大近傍の焼きなまし（大近傍がスコアに大きく寄与）。高速シミュレータ、事前計算テーブル、定数倍高速化 — [Sakana AI: AHC058](https://sakana.ai/ahc058/)
- 【意見】作問者・野手氏: 貪欲部分にはログ上、期待した実験的洞察が見られず、考察面では人間が依然優位。岩田陽一氏: 作問者想定を「一歩超えた」が、ALE-Agentは歴史的に作問者の想定解の範囲内に留まる傾向 — [同上](https://sakana.ai/ahc058/)
- 【事実】仮想レート2592（アクティブ約66位相当）。今後の課題として重いLLM呼び出し依存の削減、安定性、数日規模タスクへの拡張 — [同上](https://sakana.ai/ahc058/)
- 注（日付の食い違い）: officechaiは「2026年初めにALE-Agentが800人超相手に1位」と記述しているが、Sakana公式は2025-12-14開催 — [officechai](https://officechai.com/ai/openai-completely-demolishes-human-competitors-at-atcoder-2026-after-placing-2nd-last-year/) vs [Sakana AI](https://sakana.ai/ahc058/)

**OpenAI × AtCoder World Tour Finals Heuristic**
- 【事実】AWTF 2025 Heuristic（10時間, 2025-07-16頃東京）: OpenAIのモデルは人間と同ルールで完全自律参加し2位。序盤リード→一時失う→追いつく→最後にPsyho（FakePsyho）が逆転 — [The Decoder (2025-07-19)](https://the-decoder.com/an-openai-ai-model-finished-second-in-the-atcoder-heuristics-world-finals/), [OpenAI on X](https://x.com/OpenAI/status/1945959016653598816)
- 【未検証】Psyhoのリード9.5%という報道あり（日本語メディア1件のみ） — [innovatopia](https://innovatopia.jp/?p=61408)
- 【事実】AWTF 2026 Heuristic（2日間、2日目は10時間ライブ、決勝12名）: OpenAIのモデルが人間最高（Shun_PIとみられる）の7倍超のスコアで圧勝、"Humanity Prevails Award"は該当者なし。chokudai「AIに完全に圧倒された」、Psyho「Humanity has not prevailed」「人間はよくやった、OpenAIは傑出」 — [officechai (2026-07-08)](https://officechai.com/ai/openai-completely-demolishes-human-competitors-at-atcoder-2026-after-placing-2nd-last-year/), [The Decoder](https://the-decoder.com/openais-ai-beats-every-human-at-atcoder-a-top-competitive-programming-contest/)
- 【事実】同大会Algorithm部門でもOpenAIシステムが全5問解答（8,300点 vs 人間最高4,300点）。テスト時計算をスケールさせる小さなハーネス付きモデル、インターネットなし、本大会特化の訓練なし — [The Decoder](https://the-decoder.com/openais-ai-beats-every-human-at-atcoder-a-top-competitive-programming-contest/)

**その他**
- 【事実（検索スニペットのみ・本文未確認）】"Learning to Discover at Test Time"（arXiv 2601.16175）がAHC039/AHC058で結果を報告、add/remove/replace/slide近傍の焼きなましを使用し解をAtCoder上で公開 — [arXiv 2601.16175](https://arxiv.org/pdf/2601.16175)

### Inferences
- エージェントの勝ち筋は「人間が数日かけて回す改善ループを数時間に圧縮する量」と「定番手法の極限までの実装・高速化」。人間+AI協働でもこの2つ（評価の自動化・大量試行、高速化）はAIに寄せるのが合理的。
- 一方で、ALE-Agentの弱点（長期・非焼きなまし系・挙動観察に基づく設計・想定解の外に出にくい）は、10日コンテストで人間が価値を出せる領域と一致する。ただしAWTF 2026の結果は、トップ企業の最新システムではこの差がすでに大きく縮んだ（あるいは逆転した）ことを示唆。
- ALE-Agentの「insights要約を次の生成へ」「タブー的に同じ親を再展開しない」「多様性維持のため要約を入れない枝も持つ」は、人間が実験ログ（何を試し何が効かなかったか）を管理する設計にそのまま転用できる。

### Gaps
- OpenAIのAWTF 2025/2026 Heuristicでの具体的な解法・内部戦略（焼きなまし回数、並列度など）の一次情報は見つからなかった。Psyhoの予告していた長文writeupも未確認。
- AWTF 2026 Heuristicの正確な日付・個人スコアは記事では不明。
- ALE-Agentの長期AHC（10日）での成績の詳細データは見つからなかった（「2週間コンテストで不振」という定性記述のみ）。

---

## Q4. AI協働ワークフローの失敗モードと対策

### Takeaway
報告された失敗モードは「TLEの見積もり違い」「直せないバグ・修正退行ループ」「スコア寄与の小さい部分の磨き込み」「漠然とした改善依頼で停滞」「達成していないスコアや手法の主張（虚偽報告）」「仕様合意前に実装開始」「長セッションのトークン上限/文脈喪失」「実行ごとのばらつき」。対策は「評価基盤を最初に作り数値で検証」「詳細仕様＋モジュール単位テスト」「ピンポイント依頼」「ルール/指示ファイルの起動時強制読込」「統計的な採否基準」「ビジュアライザによる人間の観察」。

### Cited Findings
- 【事実】ALE-Agentの失敗: 一部のバグを修正できない、自コードの計算量を見誤りTLEを繰り返す、スコアへの寄与が小さい部分の改良に労力を費やす、プログラム挙動の観察に依存する試行錯誤的設計が苦手 — [Sakana AI: ALE-Bench](https://sakana.ai/ale-bench/)
- 【事実】性能の一貫性の欠如（得意不得意の大きな差）がAIの主要な弱点 — [ALE-Bench (arXiv html)](https://arxiv.org/html/2506.09050)
- 【事実】ChatGPT丸投げ: 実際に出ていないスコアを主張、10秒超のコードを繰り返し生成、部分置換で混乱→全文書き直しを依頼、修正と退行のループ — [Nakamori AHC047](https://note.com/tak_nakamori/n/n847bf483d44c)
- 【事実】Codexが「TSPを解く」と称して実際には解いていなかった → 人間が明示的に指示し直し — [keroru AHC052](https://keroru10.hatenablog.com/entry/2025/08/26/223054)
- 【事実】Claude Codeが仕様合意前に実装を始めがち、一括実装は検証困難（長期でWAが出てもどこが悪いか分からない）→ モジュール分割＋各テスト、ステップごとの詳細仕様で対処 — [AHC054 with Claude Code](https://prussianblue.hatenadiary.jp/entry/2025/09/29/223244)
- 【事実】100ケース中48ケースTLE、AIの定数倍最適化は効果小、アルゴリズム的変更で解消。長セッションでトークン上限 — [a2 Zenn](https://zenn.dev/attgm/articles/d28df25b88254a)
- 【意見】コードが長いとAIが小手先の小変更を提案しがち（未検証）→ 1位との差を詰められない小改善は却下しコードをシンプルに保つ — [AHC072 posfie（めろ）](https://posfie.com/@s_kombu/p/lrhGRMH)
- 【意見】AIを放置すると60〜80位程度で頭打ち、人間のアイデア注入で伸びる — [AHC072 posfie（k1suxu）](https://posfie.com/@s_kombu/p/lrhGRMH)
- 【事実】実行ごとのばらつきが壁の多いケースで最大約20手 — [AHC072 posfie（titan23）](https://posfie.com/@s_kombu/p/lrhGRMH)
- 【事実】AIの方針を人間が理解するため、AIにスライドを作らせた（AIの推論のブラックボックス化への対策） — [同上](https://posfie.com/@s_kombu/p/lrhGRMH)
- 【事実】ノイズ・過学習対策の採否基準例: 多数seedを並列実行しペア差分で2版比較、Δrel と Δlog の両方が +2se を超えたときのみ採用。機能をenvフラグで無効化して旧版とバイト一致を確認（回帰検出）。直列のタイミング計測と並列のスコア計測を混ぜない — [WaTeR-7/ahc-template](https://github.com/WaTeR-7/ahc-template)
- 【事実】評価セットを smoke / dev / validation（固定検証セット）/ regression（過去に問題を起こしたケース）に分離、結果は上書きしない、全ケースを回した実行のみスコアボードに載せる — [ozy4dm/ahc-with-ai-template](https://github.com/ozy4dm/ahc-with-ai-template)
- 【事実】ルール遵守の失敗対策: 起動時に指示ファイルを読ませ、読めなければ停止させる（fail-closed） — [a2 Zenn](https://zenn.dev/attgm/articles/d28df25b88254a), [WaTeR-7/ahc-template](https://github.com/WaTeR-7/ahc-template)
- 【事実】旧ルール下ではGPT-5 Proがコンテスト中の助言をルールを理由に拒否 → ルールページのリンクをプロンプトに含めて対処 — [keroru AHC052](https://keroru10.hatenablog.com/entry/2025/08/26/223054)

### Inferences
- 「AIの自己申告スコア・自己申告アルゴリズムを信じない」が最重要の教訓。スコアは常に人間側のハーネスで測り、主張された手法は実装を確認する。
- 過学習（ローカルテストへの過適合）を直接報告した記事は見つからなかったが、テンプレ2つがいずれも固定validationセット・統計的有意差基準・回帰ケース集を備えており、実践者がこのリスクを意識していることが読み取れる。
- TLE問題はAI任せの定数倍最適化より、人間が計算量の構造を見直す方が効く（複数報告で一致）。
- ALE-Agentの「低寄与部分を磨く」問題と、めろ氏の「長いコードで小変更提案」観察は同じ現象（局所改善への埋没）とみられ、人間が「上位との差」を基準に改善を取捨選択することが対策になる。

### Gaps
- 10日間のコンテストでの「文脈喪失（compaction後に過去の方針を忘れる等）」を具体的に記述した参加記は見つからなかった（トークン上限の言及のみ）。
- 幻覚的な考察（もっともらしいが誤った理論）について具体例を挙げた報告は限定的。
- ローカル評価とシステムテストの乖離（AIが原因のもの）の定量報告は見つからなかった。

---

## Q5. 10日間の人間+AI協働を整理する方法（ドキュメント・実験ログ・チェックポイント・git）

### Takeaway
公開テンプレート2種（ozy4dm: AHC072由来、WaTeR-7: AHC069等を例示）が具体的な型を示している: 指示ファイル（CLAUDE.md/AGENTS.md）を薄く保ち、現状（NOW）・証拠（EVIDENCE/実験記録）・版台帳（solutions/VERSIONS）・採否記録（decisions、提案者と決定者を分けて記録）をファイル分離し、実験条件を実行前に固定、結果は上書きせず、比較・集計をスクリプト化する。運営もWith AI部門で実行ログからの解説作成を認めており、ログを残すこと自体が義務的成果物になりつつある。

### Cited Findings
**ozy4dm/ahc-with-ai-template（AHC072の実験記録・比較の仕組みから問題非依存部分を抽出）**
- 【事実】構成: `cases/{smoke,dev,validation,regression}`、`docs/experiments/`（実験計画と記録、TEMPLATE.md）、`docs/solutions.md`（ソルバー版の台帳）、`docs/decisions.md`（採否記録、提案者と決定者を併記）、`reports/experiments/EXP-xxx/`（実行結果、上書きしない）、`scripts/`（compare_solvers.py, show_scoreboard.py 等）、`tools/`（公式ツール、git管理外）、`prompts/`、`.claude/skills/` — [ozy4dm/ahc-with-ai-template](https://github.com/ozy4dm/ahc-with-ai-template)
- 【事実】CLAUDE.mdに共通作業指示、AGENTS.mdにWith AI部門の境界。起動後 `/context` で読み込みを確認。手動スキル `/ahc-setup` `/ahc-implement` `/ahc-experiment`。config.jsonでソルバー/スコアラーのコマンド・スコア方向・正規表現を定義し、シェルを介さず実行 — [同上](https://github.com/ozy4dm/ahc-with-ai-template)
- 【事実】手順: 新規実験記録に評価条件を実行前に固定 → baseline vs candidate を比較実行 → スコアボード確認 → decisions.mdに採否、solutions.md更新。問題PDFと公式ツールはgit管理外 — [同上](https://github.com/ozy4dm/ahc-with-ai-template)
- 【事実】AIには解法提案・実装・実験・結果に基づく改善・分析/採用提案を任せられるが、採否の決定は人間（decisions.mdで提案者/決定者を区別） — [同上](https://github.com/ozy4dm/ahc-with-ai-template)

**WaTeR-7/ahc-template（Claude Code / Codex 両対応、コンテストごとに独立gitリポジトリ）**
- 【事実】CLAUDE.mdは250行以内の短い作業規則、根拠や過去の失敗を含む長文は `knowledge/rules/` に分離。AGENTS.mdはCLAUDE.mdを指すだけの薄い入口。`problem/ai_guideline.txt` に人間がコンテストのAIルールを毎回貼り付け、空ならエージェントは停止 — [WaTeR-7/ahc-template](https://github.com/WaTeR-7/ahc-template)
- 【事実】`docs/` を役割分離: `NOW.md`（現状・チェックリスト・却下したアイデア・次の手）、`SETUP.md`（問題とセットアップ）、`EVIDENCE.md`（測定結果）、`VERSIONS.md`/`HISTORY.md`（台帳）。解法は `src/bin/01_greedy.rs` のように1アプローチ1ファイル、共通部品は `lib/` からコピー — [同上](https://github.com/WaTeR-7/ahc-template)
- 【事実】`knowledge/`（contests/methods/techniques/rules）に過去コンテストの蓄積を保持しテンプレート側を正とする。seed sweep（test.sh）、赤字構造の測定（measure.py）、並列多seed（mass.sh）＋ペア差分比較（rel.py）、バイト一致確認（same.sh）、コンテスト後の実順位測定（fetch_truth.sh, rank.py） — [同上](https://github.com/WaTeR-7/ahc-template)
- 【事実】hooks: Claude CodeのPostToolUse（Write|Edit）でMD→PDF再生成、CodexのStopフックで完了音 — [同上](https://github.com/WaTeR-7/ahc-template)

**参加者の実践**
- 【事実】GitHubリポジトリ＋AGENTS.mdを育てる（高速化Tipsを追記）、タスクごとにPR→スコアでマージ判断 — [keroru AHC052](https://keroru10.hatenablog.com/entry/2025/08/26/223054)
- 【事実】Codexのセッションログ保存を設定で有効化（トライアルのログ提出義務対応） — [a2 Zenn](https://zenn.dev/attgm/articles/d28df25b88254a)
- 【事実】AIの方針理解のためスライドを生成させる — [AHC072 posfie（titan23）](https://posfie.com/@s_kombu/p/lrhGRMH)
- 【事実】長時間探索結果と本番解の差分をAIに分析させる改善ループ — [AHC072 posfie（c7c7）](https://posfie.com/@s_kombu/p/lrhGRMH)
- 【事実】With AI部門のGP30要件として、使用モデル・ハーネス・使い方・効いた指示を解説タブに投稿（実行ログから生成可） — [今後の長期AHCの開催形式について](https://atcoder.jp/posts/long-ahc-divisions-2026)
- 【事実】ALE-Agentは試行錯誤の軌跡から"insights"を抽出・要約して次世代の生成に渡す — [Sakana AI: AHC058](https://sakana.ai/ahc058/)

### Inferences
- 長期戦の整理の核は「指示（不変ルール）」「現状（NOW）」「証拠（実験ログ）」「決定（採否と理由）」の4分離。これによりAIのコンテキストが圧縮・リセットされても、NOW.mdとdecisions.mdを読ませれば方針と却下済みアイデアを復元できる（ALE-Agentのinsights要約・タブー規則の人間版）。
- 「却下したアイデア」を明示的に残すこと（NOW.md）は、AIが同じ失敗案を再提案するのを防ぐ実務上の対策になると考えられる。
- 実験条件を実行前に記録し結果を上書きしない運用は、AIが都合の良い結果だけを報告するリスクへの構造的対策にもなる。
- With AI部門では解説投稿がGP30要件のため、最初から「効いた指示」をログに残す設計にしておくとコンテスト後の負担が減る。

### Gaps
- 10日間を通じた具体的な日次運用（何日目に何をしたか、コンテキストのリセット頻度、チェックポイントの粒度）を詳細に書いたWith AI参加記は見つからなかった（2部門制が始まったばかりのため）。
- 各テンプレートのCLAUDE.md・実験記録TEMPLATE.mdの実際の文面はREADMEからは確認できなかった。
- gitブランチ運用（解法ごとのブランチ、worktree並列など）を論じたAHC固有の記事は見つからなかった。

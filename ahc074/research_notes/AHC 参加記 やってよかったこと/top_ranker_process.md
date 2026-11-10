# AHC上位者・経験者の「進め方（プロセス）」— 参加記/振り返りからの実践集

（調査日: 2026-10-31。AHC074 は開催中のため一切対象外。過去回と一般論のみ。各主張に出典URLを付記。WebFetch による要約経由の引用が含まれるため、原文の一字一句ではない箇所がある点に注意。）

主な一次情報源（以下で繰り返し参照）:
- montplusa「自分の長期AHCの時間配分などについて述べています」(2024-07-28) — https://montplusa.hatenablog.com/entry/2024/07/28/170000
- montplusa「AHCでの解法選択」(2024-06-10) — https://montplusa.hatenablog.com/entry/2024/06/10/214100
- TERRY (terry_u16)「AHC008日記」(2022-02、長期2週間、終盤まで暫定1位を争う) — https://blog.terry-u16.net/entry/ahc008-diary
- TERRY「AtCoder World Tour Finals 2025 Heuristic 参加記」(2025-07、10時間) — http://blog.terry-u16.net/entry/awtf2025heuristic
- eijirou「AHC025 参加記」(優勝, 2023-10) — https://eijirou-kyopro.hatenablog.com/entry/2023/10/29/185258
- eijirou「AHC033 参加記」(3位, 2024-05) — https://eijirou-kyopro.hatenablog.com/entry/2024/05/30/110801
- eijirou「AHC045 参加記」(2位, 2025-04) — https://eijirou-kyopro.hatenablog.com/entry/2025/04/13/233320
- shr (oimo)「AHC056 参加記 & 1位解法解説」(2025-11) — https://blog.oimo.io/2025/11/22/ahc056/
- Kiri8128「相対スコア AHC の立ち回り」(2024-05-06) — https://kiri8128.hatenablog.com/entry/2024/05/06/032420
- hitoare「AHCに取り組む上で心がけていること」(2024-04-30, AHC032で橙) — https://hitoare.hatenablog.com/entry/2024/04/30/223646
- Psyho の Tips スレッド(2022-12) 日本語訳 by ozy4dm — https://ozy4dm.hateblo.jp/entry/2022/12/22/162046 ／ 原文 https://x.com/FakePsyho/status/1605570944537280512
- Psyho「AWTF2025 humans vs AI」(2025-07) — https://github.com/FakePsyho/cpcontests/blob/master/atcoder/awtf2025/humansvsai.md
- chokudai「マラソンマッチにおける精神論」(2014, 古いが定番) — https://chokudai.hatenablog.com/entry/2014/12/04/000132
- MMRZ「AHC027で反省した話」(2023-12-21) — https://zenn.dev/mmrz/articles/ahc-hitorihanseikai
- tanaka-a「ヒューリスティックコンテストで戦うヒント」(2024-12) — https://qiita.com/tanaka-a/items/ab1c1f539a826606dc65

---

## Q0（横断）: 上位者が「やってよかった」「効いた」と明言している実践は何か

### Takeaway
繰り返し現れるのは「(1) 初日に正の点が取れる素朴解を出す」「(2) 大量ケースの高速ローカル評価（並列＋相対/対数スコア）を整え、1変更ずつ測る」「(3) ビジュアライザ/中間状態を見て"なぜ1位でないか"を問う」「(4) 実装を段階分けして重実装の先延ばしを防ぐ」「(5) 下界・上界やトップスコア推定で方針の伸びしろを判断する」の5点。

### Cited Findings
- **ビジュアライザ×試行錯誤が最重要**: TERRY は AWTF2025 で最も重要なテクニックとして「トライアンドエラー」＝書く→ビジュアライザを見る→おかしい点を見つける→改善、を挙げた — [TERRY AWTF2025](http://blog.terry-u16.net/entry/awtf2025heuristic)
- **ソルバーが動いたらすぐビジュアライザに通す**: 山登りで悪化している、制約違反などのバグを早期発見でき、無駄な動きも見える — [hitoare 2024](https://hitoare.hatenablog.com/entry/2024/04/30/223646)
- **1変更ごとに大量ケースでベンチ**: TERRY は AHC008 で改良を1つずつ足し、毎回1000ケースでベンチ。最終日には4096ケースに拡張 — [TERRY AHC008日記](https://blog.terry-u16.net/entry/ahc008-diary)
- **アイデアのTODOリストを保持**: TERRY は AHC008 中盤(6–8日目)に試したいアイデアのTODOリストを持って回した — [TERRY AHC008日記](https://blog.terry-u16.net/entry/ahc008-diary)
- **アブレーションで寄与を定量化**: eijirou は AHC045 で各要素の寄与を「300ケースでの相対スコア低下」として測定（焼きなまし 10.3%, 期待距離 1.5% など）。この測定は ±0.1% 程度ぶれると明記 — [eijirou AHC045](https://eijirou-kyopro.hatenablog.com/entry/2025/04/13/233320)
- **過去回の知見の蓄積が効いた**: eijirou は AHC045 で「過去の AHC から得た知見を活かせた」（サンプリングの強さは AHC025 で実感、SIMD並列は terry_u16 の AHC040 記事から） — [eijirou AHC045](https://eijirou-kyopro.hatenablog.com/entry/2025/04/13/233320)
- **段階的実装で「重実装回避期」をなくせた**: montplusa は AHC025 で方針が早く決まり段階的に実装したことで回避期が無くなり、伸ばし期に5日使えた — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- **ずっと改善を続けられる方針を初日に掴んだ**: montplusa は AHC029 で初日から実装を始め、モンテカルロ＋貪欲プレイアウトの方針で期間中改善を続けられた — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- **アイデアをグラフ化**: 1つの発想から複数の方針を派生させるため発想をグラフ図示したのが「特に効果的だった」(AHC027後の反省) — [MMRZ AHC027](https://zenn.dev/mmrz/articles/ahc-hitorihanseikai)
- **高速化前に「実行時間を延ばす実験」で効果を推測**: eijirou (AHC025優勝) は「実行時間を長くすることにより、高速化を行う前に推測できます」と記述。Psyho Tips #28 も同趣旨（最適化すべきか迷ったら制限時間を延ばして実行） — [eijirou AHC025](https://eijirou-kyopro.hatenablog.com/entry/2023/10/29/185258); [Psyho Tips訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- **実装をAIに委譲して重実装を回避**: shr は AHC056 で SIMD/ビット並列実装を、要件を指定し方針を議論した上で ChatGPT に任せ、難しい実装の負担を回避できたと記述（1位） — [shr AHC056](https://blog.oimo.io/2025/11/22/ahc056/)
- **局所的に最も使用回数が多い状態に絞った圧縮山登りが「非常に強力」**、圧縮で約20%伸びた（最終日24時間を切ってから実装） — [shr AHC056](https://blog.oimo.io/2025/11/22/ahc056/)
- **ストレステスト**: TERRY は AHC008 終盤にストレステストで無限ループを発見・修正 — [TERRY AHC008日記](https://blog.terry-u16.net/entry/ahc008-diary)
- **テスト実行時にソースを保存するスクリプト**（予想外の結果の再確認用） — Psyho Tips #27 [訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- **AIスコア/目標スコアをペースメーカーに**: TERRY は AWTF2025 でAIのスコアが具体的目標として役立ったと記述 — [TERRY AWTF2025](http://blog.terry-u16.net/entry/awtf2025heuristic)

### Inferences
- 「効いた」と言われる実践の多くは"評価インフラ"と"観察"に関するもので、特定アルゴリズムの選択よりもフィードバックループの速度・正確さが成績の土台になっていると読める（Psyho #8「制約になるのはプロトタイピング速度」とも整合）。
- 寄与のアブレーション記録・TODOリスト・日記形式ログは、そのまま振り返り記事の材料になり、次回の「過去知見」として再利用されている（eijirou AHC025→AHC045 の連鎖が好例）。

### Gaps
- 上位者が使う具体的なログのフォーマット（スプレッドシートの列構成など）を明示した記事は見つからなかった。

---

## Q1: 約10日の長期AHCで、強い参加者は時間をどう配分しているか（初日/中盤/終盤、提出タイミング、新方針の打ち切り）

### Takeaway
典型パターンは「初日: 読解＋素朴解提出（＋可能なら方針の当たり）」→「1–4日: 方針探索・再定式化」→「中盤: コア実装（重実装を先延ばししない）」→「後半: 高速なアイデア→実装→テストのサイクル」→「最終日: 細かいパラメータ調整・バグ取り・大量ケース検証」。ただし大きな方針転換は残り3日程度でも成功例がある一方、10時間コンテストや最終盤では「切り替える時間がない」ことが主要な後悔になる。

### Cited Findings
- **montplusa の5フェーズモデル**（長期AHC）: 問題読解 ~1日（素朴なベースラインをサニティチェックとして提出）／解法探索 1–4日（再定式化を繰り返し、将来性の低い案を捨てる）／重実装回避期 2–7日（最も非生産的）／バグ取り・伸ばし期 2–4日（最も楽しい）／停滞期 1–3日。過去回の実績表あり（例: AHC016 読1・探3・回避0・伸3・停2、AHC025 読1・探1・回避1・伸5・停1、AHC014 は停滞7日） — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- montplusa は時間配分を後から**提出履歴とGitHubコミット履歴から再構成**している — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- 重実装回避期について「完成したコードは『もっと早く書くべきだった』ように見える」、この時期はパラメータ調整をしないよう将来の自分に警告。一般論として「重実装はもっと早く始め、回避期を長引かせない」 — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- 停滞期について「長期コンテストの終盤では大きな変更をテストするのが難しい」 — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- **TERRY AHC008 (2週間) の実際の流れ**: 1日目に複数の素朴案(258M→387M)を試し、首位の点からレンジ(4–5G)を推定（実際には翌日4Gが出て過小評価だった）。2–3日目に方針転換(スリット方式)し、雑な実装で1.8G=19位を出して方向性を確認。4日目は考察（3つの部分問題に分解）、5日目に実装・チューニングで2位→1位。6–8日目TODOリストで改善、9–12日目はリファクタ・高速化・モンテカルロ導入。最終日に古いバグ発見、ローカルを4096ケースに拡張、終了約5時間前に1位を奪還するも残り2時間で抜かれる — [TERRY AHC008日記](https://blog.terry-u16.net/entry/ahc008-diary)
- **eijirou AHC025 (優勝)**: 「大雑把なパラメータ調整は実装したときに行い、細かいパラメータ調整はコンテスト最終日に行いました」、Optuna等の自動最適化は不使用 — [eijirou AHC025](https://eijirou-kyopro.hatenablog.com/entry/2023/10/29/185258)
- **hitoare**: パラメータ調整は最後に回す（ただし雑なパラメータでは解法の真価が見えない可能性もあると留保）。調整はすぐ点が上がるので時間を吸われやすい — [hitoare 2024](https://hitoare.hatenablog.com/entry/2024/04/30/223646)
- **eijirou AHC033 (3位)**: 最初の7日間タスク列の焼きなましに費やし、残り3日で方針を変えるか迷った末にビームサーチへ転換。転換初日にビームが焼きなましを上回り、残り2日で詰めて3位。焼きなまし版のままなら17位相当だったと事後検証 — [eijirou AHC033](https://eijirou-kyopro.hatenablog.com/entry/2024/05/30/110801)
- **chokudai**: 最初にすべきは「正の点数の取れるプログラムを作成すること」。「最初３日間くらいは考えるだけに留める」は「大体ロクなことにならない」 — [chokudai 精神論](https://chokudai.hatenablog.com/entry/2014/12/04/000132)
- **対立する見解（koyumeishi, 2018, TopCoder MM で2位→赤）**: 「問題は序盤に読んでおいて脳内で考察・検証」し、本格的にコードを書くのは最後の2日だけということも多い。時間を使いすぎるのは良くない — [koyumeishi 2018](https://koyumeishi.hatenablog.com/entry/2018/12/28/055220)
- **提出方針（Psyho, AWTF2025の考察）**: 定期的に（例: 15分ごと）ベストを提出、同一コードの再提出や明確に悪いものの提出はしない。1K+ケースでの1%差は有意 — [Psyho humansvsai](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/awtf2025/humansvsai.md)
- **Psyho Tips #21**: 暫定テストに提出して確認するのは時間の無駄、ローカルでテストすべき — [Psyho Tips訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- **提出を控える戦術**: eijirou は AHC033 7日目、トップ推定値(約65)に届かない段階で「提出するからには 1 位をとりたいという思いがあり、提出を控えました」 — [eijirou AHC033](https://eijirou-kyopro.hatenablog.com/entry/2024/05/30/110801)
- **montplusa**: 実装が締切2日前まで進まなかった回などの反省から段階を早く進める必要性（AHC036 hossie の記述も同趣旨: 最短パスまで実装が進んだのが締切2日前） — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000); [hossie AHC036 (検索スニペット経由)](https://qiita.com/hossie/items/6621c2a62b8fcb727a97)
- **探索期に生活タスクを入れる**: montplusa は探索フェーズ中に締切のある用事（家事等）を配置。どうせ頭の中でコンテストを考えているため — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- **終盤のTLE余裕**: AHC003 公式告知「今後もシステムテスト時に数%程度遅くなる可能性が有ります」「実行時間に余裕を持たせるか、プログラム内で時間を計測して処理を打ち切るようお願いします」 — [AHC003 告知](https://atcoder.jp/contests/ahc003?lang=ja)。AHC036 でも AHC033 でシステムテスト時に実行時間が大きく伸びた件を受け全提出リジャッジ — [AHC036 clarifications(検索スニペット経由)](https://atcoder.jp/contests/ahc036/clarifications?lang=en)
- Psyho は AWTF2025 の自分の解が制限2sに対し約1.94sで走っていた点、自分のローカルテスターがTLEを検出しなかったためスコアが水増しされていた点を注記 — [Psyho humansvsai](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/awtf2025/humansvsai.md)
- 長期AHCの標準期間は10日間（金曜〜翌々週月曜）、7日短縮案も提示 — [AHC survey 2024](https://atcoder.jp/contests/ahc-survey2024?lang=ja)

### Inferences
- 「初日にとにかく正の点」派（chokudai, Psyho #49, tanaka-a）と「序盤は脳内考察」派（koyumeishi, montplusa の upfront design）があるが、両者とも「早期に素朴解でサニティチェック」は共通（montplusa も読解日に素朴解を提出）。考察に時間をかけてよいのは"評価・実験の環境がすでにある"前提と読むのが安全。
- 大きなピボットは「残り3日・新方針の初日で既存を上回れるか」が一つの目安（eijirou AHC033）。逆に最終24時間は"既存解の上に載る追加ステージ"（shr AHC056 の状態圧縮）なら実装可能という例もある。
- パラメータ細調整は最終日に集中させるのがコンセンサス（eijirou, hitoare, montplusa）。

### Gaps
- 「何日目以降は新方針を試さない」という明確な締切ルールを公言した上位者の記述は見つからなかった（montplusa の"終盤は大変更のテストが難しい"が最も近い）。
- 上位者の最終提出の典型的な時刻（終了何時間前か）の統計は見つからなかった。

---

## Q2: 考察（上界/下界、問題の単純化、素朴解、生成器、スコア式構造）をどう進めるか

### Takeaway
上位者は「問題文・制約・スコア式・入力生成器を丁寧に読む」→「理想の最終形を描いて逆算」「緩和・粗視化・部分問題分割で単純化」→「下界/上界やトップスコア推定で伸びしろを測る」→「素朴解の実測で直感を作る」を往復している。アルゴリズム名から考え始めないことが繰り返し強調される。

### Cited Findings
- **読む対象**: hitoare は物語・制約・スコア式・入力生成器を確認する。制約から部分的な全探索可能性、スコア式から最適パラメータ、生成器から利用すべき構造が分かる。「条件を読み間違えたまま考察し始めると悲惨なので、問題文は入念に読む」 — [hitoare 2024](https://hitoare.hatenablog.com/entry/2024/04/30/223646)
- 同様に montplusa も「考察前の誤読は後まで尾を引く」と警告 — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- **理想形から逆算**: hitoare は最終解の理想像（AHC032: ほぼ全マス高得点）を描いてアルゴリズムへ逆算。AHC027 では理論上最適な訪問パターン（上界的考察）を導き、その貪欲近似を焼きなましの初期解にした。ただし誤った理想像は長期では修正が難しく、AHC025 では誤った前提に囚われ続けた — [hitoare 2024](https://hitoare.hatenablog.com/entry/2024/04/30/223646)
- **「何のアルゴリズムを使うか」から考えてはいけない**、操作・手法を早期に除外しない — [hitoare 2024](https://hitoare.hatenablog.com/entry/2024/04/30/223646)
- **単純化の手法**: 粗視化（大雑把に良さそうな解を効率的に求める）、部分問題への分割（DP・BFS等で厳密に解ける部分を作る）、自主的な制約の追加（具体化。うまくいかなければ別の制約を考えればよい） — [tanaka-a 2024](https://qiita.com/tanaka-a/items/ab1c1f539a826606dc65)
- **緩和不足が敗因**: MMRZ は AHC027 で「壁の有無」以外にも「ワープ可能」「N を小さく」「d の分布を単純化」など緩和の切り口を試すべきだった、上位者は緩和問題を焼きなましで解く・解析的な解に近づけるアプローチだったと反省。5日目に下界を見積もって経路短縮がほぼ効かないと判明したが、それが1日目に得られていれば、と読める — [MMRZ AHC027](https://zenn.dev/mmrz/articles/ahc-hitorihanseikai)
- **下界を評価関数に転用**: eijirou は AHC033 で大雑把な下界推定（約60）がトップ推定（約65）に近いことに気づき、下界をビームサーチの評価関数として使えると判断→ピボット成功 — [eijirou AHC033](https://eijirou-kyopro.hatenablog.com/entry/2024/05/30/110801)
- **下界・基準線との比較で方針の弱さを検知**: TERRY は AWTF2025 で「下界」を超えたときにスコアをコンソール出力し、僅差でしか超えないことを方針が弱いサインとした — [TERRY AWTF2025](http://blog.terry-u16.net/entry/awtf2025heuristic)
- **トップスコア推定の方法比較（Kiri8128）**: 自分の前回スコア＝非推奨、自分のベスト＝ときに可、**理論上界＝推奨**（AHC030 では状態数の議論で上界）、**10倍の時間で実行＝有用**（速度勝負の問題で特に）、上位者が解いていそうな部分問題をチート（真値を使う）して測る＝有用 — [Kiri8128 2024](https://kiri8128.hatenablog.com/entry/2024/05/06/032420)
- **素朴解の実測から直感を作る**: Psyho「いくつかの単純なアプローチを書いて性能を測り直感を作る」「ベースライン、紙での解析、部分問題の切り出しと既存研究、ビジュアライザで悪い挙動を探す、高速化、リファクタ、チューニング、ベンチ」を繰り返す — [Psyho humansvsai](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/awtf2025/humansvsai.md)
- Psyho Tips #49「開始直後は概念的にシンプルな解法の実験に集中」、#50「良い結果に至るまでの手順を考え、非現実的ならそのアプローチは見込みが薄い」 — [Psyho Tips訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- **素朴解→スコア逆算→伸びしろ把握**（tsukammo, 2018）: 素朴解スコアから平均手数を逆算し、1位との差（10%以上）を把握、目標順位を先に決め、1機能ずつ追加して再測定、中間状態の可視化で原因診断 — [tsukammo 大局観](https://qiita.com/tsukammo/items/85ffbe907e89b051d715)
- **問題特徴から手法を選ぶ観点（montplusa）**: ランダム要素の有無（なければMC弱）、近傍の細かさと差分計算速度、逆遷移の有無（SA）、部分状態の評価可能性と段階の比較可能性（BS）、要素の結合度、順序依存性。「最初に問題をじっくり見つめて吟味したものが採用されています」 — [montplusa 解法選択](https://montplusa.hatenablog.com/entry/2024/06/10/214100)
- **初手の単純化が外れることもある**: shr は AHC056 初日に「色の書き換えをしない」単純化で考えたが「箸にも棒にもかからない」。早期に大集団が同スコア（団子）に張り付いたのを見て強い局所最適だと判断し、そこから抜けるにはルール再利用が必要と見抜いた（正解だった） — [shr AHC056](https://blog.oimo.io/2025/11/22/ahc056/)
- **平均計算量で考える**: 入力はほぼランダム生成で意図的なコーナーケースは基本的にない（tanaka-a）／MMは最悪計算量でなく平均を意識、重いデータ構造は不要なことが多い（koyumeishi）／TERRY も平均的速さを意識と記述 — [tanaka-a](https://qiita.com/tanaka-a/items/ab1c1f539a826606dc65); [koyumeishi](https://koyumeishi.hatenablog.com/entry/2018/12/28/055220); [TERRY AHC001初心者向け](https://www.terry-u16.net/entry/ahc001-how-to)
- **事後に判明した理論知識の欠如**: eijirou は AHC030（3位）で「情報理論が身についていないのが敗因」（エントロピー最小化＝相互情報量最大化が正しい基準だった）、AHC045 でも凸性をコンテスト中に考察していなかった、AHC025 では Largest Differencing Method をコンテスト後に知った — [eijirou ブログ](https://eijirou-kyopro.hatenablog.com/); [eijirou AHC025](https://eijirou-kyopro.hatenablog.com/entry/2023/10/29/185258)
- **直感と異なる結果は必ず調べる**: Psyho #31（バグか直感の誤りか。後者なら学習機会） — [Psyho X #31](https://x.com/FakePsyho/status/1605679309523410946)
- **直感的に良さそうな工夫を検証する**: tsukammo の例では「最長の連鎖を優先」は「多くの場合で点数が悪化」、探索方向順の変更という安い変更で大きく伸びた — [tsukammo 大局観](https://qiita.com/tsukammo/items/85ffbe907e89b051d715)

### Inferences
- 上界/下界は「伸びしろの測定」と「評価関数の材料」の2用途で使われている（MMRZ の後悔＝前者を早くやるべきだった、eijirou の成功＝後者）。初日〜2日目に一度は数値的な上界/下界とトップスコアのレンジ推定を行うのが有効と読める。
- 生成器を読むことを明言しているのは hitoare 等に限られたが、スコア式の構造（対数/指数/逆数）を読むことは Kiri8128 の相対スコア分析と直結しており、Q4 と合わせて読むべき。

### Gaps
- 上位陣が「入力生成器のどの性質を突いたか」を一般論としてまとめた記事は見つからなかった（個別回の解説には散在）。

---

## Q3: コンテスト中に何を記録し（ログ・メモ・アイデアリスト）、振り返りにどう使うか

### Takeaway
上位者の記録は (a) 日記形式の時系列ログ（スコア・順位・何をしたか）、(b) TODO/アイデアリスト、(c) ローカルスコアの変更ごとの記録とアブレーション、(d) 実行時ソーススナップショット、(e) 提出履歴・コミット履歴。振り返りでは「失敗した方針」「上位解との差」「次回試す方針」「時間配分の実績」を明文化し、次回の解法選択・時間配分に再利用している。

### Cited Findings
- **日記形式ログ**: TERRY の AHC008日記は日付ごとに試した方針・スコア・順位・感想（「問題を読む。むっず。これは確かに2週間が妥当。」等）を時系列で記録。ローカル%（例: 53.4%→58.8%→60.50%）と提出スコアを併記 — [TERRY AHC008日記](https://blog.terry-u16.net/entry/ahc008-diary)
- **TODOリスト**: 同日記6–8日目にアイデアのTODOリストを持って作業 — [TERRY AHC008日記](https://blog.terry-u16.net/entry/ahc008-diary)
- **公開メモ**: TERRY は AWTF2025 で考えを画面上に見える形で書き出していた（配信向けでもあった） — [TERRY AWTF2025](http://blog.terry-u16.net/entry/awtf2025heuristic)
- **時間配分の事後再構成と比較表**: montplusa は提出記録とGitHubコミット履歴からフェーズごとの日数を再構成し、AHC014〜029 の比較表と各回の反省（例: AHC014「解法比較前に実装開始、調整が軽く、別方針に移れなかった」、AHC023「長い探索と回避の結果、小改善に落ち着いた」）を作成 — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- **Psyho Tips #47**: 時間を確保して全力を尽くし、**失敗理由を書き留める**。#33: コンテスト後は上位者の解法説明を必ず読む — [Psyho Tips訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- **Psyho Tips #27**: テスト実行時にソースを保存するスクリプト（予想外の結果の確認用）。#26:「バージョン管理が便利」と感じるならプロトタイピングを見直すべき — [Psyho Tips訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- **アブレーション表**: eijirou の AHC045 参加記は要素ごとの相対スコア寄与を表で記録 — [eijirou AHC045](https://eijirou-kyopro.hatenablog.com/entry/2025/04/13/233320)
- **上位解との比較による反省会**: MMRZ は AHC027 後、自分の参加記と上位解法を突き合わせ、「発想がふわふわ」「緩和不足」「最初から複雑」「焼きなまし設計が雑」「近傍が大きすぎ」「捨てた方針を見直さない」の6点を抽出。上位解法分析記事も予定 — [MMRZ AHC027](https://zenn.dev/mmrz/articles/ahc-hitorihanseikai)
- **事後検証**: eijirou は AHC033 後に焼きなまし版を採点し17位相当と確認、ピボット判断の正しさを検証 — [eijirou AHC033](https://eijirou-kyopro.hatenablog.com/entry/2024/05/30/110801)
- **振り返りの書き方の2類型**: 日付順ログ型（sankantsu AHC031 など）と考察項目別型があり、どちらも「失敗した方針」と「次に試すこと」を明記している傾向（検索結果の要約に基づく） — [sankantsu AHC031](https://sankantsu.hatenablog.com/entry/2024/04/04/011820); [messier AHC043](https://note.com/messier1206/n/n7ae50ac21033)
- **他者の参加記・SNSからの学習**: montplusa は他者の参加記やSNS投稿を読み、アプローチを推測することを推奨 — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)

### Inferences
- 時間配分の振り返りには、コンテスト中に「フェーズ（読解/探索/実装/伸ばし/停滞）」をメモしておくと、montplusa のような比較表が作りやすい（montplusa 自身は事後再構成に頼っている）。
- 「ローカルスコア（相対%）×提出スコア×順位」を同じ行に残す TERRY 形式は、暫定テストとの乖離（Q4）の検出にも使える。

### Gaps
- 上位者が自分の失敗パターンを「チェックリスト化」して次回コンテスト冒頭に読み返す、という運用を明言した記事は見つからなかった。

---

## Q4: よくある後悔・失敗パターン（視野狭窄、遅すぎるピボット、システムテストTLE、暫定テスト過適合、相対評価の無視など）

### Takeaway
頻出する後悔は「序盤に複雑な方針に飛びつく/単純解・緩和を作らない」「重実装の先延ばし」「1方針への固執か、逆に捨てた案を見直さない」「近傍・焼きなまし設計の雑さ」「遅いバグ発見（"バグってても動いちゃう"）」「10時間〜終盤で切り替える時間がない」「理論知識の不足」。TLE は公式に「システムテストで数%遅くなりうる」と警告されている。

### Cited Findings
- **序盤から複雑な方針**: MMRZ (AHC027 431位) は初日に手が動かないほど行き詰まり、序盤にシンプルな解法を作って理解を深める重要性を挙げた — [MMRZ AHC027](https://zenn.dev/mmrz/articles/ahc-hitorihanseikai)
- **典型手法に早く行きすぎ**: messier (AHC043)「この時点で典型手法に行くのではなく貪欲法と乱択である程度までスコアを上げておくべきだった」（検索結果要約経由） — [messier AHC043](https://note.com/messier1206/n/n7ae50ac21033)
- **近傍が大きすぎる・温度設計がない**: MMRZ は「近傍は小さい方がいい」原則を忘れ、理想の形を描けないまま雑に焼きなましたことを反省 — [MMRZ AHC027](https://zenn.dev/mmrz/articles/ahc-hitorihanseikai)
- **捨てた方針を再検討しない**: 「実験ができるまでは、スコア上昇につながるエッセンスが眠っている」というマインドが必要 — [MMRZ AHC027](https://zenn.dev/mmrz/articles/ahc-hitorihanseikai)
- **誤った前提への固執**: hitoare は AHC025 で誤った理想像に囚われ良いスコアに到達できなかった — [hitoare 2024](https://hitoare.hatenablog.com/entry/2024/04/30/223646)
- **解法比較前に実装開始→方針を移れない**: montplusa AHC014（停滞7日、バグが最後まで残る） — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- **探索が短く妥当性を詰めずに運で当たった**（AHC018）、**長い探索と回避→小改善で終わる**（AHC023） — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- **遅いバグ発見**: TERRY は AHC008 で0点seedや1週間以上前に書いたコードのバグを終盤に発見「バグってても動いちゃうの怖すぎ」。また実行時間を計測したと書いたのは嘘だったと自注「ちゃんと実行時間を計測しましょう」 — [TERRY AHC008日記](https://blog.terry-u16.net/entry/ahc008-diary)
- eijirou は AHC025 で参照渡し忘れを直しただけで順位表スコアが0.8%上がった — [eijirou AHC025](https://eijirou-kyopro.hatenablog.com/entry/2023/10/29/185258)／AHC033 では衝突バグに事後に気づいた — [eijirou AHC033](https://eijirou-kyopro.hatenablog.com/entry/2024/05/30/110801)
- Psyho #30: バグ除去を何よりも優先（バグがあると直感が正しく育たない） — [Psyho Tips訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- **無難策に留まり切り替えられない（短期/オンサイト）**: TERRY AWTF2025「自分の解法は無難な解法ではあるのですが、優勝を狙える解法ではないんですよね」、方法の限界に気づいた時点で切り替える時間がなく、bitboard高速化も未完 — [TERRY AWTF2025](http://blog.terry-u16.net/entry/awtf2025heuristic)
- **他の上位者にない自主制約が足かせ**: eijirou AHC033 のスタック配置制限（「反省点です」）、shr AHC056 の「マージ後の状態割当固定」は自覚した枷だが締切を考えれば正しい判断だったと評価 — [eijirou AHC033](https://eijirou-kyopro.hatenablog.com/entry/2024/05/30/110801); [shr AHC056](https://blog.oimo.io/2025/11/22/ahc056/)
- **システムテストTLE**: AHC003 で暫定より数%遅くなりTLE多発、以後TLEのリジャッジはしない方針、余裕を持つか内部で時間計測して打ち切るよう要請 — [AHC003 告知](https://atcoder.jp/contests/ahc003?lang=ja)
- **ローカルテスターがTLEを検出しない落とし穴**（Psyho, AWTF2025のAI解析） — [Psyho humansvsai](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/awtf2025/humansvsai.md)
- **seed=0 の1ケースだけで判断する落とし穴**（TERRY AHC051関連記事、検索結果要約経由。原文未確認） — [TERRY ブログ検索結果](https://blog.terry-u16.net/entry/ahc044)
- **暫定テストの甘さ/ノイズ**: TERRY AHC008「1ケース取りこぼすだけで大きくスコアが下がるので、いつも以上に順位表は参考値と考えた方が良さそう」「やっぱり暫定テストケースはちょっと甘め？」「これもう順位表見ない方が良いな」。自分の1024ケースも甘い可能性を疑い4096ケースに — [TERRY AHC008日記](https://blog.terry-u16.net/entry/ahc008-diary)
- **一度に複数の変更をしない／早すぎる最適化・拡張性設計をしない／検証前に重実装しない**（tanaka-a） — [tanaka-a 2024](https://qiita.com/tanaka-a/items/ab1c1f539a826606dc65)
- **自動チューニングより発想**: 数時間の自動パラメータ調整より小さな近傍・アイデア改善の方が効くことが多い（koyumeishi） — [koyumeishi 2018](https://koyumeishi.hatenablog.com/entry/2018/12/28/055220)
- **アイデア切れ→モチベ切れ**: MMRZ「開始早々にアイデアが尽きてやる気も尽きる」 — [MMRZ AHC027](https://zenn.dev/mmrz/articles/ahc-hitorihanseikai)
- **体調管理**: TERRY は AWTF2025 で実装時間確保のため昼食・間食を抜いたことを後悔点として記述 — [TERRY AWTF2025](http://blog.terry-u16.net/entry/awtf2025heuristic)

### Inferences
- 失敗の多くは「評価が早期に回っていない（素朴解・ベンチ・可視化の欠如）」ことに帰着し、その結果として方針比較ができず固執/停滞が起きている。
- 暫定テスト過適合について、上位者は"暫定順位を見すぎない＋ローカルケース数を増やす"で対処しており、暫定スコアに合わせた調整を推奨する記述は見当たらなかった。

### Gaps
- 「暫定テストに過適合して最終で大きく順位を落とした」と明言する上位者の具体的な体験談は今回見つからなかった。
- システムテストTLEで実際に順位を落とした個人の参加記は検索では見つからなかった（公式告知のみ）。

---

## Q5: 相対スコア（順位スコア・相対評価）とシステムテストのばらつきをどう扱うか

### Takeaway
相対スコアでは「全ケース同等」ではなく、スコア式の形（線形/指数/逆数、ペナルティ段差、0到達可否）によってケースごとの限界効率が大きく異なるため、効率の高いケース群に労力を配分し、ローカル比較は幾何平均（対数和）や理論上界基準で行う。ローカルテスターは相対スコア＋並列実行が最低条件。結果がぶれるならケース数を増やす。

### Cited Findings
- **相対スコアは最大値だけを揃える**: 各ケースのトップは正規化されるが「トップ以外の参加者にとっては依然として重要度に差がある」→ケースごとの「効率係数」（労力あたり相対スコア増分）を見て高い所に注力 — [Kiri8128 2024](https://kiri8128.hatenablog.com/entry/2024/05/06/032420)
- **スコア式の形で効率が変わる**: 線形なら全ケース同効率。指数型（AHC029様）では易しいケースの改善はほぼ効かず、難しいケースが重要。段差ペナルティ（トヨタ実課題コン2023）では、トップが成功している範囲で失敗すると相対ほぼ0。AHC031 のようにコスト0が達成可能なら正コストの解は相対ほぼ0、「「難しいケースで頑張って AC する」はスコア的にはほぼ意味なくて WA 消す価値は小さい」 — [Kiri8128 2024](https://kiri8128.hatenablog.com/entry/2024/05/06/032420)
- **逆数の罠**: 「相対スコアはペナルティの逆数に比例することに注意しましょう」。AHC030 で素朴な期待ペナルティによる閾値90%を使ったが、相対スコア期待値では約67.5%が正しく、易しいケースで点を落とした（著者の実体験） — [Kiri8128 2024](https://kiri8128.hatenablog.com/entry/2024/05/06/032420)
- **乱択/インタラクティブ**: ケース数が多ければケースごとの期待値最大化（中心極限定理）。運の要素が強いケースは最適でも期待相対スコアが低く投資効率が悪い。既に1位なら期待絶対スコア最大化、期待値を超えるギャンブルはしない — [Kiri8128 2024](https://kiri8128.hatenablog.com/entry/2024/05/06/032420)
- **ローカル比較の集計法**: 算術平均＝非推奨、提出絶対スコア和＝判断には非推奨（ただしリファクタで結果が変わっていないかのハッシュとして有用）、**幾何平均＝推奨**（指数型スコアでは破綻）。AHC025 では無ペナルティ（スコア1）が幾何平均を支配するため約100のオフセットを足すべきだったと反省 — [Kiri8128 2024](https://kiri8128.hatenablog.com/entry/2024/05/06/032420)
- **代表ケースの固定セット**: 解のパターンを網羅する代表ケースを選ぶのは序盤のボトルネック発見に有用 — [Kiri8128 2024](https://kiri8128.hatenablog.com/entry/2024/05/06/032420)
- **AHC025優勝者のローカル指標**: 「各テストケースのコストの対数を求め、その和を最小化しました」（＝幾何平均と同等） — [eijirou AHC025](https://eijirou-kyopro.hatenablog.com/entry/2023/10/29/185258)
- **順位表を使った弱点ケース特定**: eijirou は AHC025 で一部のテストケースだけ AC させる提出で、どのタイプのケースが苦手かを特定（低 Q/N が弱点） — [eijirou AHC025](https://eijirou-kyopro.hatenablog.com/entry/2023/10/29/185258)
- **ローカルテスターの最低要件**: マルチスレッド実行と相対スコアリング（Psyho #22、mmtester を紹介）。#24 強いマシンがなければクラウドVM。#53 結果が一貫しなければテスト数を増やす — [Psyho X #22](https://x.com/FakePsyho/status/1605639454600806401); [Psyho Tips訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- TERRY は AWTF2025 前に16コア(32vCPU)の Compute Engine を借りてテスト実行 — [TERRY AWTF2025](http://blog.terry-u16.net/entry/awtf2025heuristic)
- **暫定ケース数と最終ケース数の差**: 例 AHC014 は暫定50/システム2000、AHC025 は暫定100/システム5000。システムテストは最後の提出のみ採点（検索結果要約経由） — [AHC025 問題文](https://atcoder.jp/contests/ahc025/tasks_print); [AHC014 問題](https://atcoder.jp/contests/ahc014/tasks/ahc014_a)
- **低確率ケースの扱い**: 長期では1/1000で失敗するケースは約0.1%しか影響しないので許容可（tanaka-a）。ただし相対スコアで段差ペナルティがある問題ではこの限りでない点は Kiri8128 と合わせて解釈が必要 — [tanaka-a 2024](https://qiita.com/tanaka-a/items/ab1c1f539a826606dc65); [Kiri8128 2024](https://kiri8128.hatenablog.com/entry/2024/05/06/032420)
- **リスク選好**: TERRY は AWTF2025 後「次は順位の期待値を最小化するのではなく、優勝確率最大化狙いで大胆な立ち回りをするのも良いかもしれません」 — [TERRY AWTF2025](http://blog.terry-u16.net/entry/awtf2025heuristic)。Kiri8128 も、効率的手法の成功確率が10%程度でも狙う価値がある場面（AHC030 で境界でコストが約10倍変わる）を指摘 — [Kiri8128 2024](https://kiri8128.hatenablog.com/entry/2024/05/06/032420)

### Inferences
- 相対スコア回では「スコア式の形→ケース群ごとの効率」を最初の考察項目に入れ、ローカル評価指標（対数和＋オフセット等）を問題ごとに決めるのが上位者の実践と整合する。
- 目標が「上位入り（期待順位）」か「優勝（勝率）」かでリスクの取り方を変えるべき、という観点が上位者から明示されている。

### Gaps
- システムテストでのばらつき（暫定→最終の順位変動幅）を統計的に分析した記事は見つからなかった。
- 暫定順位表の活用法（他者のスコアから方針を推測する以外）について Kiri8128 は扱っていないと明記されていた。

---

## Q6: 全く別のアプローチへピボットするかどうかをどう判断するか

### Takeaway
判断材料として挙げられるのは「トップスコア推定/下界との距離」「新方針の初日で既存を上回るか」「良い結果までの手順が現実的か（Psyho #50）」「順位表の団子や上位分布（強い局所最適の兆候）」「山登りが局所解にすぐはまる構造か」。一方で chokudai は"方針全捨て"は基本不要とし、既存コードへの大きな変更（貪欲→ビーム等）で足りるとする。複数の独立した解を並行して持つ価値も指摘されている。

### Cited Findings
- **ピボット成功例（残り3日）**: eijirou AHC033 — 7日間焼きなまし→トップ推定約65・下界推定約60が近いことから下界をビーム評価関数に使えると判断しビームへ。転換初日に上回り、3位（焼きなまし版なら17位相当）。「方針を変えたおかげで 3 位まで上げられたと思うと、方針を変えた決断は正しかったんだろうと思いました」。失敗要因の事後分析: 焼きなましはスコア差分が離散的すぎてランダムウォーク化した可能性 — [eijirou AHC033](https://eijirou-kyopro.hatenablog.com/entry/2024/05/30/110801)
- **早期の素早い方向転換**: TERRY AHC008 は2–3日目に方針を変え、雑な実装で19位を出して方向性を確認 — [TERRY AHC008日記](https://blog.terry-u16.net/entry/ahc008-diary)
- **順位表の団子から局所最適を読む**: shr AHC056 — 大集団が同スコアに張り付く現象から強い局所最適と判断し、脱出に必要な要素（ルール再利用）を推定 — [shr AHC056](https://blog.oimo.io/2025/11/22/ahc056/)
- **他者の状況から方針タイプを推測**: montplusa は、重実装なしで高順位の人がいる等の途中経過が方針タイプのヒントになると記述 — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- **山登り→焼きなまし等の切替判断**: 部分破壊山登りが「局所解にすぐはまりそうな構造」なら SA を検討（AHC014）。高速化・データ構造改善で「うまくいきそう」の判定ラインは大きく変わる（AHC023）。最上位陣が皆焼いていると知って評価が変わることも（AHC014） — [montplusa 解法選択](https://montplusa.hatenablog.com/entry/2024/06/10/214100)
- **AHC027 の撤退例**: montplusa は焼きなましを速く効果的にする方法に時間を使ったが難しすぎると判断し、探索期に準備していた貪欲の亜種に切り替えた — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- **3つの進め方とトレードオフ**: 山登り型（低コスト・早期に順位表に載るが早く頭打ち）、複数実装型（複数の粗い案を比較、速く正確な実装力が必要、バグで誤判断のリスク）、事前設計型（実装前に価値を見積もる、強い考察力が必要、難しそうに見える良案を見逃すリスク）。montplusa は序盤は事前設計、停滞期は山登り — [montplusa 時間配分](https://montplusa.hatenablog.com/entry/2024/07/28/170000)
- **軽く試して駄目なら切り替える**: 「さまざまな手法を試すことが強い解法へとつながる重要な要素」 — [tanaka-a 2024](https://qiita.com/tanaka-a/items/ab1c1f539a826606dc65)
- **見込みの薄い解法に時間を使わない**（Psyho #38）、**良い結果までの手順が非現実的なら見込み薄**（#50）、**書き直さず小さな変更を重ねて速くフィードバック**（#51） — [Psyho Tips訳](https://ozy4dm.hateblo.jp/entry/2022/12/22/162046)
- **複数の独立した解を保持する価値**: Psyho は AWTF2025 のAI解析で、最良の2つのビームサーチ版がコードを共有していなかった（独立開発が効いた）と指摘。「探索が正しく機能しないなら計算資源を増やしても大きくは効かない」、探索/活用のバランスは「まともにこなすにも多くの経験が要る」 — [Psyho humansvsai](https://github.com/FakePsyho/cpcontests/blob/master/atcoder/awtf2025/humansvsai.md)
- **反対意見（chokudai）**: 局所的な停滞で方針を捨てるな、「「今の方針を捨てないといけない」というパターンは基本的にないと思って良いです」。貪欲→ビーム、評価関数を流用した焼きなまし化などの大きな変更はOKだが、ゼロからの書き直しは上位を狙う場合のみ。停滞したら「じゃあなんで自分のプログラムは１位じゃないのか」を問い、生データ→可視化→小さな実験 — [chokudai 精神論](https://chokudai.hatenablog.com/entry/2014/12/04/000132)
- **ピボットできなかった例**: TERRY AWTF2025（10時間）— 限界に気づいた時には切り替える時間がなく、優勝を諦め2位狙いで高速化・調整に集中 — [TERRY AWTF2025](http://blog.terry-u16.net/entry/awtf2025heuristic)
- **方針選択には運も絡む**: 強者でも方針が外れると中位以下になる。「妥協も大事」「実装が難しいと思う手法は他の人も難しいと思っている」 — [koyumeishi 2018](https://koyumeishi.hatenablog.com/entry/2018/12/28/055220)

### Inferences
- 実用的なピボット判定として「(1) トップ推定または理論上界との差が既存方針の改善余地を明らかに超える」「(2) 新方針の最小実装を1日以内に作り既存解と比較できる」「(3) 既存資産（評価関数・下界計算・シミュレータ）を流用できる」の3条件が、eijirou AHC033 と chokudai の主張の双方と両立する。
- 長期では「探索期に代替方針（貪欲の亜種など）を軽く用意しておく」こと（montplusa AHC027）が後のピボットコストを下げる保険になる。

### Gaps
- 何日目までならピボット可能かの定量的な目安を公言した上位者の記述は見つからなかった（成功例は残り3日、最終24時間は既存解の上に載る追加ステージなら可能、という事例のみ）。
- TERRY の AHC008 の最終順位は日記本文では明記されておらず（終了2時間前に wleite 氏に抜かれた記述まで）、本ノートでは確認していない。

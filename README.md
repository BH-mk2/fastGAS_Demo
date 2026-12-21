# fastGAS_Demo

[![プレイ動画を見る（YouTube）](https://img.youtube.com/vi/s9FdQOefT28/maxresdefault.jpg)](https://youtu.be/s9FdQOefT28)

> UE5 と C++（Gameplay Ability System）で制作した 3D 剣戟アクション（個人制作・約2か月）

---

## 制作前の思考と生成AIについて(この章は生成AIを使ってません)
### 1. 検討
- ゲーム業界から離れていた7年のブランクをどう埋めるかを考えた際、以下の3つの方法を検討しました。
  1. 書籍で業界標準のゲームエンジンを学び、サンプルを改造してポートフォリオ作成
  2. 業界標準のゲームエンジンの公式ドキュメントを読み、0からあるいは既存ゲームを参考にポートフォリオ作成
  3. 生成AIを使って業界標準のゲームエンジンを学び、0からあるいは既存ゲームを参考にポートフォリオ作成
- まずは、Microsoftの牛尾剛さんの「理解に時間をかける」という考えを元に3でいけないかを考えました。
- 1と2を先にしようと考えなかったのは、30歳までの期限を考えた時になるべく早くキャッチアップしたいと考えたためです。
- しかし、1を拒絶する理由もないので、『Unreal Engine5で極めるゲーム開発』という書籍を買い、AIが弱いであろうエディタ操作や視覚的な操作についてを補う手段としました。
- 2についても、AIが古い情報を吐き出した時や体系的に理解したいときにドキュメントを見に行く形にしました。
- AIに直接コードを生成させると便利ですが、AIを使えない現場であったり、設計をする上での知識が必要であったりした時に、エンジニアとして判断ができなくなるため、ローカルでのエージェント利用は避けました。※Unity CLIやUnreal MCPでゲームを作る実験は並行して行っています。
- よって、AIの利用は以下3つに限定することにしました。
  1. やりたいことに必要な技術についてのあいまい検索
  2. 設計ドキュメントの作成・更新
  3. 文章の校閲
### 2. 実践
- 使用する生成AIについては、優秀すぎても自分の学習にならないのと既存の契約を活かすため、Claudeは使わずGeminiを利用することにしました。
- 実際に使ってみると以下の事象が起きました。
  1. 設計・長期保守の観点で見ると破綻が目に見える、その場限りのコードが生成される
  2. 生成AIが出力したサンプルコードが便利な時はコピペしがちになる
  3. 3DモデルやアニメーションについてはAIが頼りにならない
  4. デバッグについてもAIが頼りにならない
- 1については設計の情報が足りないので、攻防の判定についてスプシでマトリクスを作って自分の頭の中で実装イメージを固めたり、AIと設計の壁打ちを行うことで対処しました。
- 2については途中で理解を深められてないと気づき、頭の中でやりたいことを考えてヘッダを作成し実装、それでも実装イメージが浮かばない場合にAIに要点だけを出させて実装を行うようにしました。
- UPROPERTYに指定する引数を自力で書くことができてないと気づいた時、ドキュメントでどういった種類があるのか一覧を見て書くようにしたことで、空で書けるようになりました。
- ロックオンターゲットの切替処理についてはAI頼りになりましたが、逆にそう実装するのかと勉強になりました。
- 3が相当厄介で、制作途中で使っていた3Dモデルとアニメーションが噛み合わない際、リターゲットのためにボーンの位置や向きを一日かけて調整したり、AnimationBPを0から作成して体系的に理解するということをしました。
- 4についてAIに聞くとそれらしい答えが返るのですが、解決できず自分で理解ができない状況が度々発生しました。
- なので、以下のような対処をしました。
  1. タイミングによって何も起きない類の不具合が出た時、テキストや図形のデバッグ表示をする
  2. 竹やオブジェクトを大量に配置して処理落ちが発生した時、Unreal Insightsを使って時間がかかった処理を確認
  3. StateTree製のAIのステートがうまく働かない時、RewindDebuggerを使ってフレームや状態遷移時の情報を確認
  4. BehaviorTree製のAIの防御・回避がうまく働かない時、enableGDTコマンドと図形表示で視覚的に挙動を確認
- 上記を行うことで不具合が出たときにAIに頼らなくても解決ができる土台ができました。
### 3. まとめ
- コード・ドキュメントに生成AIを使いましたが、写経やイメージを頭に浮かべて実装することで、アーキテクチャのレベルで考えてUEを使ったポートフォリオが作成できました。
- 素早く様々な要素に浅く広く触れることで、3Dモデラーやカメラ演出担当・スクリプターと連携しやすい設計を心掛けるようになりました。
- エディタ操作や視覚的な操作は書籍で補い、UEでのデバッグが自力でできるようになりました。
- クラス設計や実装について、AIに複数選択肢を出させることで設計検討の経験を若干積めました。
- 書籍のサンプルをポートフォリオに使わないことで、やりたいことベースでの開発ができ、単なるゲームエンジンのキャッチアップではなく、仕様から始まる開発の経験を積めました。

## 見どころ（3つの柱）

### 1. 弾き（パリィ）ととどめ攻撃を軸にした剣戟アクション
- 防御開始直後のジャストガードで敵の攻撃を弾き、体幹ダメージを反射。体幹を崩した敵へ一気に決める「とどめ攻撃」までの剣戟ループを GAS（`UGameplayAbility` / `UAttributeSet`）で構築しました。
- キャンセルウィンドウと先行入力バッファにより、コンボ・回避・スプリント・とどめ攻撃が途切れず繋がる操作感を実現しています。
- 没入感を高めるため、オープニングの抜刀演出や、通常演出に加えて Level Sequence を差し込めるシネマティックなとどめ攻撃にも対応しています。

### 2. プレイヤーの行動に反応する敵 AI と複数戦制御（StateTree / Behavior Tree）
- StateTree を用いて、カスタム Evaluator（`FSTE_CombatContext`）と Task（`FSTT_ExecuteCombatAction`）を C++ で実装。距離・角度・体力/体幹割合・プレイヤーの攻撃開始検知・連続弾き回数をもとに攻防を切り替えます。
- 複数体戦向けの制御として Behavior Tree カスタムノード群と攻撃権トークン管理（`UCombatTokenSubsystem`）を実装し、同時攻撃の制限や周囲でのストレイフ・間合い取りを成立させています。

### 3. ストック制による多段階ボスフェーズ
- とどめ攻撃でゲージ（ストック）を削り切ることで段階が進む多段階フェーズ管理（`UCombatPhaseComponent`）をデータ駆動で設計しました。
- フェーズごとに付与するアビリティセット、許可攻撃（居合技など）、とどめ攻撃の演出、体幹崩れからの復帰ルールを動的に切り替えられます。

---

## 制作概要・使用技術

| 項目 | 内容 |
|---|---|
| 制作形態 | 個人制作 |
| 制作期間 | 約2か月（2026/09/27 〜 2026/12/07） |
| エンジン / 言語 | Unreal Engine 5.8 / C++ |
| 主な技術 | Gameplay Ability System (GAS), GameplayTags, GameplayCue, Enhanced Input, StateTree, Behavior Tree, Level Sequence, UMG |

---

## 自分で作った範囲（テンプレートとの区別）

- 自作したコード（[`Source/fastGAS_Demo/Public`](Source/fastGAS_Demo/Public) / [`Private`](Source/fastGAS_Demo/Private) 配下）
  - アクション・戦闘基盤：`UGameplayAbility` / `UAttributeSet` 派生によるプレイヤー・敵共通の戦闘システム（コンボ・先行入力・ガード・弾き・とどめ攻撃・4方向回避・スプリント・ロックオン・体幹崩れ）
  - AI 基盤：StateTree 用のカスタム Evaluator / Task、Behavior Tree 用のカスタムノード群と攻撃権トークン管理、回転競合を解消するカスタム `AAIController`
  - ボス・ステージ進行管理：多段階ボスフェーズ（ストック制）、チェックポイント復活、エンカウンターゾーン＆開閉バリア、ステージリセット基盤
  - UI・演出：プレイヤー HUD・敵ゲージ・タイトル／ポーズメニュー（UMG）、どこからでも呼び出せる画面トランジション基盤
- UE5 テンプレート由来のコード（変更対象外の初期ベース）
  - `Source/fastGAS_Demo/Variant_Combat`、`Variant_Platforming`、`Variant_SideScrolling`
  - `Source/fastGAS_Demo/` 直下の `fastGAS_DemoCharacter`、`fastGAS_DemoGameMode`、`fastGAS_DemoPlayerController`（先頭に `Copyright Epic Games` が付いたファイル群）

---

## まず読んでほしいファイル

設計や実装の雰囲気がつかみやすい代表的なクラスです。

| ファイル | 役割 |
|---|---|
| [`CombatAttributeSet.cpp`](Source/fastGAS_Demo/Private/CombatAttributeSet.cpp) | 体力・体幹・移動速度・ストック数・弾き反射率の管理とブレイクイベント発火 |
| [`GA_Guard.cpp`](Source/fastGAS_Demo/Private/GA_Guard.cpp) | ガード・弾き（ジャストガード）の判定切替と、時間経過でスタックする体幹回復 GE 制御 |
| [`DeathblowAction.cpp`](Source/fastGAS_Demo/Private/DeathblowAction.cpp) | 通常演出（カメラズーム＆シェイク）と Level Sequence 演出を差し替え可能なとどめ攻撃基盤 |
| [`CombatPhaseComponent.cpp`](Source/fastGAS_Demo/Private/CombatPhaseComponent.cpp) | ストック制によるボスの多段階フェーズ遷移と、体幹崩れ／HP0 時の分岐ルール管理 |
| [`CombatTokenSubsystem.cpp`](Source/fastGAS_Demo/Private/CombatTokenSubsystem.cpp) | 複数体の敵に対する攻撃権トークン（同時攻撃数制限・全体／個別クールダウン）管理 |
| [`STE_CombatContext.cpp`](Source/fastGAS_Demo/Private/STE_CombatContext.cpp) | StateTree 用カスタム Evaluator（距離・角度・プレイヤー攻撃検知・連続弾き回数の集約） |

---

## 工夫した点（課題 → 工夫 → 結果）

### 1. 複数戦における攻撃権トークン管理と間合い取り
- 課題：複数の敵を配置した際、全員が一斉に押し寄せてくる「いかにも CPU 的な不自然な動き」になってしまい、戦闘の駆け引きが成立しなかった。
- 工夫：`UWorldSubsystem` による攻撃権トークン管理（[`CombatTokenSubsystem`](Source/fastGAS_Demo/Private/CombatTokenSubsystem.cpp)）で同時攻撃数と全体／個別クールダウンを制限し、Behavior Tree 側でトークン予約（[`BTDecorator_ReserveAttackToken`](Source/fastGAS_Demo/Private/BTDecorator_ReserveAttackToken.cpp)）・周囲ストレイフ移動（[`BTTask_CombatStrafe`](Source/fastGAS_Demo/Private/BTTask_CombatStrafe.cpp)）・囲み距離判定（[`BTService_IsInSurroundRange`](Source/fastGAS_Demo/Private/BTService_IsInSurroundRange.cpp)）を実装した。
- 結果：同時に攻撃してくる敵を絞れたことで、対人戦を意識させる「緩急」や「静と動」が生まれ、わらわらと一斉に襲い掛かる不自然さを解消できた（※現在はテストレベルで検証済み、本編ステージへ統合予定）。

### 2. モーションの重みに合わせた独自回転制御と AI 回転の競合解消
- 課題：アクションゲームに不可欠な「重いモーションでの緩やかな回転」と「軽いモーションでの即座の回転」の使い分けが標準の `CharacterMovement` では詰めきれず、さらに AI 側の標準回転制御とも競合した。
- 工夫：[`ASamuraiCharacter::UpdateRotate`](Source/fastGAS_Demo/Private/SamuraiCharacter.cpp) に即時回転・滑らか回転ウィンドウによる独自回転制御を実装し、あわせて [`ASamuraiAIController::UpdateControlRotation`](Source/fastGAS_Demo/Private/SamuraiAIController.cpp) をカスタムして独自回転を阻害しないよう調整した。
- 結果：モーションの重さ・軽さに応じた回転の使い分けができるようになり、アクションゲームとしての操作感・手触りの最低ラインをしっかり満たすことができた。

### 3. 移動速度の単一ソース化と GameplayEffect によるデータ同期
- 課題：ガード・スプリント・ストレイフなど移動速度を変更するアクションが増えてくると、各所で直接速度を上書きする作りでは状態の競合や戻し忘れが発生し、収拾がつかなくなる懸念があった。
- 工夫：移動速度の決定は [`UCombatAttributeSet`](Source/fastGAS_Demo/Private/CombatAttributeSet.cpp) の結果を正として [`ACombatCharacterBase`](Source/fastGAS_Demo/Private/CombatCharacterBase.cpp) から `CharacterMovementComponent` へ同期し、速度変更はすべて `GameplayEffect` 経由に統一した。
- 結果：速度を変える箇所が増えても行動状態とパラメータの整合が崩れにくくなり、機能追加に対して破綻しにくい良い安全装置（ハーネス）として機能している。

### その他の主な設計判断
- InPlace モーションへの柔軟な移動付与（[`ANS_ApplyCurveMovement`](Source/fastGAS_Demo/Private/ANS_ApplyCurveMovement.cpp)）：アニメーション上のカーブデータから移動量を与えるカスタム AnimNotifyState を作成し、RootMotion に頼らず踏み込み・ステップ距離を調整可能にした。
- レベル再ロードではなくインターフェースによるステージリセット（[`StageResettable`](Source/fastGAS_Demo/Public/StageResettable.h) / [`StageManagementSubsystem`](Source/fastGAS_Demo/Private/StageManagementSubsystem.cpp)）：一度開いたギミックや永続撃破済みの敵まで初期化してしまうレベル再ロードを避け、アクター単位でリセット挙動を制御できるようにした。
- どこからでも使える画面トランジション基盤（[`UIManagerSubsystem`](Source/fastGAS_Demo/Private/UIManagerSubsystem.cpp) / [`UISettings`](Source/fastGAS_Demo/Public/UISettings.h)）：読み込み時の処理落ち・アセット未ロードの見え方対策と没入感向上のため、`ULocalPlayerSubsystem` と `UDeveloperSettings` でフェード演出を一元管理した。

---

## 参考にした作品と設計で意識した点

「こうした剣戟アクションの仕組みを UE5 と C++ でどう構築すれば成立するか」を検証・再構築することを目的として制作しました。

### 参考にした作品・要素
- SEKIRO: SHADOWS DIE TWICE：弾き・体幹ゲージ・とどめ攻撃・複数ストック制による剣戟の攻防ループを参考にしました。
- 鬼武者最新作：オープニングの抜刀演出から操作へシームレスに遷移する導入演出を参考にしました。

### 自分で考え・設計でこだわった点
- キャラクターとコントローラの責務境界の整理（[`SamuraiCharacter`](Source/fastGAS_Demo/Private/SamuraiCharacter.cpp) / [`SamuraiPlayerController`](Source/fastGAS_Demo/Private/SamuraiPlayerController.cpp) / [`SamuraiAIController`](Source/fastGAS_Demo/Private/SamuraiAIController.cpp)）：プレイヤーと敵 AI が同じ戦闘キャラクター基盤を共有する構成のため、入力・AI 制御側の処理とキャラクター本体のアクション実行が混在しないよう境界を意識して整理しました。
- 移動速度の一元管理：速度変更箇所が増えても破綻しないよう、`UCombatAttributeSet` と `GameplayEffect` に集約する構成を自ら設計しました。
- 実プレイ上の違和感からの改善：複数戦での攻撃権トークンによる緩急の調整や、モーションの重さに合わせた回転制御など、動かして気になった箇所を設計に落とし込んでいます。

---

## C++ と Blueprint の役割分担・リポジトリ方針

### C++ と Blueprint の分け方
- C++：GAS の戦闘コアロジック、アトリビュート計算、状態遷移、AI のカスタムノード（StateTree / Behavior Tree）、各 Subsystem・インターフェース定義など、構造や再利用性が重要な基盤処理を担当。
- Blueprint：モンタージュや GameplayEffect・アビリティの数値調整、キャラクターごとのフェーズ設定（`PhaseConfigs`）、StateTree / Behavior Tree のアセット構築、UMG ウィジェットのレイアウトおよびメニュー演出（点滅・選択項目の移動アニメーション）を担当。

### 素材（Content）をリポジトリに含めていない理由
- 3D モデル・アニメーション・背景オブジェクトには Fab 等の外部アセットを利用しており、ライセンス規約（再配布禁止）およびリポジトリ容量の都合から、`Content/` フォルダは `.gitignore` で管理対象外としています。

### まだ作っていないもの（今後の課題）
- Behavior Tree＋攻撃権トークンによる複数戦 AI の本編ステージへの組み込み（現在はテストレベルで検証中、動画にも反映予定）
- アイテムシステム（回復薬・鍵・インベントリ等）や汎用インタラクト機能
- 回避時の無敵判定の C++ 側組み込み
- 体幹削り値・体幹防御値などの細かなステータス拡張

---

## 設計ドキュメント（図解あり）

仕様・状態遷移・クラス設計の詳細は [`Docs/`](Docs) にまとめています。状態遷移図・クラス構成図は Mermaid 記法で記述しているため、GitHub 上でそのまま図として閲覧できます。

- [要素一覧（00_all_elements.md）](Docs/00_all_elements.md)
- [仕様・状態遷移図（01_specification_and_state_transition.md）](Docs/01_specification_and_state_transition.md)
- [クラス構成・依存関係（02_class_relationship.md）](Docs/02_class_relationship.md)

---

## 使用アセット

<details>
<summary>使用した外部アセット一覧（クリックして展開）</summary>

| アセット名 | 主な用途 |
|---|---|
| White Oni Samurai（出品取り下げのためリンクなし） | プレイヤーキャラのモデル・アニメーション |
| [ARPG Samurai](https://fab.com/s/cd12d2299d7a) | 敵の歩行・攻撃アニメーション |
| [Dragon Samurai](https://fab.com/s/a06d8888d60f) | ボスのモデル |
| [Sci-fi Samurai Robot](https://fab.com/s/a6724b2d75bb) | 雑魚敵のモデル |
| [Japanese Shrine Stone Floor](https://fab.com/s/eb3b7ffc8ba0) | ステージ配置オブジェクト |
| [Granite Rock](https://fab.com/s/7b32f2358b46) | ステージ配置オブジェクト |
| [Torii Gate - 3D Model](https://fab.com/s/595a5c9a0629) | ステージ配置オブジェクト |
| [Japanese Stone Lantern](https://fab.com/s/b66bbb3183e6) | ステージ配置オブジェクト |
| [Japanese Shrine Stairs](https://fab.com/s/5846dbab9d0c) | ステージ配置オブジェクト |
| [Japanese Stone Wall](https://fab.com/s/84a26c6ec55c) | ステージ配置オブジェクト |
| [Japanese War Camp](https://fab.com/s/17ded5a780ee) | ボスステージ配置オブジェクト |

</details>

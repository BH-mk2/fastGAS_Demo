# fastGAS_Demo

[![プレイ動画を見る（YouTube）](https://img.youtube.com/vi/i4_mXGO-sZA/maxresdefault.jpg)](https://youtu.be/i4_mXGO-sZA)

> UE5 と C++（Gameplay Ability System）で制作した 3D 剣戟アクション（個人制作・約2か月）

---

## 見どころ（3つの柱）

### 1. 弾き（パリィ）ととどめ攻撃を軸にした剣戟アクション
- 防御開始直後のジャストガードで敵の攻撃を弾き、体幹ダメージを反射。体幹を崩した敵へ一気に決める「とどめ攻撃」までの剣戟ループを GAS（`UGameplayAbility` / `UAttributeSet`）で構築しました。
- キャンセルウィンドウと先行入力バッファにより、コンボ・回避・スプリント・とどめ攻撃が途切れず繋がる操作感を実現しています。
- 没入感を高めるため、オープニングの抜刀演出や、通常演出に加えて Level Sequence を差し込めるシネマティックなとどめ攻撃にも対応しています。

### 2. プレイヤーの行動に反応する敵 AI と複数戦制御（StateTree / Behavior Tree）
- StateTree を用いて、カスタム Evaluator（`FSTE_CombatContext`）と Task（`FSTT_ExecuteCombatAction`）を C++ で実装。距離・角度・体力/体幹割合・プレイヤーの攻撃開始検知・連続弾き回数をもとに攻防を切り替えます。
- 複数体戦向けの制御として Behavior Tree カスタムノード群と攻撃権トークン管理（`UCombatTokenSubsystem`）を実装し、同時攻撃の制限や周囲でのストレイフ・間合い取りを成立させています。

### 3. ストック制による多段階ボスフェーズ
- とどめ攻撃でゲージ（ストック）を削り切ることで段階が進む多段階フェーズ管理（`UCombatPhaseComponent`）を設計しました。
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

## 自分で作った範囲

- 自作した範囲（ゲームプレイ C++ / UI / AI 全般） — [`Source/fastGAS_Demo/Public`](Source/fastGAS_Demo/Public) / [`Private`](Source/fastGAS_Demo/Private)
  - アクション・戦闘基盤：`UGameplayAbility` / `UAttributeSet` 派生によるプレイヤー・敵共通の戦闘システム（コンボ・先行入力・ガード・弾き・とどめ攻撃・4方向回避・スプリント・ロックオン・体幹崩れ）
  - AI 基盤：StateTree 用のカスタム Evaluator / Task、Behavior Tree 用のカスタムノード群と攻撃権トークン管理、回転競合を解消するカスタム `AAIController`
  - ボス・ステージ進行管理：多段階ボスフェーズ（ストック制）、チェックポイント復活、エンカウンターゾーン＆開閉バリア、ステージリセット基盤
  - UI・演出：プレイヤー HUD・敵ゲージ・タイトル／ポーズメニュー（UMG）、どこからでも呼び出せる画面トランジション基盤
- 外部アセット・テンプレートの利用範囲
  - UE5 ThirdPerson テンプレートをベースにプロジェクトを作成しています（`Source/fastGAS_Demo/Variant_Combat`・`Variant_Platforming`・`Variant_SideScrolling` はテンプレート由来コードです）。
  - 3D モデル・アニメーション・背景オブジェクト等は外部アセットを使用しています（一覧は末尾を参照）。
  - ※ライセンスおよびファイルサイズの都合により、`Content/` フォルダはリポジトリ管理対象から除外しています。

---

## 工夫した点・設計判断

### アクション・ステージ設計
1. 歩行速度の単一ソース化と GameplayEffect によるデータ同期（[`CombatAttributeSet`](Source/fastGAS_Demo/Private/CombatAttributeSet.cpp) / [`CombatCharacterBase`](Source/fastGAS_Demo/Private/CombatCharacterBase.cpp)）
   - 移動速度を随所で直接上書きすると状態不整合や不具合の原因になるため、`UAttributeSet` の結果を正として `CharacterMovementComponent` へ反映する構成にしました。
   - 速度変更を `GameplayEffect` 経由に統一することで、実行中の行動（ガード・スプリント等）とパラメータが常に同期するようにしています。
2. InPlace モーションへの柔軟な移動付与（[`ANS_ApplyCurveMovement`](Source/fastGAS_Demo/Private/ANS_ApplyCurveMovement.cpp)）
   - RootMotion を持たない InPlace モーションに対しても踏み込みやステップ移動を柔軟に調整できるよう、アニメーション上のカーブデータから移動量を与えるカスタム AnimNotifyState を実装しました。
3. 独自の回転制御と AI 回転処理の競合解消（[`SamuraiCharacter`](Source/fastGAS_Demo/Private/SamuraiCharacter.cpp) / [`SamuraiAIController`](Source/fastGAS_Demo/Private/SamuraiAIController.cpp)）
   - 攻撃中や回避開始時の向き調整は標準の `CharacterMovement` では詰めきれないと判断し、`ASamuraiCharacter::UpdateRotate` で独自の回転ウィンドウ制御を実装しました。
   - 実装後に AI の標準回転制御と競合したため、`ASamuraiAIController::UpdateControlRotation` をカスタムして独自回転を阻害しないよう調整しています。
4. レベル再ロードではなくインターフェースによるリセット制御（[`StageResettable`](Source/fastGAS_Demo/Public/StageResettable.h) / [`StageManagementSubsystem`](Source/fastGAS_Demo/Private/StageManagementSubsystem.cpp)）
   - チェックポイント復活時のステージリセットにあたり、レベル再ロードでは「一度開いたギミックや永続撃破済みの敵まで戻ってしまう」問題があるため、`IStageResettable` インターフェースを設けてアクターごとにリセット挙動を制御できるようにしました。
5. 没入感を高める演出の差し込み機構（[`DeathblowAction`](Source/fastGAS_Demo/Private/DeathblowAction.cpp) / [`SamuraiCharacter`](Source/fastGAS_Demo/Private/SamuraiCharacter.cpp)）
   - オープニングでの抜刀演出に加え、とどめ攻撃のアクションをポリモーフィックに差し替えられる設計とし、任意の `LevelSequence` を用いたシネマティックなとどめ攻撃を組み込めるようにしました。

### UI 設計
- どこからでも使える画面トランジション基盤（[`UIManagerSubsystem`](Source/fastGAS_Demo/Private/UIManagerSubsystem.cpp) / [`UISettings`](Source/fastGAS_Demo/Public/UISettings.h)）
  - データ読み込み時の処理落ち・アセット未ロードの見え方対策と没入感向上のため、画面トランジション機能を導入しました。
  - `ULocalPlayerSubsystem` を継承してどのクラスからも呼び出せるようにしつつ、トランジション用ウィジェット／画像を `UDeveloperSettings` 継承クラスから設定・取得できる構成にしています。
- HUD・メニューの視認性と手触り
  - プレイヤー用 HUD・敵ゲージ類をすべて UMG で制作し、タイトルメニューやポーズメニューでは点滅や選択項目の滑らかな移動演出を加えて操作時の手触りを高めています。

### AI 設計
- カスタム StateTree Evaluator による状況集約と攻防バランス調整（[`STE_CombatContext`](Source/fastGAS_Demo/Private/STE_CombatContext.cpp)）
  - プレイヤーの状態把握と攻撃頻度のバランス調整のため、`FStateTreeEvaluatorCommonBase` を継承したカスタム Evaluator を実装。距離・角度・双方のタグ・プレイヤーの攻撃開始イベント・連続弾き回数などを集約して StateTree の遷移条件へ供給しています。
- 複数体戦向けの攻撃権トークン管理と Behavior Tree 制御（[`CombatTokenSubsystem`](Source/fastGAS_Demo/Private/CombatTokenSubsystem.cpp) / [`BTDecorator_ReserveAttackToken`](Source/fastGAS_Demo/Private/BTDecorator_ReserveAttackToken.cpp) / [`BTTask_CombatStrafe`](Source/fastGAS_Demo/Private/BTTask_CombatStrafe.cpp)）
  - 複数の敵が一斉に攻撃してくる理不尽さを防ぐため、`UWorldSubsystem` による攻撃権トークン管理（同時攻撃数制限・全体／個別クールダウン）と、待機中の周囲ストレイフ移動・囲み距離判定（[`BTService_IsInSurroundRange`](Source/fastGAS_Demo/Private/BTService_IsInSurroundRange.cpp)）を実装しています。

---

## 詳細ドキュメント（技術者向け）

仕様・状態遷移・クラス設計の詳細は [`Docs/`](Docs) にまとめています。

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

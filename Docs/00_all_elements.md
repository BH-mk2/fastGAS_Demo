# 要素の洗い出し

現在の `Source/fastGAS_Demo` の実装に基づき、プロジェクトを構成する要素を整理した一覧です。

## アクション（プレイヤー・敵共通基盤 / GASベース）
- **攻撃（コンボ攻撃）** (`UGA_Attack`)
  - モンタージュのセクション遷移による多段コンボ
  - キャンセルウィンドウ (`UANS_CancelWindowC`) と連動した先行入力バッファリング
- **忍殺（特殊攻撃）** (`UGA_Deathblow` / `UDeathblowAction`)
  - 体幹崩れ中 (`State.Action.Staggered`) の前方敵に対して攻撃入力を行うことで発動
  - 対象のストック（ゲージ）を1本消費し、残ストックが0になれば撃破
  - 通常演出（モンタージュ＋カメラズーム＆シェイク: `UDeathblowAction_Standard`）とシネマティック演出（LevelSequence再生: `UDeathblowAction_Cinematic`）の2方式に対応
- **防御（ガード）** (`UGA_Guard`)
  - 正面からの攻撃の体力ダメージを0にし、体幹ダメージを軽減
  - ガード中は常駐GameplayEffect（移動速度低下等）と、時間経過でスタックする体幹回復GameplayEffectを適用（被弾時にスタックリセット）
- **弾き（パリィ）** (`UGA_Guard` / `UANS_MeleeTraceC`)
  - 防御開始直後の一定時間（既定 0.25秒）に正面から攻撃を受けると成立
  - 自身の体力・体幹ダメージを0にし、攻撃側へ体幹ダメージ（`DamagePostureMagnitude * ParryReflectRatio`）を反射
- **回避（ステップ）** (`UGA_Dodge`)
  - 非ロックオン時：入力方向へ向いて前ステップ
  - ロックオン時：方向非入力で後ろステップ、入力方向（前後左右±45°判定）に応じた4方向ステップ
- **スプリント（ダッシュ）** (`UGA_Sprint`)
  - 回避ボタン長押し＋移動入力で発動、ボタン解放で終了
  - 回避中でもキャンセルウィンドウ内であればスプリントへ遷移可能
  - GameplayEffect により移動速度 (`MoveSpeed`) を上昇
- **ロックオン** (`UPlayerCombatComponent` / `ASamuraiCharacter` / `ASamuraiPlayerController`)
  - 視界前方の生存ターゲットを探索し、カメラとキャラクターの向きを追従させる（スプリント時は移動方向を向く）
  - ターゲット死亡 (`State.Dead`) または破棄時に自動でロック解除
- **抜刀・納刀** (`ASamuraiCharacter`)
  - 抜刀・納刀モンタージュ再生と、武器メッシュのアタッチ先ソケット切替（腰の鞘ソケット ⇔ 手のソケット）

## リアクション・動作補助
- **被弾怯み** (`UGA_DirectHitReact`)
  - 攻撃の直撃方向に応じて前後左右4方向のリアクションモンタージュを再生
- **体幹崩れ（スタガー）** (`UGA_Stagger`)
  - 体幹値が最大に達した時、または特定ルール下で体力が0になった時に移行
  - 忍殺可能状態 (`State.Action.Staggered`) になり、復帰ルールに従って時間経過で復帰可能
- **死亡・リスポーン** (`UGA_Death` / `ASamuraiPlayerController` / `ASamuraiCharacter`)
  - 死亡時に移動・コリジョン・AI/入力を停止し死亡モンタージュを再生（忍殺による撃破時は通常死亡モンタージュをスキップ）
  - プレイヤーは死亡から一定時間（2.5秒）後にチェックポイントへリスポーンし、ステージ全体をリセット
- **アニメーションカーブ移動** (`UANS_ApplyCurveMovement`)
  - アニメーションカーブ値（既定 `StepSpeed`）に応じたステップ・踏み込み移動
- **行動中の回転ウィンドウ制御** (`ASamuraiCharacter::UpdateRotate`)
  - 移動禁止 (`State.Movement.Disable`) 中でも、即時回転ウィンドウ (`State.Rotation.InstantWindow`)・滑らか回転ウィンドウ (`State.Rotation.SmoothWindow`) による向き調整に対応
- **スーパーアーマー** (`State.Combat.SuperArmor`)
  - 怯み耐性用の状態タグ

## パラメータ（`UCombatAttributeSet`）
- **体力値** (`Health` / `MaxHealth`)
  - 初期値 100 / 最大値 100
- **体幹値** (`Posture` / `MaxPosture`)
  - 初期値 0 / 最大値 100（最大到達で体幹崩れイベントを発火）
- **移動速度** (`MoveSpeed`)
  - 初期値 300（`CharacterMovementComponent::MaxWalkSpeed` と連動）
- **ゲージ本数 / ストック** (`RemainingStocks` / `MaxStocks`)
  - ボスや強敵の多段階フェーズ・忍殺必要回数を管理
- **弾き反射率** (`ParryReflectRatio`)
  - 初期値 0.5（弾き成功時に攻撃側へ返す体幹ダメージの倍率）

## 敵AI・ボスフェーズシステム
- **AI制御** (`ASamuraiAIController` + StateTree)
  - `FSTE_CombatContext`（Evaluator）：ターゲットとの距離・角度、自身の体力/体幹割合、自身・相手のGameplayTag、許可攻撃タグ、連続弾き回数 (`ConsecutiveGuardCount`) を評価・出力し、ターゲット攻撃検知時に StateTree イベントを送信
  - `FSTT_ExecuteCombatAction`（Task）：GameplayTag 経由でアビリティ起動・追加入力・解放を実行
- **多段階フェーズ管理** (`UCombatPhaseComponent` / `FEnemyPhaseConfig` / `FCombatBreakRule`)
  - ストック数＝フェーズ数として構成（例：`State.Phase.1`, `State.Phase.2`）
  - フェーズごとに専用タグ、アビリティ＆GEセット (`UCombatAbilitySet`)、許可攻撃タグ（居合技等）、忍殺アクション (`UDeathblowAction`)、体力0・体幹崩れ時の挙動ルールを切り替え可能

## ステージ・ギミック・進行管理
- **ステージ管理・一括リセット** (`UStageManagementSubsystem` / `IStageResettable`)
  - 現在の復活地点（チェックポイント）の保持と、ワールド内全リセット対象アクターへの一括リセット通知
- **チェックポイント** (`ACheckPointActor`)
  - 復活地点の登録、プレイヤー回復用GameplayEffectの適用、ステージリセットの実行
- **エンカウンターゾーン** (`AEncounterZone`)
  - プレイヤー侵入で戦闘開始（エリア封鎖＆対象スポナーから敵生成）、敵全滅監視によるクリア判定と封鎖解除
  - 1回限りクリア (`bIsOneTimeOnly`) に対応
- **敵スポナー** (`AEnemySpawner`)
  - 地面トレースによる接地スポーン、ステージリセット時の再スポーン制御（一度倒すと復活しない設定 `bDoNotRespawnOnceDefeated` 対応）、エディタ上のプレビューメッシュ表示
- **エンカウンターバリア（封鎖ギミック）** (`IEncounterBarrierInterface` / `AEncounterBarrier` / `ASlidingEncounterBarrier`)
  - 戦闘エリア出入口の封鎖・開放（物理ブロッカー＋スライド開閉する門・柵メッシュ）

## UI・演出システム
- **UIレイヤー管理・画面遷移** (`UUIManagerSubsystem` / `UUISettings` / `UTransitionWidget`)
  - GameplayTag（例：`UI.Layer.Combat`）によるアクティブUIレイヤー管理
  - フェードイン／フェードアウト演出ウィジェットの管理（プロジェクト設定 `UUISettings` からクラス指定）
- **メインHUD** (`ASamuraiPlayerController`)
  - プレイヤー所持時に `MainHUDClass` を生成してビューポートへ表示
- **ヒット演出（GameplayCue）**
  - 直撃 (`GameplayCue.Hit.Direct`)、ガード (`GameplayCue.Hit.Guard`)、弾き (`GameplayCue.Hit.Parry`)

## 初期構想からの変更点・未実装要素
- **実装済み・追加された要素**
  - スプリント、抜刀・納刀、多段階ボスフェーズ管理（ストック制）、シネマティック忍殺（LevelSequence）、StateTreeベースAI、チェックポイント＆ステージリセット、エンカウンターゾーン＆スライドバリア、UIレイヤー＆フェード遷移管理
- **現時点のC++ソースに未実装の初期構想要素**
  - ジャンプ専用アクション、アイテムシステム（インベントリ・鍵・回復薬・各種バフアイテム）、汎用インタラクトアビリティ、鍵付きドアギミック、体幹削り値・体幹防御値アトリビュート（現在は `UANS_MeleeTraceC` のダメージ値・ガード半減固定・`ParryReflectRatio` で暫定処理）

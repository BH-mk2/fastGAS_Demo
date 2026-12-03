# 仕様・状態遷移

現在の `Source/fastGAS_Demo` の実装（Gameplay Ability System / Enhanced Input / StateTree / ステージ管理）に基づく詳細仕様と状態遷移です。

---

## 1. GameplayTag 体系

`CombatGameplayTags`（ネイティブ定義）および `Config/DefaultGameplayTags.ini` により、状態・アビリティ・イベント・データを管理しています。

| カテゴリ | 主なタグ | 用途 |
|---|---|---|
| 状態（行動） | `State.Action`, `State.Action.Attack`, `State.Action.Guard`, `State.Action.Parry`, `State.Action.Dodge`, `State.Action.Sprint`, `State.Action.Deathblow`, `State.Action.Staggered`, `State.Action.DirectHitReact`, `State.Action.Incapacitated`, `State.Dead` | キャラクターの現在状態・行動排他・UI/AI判定 |
| 状態（戦闘補助） | `State.Combat.LockedOn`, `State.Combat.Cancellable.Attack` / `.Combo` / `.Dodge` / `.Guard`, `State.Combat.SuperArmor`, `State.Combat.Dodging` | ロックオン中表示、キャンセル許可窓、スーパーアーマー |
| 状態（移動・回転） | `State.Movement.Disable`, `State.Rotation.SmoothWindow`, `State.Rotation.InstantWindow` | 行動中の移動制限と向き調整ウィンドウ制御 |
| 状態（フェーズ） | `State.Phase`, `State.Phase.1`, `State.Phase.2` | 敵・ボスの現在フェーズ識別 |
| アビリティ | `Ability.Action.Attack`（`.Primary`, `.IaiStance`, `.IaiSlash`, `.IaiJumpSlash`）, `Ability.Action.Deathblow`, `Ability.Action.Guard`, `Ability.Action.Dodge`, `Ability.Action.Sprint`, `Ability.DirectHitReact`, `Ability.Stagger`, `Ability.Death`, `Ability.Executed`, `Ability.PhaseTransition` | アビリティ識別・タグ起動・キャンセル対象指定 |
| コマンド/入力イベント | `Event.Command.Continue`, `Event.Command.Release`, `Event.Input.Deathblow`, `Event.Input.Evaluate` | 追加入力（コンボ）、ボタン解放（ガード/スプリント）、忍殺起動、先行入力評価 |
| 戦闘イベント | `Event.Combat.HitBlock`, `Event.Combat.ParrySuccess`, `Event.Combat.DirectHitReact`, `Event.Combat.PostureBroken`, `Event.Combat.HealthBroken`, `Event.Combat.ExecuteDeath`, `Event.Combat.Deathblow.Impact`, `Event.Combat.Executed` | 攻防結果通知、怯み/体幹崩れ/死亡トリガー、忍殺インパクト同期 |
| StateTree通知イベント | `Event.State.Cancellable.Attack`, `Event.State.Notify.GuardEnd` / `.Death` / `.Revival` / `.Stagger` / `.UnStagger` / `.TargetAttacked` | AI のリアクション・状態遷移トリガー |
| データ・ダメージ種別 | `Data.Damage.Health`, `Data.Damage.Posture`, `Damage.Type.Normal`, `Damage.Type.Deathblow`, `Combat.Defense.Guard` | SetByCaller パラメータ、忍殺ダメージ識別、ガード判定タグ |
| GameplayCue / UI | `GameplayCue.Hit.Direct` / `.Guard` / `.Parry`, `UI.Layer.Combat` | ヒットエフェクト・SE演出、UIレイヤー管理 |

---

## 2. 戦闘状態遷移図

```mermaid
stateDiagram-v2
    direction LR

    state "待機 / 通常移動" as Idle
    state "攻撃 (GA_Attack)" as Attack
    state "忍殺 (GA_Deathblow)" as Deathblow
    state "弾き (ParrySec内)" as Parry
    state "ガード (GA_Guard)" as Guard
    state "回避 (GA_Dodge)" as Dodge
    state "スプリント (GA_Sprint)" as Sprint
    state "被弾怯み (GA_DirectHitReact)" as DirectHitReact
    state "体幹崩れ (GA_Stagger)" as Staggered
    state "被忍殺 (Executed)" as Executed
    state "死亡 (GA_Death)" as Dead

    [*] --> Idle

    Idle --> Attack : 攻撃入力
    Attack --> Attack : コンボ追加入力 / 先行入力評価
    Attack --> Deathblow : キャンセル窓内 + 体幹崩れ敵
    Attack --> Idle : 終了

    Idle --> Deathblow : 攻撃入力 (前方体幹崩れ敵)
    Deathblow --> Idle : 忍殺アクション完了

    Idle --> Parry : 防御押下
    Parry --> Guard : 0.25秒経過 (Parry解除)
    Parry --> Idle : 防御解放 (End再生)
    Guard --> Guard : ガード被弾 (Hit再生)
    Guard --> Idle : 防御解放 (End再生)

    Idle --> Dodge : 回避短押し
    Dodge --> Sprint : 長押し+移動 (キャンセル窓内)
    Dodge --> Idle : 終了

    Idle --> Sprint : 回避長押し+移動
    Sprint --> Idle : ボタン解放

    Idle --> DirectHitReact : 直撃被弾
    Attack --> DirectHitReact : 直撃被弾 (非SuperArmor)
    DirectHitReact --> Idle : 終了

    Idle --> Staggered : 体幹最大 / HP0(非即死)
    Guard --> Staggered : ガードで体幹最大
    DirectHitReact --> Staggered : 被弾で体幹最大 / HP0
    Staggered --> Idle : 復帰タイマー満了 (Recover再生)
    Staggered --> Executed : 忍殺を受ける

    Executed --> Idle : 次フェーズ移行 (残ストック有)
    Executed --> Dead : ストック0
    Idle --> Dead : HP0即死
    DirectHitReact --> Dead : HP0即死

    Dead --> Idle : 2.5秒後リスポーン (プレイヤー)
```

---

## 3. アクションと状態のマトリクス

`〇` = 即発動・遷移、`△` = 先行入力バッファ受付、`×` = 不可、`※` = アビリティ側タグ設定（Cancel/Block Tags）および `UANS_CancelWindowC` により制御

| 現在状態 | 攻撃入力 (`IA_Attack`) | 防御押下 (`IA_Guard`) | 防御解放 (`IA_Guard`) | 回避短押し (`IA_Dodge` Started) | 回避長押し+移動 (`IA_Dodge` Triggered) | ロックオン (`IA_Lock`) | 時間経過 / 終了条件 |
|---|---|---|---|---|---|---|---|
| **待機 / 移動** | 〇 攻撃起動<br/>（前方 `DeathblowSearchRadius` 内に体幹崩れ敵がいれば **忍殺** を優先起動） | 〇 防御起動（開始直後は **弾き** 状態） | - | 〇 回避起動 | 〇 スプリント起動 | 〇 ターゲット切替 | - |
| **攻撃中（キャンセル窓外）** | △ コンボ先行入力を保持 (`bComboBuffer = true`) | ※ キャンセルタグ設定に依存 | - | ※ キャンセルタグ設定に依存 | × | 〇 | キャンセル窓到達で `Event.Input.Evaluate` 送信 |
| **攻撃中（キャンセル窓内）** | 〇 次段コンボセクションへジャンプ<br/>（前方体幹崩れ敵がいれば **忍殺** へキャンセル） | ※ `Cancellable.Guard` 等でキャンセル可 | - | ※ `Cancellable.Dodge` 等でキャンセル可 | × | 〇 | モンタージュ完了で「待機」へ |
| **弾き中** (`ParrySec` 内) | ※ BPタグ設定に依存 | × | 〇 `End` セクションへ遷移 | ※ BPタグ設定に依存 | × | 〇 | 既定 0.25秒経過で `State.Action.Parry` 解除 → 「ガード中」へ |
| **ガード中** | ※ BPタグ設定に依存 | × | 〇 `End` セクションへ遷移 | ※ BPタグ設定に依存 | × | 〇 | 0.3秒毎に体幹回復GEを最大10スタックまで適用（被弾でリセット） |
| **回避中** | ※ BPタグ設定に依存 | ※ BPタグ設定に依存 | - | × | 〇（`CancelWindowTag` 付与中のみスプリントへキャンセル可） | 〇 | モンタージュ完了で「待機」へ |
| **スプリント中** | 〇（アビリティタグでスプリントをキャンセル想定） | 〇 | - | 〇 | 継続 | 〇 | ボタン解放 (`Event.Command.Release`) で「待機」へ |
| **忍殺中** | × | × | - | × | × | - | `UDeathblowAction::OnFinished` で「待機」へ |
| **被弾怯み中** (`UGA_DirectHitReact`) | × | × | - | × | × | 〇 | 4方向怯みモンタージュ完了で「待機」へ |
| **体幹崩れ中** (`UGA_Stagger`) | ×（全 `State.Action` アビリティをキャンセル） | × | - | × | × | - | 復帰ルール有効時は `StaggerRecoverSeconds`（既定4.0秒）後に `Recover` セクション再生し「待機」へ |
| **死亡中** (`State.Dead`) | ×（入力・AI停止） | × | - | × | × | 自動解除 | プレイヤーは 2.5秒後にチェックポイントへ復活 |

---

## 4. 攻防判定の仕様（`UANS_MeleeTraceC`）

### 4.1 衝突判定の仕組み
- 攻撃モンタージュ上の `UANS_MeleeTraceC` 通知期間中、毎フレーム武器ソケット `WeaponStart` ～ `WeaponEnd` 間で `SphereTraceMulti`（半径 `Radius` 既定 `30.0f`、チャンネルは `ASamuraiCharacter::WeaponTraceChannel`）を実行する。
- `NotifyBegin` で `ICombatInterface::ResetHitActors()` を呼び出し、同一攻撃ウィンドウ内での同一アクターへの多段ヒットを `AddHitActor()` で防止する。

### 4.2 命中結果の判定優先順位（`CheckHitResult`）
ヒット対象が `UAbilitySystemComponent` を持つ場合、以下の優先順位で結果を判定する。

1. **背後判定**: 攻撃者が防御者の背後（`Dot(ToSource, TargetForward) <= 0.0f`）にいる → **直撃 (`Direct`)**
2. **弾き判定**: 正面 かつ 防御者に `State.Action.Parry` タグあり → **弾き (`Parry`)**
3. **ガード判定**: 正面 かつ 防御者に `Combat.Defense.Guard` タグあり → **ガード (`Guard`)**
4. **それ以外**: → **直撃 (`Direct`)**

> ※ 回避中の無敵判定については、現時点の C++ `CheckHitResult` には無敵タグによるスルー処理は未組み込みです（コリジョン応答の変更や BP/GE 側での拡張対象）。

### 4.3 攻防結果マトリクス

| 判定結果 | 対象への体力変化 | 対象への体幹変化 | 攻撃側への体幹変化 | 発生イベント / 適用GE | 備考 |
|---|---|---|---|---|---|
| **直撃 (`Direct`)** | `DamageHealthMagnitude`<br/>（既定 `-20.0`） | `+DamagePostureMagnitude`<br/>（既定 `+20.0`） | `0` | 対象へ `DirectHitEffect` 適用<br/>対象へ `Event.Combat.DirectHitReact` 送信 | 攻撃者との相対角度（前後左右±45°）に応じた4方向怯み (`UGA_DirectHitReact`) を再生 |
| **ガード (`Guard`)** | `0` | `+DamagePostureMagnitude / 2.0`<br/>（既定 `+10.0`） | `0` | 対象へ `HitBlockedEffect` 適用<br/>対象へ `Event.Combat.HitBlock` 送信 | ガード `Hit` セクション再生、ガード体幹回復GEスタックをリセット |
| **弾き (`Parry`)** | `0` | `0` | `+DamagePostureMagnitude * ParryReflectRatio`<br/>（既定 `20.0 * 0.5 = +10.0`） | 攻撃側自身へ `ParryEffect` 適用<br/>対象へ `Event.Combat.HitBlock` & `Event.Combat.ParrySuccess` 送信 | `ParryReflectRatio` は防御側（弾いた側）の `UCombatAttributeSet` から参照 |
| **忍殺 (`Deathblow`)** | `DeathblowDamageEffect` 適用（`Damage.Type.Deathblow` 付きで体力0化） | 残ストックがあれば次フェーズで `0` にリセット | `0` | 被害者へ `Event.Combat.Executed` 送信<br/>インパクト時に `Event.Combat.Deathblow.Impact` 受信でダメージGE適用 | 敵の `RemainingStocks` を 1 消費し、次フェーズ遷移または完全撃破 |

---

## 5. 各サブシステムの詳細仕様

### 5.1 パラメータ初期値とイベント発火（`UCombatAttributeSet`）
- 初期値：`Health = 100`, `MaxHealth = 100`, `Posture = 0`, `MaxPosture = 100`, `MoveSpeed = 300`, `ParryReflectRatio = 0.5`
- `MoveSpeed` 変更時：`ACombatCharacterBase::OnMoveSpeedChanged` により `CharacterMovementComponent::MaxWalkSpeed` を即座に同期。
- `Health <= 0`（かつ未 `State.Dead`）：`Event.Combat.HealthBroken` を送信（原因GEの AssetTags を `InstigatorTags` に引き継ぐ）。
- `Posture >= MaxPosture`（かつ未 `State.Action.Staggered`）：`Event.Combat.PostureBroken` を送信。

### 5.2 先行入力とキャンセル（`UGA_Attack` / `UANS_CancelWindowC`）
- 攻撃中に再度攻撃入力があると `ACombatCharacterBase::TriggerAction` が `Event.Command.Continue` を送信する。
- `UGA_Attack::OnComboEventReceived` は `State.Combat.Cancellable.Attack` が未付与なら `bComboBuffer = true` としてバッファに記録し、付与済みなら即座に次コンボへ移行する。
- モーション上の `UANS_CancelWindowC` が `NotifyBegin` で指定 `CancelTags` を付与すると同時に `Event.Input.Evaluate` を送信し、バッファが有効なら `ComboSectionNames[ComboIndex + 1]` へ `MontageJumpToSection` する。

### 5.3 回避とスプリント・回転制御
- **回避方向判定 (`UGA_Dodge`)**:
  - 非ロックオン時：常に `ForwardDodgeMontage`（移動入力があれば入力方向へ即座に向きを変える）。
  - ロックオン時：移動入力なし → `BackwardDodgeMontage`。入力あり → キャラ正面からの相対角度で前方±45°は前、左45°〜135°は左、右45°〜135°は右、それ以外は後ろのモンタージュを選択。
- **スプリント (`UGA_Sprint`)**:
  - 回避ボタンの `Triggered` かつ移動入力がある時に発動。ボタンの `Completed` / `Canceled` で `Event.Command.Release` を送信し終了。
  - 回避中（`DodgeStateTag` 付与中）は `CancelWindowTag` 付与中のみスプリントへキャンセル発動可能。
- **回転制御 (`ASamuraiCharacter::UpdateRotate`)**:
  - `State.Action.Staggered` または `State.Dead` の間は回転しない。
  - 通常時（`State.Movement.Disable` なし）かつロックオン中：移動入力があればターゲット方向へ補間回転（ただしスプリント中は移動入力方向へ回転）。
  - 行動中（`State.Movement.Disable` あり）：移動入力がある場合、ロックオン中ならターゲット方向へ補間回転。非ロックオン時は `State.Rotation.InstantWindow` で即座に向き変更、`State.Rotation.SmoothWindow` で補間回転。

### 5.4 体幹崩れ・忍殺・フェーズ遷移（`UCombatPhaseComponent` / `UDeathblowAction`）
- **敵のストック・フェーズ構成 (`FEnemyPhaseConfig`)**:
  - `BeginPlay` で `MaxStocks = RemainingStocks = PhaseConfigs.Num()` を設定し、フェーズ0を適用（フェーズタグ、`PhaseAbilitySet`、`DeathblowAction`、`AllowedAttackTags`、`BreakRule`）。
- **体力0時の分岐 (`OnHealthBrokenEvent`)**:
  1. `Damage.Type.Deathblow` 由来 → `ConsumeStockByDeathblow()` でストックを1減算。`State.Action.Incapacitated` 解除後の次Tickで `AdvanceToNextPhase()` を実行し、次フェーズがあれば HP全快・体幹0 で次 `FEnemyPhaseConfig` を適用、なければストック0・HP0で `Event.Combat.ExecuteDeath` を発火。
  2. 通常ダメージ由来 → 残ストックが1以下 かつ `ZeroHealthBehavior == InstantDeath` なら即座に `Event.Combat.ExecuteDeath` を発火。それ以外（残ストック2以上、または `EnterDeathblowState`）は体幹崩れ (`ECombatStaggerReason::ZeroHealth`) へ移行。
- **体幹崩れ復帰 (`FCombatBreakRule`)**:
  - 体幹崩れ原因ごとに `bRecoverFromPostureBreak`（既定 true）/ `bRecoverFromZeroHealth`（既定 false）を判定し、有効なら `StaggerRecoverSeconds`（既定 4.0秒）後に復帰。
  - 復帰時：体幹最大由来は体幹を最大値の80%へ、HP0由来はHPを `MaxHealth * RecoverHealthRatio`（既定 25%）＆体幹を80%へ戻し、`State.Action.Staggered` を解除する（`UGA_Stagger` がタグ解除を検知して `Recover` セクションへ遷移）。
- **忍殺演出 (`UDeathblowAction`)**:
  - `UDeathblowAction_Standard`：被害者の正面/背面から `FrontDistance`（既定 120）の位置へ攻撃者を配置し、被害者へ `Event.Combat.Executed` を送信。カメラズーム補間を行い、`Event.Combat.Deathblow.Impact` 受信時にカメラシェイクと `DeathblowDamageEffect` を適用。
  - `UDeathblowAction_Cinematic`：`ULevelSequence` を被害者足元基準（`bUseVictimTransformOrigin`）で再生。再生中は双方のコリジョンと移動を停止し、インパクトイベントでダメージ適用。終了後にカメラを `CameraBlendOutSeconds`（既定 0.4秒）でブレンドアウトし、視点を同期する。

### 5.5 敵AI（`ASamuraiAIController` / StateTree）
- チームID：プレイヤー (`ASamuraiPlayerController`) は Team `0`、敵 (`ASamuraiAIController`) は Team `1`。
- `FSTE_CombatContext`（Evaluator）：毎Tick、ロックオン対象との距離・正面角度、自身のHP/体幹割合、自身と対象の所持タグ、`UCombatPhaseComponent` の許可攻撃タグ、および `Event.Combat.ParrySuccess` による連続弾き回数（`GuardCountResetTime` 既定2.0秒無活動でリセット）を更新。対象に `State.Action.Attack` が付与された瞬間に `Event.State.Notify.TargetAttacked` を StateTree へ送信する。
- `FSTT_ExecuteCombatAction`（Task）：指定 `AbilityTag` で `TriggerAction` を実行し、アビリティ終了まで `Running` を維持。ステート終了時に `ReleaseEventTag` が指定されていれば `ReleaseAction` で解放する。

### 5.6 ステージ進行・チェックポイント・リスポーン・UI
- **チェックポイント (`ACheckPointActor`)**：起動時に `UStageManagementSubsystem::SetRespawnTransform()` で復活地点を登録し、`bIsReset == true` なら `RestorePlayerGE` を適用して `ResetStage()` を実行。
- **プレイヤー死亡＆復活**：`UPlayerCombatComponent` が `HealthBroken` を受けて `ExecuteDeath` を送信 → `UGA_Death` で死亡処理 → `ASamuraiPlayerController` が `State.Dead` 付与を検知し 2.5秒後に `ASamuraiCharacter::RespawnAtCheckpoint()` を実行（地面トレースによる接地ワープ、死亡タグ解除、全アビリティキャンセル、属性リセット、移動・入力復帰、`ResetStage()`）。
- **エンカウンターゾーン (`AEncounterZone`)**：プレイヤーが `TriggerBox` に侵入すると `BarrierActors` を有効化（`IEncounterBarrierInterface::OnSetBarrierActive`）し、未生存の `TargetSpawners` から敵をスポーン。0.25秒間隔で全滅を監視し、全員死亡でバリア解除・クリア状態へ遷移。ステージリセット時は `bIsOneTimeOnly && bIsCleared` でない限り未クリアへ戻る。
- **敵スポナー (`AEnemySpawner`)**：地面ラインとカプセル半高で接地スポーン。ステージリセット時に再スポーンするが、`bDoNotRespawnOnceDefeated == true` かつ撃破済みなら永続撃破扱いとなり復活しない。
- **UI (`UUIManagerSubsystem` / `UTransitionWidget`)**：GameplayTag によるアクティブUIレイヤー通知（`OnActiveUILayersChanged`）および ZOrder `999` の画面フェードイン／フェードアウトを提供。

---

## 6. 主要シナリオケース

### ケース1：通常攻撃とコンボ先行入力
1. プレイヤーが攻撃ボタンを押す → `ASamuraiPlayerController::Input_Attack` → `ASamuraiCharacter::ExecAttack()`。
2. 前方に体幹崩れ敵がいないため `TriggerAction(Ability.Action.Attack, Event.Command.Continue)` を呼び出し、`UGA_Attack` が起動して1段目セクションを再生する。
3. 攻撃中に武器の `UANS_MeleeTraceC` が敵にヒットし、敵が正面ガード／弾き状態でなければ `ProcessDirect()` により `DirectHitEffect`（HP `-20`, 体幹 `+20`）と `Event.Combat.DirectHitReact` が適用される。
4. キャンセル窓到達前にプレイヤーが再度攻撃ボタンを押すと `Event.Command.Continue` が届き、`UGA_Attack` が `bComboBuffer = true` として保持する。
5. モーションが `UANS_CancelWindowC` に到達すると `State.Combat.Cancellable.Attack` 付与と `Event.Input.Evaluate` 送信が行われ、`UGA_Attack` が2段目セクションへジャンプする。

### ケース2：弾き（パリィ）とガードの分岐
1. プレイヤーが防御ボタンを押す → `UGA_Guard` 起動、`State.Action.Parry` を付与し `ParrySec`（0.25秒）タイマーを開始。同時に `PassiveGuardEffect` とスタック式 `GuardPostureGE` を開始。
2. 0.25秒以内に敵の攻撃が正面から当たると、`UANS_MeleeTraceC::CheckHitResult` が `EHitKind::Parry` と判定。プレイヤーへのダメージは0となり、敵自身の体幹に `DamagePostureMagnitude * ParryReflectRatio` のダメージが反射される。
3. 0.25秒経過後に攻撃が正面から当たると、`EHitKind::Guard` と判定。プレイヤーの体力ダメージは0・体幹ダメージは半減値となり、`UGA_Guard` が `Hit` セクションを再生しつつ体幹回復スタックをリセットする。

### ケース3：体幹崩れからの忍殺とボスフェーズ遷移
1. 敵の体幹が最大（または残ストック2以上でHPが0）になると `UCombatPhaseComponent` が `State.Action.Staggered` を付与し、`UGA_Stagger` が起動する。
2. プレイヤーが敵の前方 `DeathblowSearchRadius` 以内で攻撃ボタンを押すと、`ASamuraiCharacter::ExecAttack()` が `FindDeathblowTarget()` で対象を検出し、`Event.Input.Deathblow` で `UGA_Deathblow` を起動する。
3. `UGA_Deathblow` は敵に設定された `UDeathblowAction`（通常またはシネマティック）を実行する。
4. 演出中のインパクトタイミングで `Event.Combat.Deathblow.Impact` が発火し、`DeathblowDamageEffect`（`Damage.Type.Deathblow` 付き）が適用される。
5. `UCombatPhaseComponent::ConsumeStockByDeathblow()` が `RemainingStocks` を1減算し、`State.Action.Incapacitated` 解除後に次フェーズ（HP全快・体幹0・新 `PhaseAbilitySet` / `AllowedAttackTags` / `DeathblowAction`）へ遷移する。残ストックが0であれば `Event.Combat.ExecuteDeath` で完全撃破となる。

### ケース4：回避からスプリントへの移行
1. プレイヤーが回避ボタンを押す（`Started`）→ `UGA_Dodge` が起動し、ロックオン有無と移動入力方向に応じたステップモンタージュを再生する。
2. 回避ボタンを押し続けながら移動入力を維持する（`Triggered`）→ `HoldSprintInput()` が `UGA_Sprint` の起動を試みる。
3. 回避モーションが `UANS_CancelWindowC` の `CancelWindowTag` 期間に入ると `UGA_Sprint::CanActivateAbility()` が許可され、回避をキャンセルしてスプリント状態へ移行し `SprintEffectClass` により移動速度が上昇する。
4. 回避ボタンを離す（`Completed`/`Canceled`）→ `Event.Command.Release` により `UGA_Sprint` が終了し速度が元に戻る。

### ケース5：プレイヤー死亡からチェックポイント復活＆エンカウンターリセット
1. プレイヤーのHPが0になると `UCombatAttributeSet` → `Event.Combat.HealthBroken` → `UPlayerCombatComponent` → `Event.Combat.ExecuteDeath` → `UGA_Death` が起動し、`State.Dead` 付与・入力無効化・死亡モーション再生が行われる。
2. `ASamuraiPlayerController` が `State.Dead` 付与を検知し、2.5秒後に `ASamuraiCharacter::RespawnAtCheckpoint()` を実行する。
3. プレイヤーは最後に登録された `ACheckPointActor` の位置へ接地ワープし、状態・属性・入力を復元後、`UStageManagementSubsystem::ResetStage()` が呼ばれる。
4. ワールド内の全 `AEncounterZone`（未永続クリア分）と `AEnemySpawner`（未永続撃破分）が `IStageResettable::OnStageReset` により初期化され、バリアが開放・敵が再配置される。

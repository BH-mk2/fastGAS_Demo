# クラス関連図

現在の `Source/fastGAS_Demo` の C++ 実装に基づく機能マッピングとクラス関連図です。  
※ 初期構想にあった `APlayerCharacter` / `AEnemyCharacter` / `ABossCharacter` の継承分岐は廃止され、共通の `ASamuraiCharacter` にコントローラおよびコンポーネント（プレイヤー用 `UPlayerCombatComponent`、敵/ボス用 `UCombatPhaseComponent` + StateTree）を組み合わせるコンポーネント指向設計になっています。

---

## 1. 要素とクラスのマッピング

### 1.1 キャラクター・武器・コントローラ
| No | 役割 | 種別 | クラス / ファイル | 主な責務 |
|---|---|---|---|---|
| 1 | 戦闘共通インターフェース | Interface | `ICombatInterface` (`CombatInterface.h`) | 武器判定の始点・終点取得 (`GetAttackPoints`)、ヒット済みアクター管理 (`ResetHitActors`, `AddHitActor`) |
| 2 | 戦闘キャラ基底クラス | Character | `ACombatCharacterBase` (`CombatCharacterBase.h`) | `ACharacter` + `ICombatInterface`。`UAbilitySystemComponent` / `UCombatAttributeSet` / `AWeaponBase` / `UCombatAbilitySet` を保持し、`TriggerAction` / `ReleaseAction` / `MoveSpeed` 同期を提供 |
| 3 | 侍キャラクター（PC/敵共通） | Character | `ASamuraiCharacter` (`SamuraiCharacter.h`) | `ACombatCharacterBase` + `IGenericTeamAgentInterface`。攻撃・忍殺探索・ガード・回避・スプリント実行、抜刀/納刀、ロックオン追従、行動中回転制御、チェックポイント復活 |
| 4 | 武器（刀） | Actor | `AWeaponBase` (`WeaponBase.h`) | `AActor`。コリジョン無効の `UStaticMeshComponent` を保持（`WeaponStart` / `WeaponEnd` ソケットを近接トレースに使用） |
| 5 | プレイヤーコントローラ | Controller | `ASamuraiPlayerController` (`SamuraiPlayerController.h`) | `APlayerController` + `IGenericTeamAgentInterface` (Team 0)。EnhancedInput バインド、ロックオンカメラ追従、MainHUD生成、死亡タグ監視と 2.5秒後の自動リスポーン |
| 6 | プレイヤー戦闘コンポーネント | Component | `UPlayerCombatComponent` (`PlayerCombatComponent.h`) | ロックオンターゲット探索・トグル (`ToggleLockOnTarget`)、`Event.Combat.HealthBroken` 受信時の `Event.Combat.ExecuteDeath` 発火 |
| 7 | 敵AIコントローラ | Controller | `ASamuraiAIController` (`SamuraiAIController.h`) | `AAIController` (Team 1)。`SetCombatFocus` / `ClearCombatFocus` によるロックオン対象連携、制御回転の上書き抑止 |

### 1.2 GAS基盤（タグ・アトリビュート・アビリティセット）
| No | 役割 | 種別 | クラス / ファイル | 主な責務 |
|---|---|---|---|---|
| 8 | ネイティブGameplayTag定義 | Namespace | `CombatGameplayTags` (`CombatGameplayTags.h`) | Event / State / Data / Damage / Defense / GameplayCue / Ability 各種タグの定義（補完定義は `Config/DefaultGameplayTags.ini`） |
| 9 | 戦闘アトリビュートセット | AttributeSet | `UCombatAttributeSet` (`CombatAttributeSet.h`) | `Health`, `MaxHealth`, `Posture`, `MaxPosture`, `MoveSpeed`, `RemainingStocks`, `MaxStocks`, `ParryReflectRatio` の管理と `HealthBroken` / `PostureBroken` イベント発火 |
| 10 | アビリティ＆GEセット | DataAsset | `UCombatAbilitySet` (`CombatAbilitySet.h`) | `UPrimaryDataAsset`。付与対象アビリティ配列・GE配列とハンドル管理 (`FCombatAbilitySet_GrantedHandles`)。初期付与およびフェーズ切替時の差し替えに使用 |

### 1.3 GameplayAbility・忍殺演出・AnimNotifyState
| No | 役割 | 種別 | クラス / ファイル | 主な責務 |
|---|---|---|---|---|
| 11 | 戦闘アビリティ基底 | Ability | `UCombatGameplayAbility` (`CombatGameplayAbility.h`) | `UGameplayAbility` 派生。`GetCombatCharacter()` ヘルパーを提供 |
| 12 | 通常・コンボ攻撃 | Ability | `UGA_Attack` (`GA_Attack.h`) | コンボセクション再生、`Event.Command.Continue` による先行入力保持、`Event.Input.Evaluate` による次段セクション遷移 |
| 13 | 防御・弾き | Ability | `UGA_Guard` (`GA_Guard.h`) | 開始直後 `ParrySec` 間の弾きタグ付与、常駐ガードGE・スタック式体幹回復GE適用、`Hit` / `End` セクション遷移 |
| 14 | 回避（ステップ） | Ability | `UGA_Dodge` (`GA_Dodge.h`) | ロックオン状態と移動入力方向に応じた前後左右4方向モンタージュ選択・再生 |
| 15 | スプリント | Ability | `UGA_Sprint` (`GA_Sprint.h`) | `SprintEffectClass` 適用、解放イベント待機、回避キャンセルウィンドウ内からの遷移許可判定 |
| 16 | 忍殺（特殊攻撃） | Ability | `UGA_Deathblow` (`GA_Deathblow.h`) | 被害者から `UDeathblowAction` を取得し実行・完了待機 |
| 17 | 忍殺アクション基底・実装 | UObject | `UDeathblowAction` / `UDeathblowAction_Standard` / `UDeathblowAction_Cinematic` (`DeathblowAction.h`) | 忍殺ダメージGE適用。Standard（位置合わせ＋モンタージュ＋カメラズーム/シェイク）と Cinematic（LevelSequence再生＋カメラブレンドアウト）の2方式 |
| 18 | 直撃リアクション | Ability | `UGA_DirectHitReact` (`GA_DirectHitReact.h`) | 攻撃者とのローカル相対角度から前後左右4方向の被弾怯みモンタージュを再生 |
| 19 | 体幹崩れ | Ability | `UGA_Stagger` (`GA_Stagger.h`) | `PostureBroken` トリガー。全行動キャンセル、`StaggerEffect` 適用、`State.Action.Staggered` 解除検知で `Recover` セクションへ遷移し終了時に `EffectOnEnd` 適用 |
| 20 | 死亡処理 | Ability | `UGA_Death` (`GA_Death.h`) | `State.Dead` 付与、全アビリティキャンセル、移動・コリジョン・AI/入力停止、通常死亡モンタージュ再生（忍殺時はスキップ） |
| 21 | 近接攻撃トレース | AnimNotifyState | `UANS_MeleeTraceC` (`ANS_MeleeTraceC.h`) | 武器ソケット間 `SphereTraceMulti`、正面/背面・弾き・ガード・直撃の分岐判定と各GE・イベント適用 (`FInnerProcessor`) |
| 22 | キャンセルウィンドウ | AnimNotifyState | `UANS_CancelWindowC` (`ANS_CancelWindowC.h`) | 通知期間中 `CancelTags` を付与し、開始時に `Event.Input.Evaluate` を送信して先行入力を評価 |
| 23 | カーブ移動適用 | AnimNotifyState | `UANS_ApplyCurveMovement` (`ANS_ApplyCurveMovement.h`) | アニメーションカーブ値 (`StepSpeed` 等) と指定角度に応じたオフセット移動を毎Tick適用 |

### 1.4 フェーズ管理・AI（StateTree）
| No | 役割 | 種別 | クラス / ファイル | 主な責務 |
|---|---|---|---|---|
| 24 | フェーズ・ストック管理 | Component | `UCombatPhaseComponent` (`CombatPhaseComponent.h`) | ストック数管理、フェーズ切替（タグ/AbilitySet/DeathblowAction/AllowedAttackTags切替）、HP0/体幹崩れ時のスタガー移行とタイマー復帰 |
| 25 | フェーズ設定型定義 | Struct / Enum | `FEnemyPhaseConfig`, `FCombatBreakRule`, `EZeroHealthBehavior` (`EnemyPhaseTypes.h`) | フェーズ毎の行動セット、忍殺演出、HP0挙動（即死/忍殺待機）および復帰猶予・回復割合の定義 |
| 26 | 戦闘コンテキスト評価器 | StateTree Evaluator | `FSTE_CombatContext` (`STE_CombatContext.h`) | ターゲット距離・角度、HP/体幹比、自身・相手タグ、許可攻撃タグ、連続弾き回数 (`FCombatGuardTracker`) の更新およびターゲット攻撃検知イベント送信 |
| 27 | 戦闘アクション実行タスク | StateTree Task | `FSTT_ExecuteCombatAction` (`STT_ExecuteCombatAction.h`) | `ACombatCharacterBase` の `TriggerAction` / `IsAbilityActiveByTag` / `ReleaseAction` を StateTree から制御 |

### 1.5 ステージ管理・エンカウンター・UI・テスト
| No | 役割 | 種別 | クラス / ファイル | 主な責務 |
|---|---|---|---|---|
| 28 | ステージ管理サブシステム | WorldSubsystem | `UStageManagementSubsystem` (`StageManagementSubsystem.h`) | リスポーン地点 (`FTransform`) の管理と、ワールド内全 `IStageResettable` への一括リセット実行 |
| 29 | ステージリセットIF | Interface | `IStageResettable` (`StageResettable.h`) | ステージリセット時に呼ばれる `OnStageReset` イベント定義 |
| 30 | チェックポイント | Actor | `ACheckPointActor` (`CheckPointActor.h`) | 復活地点登録、プレイヤー回復GE適用、ステージリセット起動 |
| 31 | エンカウンターゾーン | Actor | `AEncounterZone` (`EncounterZone.h`) | `AActor` + `IStageResettable`。エリア侵入検知、バリア封鎖、敵スポーン、0.25秒周期の全滅監視、クリア開放 |
| 32 | 敵スポナー | Actor | `AEnemySpawner` (`EnemySpawner.h`) | `AActor` + `IStageResettable`。地面トレース接地スポーン、生存確認、リセット時再スポーン/永続撃破管理、エディタプレビュー表示 |
| 33 | バリア制御IF・基底・実装 | Interface / Actor | `IEncounterBarrierInterface` (`EncounterBarrierInterface.h`) / `AEncounterBarrier` (`EncounterBarrier.h`) / `ASlidingEncounterBarrier` (`SlidingEncounterBarrier.h`) | 物理ブロッカー (`BlockerBox`) の有効化制御と、スライド開閉する門メッシュ (`GateMesh`) の補間制御 |
| 34 | UI管理サブシステム | LocalPlayerSubsystem | `UUIManagerSubsystem` (`UIManagerSubsystem.h`) | アクティブUIレイヤータグ管理と、フェード遷移ウィジェット (`UTransitionWidget`) の生成・制御 |
| 35 | UI設定 | DeveloperSettings | `UUISettings` (`UISettings.h`) | `TransitionWidgetClass` を `DefaultGame.ini` から設定可能にするプロジェクト設定 |
| 36 | 画面遷移ウィジェット | UserWidget | `UTransitionWidget` (`TransitionWidget.h`) | Abstract。`BP_PlayFadeOut` / `BP_PlayFadeIn` と完了コールバック (`NotifyTransitionFinished`) を提供 |
| 37 | 自動テスト | AutomationTest | `FCombatCharacterBaseCheckTest` (`CombatCharacterBaseTest.cpp`) | `ACombatCharacterBase` の全派生クラスのCDOで `GetDesiredMoveDirection()` が実装されているか検証 |

> ※ `Source/fastGAS_Demo/` 直下の `fastGAS_Demo*` / `MyCharacter` および `Variant_*` フォルダ配下はテンプレート／初期検証用コードのため、本図の対象外としています。

---

## 2. クラス関連図

各図は横幅が 2〜3 ボックス程度に収まるよう、階層構造に合わせてレイアウト方向（`TB` / `LR`）と粒度を調整しています。

### 2.1 キャラクター・武器・コントローラ基盤

```mermaid
classDiagram
    direction TB

    class ASamuraiPlayerController {
        <<APlayerController>>
        #DefaultIMC
        #MainHUDClass
        +SetPlayerInputEnabled()
    }

    class UPlayerCombatComponent {
        <<UActorComponent>>
        #LockOnRadius
        +ToggleLockOnTarget()
        -OnPlayerHealthBroken()
    }

    class ASamuraiAIController {
        <<AAIController>>
        +SetCombatFocus()
        +ClearCombatFocus()
    }

    class ASamuraiCharacter {
        <<IGenericTeamAgentInterface>>
        #bIsArmed
        #DeathblowSearchRadius
        #WeaponTraceChannel
        +ExecAttack()
        +ExecDodge()
        +StartGuard()
        +StopGuard()
        +HoldSprintInput()
        +ReleaseSprintInput()
        +UnsheatheWeapon()
        +SheatheWeapon()
        +SetLockOnTarget()
        +LockOff()
        +RespawnAtCheckpoint()
    }

    class ACombatCharacterBase {
        <<ACharacter>>
        #AbilitySystemComponent
        #AttributeSet
        #Weapon
        #DefaultAbilitySet
        +TriggerAction()
        +ReleaseAction()
        +IsAbilityActiveByTag()
        +ResetAttributes()
    }

    class ICombatInterface {
        <<interface>>
        +GetAttackPoints()
        +ResetHitActors()
        +AddHitActor()
    }

    class AWeaponBase {
        <<AActor>>
        #WeaponMesh
        +GetWeaponMesh()
    }

    class UCombatAttributeSet {
        <<UAttributeSet>>
        +Health / MaxHealth
        +Posture / MaxPosture
        +MoveSpeed
        +RemainingStocks / MaxStocks
        +ParryReflectRatio
    }

    ASamuraiPlayerController --> ASamuraiCharacter : possesses
    ASamuraiPlayerController --> UPlayerCombatComponent : LockOn操作
    UPlayerCombatComponent --> ASamuraiCharacter : OwnerSamurai
    ASamuraiAIController --> ASamuraiCharacter : possesses / Focus

    ASamuraiCharacter --|> ACombatCharacterBase
    ACombatCharacterBase ..|> ICombatInterface
    ACombatCharacterBase o-- AWeaponBase
    ACombatCharacterBase *-- UCombatAttributeSet
```

### 2.2 GameplayAbility 階層

```mermaid
classDiagram
    direction LR

    class UCombatGameplayAbility {
        <<UGameplayAbility>>
        +GetCombatCharacter()
    }

    class UGA_Attack {
        +AttackMontage
        +ComboSectionNames
        -ComboIndex / bComboBuffer
    }

    class UGA_Guard {
        +GuardMontage
        +ParrySec
        +PassiveGuardEffect
        +GuardPostureGE
    }

    class UGA_Dodge {
        +Forward / Backward
        +Left / Right DodgeMontage
    }

    class UGA_Sprint {
        #SprintEffectClass
        #DodgeStateTag
        #CancelWindowTag
    }

    class UGA_Deathblow {
        -ActiveDeathblowAction
    }

    class UGA_DirectHitReact {
        #Front / Back
        #Left / Right ReactMontage
    }

    class UGA_Stagger {
        #StaggerEffect / EffectOnEnd
        #StaggerMontage
        #RecoverSectionName
    }

    class UGA_Death {
        #DefaultDeathMontage
    }

    UCombatGameplayAbility <|-- UGA_Attack
    UCombatGameplayAbility <|-- UGA_Guard
    UCombatGameplayAbility <|-- UGA_Dodge
    UCombatGameplayAbility <|-- UGA_Sprint
    UCombatGameplayAbility <|-- UGA_Deathblow
    UCombatGameplayAbility <|-- UGA_DirectHitReact
    UCombatGameplayAbility <|-- UGA_Stagger
    UCombatGameplayAbility <|-- UGA_Death
```

### 2.3 忍殺演出（DeathblowAction）

```mermaid
classDiagram
    direction TB

    class UGA_Deathblow {
        <<UCombatGameplayAbility>>
        -ActiveDeathblowAction
        +OnDeathblowActionFinished()
    }

    class UDeathblowAction {
        <<abstract / UObject>>
        +OnFinished
        #DeathblowDamageEffect
        +Execute(Attacker, Victim)
        #ApplyResultEffect()
    }

    class UDeathblowAction_Standard {
        #AttackerMontage / VictimMontage
        #FrontDistance
        #ZoomArmLength / ZoomFOV
        #ShakeClass
    }

    class UDeathblowAction_Cinematic {
        #DeathblowSequence
        #AttackerBindingTag / VictimBindingTag
        #CameraBlendOutSeconds
    }

    UGA_Deathblow --> UDeathblowAction : Execute / OnFinished
    UDeathblowAction <|-- UDeathblowAction_Standard
    UDeathblowAction <|-- UDeathblowAction_Cinematic
```

### 2.4 AnimNotifyState・GASデータ基盤

```mermaid
classDiagram
    direction TB

    class UAnimNotifyState {
        <<Engine>>
    }

    class UANS_MeleeTraceC {
        +Radius
        +DirectHitEffect
        +HitBlockedEffect
        +ParryEffect
        +DamageHealthMagnitude
        +DamagePostureMagnitude
    }

    class UANS_CancelWindowC {
        +CancelTags
    }

    class UANS_ApplyCurveMovement {
        +CurveName
        +SpeedMultiplier
        +DirectionAngle
    }

    class ICombatInterface {
        <<interface>>
        +GetAttackPoints()
        +ResetHitActors()
        +AddHitActor()
    }

    class UCombatAttributeSet {
        <<UAttributeSet>>
        +ParryReflectRatio
    }

    class UCombatAbilitySet {
        <<UPrimaryDataAsset>>
        #GrantedGameplayAbilities
        #GrantedGameplayEffects
        +GiveToAbilitySystem()
        +ApplyGameplayEffectsToAbilitySystem()
    }

    UAnimNotifyState <|-- UANS_MeleeTraceC
    UAnimNotifyState <|-- UANS_CancelWindowC
    UAnimNotifyState <|-- UANS_ApplyCurveMovement

    UANS_MeleeTraceC --> ICombatInterface : 判定取得 / ヒット管理
    UANS_MeleeTraceC --> UCombatAttributeSet : ParryReflectRatio参照
```

### 2.5 AI（StateTree）・フェーズ管理

```mermaid
classDiagram
    direction TB

    class FSTE_CombatContext {
        <<StateTreeEvaluator>>
        +TreeStart()
        +Tick()
        +TreeStop()
    }

    class FSTT_ExecuteCombatAction {
        <<StateTreeTask>>
        +EnterState()
        +Tick()
        +ExitState()
    }

    class UCombatPhaseComponent {
        <<UActorComponent>>
        #PhaseConfigs
        #CurrentGrantedHandles
        +OnPhaseChanged
        +ConsumeStockByDeathblow()
        +GetCurrentAllowedAttackTags()
    }

    class ACombatCharacterBase {
        <<ACharacter>>
        +TriggerAction()
        +ReleaseAction()
    }

    class FEnemyPhaseConfig {
        <<struct>>
        +PhaseTag
        +PhaseAbilitySet
        +AllowedAttackTags
        +DeathblowAction
        +BreakRule
    }

    class FCombatBreakRule {
        <<struct>>
        +ZeroHealthBehavior
        +bRecoverFromZeroHealth
        +bRecoverFromPostureBreak
        +StaggerRecoverSeconds
        +RecoverHealthRatio
    }

    FSTE_CombatContext --> UCombatPhaseComponent : AllowedAttackTags取得
    FSTE_CombatContext --> ACombatCharacterBase : 状態・ターゲット評価
    FSTT_ExecuteCombatAction --> ACombatCharacterBase : Trigger / ReleaseAction

    UCombatPhaseComponent *-- FEnemyPhaseConfig
    FEnemyPhaseConfig *-- FCombatBreakRule
```

### 2.6 ステージ進行・エンカウンター

```mermaid
classDiagram
    direction TB

    class ACheckPointActor {
        <<AActor>>
        #InteractionSphere
        #RespawnPoint
        #RestorePlayerGE
        +ActivateCheckpoint()
    }

    class ASamuraiCharacter {
        <<ACombatCharacterBase>>
        +RespawnAtCheckpoint()
    }

    class UStageManagementSubsystem {
        <<UWorldSubsystem>>
        +OnStageResetDelegate
        +SetRespawnTransform()
        +GetRespawnTransform()
        +ResetStage()
    }

    class IStageResettable {
        <<interface>>
        +OnStageReset()
    }

    class AEncounterZone {
        <<AActor>>
        #TriggerBox
        #TargetSpawners
        #BarrierActors
        #bIsOneTimeOnly
        +OnEncounterStarted
        +OnEncounterCleared
    }

    class AEnemySpawner {
        <<AActor>>
        #EnemyClass
        #bSpawnOnBeginPlay
        #bDoNotRespawnOnceDefeated
        +SpawnEnemy()
        +IsEnemyAlive()
    }

    class IEncounterBarrierInterface {
        <<interface>>
        +OnSetBarrierActive()
    }

    class AEncounterBarrier {
        <<AActor>>
        #BlockerBox
        #PlayBarrierTransition()
        #UpdateBarrierProgress()
    }

    class ASlidingEncounterBarrier {
        #GateMesh
        #ClosedLocation / OpenLocation
        #TransitionDuration
    }

    ACheckPointActor --> UStageManagementSubsystem : 復活地点登録 / ResetStage
    ASamuraiCharacter --> UStageManagementSubsystem : 復活地点取得 / ResetStage
    UStageManagementSubsystem --> IStageResettable : 一括リセット実行

    IStageResettable <|.. AEncounterZone
    IStageResettable <|.. AEnemySpawner
    AEncounterZone o-- AEnemySpawner
    AEncounterZone --> IEncounterBarrierInterface : バリア開閉

    IEncounterBarrierInterface <|.. AEncounterBarrier
    AEncounterBarrier <|-- ASlidingEncounterBarrier
```

### 2.7 UIシステム

```mermaid
classDiagram
    direction TB

    class UUIManagerSubsystem {
        <<ULocalPlayerSubsystem>>
        +OnActiveUILayersChanged
        #TransitionWidget
        +AddLayerTag()
        +RemoveLayerTag()
        +IsLayerActive()
        +FadeOut()
        +FadeIn()
    }

    class UUISettings {
        <<UDeveloperSettings>>
        +TransitionWidgetClass
    }

    class UTransitionWidget {
        <<abstract / UUserWidget>>
        +StartFadeOut()
        +StartFadeIn()
        #BP_PlayFadeOut()
        #BP_PlayFadeIn()
        #NotifyTransitionFinished()
    }

    UUIManagerSubsystem --> UUISettings : Widgetクラス取得
    UUIManagerSubsystem *-- UTransitionWidget
```

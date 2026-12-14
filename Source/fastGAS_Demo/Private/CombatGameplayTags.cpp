#include "CombatGameplayTags.h"

namespace CombatGameplayTags
{
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_Command_Continue, "Event.Command.Continue");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_Command_Release, "Event.Command.Release");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_Input_Deathblow, "Event.Input.Deathblow");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_Input_Evaluate, "Event.Input.Evaluate");

	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_Combat_HitBlock, "Event.Combat.HitBlock");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_Combat_ParrySuccess, "Event.Combat.ParrySuccess");		  // 弾きを成功させたイベント
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_Combat_PostureBroken, "Event.Combat.PostureBroken");		  // 体幹が崩れたときのイベント
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_Combat_DirectHitReact, "Event.Combat.DirectHitReact");	  // 攻撃が直撃したときのイベント
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_Combat_HealthBroken, "Event.Combat.HealthBroken");		  // 体力が無くなったときのイベント
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_Combat_ExecuteDeath, "Event.Combat.ExecuteDeath");     // 体力が無くなって死亡を確定させるときのイベント
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_Combat_Deathblow_Impact, "Event.Combat.Deathblow.Impact"); // 忍殺で攻撃を当てたタイミングのイベント
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_Combat_Executed, "Event.Combat.Executed");					// 忍殺攻撃を受けるときのイベント

	// StateTreeイベント用
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_State_Cancellable_Attack, "Event.State.Cancellable.Attack"); // 攻撃キャンセル可能を通知
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_State_Notify_GuardEnd, "Event.State.Notify.GuardEnd");		// 防御が解除されたことを通知
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_State_Notify_Death, "Event.State.Notify.Death");				// 死亡したことを通知
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_State_Notify_Revival, "Event.State.Notify.Revival");			// 復活したことを通知
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_State_Notify_Stagger, "Event.State.Notify.Stagger");			// 体幹が崩れたことを通知
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_State_Notify_UnStagger, "Event.State.Notify.UnStagger");		// 体幹が回復したことを通知
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_EVENT_State_Notify_TargetAttacked, "Event.State.Notify.TargetAttacked"); // 対象が攻撃したことを通知

	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Dead, "State.Dead");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Action, "State.Action");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Action_Attack, "State.Action.Attack");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Action_Guard, "State.Action.Guard");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Action_Parry, "State.Action.Parry");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Action_Dodge, "State.Action.Dodge");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Action_Sprint, "State.Action.Sprint");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Action_Staggered, "State.Action.Staggered");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Action_DirectHitReact, "State.Action.DirectHitReact");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Action_Incapacitated, "State.Action.Incapacitated");

	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Combat_LockedOn, "State.Combat.LockedOn");

	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Combat_Cancellable_Attack, "State.Combat.Cancellable.Attack");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Combat_Cancellable_Dodge, "State.Combat.Cancellable.Dodge");

	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Combat_SuperArmor, "State.Combat.SuperArmor");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Combat_Invincible, "State.Combat.Invincible");

	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Movement_Disable, "State.Movement.Disable");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Rotation_SmoothWindow, "State.Rotation.SmoothWindow");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Rotation_InstantWindow, "State.Rotation.InstantWindow");

	UE_DEFINE_GAMEPLAY_TAG(CGTAG_STATE_Phase, "State.Phase");

	// データ用
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_DATA_Damage_Health, "Data.Damage.Health");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_DATA_Damage_Posture, "Data.Damage.Posture");

	UE_DEFINE_GAMEPLAY_TAG(CGTAG_DAMAGE_Type_Normal, "Damage.Type.Normal");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_DAMAGE_Type_Deathblow, "Damage.Type.Deathblow");

	// 判定用
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_COMBAT_Defense_Guard, "Combat.Defense.Guard");

	// 危険検知用
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_THREAT, "Threat");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_THREAT_Normal, "Threat.Normal");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_THREAT_Unblockable, "Threat.Unblockable");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_THREAT_Projectile, "Threat.Projectile");

	/* Gameplay Cue用 */
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_GAMEPLAYCUE_Hit_Direct, "GameplayCue.Hit.Direct");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_GAMEPLAYCUE_Hit_Guard, "GameplayCue.Hit.Guard");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_GAMEPLAYCUE_Hit_Parry, "GameplayCue.Hit.Parry");

	/* Gameplay Abilities用 */
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_ABILITY, "Ability");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_ABILITY_Action_Attack, "Ability.Action.Attack");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_ABILITY_Action_Deathblow, "Ability.Action.Deathblow");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_ABILITY_Action_Guard, "Ability.Action.Guard");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_ABILITY_Action_Dodge, "Ability.Action.Dodge");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_ABILITY_Action_Sprint, "Ability.Action.Sprint");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_ABILITY_Death, "Ability.Death");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_ABILITY_Executed, "Ability.Executed");
	UE_DEFINE_GAMEPLAY_TAG(CGTAG_ABILITY_Stagger, "Ability.Stagger");

	UE_DEFINE_GAMEPLAY_TAG(CGTAG_ABILITY_PhaseTransition, "Ability.PhaseTransition");

	UE_DEFINE_GAMEPLAY_TAG(CGTAG_ABILITY_DirectHitReact, "Ability.DirectHitReact");
}

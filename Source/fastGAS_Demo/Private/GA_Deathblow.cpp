// Fill out your copyright notice in the Description page of Project Settings.


#include "GA_Deathblow.h"
#include "SamuraiCharacter.h"
#include "DeathblowAction.h"
#include "CombatGameplayTags.h"

void UGA_Deathblow::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ASamuraiCharacter* Attacker = Cast<ASamuraiCharacter>(GetAvatarActorFromActorInfo());
	if (!Attacker)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (!TriggerEventData)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	auto AttackerASC = Attacker->GetAbilitySystemComponent();
	if (!AttackerASC)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	AttackerASC->AddLooseGameplayTag(CombatGameplayTags::CGTAG_STATE_Combat_Invincible);

	auto TargetActors= UAbilitySystemBlueprintLibrary::GetAllActorsFromTargetData(TriggerEventData->TargetData);
	if (TargetActors.IsEmpty())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	ASamuraiCharacter* Victim= Cast<ASamuraiCharacter>(TargetActors[0]);
	ActiveDeathblowAction = Victim->GetDeathblowAction();
	if (!Victim || !ActiveDeathblowAction.IsValid())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (auto VictimASC = Victim->GetAbilitySystemComponent())
	{
		VictimASC->RemoveLooseGameplayTag(CombatGameplayTags::CGTAG_STATE_Action_Staggered);
	}

	ActiveDeathblowAction->OnFinished.AddDynamic(this, &UGA_Deathblow::OnDeathblowActionFinished);

	ActiveDeathblowAction->Execute(Attacker, Victim);
}

void UGA_Deathblow::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (ActiveDeathblowAction.IsValid())
	{
		ActiveDeathblowAction->OnFinished.RemoveDynamic(this, &UGA_Deathblow::OnDeathblowActionFinished);
		ActiveDeathblowAction = nullptr;
	}

	if (ASamuraiCharacter* Attacker = Cast<ASamuraiCharacter>(GetAvatarActorFromActorInfo()))
	{
		if (auto AttackerASC = Attacker->GetAbilitySystemComponent())
		{
			AttackerASC->RemoveLooseGameplayTag(CombatGameplayTags::CGTAG_STATE_Combat_Invincible);
		}
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UGA_Deathblow::OnDeathblowActionFinished()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}


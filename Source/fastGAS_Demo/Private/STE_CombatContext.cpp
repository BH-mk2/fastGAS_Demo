#include "STE_CombatContext.h"

#include "Components/StateTreeComponent.h"
#include "StateTreeExecutionContext.h"
#include "AbilitySystemComponent.h"
#include "Kismet/KismetSystemLibrary.h"

#include "SamuraiCharacter.h"
#include "CombatPhaseComponent.h"
#include "CombatAttributeSet.h"
#include "CombatGameplayTags.h"

void FSTE_CombatContext::TreeStart(FStateTreeExecutionContext& Context) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	InstanceData.GuardTracker = MakeShared<FCombatGuardTracker>();
	UpdateContextData(Context, InstanceData);

	if (InstanceData.OwnerCharacter)
	{
		if (auto ASC = InstanceData.OwnerCharacter->GetAbilitySystemComponent())
		{
			ASC->GetOwnedGameplayTags(InstanceData.OwnedTags);

			UStateTreeComponent* STComp = Cast<UStateTreeComponent>(Context.GetOwner());
			if (!STComp)
			{
				if (const AActor* OwnerActor = Cast<AActor>(Context.GetOwner()))
				{
					STComp = OwnerActor->FindComponentByClass<UStateTreeComponent>();
				}
			}

			TSharedPtr<FCombatGuardTracker> Tracker = InstanceData.GuardTracker;
			InstanceData.ParryEventHandle = ASC->GenericGameplayEventCallbacks.FindOrAdd(CombatGameplayTags::CGTAG_EVENT_Combat_ParrySuccess)
				.AddLambda([Tracker, World = InstanceData.OwnerCharacter->GetWorld()](const FGameplayEventData* Payload)
					{
						if (!Tracker.IsValid())
						{
							return;
						}

						Tracker->ConsecutiveGuardCount++;
						FString Msg = TEXT("ConsecutiveGuardCount:");
						Msg += FString::FormatAsNumber(Tracker->ConsecutiveGuardCount);
						UKismetSystemLibrary::PrintString(World, Msg);
						if (World)
						{
							Tracker->LastGuardTime = World->GetTimeSeconds();
						}
					});
		}
	}
}

void FSTE_CombatContext::Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	UpdateContextData(Context, InstanceData);
}

void FSTE_CombatContext::TreeStop(FStateTreeExecutionContext& Context) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	if (InstanceData.BoundTargetASC.IsValid() && InstanceData.TargetAttackTagHandle.IsValid())
	{
		InstanceData.BoundTargetASC->UnregisterGameplayTagEvent(InstanceData.TargetAttackTagHandle, CombatGameplayTags::CGTAG_STATE_Action_Attack);
		InstanceData.BoundTargetASC->GenericGameplayEventCallbacks.Remove(CombatGameplayTags::CGTAG_EVENT_Combat_ParrySuccess);
		InstanceData.ParryEventHandle.Reset();
	}
}

void FSTE_CombatContext::UpdateContextData(FStateTreeExecutionContext& Context, FInstanceDataType& InstanceData) const
{
	ASamuraiCharacter* Character = InstanceData.OwnerCharacter;
	if (!Character)
		return;

	if (InstanceData.GuardTracker.IsValid())
	{
		if (InstanceData.GuardTracker->ConsecutiveGuardCount > 0 && Character->GetWorld())
		{
			const float Elapsed = Character->GetWorld()->GetTimeSeconds() - InstanceData.GuardTracker->LastGuardTime;
			if (Elapsed > InstanceData.GuardCountResetTime)
			{
				InstanceData.GuardTracker->ConsecutiveGuardCount = 0;
			}
		}
		InstanceData.ConsectiveGuardCount = InstanceData.GuardTracker->ConsecutiveGuardCount;
	}

	TWeakObjectPtr<AActor> Target = Character->GetLockedOnTarget();
	if (not Target.IsValid())
	{
		InstanceData.TargetActor = nullptr;
		InstanceData.AngleToTarget = 0.0f;
		InstanceData.DistanceToTarget = TNumericLimits<float>::Max();
		InstanceData.TargetTags.Reset();
		if (InstanceData.BoundTargetASC.IsValid() && InstanceData.TargetAttackTagHandle.IsValid())
		{
			InstanceData.BoundTargetASC->UnregisterGameplayTagEvent(InstanceData.TargetAttackTagHandle, CombatGameplayTags::CGTAG_STATE_Action_Attack);
		}
		InstanceData.BoundTargetASC = nullptr;
		InstanceData.TargetAttackTagHandle.Reset();
	}
	else
	{
		InstanceData.TargetActor = Target.Get();

		FVector ToTarget = Target->GetActorLocation() - Character->GetActorLocation();
		ToTarget.Z = 0.0f;
		InstanceData.DistanceToTarget= ToTarget.Size();

		if (ToTarget.IsNearlyZero())
		{
			InstanceData.AngleToTarget = 0.0f;
		}
		else
		{
			const FVector Forward = Character->GetActorForwardVector().GetSafeNormal2D();
			const FVector Dir = ToTarget.GetSafeNormal();
			const float Dot = FMath::Clamp(FVector::DotProduct(Forward, Dir), -1.0f, 1.0f); // ab * cosθ
			const float Radian = FMath::Acos(Dot);
			InstanceData.AngleToTarget = FMath::RadiansToDegrees(Radian);
		}

		if (ASamuraiCharacter* TargetSamurai = Cast<ASamuraiCharacter>(InstanceData.TargetActor))
		{
			if (UAbilitySystemComponent* ASC = TargetSamurai->GetAbilitySystemComponent())
			{
				// ターゲットが所持しているタグを取得
				ASC->GetOwnedGameplayTags(InstanceData.TargetTags);

				// ターゲットが攻撃したタイミングに反応してイベントを投げる
				if (InstanceData.BoundTargetASC.Get() != ASC)
				{
					if (InstanceData.BoundTargetASC.IsValid() && InstanceData.TargetAttackTagHandle.IsValid())
					{
						InstanceData.BoundTargetASC->UnregisterGameplayTagEvent(InstanceData.TargetAttackTagHandle, CombatGameplayTags::CGTAG_STATE_Action_Attack);
					}

					UStateTreeComponent* STComp = Cast<UStateTreeComponent>(Context.GetOwner());
					if (!STComp)
					{
						if (const AActor* OwnerActor = Cast<AActor>(Context.GetOwner()))
						{
							STComp = OwnerActor->FindComponentByClass<UStateTreeComponent>();
						}
					}

					TWeakObjectPtr<UStateTreeComponent> WeakSTComp = STComp;

					InstanceData.BoundTargetASC = ASC;
					InstanceData.TargetAttackTagHandle = ASC->RegisterGameplayTagEvent(
						CombatGameplayTags::CGTAG_STATE_Action_Attack
						).AddLambda([WeakSTComp](const FGameplayTag Tag, int32 NewCount)
							{
								if (NewCount > 0 && WeakSTComp.IsValid())
								{
									WeakSTComp->SendStateTreeEvent(FStateTreeEvent((CombatGameplayTags::CGTAG_EVENT_State_Notify_TargetAttacked)));
								}
							});
				}
			}
		}
	}

	if (UCombatPhaseComponent* PhaseComp = Character->FindComponentByClass<UCombatPhaseComponent>())
	{
		InstanceData.AllowedAttackTags = PhaseComp->GetCurrentAllowedAttackTags();
	}
	else
	{
		InstanceData.AllowedAttackTags.Reset();
	}

	if (const UAbilitySystemComponent* ASC = Character->GetAbilitySystemComponent())
	{
		if (const UCombatAttributeSet* AttrSet = ASC->GetSet<UCombatAttributeSet>())
		{
			const float MaxHP = AttrSet->GetMaxHealth();
			InstanceData.HealthRatio = (MaxHP > 0.0f) ? (AttrSet->GetHealth() / MaxHP) : 0.0f;

			const float MaxPosture = AttrSet->GetMaxPosture();
			InstanceData.PostureRatio = (MaxPosture > 0.0f) ? (AttrSet->GetPosture() / MaxPosture) : 0.0f;
		}

		ASC->GetOwnedGameplayTags(InstanceData.OwnedTags);
	}
}

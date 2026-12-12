// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_CombatStrafe.h"
#include "AIController.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"

#include "SamuraiCharacter.h"

UBTTask_CombatStrafe::UBTTask_CombatStrafe()
{
	NodeName = TEXT("Combat Strafe");
	bNotifyTick = true;
	bNotifyTaskFinished = true;
}

EBTNodeResult::Type UBTTask_CombatStrafe::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AICon = OwnerComp.GetAIOwner();
	APawn* Pawn = AICon ? AICon->GetPawn() : nullptr;
	if (!Pawn)
		return EBTNodeResult::Failed;

	auto ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Pawn);
	if (!ASC)
		return EBTNodeResult::Failed;

	if (!WalkSpeedEffectClass)
		return EBTNodeResult::Failed;

	if (!NodeMemory)
		return EBTNodeResult::Failed;

	FStrafeTaskMemory* StrafeTaskMemory = reinterpret_cast<FStrafeTaskMemory*>(NodeMemory);

	StrafeTaskMemory->RemainingTime = StrafeDuration;

	StrafeTaskMemory->Direction = FMath::RandBool() ? +1.0f : -1.0f;

	StrafeTaskMemory->ActiveSpeedEffectHandle = ASC->ApplyGameplayEffectToSelf(WalkSpeedEffectClass.GetDefaultObject(), 1.0f, FGameplayEffectContextHandle());

	return EBTNodeResult::InProgress;
}

void UBTTask_CombatStrafe::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	do{
		if (!NodeMemory)
			break;

		FStrafeTaskMemory* StrafeTaskMemory = reinterpret_cast<FStrafeTaskMemory*>(NodeMemory);
		if (!StrafeTaskMemory->ActiveSpeedEffectHandle.IsValid())
			break;

		AAIController* AICon = OwnerComp.GetAIOwner();
		if (!AICon)
			break;

		APawn* Pawn = AICon->GetPawn();
		if (!Pawn)
			break;

		auto ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Pawn);
		if (!ASC)
			break;

		ASC->RemoveActiveGameplayEffect(StrafeTaskMemory->ActiveSpeedEffectHandle);
	}while(false);

	Super::OnTaskFinished(OwnerComp, NodeMemory, TaskResult);
}

void UBTTask_CombatStrafe::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	FStrafeTaskMemory* Memory = reinterpret_cast<FStrafeTaskMemory*>(NodeMemory);

	Memory->RemainingTime -= DeltaSeconds;
	if (Memory->RemainingTime <= 0.0f)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		return;
	}

	if (AAIController* AICon = OwnerComp.GetAIOwner())
	{
		if (APawn* Pawn = AICon->GetPawn())
		{
			// 敵を軸に左右に動く
			Pawn->AddMovementInput(Pawn->GetActorRightVector() * Memory->Direction, 1.0f);
		}
	}
}

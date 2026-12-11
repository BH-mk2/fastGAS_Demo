// Fill out your copyright notice in the Description page of Project Settings.


#include "BTDecorator_ReserveAttackToken.h"
#include "AIController.h"

#include "CombatTokenSubsystem.h"

UBTDecorator_ReserveAttackToken::UBTDecorator_ReserveAttackToken()
{
	NodeName = TEXT("Reserve Attack Token");
	bNotifyDeactivation = true;
}

bool UBTDecorator_ReserveAttackToken::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	AAIController* AICon = OwnerComp.GetAIOwner();
	APawn* Pawn = AICon ? AICon->GetPawn() : nullptr;
	UWorld* World = GetWorld();

	if (!Pawn || !World)
		return false;

	if (UCombatTokenSubsystem* TokenSys = World->GetSubsystem<UCombatTokenSubsystem>())
	{
		return TokenSys->TryAcquireToken(Pawn);
	}

	return false;
}

void UBTDecorator_ReserveAttackToken::OnNodeDeactivation(FBehaviorTreeSearchData& SearchData, EBTNodeResult::Type NodeResult)
{
	Super::OnNodeDeactivation(SearchData, NodeResult);

	AAIController* AICon = SearchData.OwnerComp.GetAIOwner();
	APawn* Pawn = AICon ? AICon->GetPawn() : nullptr;
	UWorld* World = GetWorld();

	if (!Pawn || !World)
		return;

	if (UCombatTokenSubsystem* TokenSys = World->GetSubsystem<UCombatTokenSubsystem>())
	{
		TokenSys->ReleaseToken(Pawn);
	}
}

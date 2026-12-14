// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTService_CheckThreat.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/BlackboardComponent.h"

#include "Combat/CombatThreatSubsystem.h"
#include "CombatGameplayTags.h"

UBTService_CheckThreat::UBTService_CheckThreat()
{
	NodeName = TEXT("Check In Threat");
	IsInThreatKeyName.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_CheckThreat, IsInThreatKeyName));
	IsInUnblockableKeyName.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_CheckThreat, IsInUnblockableKeyName));
	bNotifyTick = true;
}

void UBTService_CheckThreat::InitializeFromAsset(UBehaviorTree& Asset)
{
	if (auto BBAsset = GetBlackboardAsset())
	{
		IsInThreatKeyName.ResolveSelectedKey(*BBAsset);
		IsInUnblockableKeyName.ResolveSelectedKey(*BBAsset);
	}
}

void UBTService_CheckThreat::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	auto BB = OwnerComp.GetBlackboardComponent();
	if (!BB)
		return;

	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon)
		return;

	APawn* Pawn = AICon->GetPawn();
	if (!Pawn)
		return;

	UWorld* World = GetWorld();
	if (!World)
		return;

	UCombatThreatSubsystem* CombatThreatSub = World->GetSubsystem<UCombatThreatSubsystem>();
	if (!CombatThreatSub)
		return;

	TArray<FCombatThreatShape> HitThreats;
	CombatThreatSub->QueryThreatAtLocation(Pawn, Pawn->GetActorLocation(), HitThreats);

	BB->SetValueAsBool(IsInThreatKeyName.SelectedKeyName, HitThreats.Num() > 0);

	bool bIsUnblockable = false;
	for (const auto& HitThreat : HitThreats)
	{
		if (HitThreat.Tag.MatchesTag(CombatGameplayTags::CGTAG_THREAT_Unblockable))
		{
			bIsUnblockable = true;
			break;
		}
	}
	BB->SetValueAsBool(IsInUnblockableKeyName.SelectedKeyName, bIsUnblockable);
}

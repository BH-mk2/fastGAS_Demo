// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_IsInSurroundRange.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTService_IsInSurroundRange::UBTService_IsInSurroundRange()
{
	NodeName = TEXT("Is InSurround range");
	bNotifyTick = true;
}

void UBTService_IsInSurroundRange::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon)
		return;

	APawn* Pawn = AICon->GetPawn();
	if (!Pawn)
		return;

	auto BB = AICon->GetBlackboardComponent();
	if (!BB)
		return;

	AActor* TargetActor = Cast<AActor>(BB->GetValueAsObject(TargetActorKeyName.SelectedKeyName));
	if (!TargetActor)
	{
		BB->SetValueAsBool(IsInSurroundRangeKeyName.SelectedKeyName, false);
		return;
	}

	const float DistSq = FVector::DistSquared2D(Pawn->GetActorLocation(), TargetActor->GetActorLocation());
	const bool bCurrentlyInRange = BB->GetValueAsBool(IsInSurroundRangeKeyName.SelectedKeyName);

	// 範囲に入っている場合は出る範囲を見る、範囲外にいる場合は入る範囲を見る
	const float Threshold = bCurrentlyInRange ? ExitSurroundDistance : EnterSurroundDistance;
	BB->SetValueAsBool(IsInSurroundRangeKeyName.SelectedKeyName, DistSq <= FMath::Square(Threshold));
}

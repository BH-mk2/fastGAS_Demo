// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTTask_SetDesiredDirection.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

#include "SamuraiCharacter.h"

UBTTask_SetDesiredDirection::UBTTask_SetDesiredDirection()
{
	NodeName = TEXT("Set Desired Direction");
	TargetLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_SetDesiredDirection, TargetLocationKey));
}

EBTNodeResult::Type UBTTask_SetDesiredDirection::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	auto AICon = OwnerComp.GetAIOwner();
	if (!AICon)
		return EBTNodeResult::Failed;

	auto Pawn = AICon->GetPawn();
	if (!Pawn)
		return EBTNodeResult::Failed;

	auto Samurai = Cast<ASamuraiCharacter>(Pawn);
	if (!Samurai)
		return EBTNodeResult::Failed;

	auto BB = OwnerComp.GetBlackboardComponent();
	if (!BB)
		return EBTNodeResult::Failed;

	const FVector TargetLocation = BB->GetValueAsVector(TargetLocationKey.SelectedKeyName);
	const FVector DesiredDirection = TargetLocation - Pawn->GetActorLocation();
#if ENABLE_DRAW_DEBUG
	DrawDebugLine(
		Pawn->GetWorld(),
		Pawn->GetActorLocation(),
		TargetLocation,
		FColor::Blue,
		false,
		1.0f
	);
	DrawDebugSphere(
		Pawn->GetWorld(),
		Pawn->GetActorLocation(),
		10.0f,
		1,
		FColor(255, 0, 0, 125),
		false,
		1.0f
	);
	DrawDebugSphere(
		Pawn->GetWorld(),
		TargetLocation,
		10.0f,
		1,
		FColor(0, 255, 0, 125),
		false,
		1.0f
	);
#endif
	Samurai->SetDesiredMoveDirection(DesiredDirection);
	
	return EBTNodeResult::Succeeded;
}

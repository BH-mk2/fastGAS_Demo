// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_CheckTargetAttacking.generated.h"

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API UBTService_CheckTargetAttacking : public UBTService
{
	GENERATED_BODY()
	
public:
	UBTService_CheckTargetAttacking();

protected:
	virtual void InitializeFromAsset(UBehaviorTree& Asset) override;

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector TargetActorKey;

	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector IsTargetAttackingKey;

	UPROPERTY(EditAnywhere, Category = "GAS")
	FGameplayTag AttackStateTag;
};

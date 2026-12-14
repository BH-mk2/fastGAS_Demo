// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_SetDesiredDirection.generated.h"

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API UBTTask_SetDesiredDirection : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_SetDesiredDirection();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	UPROPERTY(EditAnywhere, Category = "Combat")
	FBlackboardKeySelector TargetLocationKey;
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_AddIntKey.generated.h"

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API UBTTask_AddIntKey : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
	
public:
	UBTTask_AddIntKey();
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

protected:
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	int32 DeltaValue = 1;
};

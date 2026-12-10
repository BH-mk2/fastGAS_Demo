// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_ActivateAbilityByTag.generated.h"

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API UBTTask_ActivateAbilityByTag : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_ActivateAbilityByTag();
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;

protected:
	UPROPERTY(EditAnywhere, Category = "GAS")
	FGameplayTag AbilityTag;

	UPROPERTY(EditAnywhere, Category = "GAS")
	FGameplayTag FollowUpEventTag;

	UPROPERTY(EditAnywhere, Category = "GAS")
	FGameplayTag ReleaseEventTag;
};

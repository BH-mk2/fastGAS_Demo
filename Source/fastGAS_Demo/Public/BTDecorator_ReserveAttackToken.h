// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTDecorator_ReserveAttackToken.generated.h"

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API UBTDecorator_ReserveAttackToken : public UBTDecorator
{
	GENERATED_BODY()
	
public:

	UBTDecorator_ReserveAttackToken();

protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	virtual void OnNodeDeactivation(FBehaviorTreeSearchData& SearchData, EBTNodeResult::Type NodeResult) override;
};

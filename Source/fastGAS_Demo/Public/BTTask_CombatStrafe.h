// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "ActiveGameplayEffectHandle.h"
#include "GameplayEffect.h"
#include "BTTask_CombatStrafe.generated.h"

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API UBTTask_CombatStrafe : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_CombatStrafe();
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, Category = "Strafe")
	TSubclassOf<UGameplayEffect> WalkSpeedEffectClass;

	UPROPERTY(EditAnywhere, Category = "Strafe")
	double StrafeDuration = 1.0f;
private:
	struct FStrafeTaskMemory
	{
		float RemainingTime = 0.0f;
		float Direction = 1.0f; // +1.0f: Right, -1.0f: Left
		FActiveGameplayEffectHandle ActiveSpeedEffectHandle;
	};

	virtual uint16 GetInstanceMemorySize() const override { return sizeof(FStrafeTaskMemory); }
};

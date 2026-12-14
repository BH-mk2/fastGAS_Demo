// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_CheckThreat.generated.h"

/**
 * 自身が危険地帯にいるかを確認する機能
 */
UCLASS()
class FASTGAS_DEMO_API UBTService_CheckThreat : public UBTService
{
	GENERATED_BODY()
	
public:
	UBTService_CheckThreat();
protected:
	virtual void InitializeFromAsset(UBehaviorTree& Asset) override;
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	// 結果を保存するキー名
	UPROPERTY(EditAnywhere, Category = "Combat")
	FBlackboardKeySelector IsInThreatKeyName;

	UPROPERTY(EditAnywhere, Category = "Combat")
	FBlackboardKeySelector IsInUnblockableKeyName;
};

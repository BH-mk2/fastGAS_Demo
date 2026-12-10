// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "GameplayTagContainer.h"
#include "Perception/AIPerceptionTypes.h"
#include "TestBTAIController.generated.h"

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API ATestBTAIController : public AAIController
{
	GENERATED_BODY()

public:
	ATestBTAIController();
	
protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	UFUNCTION()
	void HandleTargetPerceptionForgotten(AActor* Actor);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UAIPerceptionComponent> AIPerception;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTreeAsset;

	UPROPERTY(EditDefaultsOnly, Category = "GAS")
	FName IsCancellableAttackName = TEXT("bIsCancellableAttack");

	UPROPERTY(EditDefaultsOnly, Category = "GAS")
	FGameplayTag CancellableAttackTag;

	UPROPERTY(EditDefaultsOnly, Category = "GAS")
	FName IsAttackingName = TEXT("bIsAttacking");
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GameplayTagContainer.h"
#include "CombatThreatSubsystem.generated.h"

USTRUCT()
struct FCombatThreatShape
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Combat")
	TWeakObjectPtr<AActor> Instigator;

	UPROPERTY(EditAnywhere, Category = "Combat")
	FTransform Transform = FTransform::Identity;

	UPROPERTY(EditAnywhere, Category = "Combat")
	FVector Extent = FVector(10.0f, 10.0f, 10.0f);

	UPROPERTY(EditAnywhere, Category = "Combat")
	FGameplayTag Tag;
};

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API UCombatThreatSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	UCombatThreatSubsystem();

	// 危険範囲の登録
	// 戻り値: IDを返す
	int32 RegisterThreat(const FCombatThreatShape Shape);

	// 危険範囲の登録解除
	void UnregisterThreat(int32 Id);

	// 特定の地点が登録された危険範囲にあるかどうかを調べる
	void QueryThreatAtLocation(const AActor* Querier, const FVector& CurrentLocation, TArray<FCombatThreatShape>& OutThreats);

	// 危険範囲の姿勢更新
	void UpdateThreatTransform(int32 Id, const FTransform& NewTransform);

private:
	TMap<int32, FCombatThreatShape> Shapes;

	int32 IdCounter = 1;
};

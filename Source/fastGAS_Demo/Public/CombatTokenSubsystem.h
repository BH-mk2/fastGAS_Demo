// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CombatTokenSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API UCombatTokenSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	int32 MaxConcurrentAttackers = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float GlobalAtatckCooldown = 1.8f;

	// 一度攻撃した敵が再度攻撃権を取得できるまでの時間(秒)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	double IndividualAttackCooldown = 4.5f;

	bool TryAcquireToken(AActor* Attacker);
	void ReleaseToken(AActor* Attacker);
	bool HasToken(const AActor* Attacker) const;

private:
	TSet<TWeakObjectPtr<AActor>> ActiveAttackers;
	double LastReleaseTime = -100.0;

	TMap<TWeakObjectPtr<AActor>, double> CooldownEndTimes;
};

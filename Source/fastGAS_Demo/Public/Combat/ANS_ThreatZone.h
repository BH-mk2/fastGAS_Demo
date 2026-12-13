// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "GameplayTagContainer.h"
#include "Components/BoxComponent.h"
#include "ANS_ThreatZone.generated.h"

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API UANS_ThreatZone : public UAnimNotifyState
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditAnywhere, Category = "Combat")
	FVector LocalOffset;

	UPROPERTY(EditAnywhere, Category = "Combat")
	FVector Extent = FVector(10.0f, 10.0f, 10.0f);

	UPROPERTY(EditAnywhere, Category = "Combat")
	FGameplayTag ThreatTag;

	UPROPERTY(EditAnywhere, Category = "Combat")
	bool bIsFollow;

	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

private:
	TMap<TWeakObjectPtr<USkeletalMeshComponent>,int32> ThreatIds;

#if ENABLE_DRAW_DEBUG
	TMap<TWeakObjectPtr<USkeletalMeshComponent>, TWeakObjectPtr<UBoxComponent>> DebugBoxes;
#endif
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "GameplayTagContainer.h"
#include "UIManagerSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActiveUILayerChanged, const FGameplayTagContainer&, ActiveLayers);

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API UUIManagerSubsystem : public ULocalPlayerSubsystem
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "UI")
	void AddLayerTag(FGameplayTag LayerTag)
	{
		if (LayerTag.IsValid() && !ActiveLayerTags.HasTagExact(LayerTag))
		{
			ActiveLayerTags.AddTag(LayerTag);
			OnActiveUILayersChanged.Broadcast(ActiveLayerTags);
		}
	}
	UFUNCTION(BlueprintCallable, Category = "UI")
	void RemoveLayerTag(FGameplayTag LayerTag)
	{
		if (ActiveLayerTags.RemoveTag(LayerTag))
		{
			OnActiveUILayersChanged.Broadcast(ActiveLayerTags);
		}
	}

	UFUNCTION(BlueprintPure, Category = "UI")
	bool IsLayerActive(FGameplayTag LayerTag) const
	{
		return ActiveLayerTags.HasTag(LayerTag);
	}

	UPROPERTY(BlueprintAssignable, Category = "UI")
	FOnActiveUILayerChanged OnActiveUILayersChanged;

private:
	UPROPERTY()
	FGameplayTagContainer ActiveLayerTags;
};

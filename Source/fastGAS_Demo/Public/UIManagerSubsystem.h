// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "GameplayTagContainer.h"
#include <Subsystems/SubsystemCollection.h>
#include "TransitionWidget.h"
#include "UIManagerSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActiveUILayerChanged, const FGameplayTagContainer&, ActiveLayers);

/**
 * 
 */
UCLASS(Config = Game, DefaultConfig)
class FASTGAS_DEMO_API UUIManagerSubsystem : public ULocalPlayerSubsystem
{
	GENERATED_BODY()

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	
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

	UFUNCTION(BlueprintCallable, Category = "UI|Transition", meta = (AutoCreateRefTerm = "OnFinished"))
	void FadeOut(float Duration, FOnTransitionFinished OnFinished);

	UFUNCTION(BlueprintCallable, Category = "UI|Transition", meta = (AutoCreateRefTerm = "OnFinished"))
	void FadeIn(float Duration, FOnTransitionFinished OnFinished);

protected:
	UPROPERTY(Transient)
	TObjectPtr<UTransitionWidget> TransitionWidget;

private:
	UPROPERTY()
	FGameplayTagContainer ActiveLayerTags;

	UTransitionWidget* GetOrCreateTransitionWidget();
};

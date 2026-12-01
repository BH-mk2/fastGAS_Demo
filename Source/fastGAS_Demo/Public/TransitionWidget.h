// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TransitionWidget.generated.h"

DECLARE_DYNAMIC_DELEGATE(FOnTransitionFinished);

/**
 * 
 */
UCLASS(Abstract)
class FASTGAS_DEMO_API UTransitionWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void StartFadeOut(float Duration, FOnTransitionFinished InOnFinished);
	void StartFadeIn(float Duration, FOnTransitionFinished InOnFinished);

protected:
	UFUNCTION(BlueprintImplementableEvent, Category = "Transition")
	void BP_PlayFadeOut(float Duration);

	UFUNCTION(BlueprintImplementableEvent, Category = "Transition")
	void BP_PlayFadeIn(float Duration);

	UFUNCTION(BlueprintCallable, Category="Transition")
	void NotifyTransitionFinished();

private:
	FOnTransitionFinished OnFinishedCallback;
};

// Fill out your copyright notice in the Description page of Project Settings.


#include "TransitionWidget.h"

void UTransitionWidget::StartFadeOut(float Duration, FOnTransitionFinished InOnFinished)
{
	SetVisibility(ESlateVisibility::Visible);
	OnFinishedCallback = InOnFinished;
	BP_PlayFadeOut(Duration);
}

void UTransitionWidget::StartFadeIn(float Duration, FOnTransitionFinished InOnFinished)
{
	OnFinishedCallback = InOnFinished;
	BP_PlayFadeIn(Duration);
}

void UTransitionWidget::NotifyTransitionFinished()
{
	FOnTransitionFinished Callback = OnFinishedCallback;
	OnFinishedCallback.Clear();
	Callback.ExecuteIfBound();
}

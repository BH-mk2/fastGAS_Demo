// Fill out your copyright notice in the Description page of Project Settings.


#include "UIManagerSubsystem.h"

#include "Blueprint/UserWidget.h"
#include "UISettings.h"

void UUIManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
}

void UUIManagerSubsystem::Deinitialize()
{
	if (TransitionWidget)
	{
		if (ULocalPlayer* LP = GetLocalPlayer(); LP && LP->ViewportClient)
		{
			LP->ViewportClient->RemoveViewportWidgetContent(TransitionWidget->TakeWidget());
		}
		TransitionWidget = nullptr;
	}

	Super::Deinitialize();
}

void UUIManagerSubsystem::FadeOut(float Duration, FOnTransitionFinished OnFinished)
{
	if (UTransitionWidget* Widget = GetOrCreateTransitionWidget())
	{
		Widget->StartFadeOut(Duration, OnFinished);
	}
}

void UUIManagerSubsystem::FadeIn(float Duration, FOnTransitionFinished OnFinished)
{
	if (UTransitionWidget* Widget = GetOrCreateTransitionWidget())
	{
		Widget->StartFadeIn(Duration, OnFinished);
	}
}

UTransitionWidget* UUIManagerSubsystem::GetOrCreateTransitionWidget()
{
	if (TransitionWidget)
		return TransitionWidget;

	const UUISettings* UISettings = GetDefault<UUISettings>();
	ULocalPlayer* LP = GetLocalPlayer();
	if (!UISettings || !UISettings->TransitionWidgetClass || !LP || !LP->GetGameInstance() || !LP->ViewportClient)
	{
		return nullptr;
	}
	
	TransitionWidget = CreateWidget<UTransitionWidget>(LP->GetGameInstance(), UISettings->TransitionWidgetClass);
	if (TransitionWidget)
	{
		LP->ViewportClient->AddViewportWidgetContent(TransitionWidget->TakeWidget(), 999);
	}

	return TransitionWidget;
}

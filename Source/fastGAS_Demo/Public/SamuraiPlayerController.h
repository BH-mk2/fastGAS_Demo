// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "GameplayTagContainer.h"
#include "GenericTeamAgentInterface.h"
#include "SamuraiPlayerController.generated.h"

class ASamuraiCharacter;
class UInputMappingContext;
class UInputAction;
class UUserWidget;
class UPlayerCombatComponent;

/**
 * 
 */
UCLASS()
class FASTGAS_DEMO_API ASamuraiPlayerController : public APlayerController, public IGenericTeamAgentInterface
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	virtual void PlayerTick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category="Input")
	void SetPlayerInputEnabled(bool bEnabled = false);

	virtual FGenericTeamId GetGenericTeamId() const override {
		return FGenericTeamId(0); 
	}

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	bool bAutoInputDisableOnBeginPlay = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputMappingContext> DefaultIMC;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	float EnterLookSwitchInput = 0.6f;
	float ExitLookSwitchInput = 0.2f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> AttackAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> LockAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	float TurnAroundSpeedForLockon = 10.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> DodgeAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> GuardAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "HUD")
	TSubclassOf<UUserWidget> MainHUDClass;

private:
	UPROPERTY()
	TObjectPtr<ASamuraiCharacter> ControlledCharacter;

	TObjectPtr<UPlayerCombatComponent> PlayerCombatComp;

	void Input_Move(const FInputActionValue& Value);
	void Input_MoveEnd(const FInputActionValue& Value);
	void Input_Look(const FInputActionValue& Value);
	void Input_Attack(const FInputActionValue& Value);
	void Input_Lock(const FInputActionValue& Value);
	void Input_DodgeStarted(const FInputActionValue& Value);
	void Input_DodgeTriggered(const FInputActionValue& Value);
	void Input_DodgeReleased(const FInputActionValue& Value);
	void Input_Guard(const FInputActionValue& Value);

	UFUNCTION()
	void OnDodgeTagChanged(FGameplayTag Tag, int32 NewCount);
	FDelegateHandle HandleForOnDodgeTagChanged;

	UFUNCTION()
	void OnDeadTagChanged(FGameplayTag Tag, int32 NewCount);
	FDelegateHandle HandleForOnDeadTagChanged;
	void ExecutePlayerRespawn();

	UUserWidget* MainHUD;

	bool bLookSwitchInput = false;
};

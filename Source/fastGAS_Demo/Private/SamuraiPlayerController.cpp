// Fill out your copyright notice in the Description page of Project Settings.


#include "SamuraiPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"

#include "SamuraiCharacter.h"
#include "CombatGameplayTags.h"
#include "PlayerCombatComponent.h"

void ASamuraiPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if(bAutoInputDisableOnBeginPlay)
		SetPlayerInputEnabled(false);
	else
		SetPlayerInputEnabled(true);

	if (PlayerCameraManager)
	{
		PlayerCameraManager->ViewPitchMin = -45.0f;
		PlayerCameraManager->ViewPitchMax = 30.0f;
	}
}

void ASamuraiPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (!EnhancedInputComponent)
		return;

	if (MoveAction)
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ASamuraiPlayerController::Input_Move);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &ASamuraiPlayerController::Input_MoveEnd);
	}

	if (LookAction)
	{
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ASamuraiPlayerController::Input_Look);
	}

	if (AttackAction)
	{
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &ASamuraiPlayerController::Input_Attack);
	}

	if (LockAction)
	{
		EnhancedInputComponent->BindAction(LockAction, ETriggerEvent::Triggered, this, &ASamuraiPlayerController::Input_Lock);
	}

	if (DodgeAction)
	{
		EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Started, this, &ASamuraiPlayerController::Input_DodgeStarted);
		EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Triggered, this, &ASamuraiPlayerController::Input_DodgeTriggered);
		EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Completed, this, &ASamuraiPlayerController::Input_DodgeReleased);
		EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Canceled, this, &ASamuraiPlayerController::Input_DodgeReleased);
	}

	if (GuardAction)
	{
		EnhancedInputComponent->BindAction(GuardAction, ETriggerEvent::Triggered, this, &ASamuraiPlayerController::Input_Guard);
	}
}

void ASamuraiPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	ControlledCharacter = Cast<ASamuraiCharacter>(InPawn);

	if (!ControlledCharacter)
	{
		return;
	}

	PlayerCombatComp = ControlledCharacter->FindComponentByClass<UPlayerCombatComponent>();

	auto ASC = ControlledCharacter->GetAbilitySystemComponent();
	HandleForOnDodgeTagChanged = ASC->RegisterGameplayTagEvent(CombatGameplayTags::CGTAG_STATE_Action_Dodge)
		.AddUObject(this, &ASamuraiPlayerController::OnDodgeTagChanged);

	HandleForOnDeadTagChanged = ASC->RegisterGameplayTagEvent(CombatGameplayTags::CGTAG_STATE_Dead)
		.AddUObject(this, &ASamuraiPlayerController::OnDeadTagChanged);

	if (MainHUDClass)
	{
		MainHUD = CreateWidget<UUserWidget>(GetWorld(), MainHUDClass, TEXT("MainHUD"));
		if (!MainHUD)
			return;

		MainHUD->AddToViewport();
	}
}

void ASamuraiPlayerController::OnUnPossess()
{
	Super::OnUnPossess();

	auto ASC = ControlledCharacter->GetAbilitySystemComponent();
	ASC->UnregisterGameplayTagEvent(HandleForOnDodgeTagChanged, CombatGameplayTags::CGTAG_STATE_Action_Dodge);
	HandleForOnDodgeTagChanged.Reset();
	ASC->UnregisterGameplayTagEvent(HandleForOnDeadTagChanged, CombatGameplayTags::CGTAG_STATE_Dead);
	HandleForOnDeadTagChanged.Reset();

	PlayerCombatComp = nullptr;
	ControlledCharacter = nullptr;
}

void ASamuraiPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	// カメラの向きをターゲットの方向に向ける
	ASamuraiCharacter* Samurai = Cast<ASamuraiCharacter>(GetPawn());
	if (!Samurai) return;

	if (AActor* Target = Samurai->GetLockedOnTarget())
	{
		const FVector CameraLocation = PlayerCameraManager->GetCameraLocation();
		const FVector TargetLocation = Target->GetActorLocation();

		const FRotator CurrentRot = GetControlRotation();
		const FRotator TargetRot = (TargetLocation - CameraLocation).Rotation();
		FRotator NewRot = FMath::RInterpTo(CurrentRot,TargetRot,DeltaTime, TurnAroundSpeedForLockon);

		SetControlRotation(NewRot);
	}
}

void ASamuraiPlayerController::SetPlayerInputEnabled(bool bEnabled)
{
	ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (!LocalPlayer)return;

	UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (!Subsystem || !DefaultIMC) return;

	if (bEnabled)
	{
		Subsystem->AddMappingContext(DefaultIMC, 0);
		UE_LOG(LogTemp, Log, TEXT("[Input] DefaultIMC Added (Input Enabled)"));
	}
	else
	{
		Subsystem->RemoveMappingContext(DefaultIMC);
		UE_LOG(LogTemp, Log, TEXT("[Input] DefaultIMC Removed (Input Disabled)"));
	}
}

void ASamuraiPlayerController::Input_Move(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();

	if (!ControlledCharacter)return;

	const FRotator CameraRotation = GetControlRotation();
	const FRotator YawRotation(0.0f, CameraRotation.Yaw, 0.0f);

	const FVector ForwardVec = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightVec = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	const FVector DesiredDirection = (ForwardVec * MovementVector.Y + RightVec * MovementVector.X).GetSafeNormal();
	ControlledCharacter->AddMovementInput(DesiredDirection, 1.0f);
}

void ASamuraiPlayerController::Input_MoveEnd(const FInputActionValue& Value)
{
	if (!ControlledCharacter)return;

	ControlledCharacter->AddMovementInput(FVector::ZeroVector, 0.0f);
}

void ASamuraiPlayerController::Input_Look(const FInputActionValue& Value)
{
	const FVector2D LookAxisVector = Value.Get<FVector2D>();

	const bool bOldLookSwitchInput = bLookSwitchInput;
	if (LookAxisVector.IsNearlyZero())
	{
		bLookSwitchInput = false;
	}
	else
	{
		float InputLength = LookAxisVector.Length();
		if (!bLookSwitchInput)
		{
			if (InputLength >= EnterLookSwitchInput)
			{
				bLookSwitchInput = true;
			}
		}
		else
		{
			if (InputLength <= ExitLookSwitchInput)
			{
				bLookSwitchInput = false;
			}
		}
	}

	const bool bNewSwitchInput = (bOldLookSwitchInput == false) && (bLookSwitchInput == true);

	if (ControlledCharacter && ControlledCharacter->GetLockedOnTarget() && bNewSwitchInput)
	{
		PlayerCombatComp->SwitchLockOnTarget(LookAxisVector.X, LookAxisVector.Y);
	}
	else
	{
		AddYawInput(LookAxisVector.X);
		AddPitchInput(LookAxisVector.Y);
	}
}

void ASamuraiPlayerController::Input_Attack(const FInputActionValue& Value)
{
	const bool bIsAttack = Value.Get<bool>();

	if (!ControlledCharacter)
		return;

	ControlledCharacter->ExecAttack();
}

void ASamuraiPlayerController::Input_Lock(const FInputActionValue& Value)
{
	const bool bIsPush = Value.Get<bool>();
	if (!bIsPush)
		return;

	if (!ControlledCharacter)
		return;

	if (!PlayerCombatComp)
		return;

	PlayerCombatComp->ToggleLockOnTarget();
}

void ASamuraiPlayerController::Input_DodgeStarted(const FInputActionValue& Value)
{
	if (!ControlledCharacter)
		return;
	ControlledCharacter->ExecDodge();
}

void ASamuraiPlayerController::Input_DodgeTriggered(const FInputActionValue& Value)
{
	UEnhancedPlayerInput* EPI = Cast<UEnhancedPlayerInput>(PlayerInput);
	if (!EPI)
		return;

	const FVector2D MoveInput = EPI->GetActionValue(MoveAction).Get<FVector2D>();
	if (MoveInput.IsNearlyZero())
		return;

	ControlledCharacter->HoldSprintInput();
}

void ASamuraiPlayerController::Input_DodgeReleased(const FInputActionValue& Value)
{
	ControlledCharacter->ReleaseSprintInput();
}

void ASamuraiPlayerController::OnDodgeTagChanged(FGameplayTag Tag, int32 NewCount)
{
	bool bIsAdded = (NewCount > 0);

	if (bIsAdded)
	{
		return;
	}
}

void ASamuraiPlayerController::OnDeadTagChanged(FGameplayTag Tag, int32 NewCount)
{
	bool bIsAdded = (NewCount > 0);

	if (bIsAdded)
	{
		FTimerHandle RespawnTimerHandle;
		GetWorldTimerManager().SetTimer(
			RespawnTimerHandle,
			this,
			&ASamuraiPlayerController::ExecutePlayerRespawn,
			2.5f,
			false
		);
	}
}

void ASamuraiPlayerController::ExecutePlayerRespawn()
{
	if (!ControlledCharacter)
		return;

	ControlledCharacter->RespawnAtCheckpoint();
}

void ASamuraiPlayerController::Input_Guard(const FInputActionValue& Value)
{
	const bool bIsPush = Value.Get<bool>();

	if (bIsPush)
	{
		ControlledCharacter->StartGuard();
		return;
	}
	else
	{
		ControlledCharacter->StopGuard();
		return;
	}
}

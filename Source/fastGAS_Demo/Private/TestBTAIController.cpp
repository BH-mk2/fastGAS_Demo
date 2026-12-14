// Fill out your copyright notice in the Description page of Project Settings.


#include "TestBTAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Perception/AIPerceptionComponent.h"

#include "CombatGameplayTags.h"
#include "SamuraiCharacter.h"

ATestBTAIController::ATestBTAIController()
{
	AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
	SetPerceptionComponent(*AIPerception);

	SetGenericTeamId(FGenericTeamId(1));
}

void ATestBTAIController::BeginPlay()
{
	Super::BeginPlay();
	if (auto Perception = GetPerceptionComponent())
	{
		Perception->OnTargetPerceptionUpdated.AddDynamic(this, &ATestBTAIController::HandleTargetPerceptionUpdated);
		Perception->OnTargetPerceptionForgotten.AddDynamic(this, &ATestBTAIController::HandleTargetPerceptionForgotten);
	}
}

void ATestBTAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (BehaviorTreeAsset)
	{
		RunBehaviorTree(BehaviorTreeAsset);
	}

	if (UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(InPawn))
	{
		ASC->RegisterGameplayTagEvent(CancellableAttackTag)
			.AddWeakLambda(this, [this](const FGameplayTag Tag, int32 NewCount)
				{
					if (UBlackboardComponent* BB = GetBlackboardComponent())
					{
						BB->SetValueAsBool(IsCancellableAttackName, NewCount > 0);
					}
				});
		ASC->RegisterGameplayTagEvent(CombatGameplayTags::CGTAG_STATE_Action_Attack)
			.AddWeakLambda(this, [this](const FGameplayTag Tag, int32 NewCount)
				{
					if (UBlackboardComponent* BB = GetBlackboardComponent())
					{
						BB->SetValueAsBool(IsAttackingName, NewCount > 0);
					}
				});
	}
}

void ATestBTAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	/*
	if (ASamuraiCharacter* Samurai = Cast<ASamuraiCharacter>(GetPawn()))
	{
		if (auto Target = Samurai->GetLockedOnTarget())
		{
			const FVector Direction = Target->GetActorLocation() - Samurai->GetActorLocation();
			Samurai->SetDesiredMoveDirection(Direction);
		}
	}
	//*/
}

void ATestBTAIController::HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (Stimulus.WasSuccessfullySensed())
	{
		if (UBlackboardComponent* BB = GetBlackboardComponent())
		{
			BB->SetValueAsObject(TEXT("TargetActor"), Actor);
		}

		if (ASamuraiCharacter* Samurai = Cast<ASamuraiCharacter>(GetPawn()))
		{
			Samurai->SetLockOnTarget(Actor);
		}
	}
}

void ATestBTAIController::HandleTargetPerceptionForgotten(AActor* Actor)
{
	UBlackboardComponent* BB = GetBlackboardComponent();
	if (!BB)
		return;

	if (BB->GetValueAsObject(TEXT("TargetActor")) == Actor)
	{
		BB->ClearValue(TEXT("TargetActor"));
		if (ASamuraiCharacter* Samurai = Cast<ASamuraiCharacter>(GetPawn()))
		{
			Samurai->LockOff();
		}
	}
}

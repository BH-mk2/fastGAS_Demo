// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_CheckTargetAttacking.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"

UBTService_CheckTargetAttacking::UBTService_CheckTargetAttacking()
{
	NodeName = TEXT("Check Target Attacking");

	Interval = 0.05f;
	RandomDeviation = 0.0f;

	TargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_CheckTargetAttacking, TargetActorKey), AActor::StaticClass());
	IsTargetAttackingKey.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_CheckTargetAttacking, IsTargetAttackingKey));
}

void UBTService_CheckTargetAttacking::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);

	if (UBlackboardData* BBAsset = GetBlackboardAsset())
	{
		TargetActorKey.ResolveSelectedKey(*BBAsset);
		IsTargetAttackingKey.ResolveSelectedKey(*BBAsset);
	}
}

void UBTService_CheckTargetAttacking::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB)
		return;

	AActor* TargetActor = Cast<AActor>(BB->GetValueAsObject(TargetActorKey.SelectedKeyName));

	bool bIsAttacking = false;
	if (TargetActor && AttackStateTag.IsValid())
	{
		if (UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(TargetActor))
		{
			bIsAttacking = TargetASC->HasMatchingGameplayTag(AttackStateTag);
		}
	}

	BB->SetValueAsBool(IsTargetAttackingKey.SelectedKeyName, bIsAttacking);
}

// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_AddIntKey.h"

#include "BehaviorTree/BlackboardComponent.h"

UBTTask_AddIntKey::UBTTask_AddIntKey()
{
	NodeName = TEXT("Add Int Key");
	BlackboardKey.AddIntFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_AddIntKey, BlackboardKey));
}

EBTNodeResult::Type UBTTask_AddIntKey::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (auto BBComp = OwnerComp.GetBlackboardComponent())
	{
		const int CurrentValue = BBComp->GetValueAsInt(BlackboardKey.SelectedKeyName);
		BBComp->SetValueAsInt(BlackboardKey.SelectedKeyName, CurrentValue + DeltaValue);

		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::Failed;
}

#include "BTTask_AddIntKey.h"

#include "BehaviorTree/BlackboardComponent.h"

UBTTask_AddIntKey::UBTTask_AddIntKey()
{
	NodeName = TEXT("Add Int Key");
	BlackboardKey.AddIntFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_AddIntKey, BlackboardKey));
}

EBTNodeResult::Type UBTTask_AddIntKey::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	auto BBComp = OwnerComp.GetBlackboardComponent();
	if (!BBComp)
		return EBTNodeResult::Failed;

	const int CurrentValue = BBComp->GetValueAsInt(BlackboardKey.SelectedKeyName);
	BBComp->SetValueAsInt(BlackboardKey.SelectedKeyName, CurrentValue + DeltaValue);

	return EBTNodeResult::Succeeded;
}

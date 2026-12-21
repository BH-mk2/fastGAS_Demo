#include "BTTask_ActivateAbilityByTag.h"

#include "AIController.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"

#include "SamuraiCharacter.h"

UBTTask_ActivateAbilityByTag::UBTTask_ActivateAbilityByTag()
{
	NodeName = TEXT("Activate Ability By Tag");
	INIT_TASK_NODE_NOTIFY_FLAGS();
}

EBTNodeResult::Type UBTTask_ActivateAbilityByTag::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AICon = OwnerComp.GetAIOwner();
	APawn* Pawn = AICon ? AICon->GetPawn() : nullptr;
	UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Pawn);

	if (!ASC || !AbilityTag.IsValid())
		return EBTNodeResult::Failed;

	ASamuraiCharacter* Samurai = Cast<ASamuraiCharacter>(Pawn);
	if (!Samurai)
		return EBTNodeResult::Failed;

	Samurai->TriggerAction(AbilityTag, FollowUpEventTag);
	if (!Samurai->IsAbilityActiveByTag(AbilityTag))
		return EBTNodeResult::Failed;

	return EBTNodeResult::InProgress;
}

void UBTTask_ActivateAbilityByTag::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	AAIController* AICon = OwnerComp.GetAIOwner();
	APawn* Pawn = AICon ? AICon->GetPawn() : nullptr;
	UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Pawn);

	if (ASC && AbilityTag.IsValid())
	{
		if (ASamuraiCharacter* Samurai = Cast<ASamuraiCharacter>(Pawn))
		{
			Samurai->ReleaseAction(AbilityTag, ReleaseEventTag);
		}
	}
}

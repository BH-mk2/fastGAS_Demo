#include "BTDecorator_ReserveAttackToken.h"
#include "AIController.h"

#include "CombatTokenSubsystem.h"

UBTDecorator_ReserveAttackToken::UBTDecorator_ReserveAttackToken()
{
	NodeName = TEXT("Reserve Attack Token");
	bNotifyDeactivation = true;
}

bool UBTDecorator_ReserveAttackToken::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	AAIController* AICon = OwnerComp.GetAIOwner();
	APawn* Pawn = AICon ? AICon->GetPawn() : nullptr;
	UWorld* World = GetWorld();

	if (!Pawn || !World)
		return false;

	UCombatTokenSubsystem* TokenSys = World->GetSubsystem<UCombatTokenSubsystem>();
	if (!TokenSys)
		return false;

	return TokenSys->TryAcquireToken(Pawn);
}

void UBTDecorator_ReserveAttackToken::OnNodeDeactivation(FBehaviorTreeSearchData& SearchData, EBTNodeResult::Type NodeResult)
{
	Super::OnNodeDeactivation(SearchData, NodeResult);

	AAIController* AICon = SearchData.OwnerComp.GetAIOwner();
	APawn* Pawn = AICon ? AICon->GetPawn() : nullptr;
	UWorld* World = GetWorld();

	if (!Pawn || !World)
		return;

	UCombatTokenSubsystem* TokenSys = World->GetSubsystem<UCombatTokenSubsystem>();
	if (!TokenSys)
		return;

	TokenSys->ReleaseToken(Pawn);
}

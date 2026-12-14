// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/EnvQueryTest_InThreat.h"

#include "EnvironmentQuery/Items/EnvQueryItemType_VectorBase.h"

#include "Combat/CombatThreatSubsystem.h"

UEnvQueryTest_InThreat::UEnvQueryTest_InThreat()
{
	Cost = EEnvTestCost::Low;
	ValidItemType = UEnvQueryItemType_VectorBase::StaticClass();
	SetWorkOnFloatValues(false);
}

void UEnvQueryTest_InThreat::RunTest(FEnvQueryInstance& QueryInstance) const
{
	AActor* Querier = Cast<AActor>(QueryInstance.Owner.Get());
	if (!Querier)
		return;

	UWorld* World = Querier->GetWorld();
	if (!World)
		return;

	UCombatThreatSubsystem* CombatThreatSub = World->GetSubsystem<UCombatThreatSubsystem>();
	if (!CombatThreatSub)
		return;

	BoolValue.BindData(Querier, QueryInstance.QueryID);
	const bool bWantsInThreat = BoolValue.GetValue();

	for (FEnvQueryInstance::ItemIterator It(this, QueryInstance); It; ++It)
	{
		auto Location = GetItemLocation(QueryInstance, It.GetIndex());
		TArray<FCombatThreatShape> HitThreats;
		CombatThreatSub->QueryThreatAtLocation(Querier, Location, HitThreats);

		bool bInThreat = HitThreats.Num() > 0;
		It.SetScore(TestPurpose, FilterType, bInThreat, bWantsInThreat);
	}
}

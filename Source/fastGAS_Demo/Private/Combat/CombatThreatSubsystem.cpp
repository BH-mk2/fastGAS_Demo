// Fill out your copyright notice in the Description page of Project Settings.


#include "Combat/CombatThreatSubsystem.h"

UCombatThreatSubsystem::UCombatThreatSubsystem()
{
}

int32 UCombatThreatSubsystem::RegisterThreat(const FCombatThreatShape Shape)
{
	int32 Id = IdCounter;

	Shapes.Add(Id, Shape);

	return Id;
}

void UCombatThreatSubsystem::UnregisterThreat(int32 Id)
{
	FCombatThreatShape* Shape = Shapes.Find(Id);
	if (!Shape)
		return;

	Shapes.Remove(Id);
}

void UCombatThreatSubsystem::QueryThreatAtLocation(const AActor* Querier, const FVector& CurrentLocation, TArray<FCombatThreatShape>& OutThreats)
{
	for (auto It = Shapes.CreateConstIterator(); It;++It)
	{
		int32 Id = It.Key();
		const FCombatThreatShape& Shape = It.Value();

		auto Instigator = Shape.Instigator;
		if (!Instigator.IsValid())
			continue;

		if (Instigator == Querier)
			continue;

		const FVector LocalPosition = Shape.Transform.InverseTransformPosition(CurrentLocation);
		const FBox Box = FBox(-Shape.Extent, Shape.Extent);
		if (Box.IsInsideOrOn(LocalPosition))
		{
			OutThreats.Add(Shape);
		}
	}
}

void UCombatThreatSubsystem::UpdateThreatTransform(int32 Id, const FTransform& NewTransform)
{
	auto Shape = Shapes.Find(Id);
	if (!Shape)
		return;

	Shape->Transform = NewTransform;
}

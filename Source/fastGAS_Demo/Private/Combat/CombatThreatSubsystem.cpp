#include "Combat/CombatThreatSubsystem.h"

#if ENABLE_DRAW_DEBUG
#include "HAL/IConsoleManager.h"

static TAutoConsoleVariable<bool> CVarCombatDebugDrawThreat(
	TEXT("combat.DebugDrawThreat"),
	false,
	TEXT("Draw debug shapes for CombatThreatSubsystem queries."),
	ECVF_Default
);
#endif

UCombatThreatSubsystem::UCombatThreatSubsystem()
{
}

int32 UCombatThreatSubsystem::RegisterThreat(const FCombatThreatShape Shape)
{
	int32 Id = IdCounter++;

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

#if ENABLE_DRAW_DEBUG
		if (CVarCombatDebugDrawThreat.GetValueOnGameThread())
		{
			DrawDebugBox(
				GetWorld(),
				Shape.Transform.GetLocation(),
				Shape.Extent,
				Shape.Transform.GetRotation(),
				FColor(255, 0, 0, 125),
				false,
				0.1f
			);
			DrawDebugSphere(
				GetWorld(),
				CurrentLocation,
				10.0f,
				1,
				FColor::White,
				false,
				0.1f
			);
		}
#endif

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

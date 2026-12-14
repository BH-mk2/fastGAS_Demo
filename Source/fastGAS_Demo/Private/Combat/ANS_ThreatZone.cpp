// Fill out your copyright notice in the Description page of Project Settings.


#include "Combat/ANS_ThreatZone.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/Character.h"
#include "Components/CapsuleComponent.h"

#include "Combat/CombatThreatSubsystem.h"


static FTransform CalcTransform(AActor* Owner, UWorld* World, USkeletalMeshComponent* MeshComp, const FVector& LocalOffset)
{
	FTransform BaseTransform = Owner->GetActorTransform();
	if (const ACharacter* Character = Cast<ACharacter>(Owner))
	{
		if (auto Capsule = Character->GetCapsuleComponent())
		{
			BaseTransform.AddToTranslation(FVector(0.0f, 0.0f, -Capsule->GetScaledCapsuleHalfHeight()));
		}
	}
	FTransform Transform = Owner && World->IsGameWorld() ?
		BaseTransform
		: FTransform(FRotator(0.0f, 90.0f, 0.0f)) * MeshComp->GetComponentTransform();
	return FTransform(Transform.GetRotation(), Transform.TransformPosition(LocalOffset));
}

void UANS_ThreatZone::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	auto World = MeshComp->GetWorld();
	if (!World)
		return;

	auto Owner = MeshComp->GetOwner();

	const FTransform LatestTransform = CalcTransform(Owner, World, MeshComp, LocalOffset);

	if (World->IsGameWorld())
	{
		UCombatThreatSubsystem* CombatThreatSub = World->GetSubsystem<UCombatThreatSubsystem>();
		if (!CombatThreatSub)
			return;

		FCombatThreatShape CombatThreatShape;
		CombatThreatShape.Instigator = MeshComp->GetOwner();
		CombatThreatShape.Tag = ThreatTag;

		CombatThreatShape.Transform = LatestTransform;

		CombatThreatShape.Extent = Extent;
		ThreatIds.Add(MeshComp, CombatThreatSub->RegisterThreat(CombatThreatShape));
	}
	else
	{
#if ENABLE_DRAW_DEBUG
		auto Box = NewObject<UBoxComponent>(MeshComp->GetOwner());
		Box->SetBoxExtent(Extent);
		Box->SetWorldTransform(LatestTransform);
		if(bIsFollow)
			Box->AttachToComponent(MeshComp, FAttachmentTransformRules::KeepWorldTransform);
		Box->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Box->RegisterComponent();
		DebugBoxes.Add(MeshComp, Box);
#endif
	}
}

void UANS_ThreatZone::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	auto World = MeshComp->GetWorld();
	if (!World)
		return;

	auto Owner = MeshComp->GetOwner();

	const FTransform LatestTransform = CalcTransform(Owner, World, MeshComp, LocalOffset);

	/*
#if ENABLE_DRAW_DEBUG
	DrawDebugBox(
		World,
		LatestTransform.GetLocation(),
		Extent,
		LatestTransform.GetRotation(),
		FColor::Green,
		false,
		-1.0f
	);
#endif
	//*/

	if (World->IsGameWorld())
	{
		if (bIsFollow)
		{
			UCombatThreatSubsystem* CombatThreatSub = World->GetSubsystem<UCombatThreatSubsystem>();
			if (!CombatThreatSub)
				return;

			auto ThreatId = ThreatIds.Find(MeshComp);
			if (!ThreatId)
				return;

			CombatThreatSub->UpdateThreatTransform(*ThreatId, LatestTransform);
		}
	}
}

void UANS_ThreatZone::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	if (!MeshComp)
		return;

#if ENABLE_DRAW_DEBUG
	if (auto DebugBox = DebugBoxes.Find(MeshComp); DebugBox && DebugBox->IsValid())
	{
		(*DebugBox)->DestroyComponent();
		DebugBoxes.Remove(MeshComp);
	}
#endif

	auto World = MeshComp->GetWorld();
	if (!World)
		return;

	if (!World->IsGameWorld())
		return;

	UCombatThreatSubsystem* CombatThreatSub = World->GetSubsystem<UCombatThreatSubsystem>();
	if (!CombatThreatSub)
		return;

	auto ThreatId = ThreatIds.Find(MeshComp);
	if (!ThreatId)
		return;

	CombatThreatSub->UnregisterThreat(*ThreatId);

	ThreatIds.Remove(MeshComp);
}

// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatTokenSubsystem.h"

bool UCombatTokenSubsystem::TryAcquireToken(AActor* Attacker)
{
	const UWorld* World = GetWorld();
	if (!Attacker || !World)
		return false;

	const double Now = World->GetTimeSeconds();

	for (auto It = ActiveAttackers.CreateIterator(); It; ++It)
	{
		if (!It->IsValid())
			It.RemoveCurrent();
	}
	for (auto It = CooldownEndTimes.CreateIterator(); It; ++It)
	{
		if (!It.Key().IsValid() || Now >= It.Value())
		{
			It.RemoveCurrent();
		}
	}

	if (ActiveAttackers.Contains(Attacker))
	{
		return true;
	}

	if ((World->GetTimeSeconds() - LastReleaseTime) < GlobalAtatckCooldown)
	{
		return false;
	}

	if (const double* EndTime = CooldownEndTimes.Find(Attacker))
	{
		if (Now < *EndTime)
		{
			return false;
		}
	}

	if (ActiveAttackers.Num() < MaxConcurrentAttackers)
	{
		ActiveAttackers.Add(Attacker);
		return true;
	}

	return false;
}

void UCombatTokenSubsystem::ReleaseToken(AActor* Attacker)
{
	if (Attacker)
	{
		ActiveAttackers.Remove(Attacker);

		if (const UWorld* World = GetWorld())
		{
			const double Now = World->GetTimeSeconds();
			LastReleaseTime = Now;
			CooldownEndTimes.Add(Attacker, Now + IndividualAttackCooldown);
		}
	}
}

bool UCombatTokenSubsystem::HasToken(const AActor* Attacker) const
{
	return Attacker && ActiveAttackers.Contains(Attacker);
}

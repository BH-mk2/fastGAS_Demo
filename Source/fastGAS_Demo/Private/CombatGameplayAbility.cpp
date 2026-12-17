#include "CombatGameplayAbility.h"

ACombatCharacterBase* UCombatGameplayAbility::GetCombatCharacter()
{
	if (!CurrentActorInfo)
		return nullptr;

	auto ret = Cast<ACombatCharacterBase>(CurrentActorInfo->AvatarActor);
	return ret;
}

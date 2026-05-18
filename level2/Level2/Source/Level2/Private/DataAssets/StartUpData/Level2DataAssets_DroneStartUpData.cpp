#include "DataAssets/StartUpData/Level2DataAssets_DroneStartUpData.h"

#include "AbilitySystem/AbilitySystem/Level2GameplayAbility.h"
#include "AbilitySystem/Level2AbilitySystemComponent.h"

void ULevel2DataAssets_DroneStartUpData::GiveToAbilitySystemComponent(ULevel2AbilitySystemComponent* InASCToGive, int32 ApplyLevel)
{
	Super::GiveToAbilitySystemComponent(InASCToGive, ApplyLevel);

	if (!InASCToGive)
	{
		return;
	}

	GrantAbilities(DroneStartUpAbilitySets, InASCToGive, ApplyLevel);
}

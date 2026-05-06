// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/StartUpData/Level2DataAssets_EnemyStartUpDat.h"
#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include "AbilitySystem/AbilitySystem/Level2GameplayAbility.h"

void ULevel2DataAssets_EnemyStartUpDat::GiveToAbilitySystemComponent(ULevel2AbilitySystemComponent* InASCToGive, int32 ApplyLevel)
{
	Super::GiveToAbilitySystemComponent(InASCToGive, ApplyLevel);

	if (!InASCToGive)
	{
		return;
	}

	GrantAbilities(EnemyStartUpAbilitySets, InASCToGive, ApplyLevel);
}



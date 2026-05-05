// Fill out your copyright notice in the Description page of Project Settings.

#include "Level2Types/Level2StryctTypes.h"
#include "AbilitySystem/AbilitySystem/Level2HeroGameplayAbility.h"

bool FLevel2AbilitySet::IsValid() const
{
	return InputTag.IsValid() && AbilityToGrant != nullptr;
}

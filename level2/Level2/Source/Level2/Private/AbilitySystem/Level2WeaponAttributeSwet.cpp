// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Level2WeaponAttributeSwet.h"
#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include "Level2GameplayTags.h"
#include "Weapon/Level2Weapon.h"
#include "Character/Level2BasicFighter.h"

void ULevel2WeaponAttributeSwet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	float CurrentAmmoValue = GetCurrentAmmon();
	float CurrentReadyAmmunitionValue = GetReadyAmmunition();
	float CurrentNewAmmonValue = GetNewammon();
	
	ALevel2Weapon* WeaponActor = Cast<ALevel2Weapon>(GetOwningActor());
	
	if (!WeaponActor)
	{
		return;
	}

	ALevel2BasicFighter* OwningActor = WeaponActor->GetWeaponOwnerCharacter();
	if (!OwningActor)
	{
		return;
	}

	if (CurrentNewAmmonValue > 0.f) {
		if (CurrentNewAmmonValue <= CurrentReadyAmmunitionValue || CurrentReadyAmmunitionValue + CurrentAmmoValue >= CurrentNewAmmonValue)
		{
			float ShouldReduceAmmon = CurrentNewAmmonValue - CurrentAmmoValue;
			SetCurrentAmmon(CurrentNewAmmonValue);
			SetReadyAmmunition(CurrentReadyAmmunitionValue - ShouldReduceAmmon);
			SetNewammon(0.f);
		}
		else
		{
			SetCurrentAmmon(CurrentAmmoValue + CurrentReadyAmmunitionValue);
			SetReadyAmmunition(0.f);
			SetNewammon(0.f);
		}
		CurrentAmmoValue = GetCurrentAmmon();
	}

	if (CurrentAmmoValue <= 0.f)
	{
		OwningActor->AddGameplayTagToActorIfNone(Level2GameplayTags::Player_Status_EmptyAmmo);
	}
	else
	{
		OwningActor->RemoveGameplayTagFromActorIfFound(Level2GameplayTags::Player_Status_EmptyAmmo);
	}

	if (CurrentReadyAmmunitionValue <= 0.f)
	{
		OwningActor->AddGameplayTagToActorIfNone(Level2GameplayTags::Player_Status_EmptyAmmunition);
	}
	else
	{
		OwningActor->RemoveGameplayTagFromActorIfFound(Level2GameplayTags::Player_Status_EmptyAmmunition);
	}

}

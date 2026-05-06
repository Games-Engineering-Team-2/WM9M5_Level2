// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Level2AttributeSet.h"
#include "Character/Level2BasicFighter.h"
#include "Level2GameplayTags.h"

void ULevel2AttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	 float CurrentAmmoValue = GetWeaponOneCurrentAmmon();
	const float CurrentHealthValue = GetCurrentHealth();
	const float CurrentDamageValue = GetDamageTaken();
	const float CurrentWeaponOneAmmonValue = GetWeaponOneCurrentAmmon();
	const float CurrentWeaponOneLoadAmmunitionValue = GetWeaponOneLoadAmmunition();
	const float CurrentWeaponOneReadyAmmonValue = GetWeaponOneNewAmmon();

	ALevel2BasicFighter* OwningActor = Cast<ALevel2BasicFighter>(GetOwningActor());

	if (CurrentWeaponOneReadyAmmonValue > 0.f) {
		if (CurrentWeaponOneReadyAmmonValue <= CurrentWeaponOneLoadAmmunitionValue|| CurrentWeaponOneLoadAmmunitionValue + CurrentWeaponOneAmmonValue>= CurrentWeaponOneReadyAmmonValue)
		{
			float ShouldReduceAmmon = CurrentWeaponOneReadyAmmonValue - CurrentWeaponOneAmmonValue;
			SetWeaponOneCurrentAmmon(CurrentWeaponOneReadyAmmonValue);
			SetWeaponOneLoadAmmunition(CurrentWeaponOneLoadAmmunitionValue - ShouldReduceAmmon);
			SetWeaponOneNewAmmon(0.f);
		}
		else
		{
			SetWeaponOneCurrentAmmon(CurrentWeaponOneAmmonValue + CurrentWeaponOneLoadAmmunitionValue);
			SetWeaponOneLoadAmmunition(0.f);
			SetWeaponOneNewAmmon(0.f);
		}
		CurrentAmmoValue = GetWeaponOneCurrentAmmon();
	}
	


	if (CurrentDamageValue > 0.f)
	{
		SetDamageTaken(0.f);
		SetCurrentHealth(CurrentHealthValue - CurrentDamageValue);
		if (CurrentHealthValue <= 0.f) {
			UE_LOG(LogTemp, Warning, TEXT("Enemy Dead"));
		}
	}
	if (!OwningActor)
	{
		return;
	}

	if (CurrentAmmoValue <= 0.f)
	{
		OwningActor->AddGameplayTagToActorIfNone(Level2GameplayTags::Player_Status_EmptyAmmo);
	}
	else
	{
		OwningActor->RemoveGameplayTagFromActorIfFound(Level2GameplayTags::Player_Status_EmptyAmmo);
	}
	
	if (CurrentWeaponOneLoadAmmunitionValue <= 0.f)
	{
		OwningActor->AddGameplayTagToActorIfNone(Level2GameplayTags::Player_Status_EmptyAmmunition);
	}
	else
	{
		OwningActor->RemoveGameplayTagFromActorIfFound(Level2GameplayTags::Player_Status_EmptyAmmunition);
	}
	
	
}

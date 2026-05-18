// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AbilitySystem/Level2HeroGameplayAbility.h"
#include "AbilitySystem/Level2AttributeSet.h"
#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include "Character/Level2DroneCharacter.h"
#include "Character/Level2HeroCharacter.h"
#include "EngineUtils.h"
#include "Weapon/Level2HeroWeapon.h"
ALevel2HeroCharacter* ULevel2HeroGameplayAbility::GetHeroCharacterFromActorInfo()
{
	if (!CachedLevel2HeroCharacter.IsValid()) {
		CachedLevel2HeroCharacter = Cast<ALevel2HeroCharacter>(CurrentActorInfo->AvatarActor);
	}
	return CachedLevel2HeroCharacter.IsValid() ? CachedLevel2HeroCharacter.Get() : nullptr;
}

ALevel2DroneCharacter* ULevel2HeroGameplayAbility::GetDroneCharacterFromActorInfo()
{
	if (CachedLevel2DroneCharacter.IsValid())
	{
		return CachedLevel2DroneCharacter.Get();
	}

	const UWorld* World = GetWorld();
	if (!World)
	{
		return nullptr;
	}

	for (TActorIterator<ALevel2DroneCharacter> It(World); It; ++It)
	{
		CachedLevel2DroneCharacter = *It;
		return CachedLevel2DroneCharacter.Get();
	}

	return nullptr;
}

APlayerController* ULevel2HeroGameplayAbility::GetHeroControllerFromActorInfo()
{
	if (!CachedLEvel2Controller.IsValid())
	{
		// 当前 AbilityActorInfo 里已经存了 PlayerController。
		CachedLEvel2Controller = Cast<APlayerController>(CurrentActorInfo->PlayerController);
	}

	return CachedLEvel2Controller.IsValid() ? CachedLEvel2Controller.Get() : nullptr;
}

ALevel2HeroWeapon* ULevel2HeroGameplayAbility::GetHeroCurrentWeaponFromActorInfo()
{
	return CachedCurrentWeapon.Get();
}

bool ULevel2HeroGameplayAbility::UpdateHeroCurrentWeapon(ALevel2HeroWeapon* heroweapon)
{
	CachedCurrentWeapon = Cast<ALevel2HeroWeapon>(heroweapon);
	return CachedCurrentWeapon.IsValid();
}

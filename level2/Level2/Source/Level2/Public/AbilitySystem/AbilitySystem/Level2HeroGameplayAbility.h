// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/AbilitySystem/Level2GameplayAbility.h"
#include "GameFramework/PlayerController.h"
#include "Level2HeroGameplayAbility.generated.h"
class ULevel2AbilitySystemComponent;
class ALevel2HeroCharacter;
class ALevel2HeroWeapon;
class ALevel2DroneCharacter;
/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2HeroGameplayAbility : public ULevel2GameplayAbility
{
	GENERATED_BODY()
	
	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	ALevel2HeroCharacter* GetHeroCharacterFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	ALevel2DroneCharacter* GetDroneCharacterFromActorInfo();

	
	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	APlayerController* GetHeroControllerFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	ALevel2HeroWeapon* GetHeroCurrentWeaponFromActorInfo();

	UFUNCTION(BlueprintCallable, Category = "Warrior|Ability")
	bool UpdateHeroCurrentWeapon(ALevel2HeroWeapon* heroweapon);
private:
	TWeakObjectPtr<ALevel2HeroCharacter> CachedLevel2HeroCharacter;
	TWeakObjectPtr<ALevel2DroneCharacter> CachedLevel2DroneCharacter;
	TWeakObjectPtr<APlayerController> CachedLEvel2Controller;
	TWeakObjectPtr<ALevel2HeroWeapon> CachedCurrentWeapon;
	
};

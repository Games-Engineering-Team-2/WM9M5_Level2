// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/AbilitySystem/Level2GameplayAbility.h"
#include "GameFramework/PlayerController.h"
#include "Level2HeroGameplayAbility.generated.h"
class ULevel2AbilitySystemComponent;
class ALevel2HeroCharacter;
class ALevel2HeroWeapon;
/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2HeroGameplayAbility : public ULevel2GameplayAbility
{
	GENERATED_BODY()
	// 取当前能力对应的主角角色对象。

	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	ALevel2HeroCharacter* GetHeroCharacterFromActorInfo();

	// 取当前能力对应的主角控制器。
	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	APlayerController* GetHeroControllerFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	ALevel2HeroWeapon* GetHeroCurrentWeaponFromActorInfo();

	UFUNCTION(BlueprintCallable, Category = "Warrior|Ability")
	bool UpdateHeroCurrentWeapon(ALevel2HeroWeapon* heroweapon);
private:
	TWeakObjectPtr<ALevel2HeroCharacter> CachedLevel2HeroCharacter;
	TWeakObjectPtr<APlayerController> CachedLEvel2Controller;
	TWeakObjectPtr<ALevel2HeroWeapon> CachedCurrentWeapon;
	
};

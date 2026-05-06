// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/AbilitySystem/Level2GameplayAbility.h"
#include "Level2EnemyGameplayAbility.generated.h"
class ALevel2EnemyCharacter;
/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2EnemyGameplayAbility : public ULevel2GameplayAbility
{
	GENERATED_BODY()
public:

	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	ALevel2EnemyCharacter* GetEnemyCharacterFromActorInfo();


	//UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	//APlayerController* GetHeroControllerFromActorInfo();

	//UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	//ALevel2HeroWeapon* GetHeroCurrentWeaponFromActorInfo();

	
private:
	TWeakObjectPtr<ALevel2EnemyCharacter> CachedLevel2EnemyCharacter;
	
	//TWeakObjectPtr<ALevel2EnemyWeapon> CachedCurrentWeapon;
	
};

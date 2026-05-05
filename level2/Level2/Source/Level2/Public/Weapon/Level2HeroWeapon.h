// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapon/Level2Weapon.h"
#include "Level2Types/Level2StryctTypes.h"
#include "GameplayAbilitySpecHandle.h"
#include "Level2HeroWeapon.generated.h"

/**
 * 
 */
UCLASS()
class LEVEL2_API ALevel2HeroWeapon : public ALevel2Weapon
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "WeaponData")
	FLevel2HeroWeaponData HeroWeaponData;

	
	UFUNCTION(BlueprintCallable)
	void AssignGrantedAbilitySpecHandles(const TArray<FGameplayAbilitySpecHandle>& InSpecHandles);

	
	UFUNCTION(BlueprintPure)
	TArray<FGameplayAbilitySpecHandle> GetGrantedAbilitySpecHandles() const;

private:
	
	TArray<FGameplayAbilitySpecHandle> GrantedAbilitySpecHandles;
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"

#include "Level2Types/Level2StryctTypes.h"
#include "Level2AbilitySystemComponent.generated.h"

/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2AbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
public:
	
	void OnAbilityInputPressed(const FGameplayTag& InInputTag);
	
	void OnAbilityInputReleased(const FGameplayTag& InInputTag);

	
	UFUNCTION(BlueprintCallable, Category = "Warrior|Ability", meta = (ApplyLevel = "1"))
	void GrantHeroWeaponAbilities(const TArray<FLevel2AbilitySet>& InDefaultWeaponAbilities, int32 ApplyLevel, TArray<FGameplayAbilitySpecHandle>& OutGrantedAbilitySpecHandles);

	
	UFUNCTION(BlueprintCallable, Category = "Warrior|Ability")
	void RemovedGrantedHeroWeaponAbilities(UPARAM(ref) TArray<FGameplayAbilitySpecHandle>& InSpecHandlesToRemove);

	
	UFUNCTION(BlueprintCallable, Category = "Warrior|Ability")
	bool TryActivateAbilityByTag(FGameplayTag AbilityTagToActivate);

	UFUNCTION(BlueprintPure, Category = "Warrior|Cooldown")
	float GetCooldownRemainingByTag(FGameplayTag CooldownTag) const;

	UFUNCTION(BlueprintPure, Category = "Warrior|Cooldown")
	bool GetCooldownRemainingAndDurationByTag(FGameplayTag CooldownTag, float& OutRemainingTime, float& OutDuration) const;
	
};

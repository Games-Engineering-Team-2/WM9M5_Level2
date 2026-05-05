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
	// 主角武器的数据配置，通常包含基础伤害、能力集等。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "WeaponData")
	FLevel2HeroWeaponData HeroWeaponData;

	// 保存这把武器授予给主角的能力句柄，便于卸下武器时回收。
	UFUNCTION(BlueprintCallable)
	void AssignGrantedAbilitySpecHandles(const TArray<FGameplayAbilitySpecHandle>& InSpecHandles);

	// 读取这把武器曾经授予过的能力句柄。
	UFUNCTION(BlueprintPure)
	TArray<FGameplayAbilitySpecHandle> GetGrantedAbilitySpecHandles() const;

private:
	// 这把武器动态授予的能力句柄缓存。
	TArray<FGameplayAbilitySpecHandle> GrantedAbilitySpecHandles;
};

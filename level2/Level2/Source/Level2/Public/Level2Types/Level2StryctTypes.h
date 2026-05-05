// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "ScalableFloat.h"
#include "Level2StryctTypes.generated.h"
class UTexture2D;
class ULevel2HeroGameplayAbility;
class UInputMappingContext;
/**
 * 
 */
USTRUCT(BlueprintType)
struct FLevel2AbilitySet
{
	GENERATED_BODY()

	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "InputTag"))
	FGameplayTag InputTag;

	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<ULevel2HeroGameplayAbility> AbilityToGrant;

	bool IsValid() const;
};

USTRUCT(BlueprintType)
struct FLevel2HeroWeaponData
{
	GENERATED_BODY()

	

	// 装备该武器时额外添加的输入映射上下文。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputMappingContext* WeaponInputMappingContext;

	// 武器默认能力，例如普通轻攻击、重攻击等。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (TitleProperty = "InputTag"))
	TArray<FLevel2AbilitySet> DefaultWeaponAbilities;

	
	// 武器基础伤害，ScalableFloat 可以根据等级返回不同数值。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FScalableFloat WeaponBaseDamage;

	// 武器 UI 图标，软引用降低硬依赖。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSoftObjectPtr<UTexture2D> SoftWeaponIconTexture;
};
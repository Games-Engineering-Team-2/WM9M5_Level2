// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Level2DataAssets_StartUpData.generated.h"
class ULevel2AbilitySystemComponent;
class ULevel2GameplayAbility;
class UGameplayEffect;
/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2DataAssets_StartUpData : public UDataAsset
{
	GENERATED_BODY()
public:
	virtual void GiveToAbilitySystemComponent(ULevel2AbilitySystemComponent* InASCToGive, int32 ApplyLevel = 1);

	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray< TSubclassOf < ULevel2GameplayAbility > > ActivateOnGivenAbilities;

	// 反应型能力。
	// 这类能力通常先授予给 ASC，之后等待输入或 GameplayEvent 触发。
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray< TSubclassOf < ULevel2GameplayAbility > > ReactiveAbilities;

	// 角色出生/初始化时自动应用到自己身上的 GameplayEffect。
	// 常用于初始化生命、怒气、攻击力、防御力等属性。
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray< TSubclassOf < UGameplayEffect > > StartUpGameplayEffects;

	// 内部辅助函数：批量把 AbilityClass 转成 AbilitySpec 并 GiveAbility。
	void GrantAbilities(const TArray< TSubclassOf < ULevel2GameplayAbility > >& InAbilitiesToGive, ULevel2AbilitySystemComponent* InASCToGive, int32 ApplyLevel = 1);

	
};

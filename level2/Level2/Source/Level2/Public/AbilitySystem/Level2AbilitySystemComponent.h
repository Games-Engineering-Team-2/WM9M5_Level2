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
	// 接收“输入按下”事件，并尝试激活带有对应输入 Tag 的能力。
	void OnAbilityInputPressed(const FGameplayTag& InInputTag);
	// 接收“输入松开”事件，主要用于结束需要持续按住的能力。
	void OnAbilityInputReleased(const FGameplayTag& InInputTag);

	// 根据武器配置批量授予主角能力。
	// OutGrantedAbilitySpecHandles 用来记录本次授予的句柄，便于后续卸下武器时回收。
	UFUNCTION(BlueprintCallable, Category = "Warrior|Ability", meta = (ApplyLevel = "1"))
	void GrantHeroWeaponAbilities(const TArray<FLevel2AbilitySet>& InDefaultWeaponAbilities, int32 ApplyLevel, TArray<FGameplayAbilitySpecHandle>& OutGrantedAbilitySpecHandles);

	// 把之前动态授予的武器能力移除。
	UFUNCTION(BlueprintCallable, Category = "Warrior|Ability")
	void RemovedGrantedHeroWeaponAbilities(UPARAM(ref) TArray<FGameplayAbilitySpecHandle>& InSpecHandlesToRemove);

	// 通过 AbilityTag 查找可激活技能，并随机激活其中一个。
	// 常用于敌人 AI 从一组同类技能里随机选一个出招。
	UFUNCTION(BlueprintCallable, Category = "Warrior|Ability")
	bool TryActivateAbilityByTag(FGameplayTag AbilityTagToActivate);
	
};

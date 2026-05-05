// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Level2GameplayAbility.generated.h"
class ULevel2AbilitySystemComponent;
UENUM(BlueprintType)
enum class ELevel2AbilityActivationPolicy : uint8
{
	// 默认模式: 等待输入或显式调用后再激活。
	OnTriggered,
	// 一旦被授予到 ASC 上就立刻激活。
	// 常用于被动能力、出生即生效的能力，或者一次性初始化能力。
	OnGiven
};

/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2GameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	// Ability 结束时调用。
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	UPROPERTY(EditDefaultsOnly, Category = "WarriorAbility")
	ELevel2AbilityActivationPolicy AbilityActivationPolicy = ELevel2AbilityActivationPolicy::OnTriggered;

	

	// 取本项目自定义的 ASC，省去每个子类重复 Cast。
	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	ULevel2AbilitySystemComponent* GetLevel2AbilitySystemComponentFromActorInfo() const;

	// C++ 版本: 把一个已配置好的 GameplayEffectSpec 应用到目标 Actor。
	FActiveGameplayEffectHandle NativeApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle);

	UFUNCTION(BlueprintCallable, Category = "Warrior|Ability")
	FActiveGameplayEffectHandle BP_ApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle, bool bSuccess);


	// 批量把一个 EffectSpec 应用到一组命中结果上。
	// 一般用于近战/范围攻击在扫到多个目标时统一结算。
	UFUNCTION(BlueprintCallable, Category = "Warrior|Ability")
	void ApplyGameplayEffectSpecHandleToHitResults(const FGameplayEffectSpecHandle& InSpecHandle, const TArray<FHitResult>& InHitResults);
};

// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Level2GameplayAbility.generated.h"
class ULevel2AbilitySystemComponent;
UENUM(BlueprintType)
enum class ELevel2AbilityActivationPolicy : uint8
{

	OnTriggered,
	
	OnGiven
};

/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2GameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
protected:
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	UPROPERTY(EditDefaultsOnly, Category = "WarriorAbility")
	ELevel2AbilityActivationPolicy AbilityActivationPolicy = ELevel2AbilityActivationPolicy::OnTriggered;

	


	UFUNCTION(BlueprintPure, Category = "Warrior|Ability")
	ULevel2AbilitySystemComponent* GetLevel2AbilitySystemComponentFromActorInfo() const;

	
	FActiveGameplayEffectHandle NativeApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle);

	UFUNCTION(BlueprintCallable, Category = "Warrior|Ability")
	FActiveGameplayEffectHandle BP_ApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle, bool bSuccess);


	UFUNCTION(BlueprintCallable, Category = "Warrior|Ability")
	void ApplyGameplayEffectSpecHandleToHitResults(const FGameplayEffectSpecHandle& InSpecHandle, const TArray<FHitResult>& InHitResults);
};

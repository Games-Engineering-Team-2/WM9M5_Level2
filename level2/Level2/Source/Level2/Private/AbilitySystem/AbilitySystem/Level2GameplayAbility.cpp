// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AbilitySystem/Level2GameplayAbility.h"
#include "AbilitySystem/Level2AttributeSet.h"
#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include "Level2GameplayTags.h"
void ULevel2GameplayAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);
	// �������������ó� OnGiven����ô���ձ�����ʱ���������Լ��
	if (AbilityActivationPolicy == ELevel2AbilityActivationPolicy::OnGiven)
	{
		if (ActorInfo && !Spec.IsActive()) {
			ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle);
		}

	}
}

void ULevel2GameplayAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
	// ���� OnGiven ���͵�������������˳�ְ��Լ��� ASC �������
	// ����ζ��������һ������������
	if (AbilityActivationPolicy == ELevel2AbilityActivationPolicy::OnGiven)
	{
		if (ActorInfo) {
			ActorInfo->AbilitySystemComponent->ClearAbility(Handle);
		}
	}
}

ULevel2AbilitySystemComponent* ULevel2GameplayAbility::GetLevel2AbilitySystemComponentFromActorInfo() const
{
	// Defensive null check: CurrentActorInfo may be null during CanActivateAbility on a CDO
	if (!CurrentActorInfo)
	{
		return nullptr;
	}
	return Cast<ULevel2AbilitySystemComponent>(CurrentActorInfo->AbilitySystemComponent);
}

FActiveGameplayEffectHandle ULevel2GameplayAbility::NativeApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle)
{
	return FActiveGameplayEffectHandle();
}

FActiveGameplayEffectHandle ULevel2GameplayAbility::BP_ApplyEffectSpecHandleToTarget(AActor* TargetActor, const FGameplayEffectSpecHandle& InSpecHandle, bool success)
{
	return FActiveGameplayEffectHandle();
}

void ULevel2GameplayAbility::ApplyGameplayEffectSpecHandleToHitResults(const FGameplayEffectSpecHandle& InSpecHandle, const TArray<FHitResult>& InHitResults)
{
}


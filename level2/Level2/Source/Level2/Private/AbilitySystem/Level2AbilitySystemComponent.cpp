// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include "AbilitySystem/AbilitySystem/Level2HeroGameplayAbility.h"
#include "Level2GameplayTags.h"

void ULevel2AbilitySystemComponent::OnAbilityInputPressed(const FGameplayTag& InInputTag)
{

	if (!InInputTag.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("OnAbilityInputPressed: invalid input tag"));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("OnAbilityInputPressed: %s"), *InInputTag.ToString());

	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		UE_LOG(LogTemp, Warning, TEXT("Checking spec: %s"),
			*GetNameSafe(AbilitySpec.Ability));

		if (!AbilitySpec.DynamicAbilityTags.HasTagExact(InInputTag))
		{
			continue;
		}

		UE_LOG(LogTemp, Warning, TEXT("Matched spec with tag %s, trying activate"), *InInputTag.ToString());

		const bool bActivated = TryActivateAbility(AbilitySpec.Handle);

		UE_LOG(LogTemp, Warning, TEXT("TryActivateAbility result: %s"), bActivated ? TEXT("true") : TEXT("false"));
	}
}


void ULevel2AbilitySystemComponent::OnAbilityInputReleased(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid() || !InInputTag.MatchesTag(Level2GameplayTags::InputTag_MustBeHeld))
	{
		return;
	}

	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		// 输入对应且当前正在激活时，松开按键就取消能力。
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InInputTag) && AbilitySpec.IsActive())
		{
			CancelAbilityHandle(AbilitySpec.Handle);
		}
	}
}

void ULevel2AbilitySystemComponent::GrantHeroWeaponAbilities(const TArray<FLevel2AbilitySet>& InDefaultWeaponAbilities, int32 ApplyLevel, TArray<FGameplayAbilitySpecHandle>& OutGrantedAbilitySpecHandles)
{
	if (InDefaultWeaponAbilities.IsEmpty())
	{
		return;
	}

	for (const FLevel2AbilitySet& AbilitySet : InDefaultWeaponAbilities)
	{
		if (!AbilitySet.IsValid()) continue;

		// 构造一个 AbilitySpec，里面包含:
		// 要授予的能力类、来源对象、等级、输入 Tag 等信息。
		FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
		AbilitySpec.SourceObject = GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;
		AbilitySpec.DynamicAbilityTags.AddTag(AbilitySet.InputTag);

		// GiveAbility 的返回值是句柄，后面移除能力要靠它。
		OutGrantedAbilitySpecHandles.AddUnique(GiveAbility(AbilitySpec));
	}

	
}

void ULevel2AbilitySystemComponent::RemovedGrantedHeroWeaponAbilities(UPARAM(ref)TArray<FGameplayAbilitySpecHandle>& InSpecHandlesToRemove)
{
	UE_LOG(LogTemp, Warning, TEXT("RemovedGrantedHeroWeaponAbilities called. Handles Num: %d"), InSpecHandlesToRemove.Num());

	if (InSpecHandlesToRemove.IsEmpty())
	{
		return;
	}

	for (const FGameplayAbilitySpecHandle& SpecHandle : InSpecHandlesToRemove)
	{
		if (SpecHandle.IsValid())
		{
			// 直接从 ASC 里清掉对应能力。
			ClearAbility(SpecHandle);
		}
	}

	// 既然已经移除了，顺手把外部缓存数组也清空，避免残留无效句柄。
	InSpecHandlesToRemove.Empty();
}

bool ULevel2AbilitySystemComponent::TryActivateAbilityByTag(FGameplayTag AbilityTagToActivate)
{
	check(AbilityTagToActivate.IsValid());

	// 通过 AbilityTag 找到所有匹配的 AbilitySpec。
	TArray<FGameplayAbilitySpec*> FoundAbilitySpecs;
	GetActivatableGameplayAbilitySpecsByAllMatchingTags(AbilityTagToActivate.GetSingleTagContainer(), FoundAbilitySpecs);

	if (!FoundAbilitySpecs.IsEmpty())
	{
		// 如果同一个标签下面有多个技能，则随机选一个。
		const int32 RandomAbilityIndex = FMath::RandRange(0, FoundAbilitySpecs.Num() - 1);
		FGameplayAbilitySpec* SpecToActivate = FoundAbilitySpecs[RandomAbilityIndex];

		check(SpecToActivate);

		// 防止重复激活已经处于激活态的技能。
		if (!SpecToActivate->IsActive())
		{
			return TryActivateAbility(SpecToActivate->Handle);
		}
	}

	return false;
}

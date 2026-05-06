// Fill out your copyright notice in the Description page of Project Settings.

#include "DataAssets/StartUpData/Level2DataAssets_StartUpData.h"

#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include "AbilitySystem/AbilitySystem/Level2GameplayAbility.h"

void ULevel2DataAssets_StartUpData::GiveToAbilitySystemComponent(ULevel2AbilitySystemComponent* InASCToGive, int32 ApplyLevel)
{
	check(InASCToGive);

	// 先授予“给了就激活”的能力，再授予等待触发的反应型能力。
	GrantAbilities(ActivateOnGivenAbilities, InASCToGive, ApplyLevel);
	GrantAbilities(ReactiveAbilities, InASCToGive, ApplyLevel);

	if (!StartUpGameplayEffects.IsEmpty())
	{
		for (const TSubclassOf < UGameplayEffect >& EffectClass : StartUpGameplayEffects)
		{
			if (!EffectClass) continue;

			// 这里使用 GE 的 CDO 作为模板，应用到 ASC 自己身上。
			UGameplayEffect* EffectCDO = EffectClass->GetDefaultObject<UGameplayEffect>();

			InASCToGive->ApplyGameplayEffectToSelf(
				EffectCDO,
				ApplyLevel,
				InASCToGive->MakeEffectContext()
			);
		}
	}
}

void ULevel2DataAssets_StartUpData::GrantAbilities(const TArray<TSubclassOf<ULevel2GameplayAbility>>& InAbilitiesToGive, ULevel2AbilitySystemComponent* InASCToGive, int32 ApplyLevel)
{
	if (InAbilitiesToGive.IsEmpty()) {
		return;
	}

	for (const TSubclassOf<ULevel2GameplayAbility>& Ability : InAbilitiesToGive)
	{
		if (!Ability) continue;

		// AbilitySpec 是“把某个 Ability 类授予给某个 ASC 时”的运行时描述。
		FGameplayAbilitySpec AbilitySpec(Ability);
		AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;

		// 真正把能力加入 ASC 的可激活能力列表。
		InASCToGive->GiveAbility(AbilitySpec);
	}
}


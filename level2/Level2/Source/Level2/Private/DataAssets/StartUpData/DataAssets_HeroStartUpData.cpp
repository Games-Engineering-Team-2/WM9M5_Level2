// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/StartUpData/DataAssets_HeroStartUpData.h"

#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include "AbilitySystem/AbilitySystem/Level2HeroGameplayAbility.h"

void UDataAssets_HeroStartUpData::GiveToAbilitySystemComponent(ULevel2AbilitySystemComponent* InASCToGive, int32 ApplyLevel)
{
	Super::GiveToAbilitySystemComponent(InASCToGive, ApplyLevel);
    for (const FLevel2AbilitySet& AbilitySet : HeroStartUpAbilitySets)
    {
        if (!AbilitySet.IsValid()) continue;

        // 这里是“输入 Tag 和 Ability 建立关系”的关键位置。
        FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
        AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();
        AbilitySpec.Level = ApplyLevel;
        // ASC 收到输入 Tag 后，会在 AbilitySpec.DynamicAbilityTags 中查找匹配项。
        AbilitySpec.DynamicAbilityTags.AddTag(AbilitySet.InputTag);

        InASCToGive->GiveAbility(AbilitySpec);
    }
}

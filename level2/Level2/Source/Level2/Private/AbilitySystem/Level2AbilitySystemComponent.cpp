// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include "AbilitySystem/AbilitySystem/Level2HeroGameplayAbility.h"
#include "GameplayEffectTypes.h"
#include "Level2GameplayTags.h"

void ULevel2AbilitySystemComponent::OnAbilityInputPressed(const FGameplayTag& InInputTag)
{

	if (!InInputTag.IsValid())
	{
		//UE_LOG(LogTemp, Warning, TEXT("OnAbilityInputPressed: invalid input tag"));
		return;
	}

	//UE_LOG(LogTemp, Warning, TEXT("OnAbilityInputPressed: %s"), *InInputTag.ToString());

	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		//UE_LOG(LogTemp, Warning, TEXT("Checking spec: %s"),
			//*GetNameSafe(AbilitySpec.Ability));

		if (!AbilitySpec.DynamicAbilityTags.HasTagExact(InInputTag))
		{
			continue;
		}

		//UE_LOG(LogTemp, Warning, TEXT("Matched spec with tag %s, trying activate"), *InInputTag.ToString());

		const bool bActivated = TryActivateAbility(AbilitySpec.Handle);

		//UE_LOG(LogTemp, Warning, TEXT("TryActivateAbility result: %s"), bActivated ? TEXT("true") : TEXT("false"));
	}
}


void ULevel2AbilitySystemComponent::OnAbilityInputReleased(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid())
	{
		return;
	}

	const bool bShouldCancelOnRelease =
		InInputTag.MatchesTag(Level2GameplayTags::InputTag_Shot) ||
		InInputTag.MatchesTag(Level2GameplayTags::InputTag_Running)||
		InInputTag.MatchesTag(Level2GameplayTags::InputTag_Crouch);

	if (!bShouldCancelOnRelease)
	{
		return;
	}

	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		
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

	
		FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
		AbilitySpec.SourceObject = GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;
		AbilitySpec.DynamicAbilityTags.AddTag(AbilitySet.InputTag);

		
		OutGrantedAbilitySpecHandles.AddUnique(GiveAbility(AbilitySpec));
	}

	
}

void ULevel2AbilitySystemComponent::RemovedGrantedHeroWeaponAbilities(UPARAM(ref)TArray<FGameplayAbilitySpecHandle>& InSpecHandlesToRemove)
{
	//UE_LOG(LogTemp, Warning, TEXT("RemovedGrantedHeroWeaponAbilities called. Handles Num: %d"), InSpecHandlesToRemove.Num());

	if (InSpecHandlesToRemove.IsEmpty())
	{
		return;
	}

	for (const FGameplayAbilitySpecHandle& SpecHandle : InSpecHandlesToRemove)
	{
		if (SpecHandle.IsValid())
		{
			
			ClearAbility(SpecHandle);
		}
	}

	
	InSpecHandlesToRemove.Empty();
}

bool ULevel2AbilitySystemComponent::TryActivateAbilityByTag(FGameplayTag AbilityTagToActivate)
{
	check(AbilityTagToActivate.IsValid());

	
	TArray<FGameplayAbilitySpec*> FoundAbilitySpecs;
	GetActivatableGameplayAbilitySpecsByAllMatchingTags(AbilityTagToActivate.GetSingleTagContainer(), FoundAbilitySpecs);

	if (!FoundAbilitySpecs.IsEmpty())
	{
		
		const int32 RandomAbilityIndex = FMath::RandRange(0, FoundAbilitySpecs.Num() - 1);
		FGameplayAbilitySpec* SpecToActivate = FoundAbilitySpecs[RandomAbilityIndex];

		check(SpecToActivate);

		
		if (!SpecToActivate->IsActive())
		{
			return TryActivateAbility(SpecToActivate->Handle);
		}
	}

	return false;
}

float ULevel2AbilitySystemComponent::GetCooldownRemainingByTag(FGameplayTag CooldownTag) const
{
	float RemainingTime = 0.f;
	float Duration = 0.f;
	GetCooldownRemainingAndDurationByTag(CooldownTag, RemainingTime, Duration);
	return RemainingTime;
}

bool ULevel2AbilitySystemComponent::GetCooldownRemainingAndDurationByTag(FGameplayTag CooldownTag, float& OutRemainingTime, float& OutDuration) const
{
	OutRemainingTime = 0.f;
	OutDuration = 0.f;

	if (!CooldownTag.IsValid())
	{
		return false;
	}

	FGameplayEffectQuery Query = FGameplayEffectQuery::MakeQuery_MatchAnyOwningTags(CooldownTag.GetSingleTagContainer());
	TArray<TPair<float, float>> RemainingTimeAndDuration = GetActiveEffectsTimeRemainingAndDuration(Query);
	if (RemainingTimeAndDuration.IsEmpty())
	{
		return false;
	}

	for (const TPair<float, float>& TimePair : RemainingTimeAndDuration)
	{
		if (TimePair.Key > OutRemainingTime)
		{
			OutRemainingTime = TimePair.Key;
			OutDuration = TimePair.Value;
		}
	}

	return OutRemainingTime > 0.f;
}

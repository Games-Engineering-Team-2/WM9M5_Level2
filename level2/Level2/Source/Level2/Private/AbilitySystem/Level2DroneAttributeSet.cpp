// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Level2DroneAttributeSet.h"

#include "Character/Level2BasicFighter.h"
#include "Level2GameplayTags.h"

void ULevel2DroneAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	if (Data.EvaluatedData.Attribute != GetCurrentAmmonAttribute())
	{
		return;
	}

	SetCurrentAmmon(FMath::Max(GetCurrentAmmon(), 0.f));

	ALevel2BasicFighter* OwningFighter = Cast<ALevel2BasicFighter>(GetOwningActor());
	if (!OwningFighter)
	{
		return;
	}

	if (GetCurrentAmmon() <= 0.f)
	{
		OwningFighter->AddGameplayTagToActorIfNone(Level2GameplayTags::Drone_Status_NoAmmo);
	}
	else
	{
		OwningFighter->RemoveGameplayTagFromActorIfFound(Level2GameplayTags::Drone_Status_NoAmmo);
	}
}

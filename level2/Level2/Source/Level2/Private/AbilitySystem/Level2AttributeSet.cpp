// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Level2AttributeSet.h"
#include "Character/Level2BasicFighter.h"
#include "Level2GameplayTags.h"

void ULevel2AttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	
	const float CurrentHealthValue = GetCurrentHealth();
	const float CurrentDamageValue = GetDamageTaken();


	ALevel2BasicFighter* OwningActor = Cast<ALevel2BasicFighter>(GetOwningActor());


	


	if (CurrentDamageValue > 0.f)
	{
		UE_LOG(LogTemp, Warning, TEXT("Enemy be damage"));

		SetDamageTaken(0.f);
		SetCurrentHealth(CurrentHealthValue - CurrentDamageValue);
		if (CurrentHealthValue <= 0.f) {
			UE_LOG(LogTemp, Warning, TEXT("Enemy Dead"));
			OwningActor->AddGameplayTagToActorIfNone(Level2GameplayTags::Shared_Status_Dead);
		}
	}
	if (!OwningActor)
	{
		return;
	}
	
	
	
	
	
}

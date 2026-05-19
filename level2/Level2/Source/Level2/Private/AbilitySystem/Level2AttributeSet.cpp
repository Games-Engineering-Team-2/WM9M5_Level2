// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Level2AttributeSet.h"
#include "Character/Level2BasicFighter.h"
#include "Level2GameplayTags.h"

void ULevel2AttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	ALevel2BasicFighter* OwningActor = Cast<ALevel2BasicFighter>(GetOwningActor());
	if (!OwningActor)
	{
		return;
	}

	float CurrentHealthValue = GetCurrentHealth();
	const float CurrentDamageValue = GetDamageTaken();
	float CurrentGranadeValue = GetWeaponCurrentGrenade();
	if (CurrentGranadeValue > 3)
	{
		SetWeaponCurrentGrenade(3);
	}
	if (CurrentGranadeValue <= 0.f)
	{
		OwningActor->AddGameplayTagToActorIfNone(Level2GameplayTags::Player_Status_EmptyGrenade);
	}
	else
	{
		OwningActor->RemoveGameplayTagFromActorIfFound(Level2GameplayTags::Player_Status_EmptyGrenade);
	}

	if (CurrentDamageValue > 0.f)
	{
		//UE_LOG(LogTemp, Warning, TEXT("Enemy be damage"));
		if (OwningActor->DoesActorHaveTag(Level2GameplayTags::Player_Status_Invincible))
		{
			SetDamageTaken(0.f);
			FGameplayEventData Payload;
			Payload.EventTag = Level2GameplayTags::Player_Event_Behit;
			Payload.Instigator = OwningActor;
			Payload.Target = OwningActor;

			OwningActor->GetAbilitySystemComponent()->HandleGameplayEvent(Level2GameplayTags::Player_Event_Behit, &Payload);
			if (CurrentHealthValue <= 0.f) {
				//UE_LOG(LogTemp, Warning, TEXT("Enemy Dead"));
				OwningActor->AddGameplayTagToActorIfNone(Level2GameplayTags::Shared_Status_Dead);
			}
		}
		else {
			float AppliedDamage = CurrentDamageValue;

			// Phase 2 boss takes 50% less damage
			if (OwningActor->DoesActorHaveTag(Level2GameplayTags::Boss_Status_Phase2DamageReduction))
			{
				AppliedDamage *= 0.5f;
			}

			// Undying: never let HP drop below 1 (damage still felt, just can't kill)
			if (OwningActor->DoesActorHaveTag(Level2GameplayTags::Boss_Status_Undying))
			{
				const float MaxAllowedDamage = FMath::Max(0.f, CurrentHealthValue - 1.f);
				AppliedDamage = FMath::Min(AppliedDamage, MaxAllowedDamage);
			}

			SetDamageTaken(0.f);
			SetCurrentHealth(FMath::Clamp(CurrentHealthValue - AppliedDamage, 0.0f, GetMaxHealth()));
			CurrentHealthValue = GetCurrentHealth();
			FGameplayEventData Payload;
			Payload.EventTag = Level2GameplayTags::Player_Event_Behit;
			Payload.Instigator = OwningActor;
			Payload.Target = OwningActor;

			OwningActor->GetAbilitySystemComponent()->HandleGameplayEvent(Level2GameplayTags::Player_Event_Behit, &Payload);
			if (CurrentHealthValue <= 0.f) {
				//UE_LOG(LogTemp, Warning, TEXT("Enemy Dead"));
				OwningActor->AddGameplayTagToActorIfNone(Level2GameplayTags::Shared_Status_Dead);
			}

		}

	}

	
	if (CurrentHealthValue > GetMaxHealth())
	{
		SetCurrentHealth(GetMaxHealth());
		CurrentHealthValue = GetCurrentHealth();
	}

	if (CurrentHealthValue >= GetMaxHealth() - KINDA_SMALL_NUMBER)
	{
		OwningActor->AddGameplayTagToActorIfNone(Level2GameplayTags::Player_Status_FullHealth);
	}
	else
	{
		OwningActor->RemoveGameplayTagFromActorIfFound(Level2GameplayTags::Player_Status_FullHealth);
	}

	// Catch-all: if a GE modified CurrentHealth directly (e.g. Nova Override = 0) and HP <= 0, mark dead.
	// Guarded by attribute check so init flows that haven't touched CurrentHealth yet don't trigger death.
	if (Data.EvaluatedData.Attribute == GetCurrentHealthAttribute() && GetCurrentHealth() <= 0.f)
	{
		OwningActor->AddGameplayTagToActorIfNone(Level2GameplayTags::Shared_Status_Dead);
	}
}

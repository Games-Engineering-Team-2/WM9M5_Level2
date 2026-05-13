// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "GameplayEffectExtension.h"

#include "AbilitySystemComponent.h"

#include "Level2AttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)
/**
 *
 */
UCLASS()
class LEVEL2_API ULevel2AttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;

	// 当前生命值。
	UPROPERTY(BlueprintReadOnly, Category = "Health")
	FGameplayAttributeData CurrentHealth;
	ATTRIBUTE_ACCESSORS(ULevel2AttributeSet, CurrentHealth)

		UPROPERTY(BlueprintReadOnly, Category = "Health")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(ULevel2AttributeSet, MaxHealth)

		UPROPERTY(BlueprintReadOnly, Category = "Health")
	FGameplayAttributeData DamageTaken;
	ATTRIBUTE_ACCESSORS(ULevel2AttributeSet, DamageTaken)

		UPROPERTY(BlueprintReadOnly, Category = "Grenade")
	FGameplayAttributeData WeaponMaxGrenade;
	ATTRIBUTE_ACCESSORS(ULevel2AttributeSet, WeaponMaxGrenade)

		UPROPERTY(BlueprintReadOnly, Category = "Grenade")
	FGameplayAttributeData WeaponCurrentGrenade;
	ATTRIBUTE_ACCESSORS(ULevel2AttributeSet, WeaponCurrentGrenade)


		


};

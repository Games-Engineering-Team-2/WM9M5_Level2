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

		UPROPERTY(BlueprintReadOnly, Category = "Ammo")
	FGameplayAttributeData WeaponOneLoadAmmunition;
	ATTRIBUTE_ACCESSORS(ULevel2AttributeSet, WeaponOneLoadAmmunition)

		UPROPERTY(BlueprintReadOnly, Category = "Ammo")
	FGameplayAttributeData WeaponOneCurrentAmmon;
	ATTRIBUTE_ACCESSORS(ULevel2AttributeSet, WeaponOneCurrentAmmon)

		UPROPERTY(BlueprintReadOnly, Category = "Ammo")
	FGameplayAttributeData WeaponOneMaxAmmon;
	ATTRIBUTE_ACCESSORS(ULevel2AttributeSet, WeaponOneMaxAmmon)

		UPROPERTY(BlueprintReadOnly, Category = "Ammo")
	FGameplayAttributeData WeaponOneNewAmmon;
	ATTRIBUTE_ACCESSORS(ULevel2AttributeSet, WeaponOneNewAmmon)


		UPROPERTY(BlueprintReadOnly, Category = "Ammo")
	FGameplayAttributeData WeaponTwoCurrentAmmon;
	ATTRIBUTE_ACCESSORS(ULevel2AttributeSet, WeaponTwoCurrentAmmon)

		UPROPERTY(BlueprintReadOnly, Category = "Ammo")
	FGameplayAttributeData WeaponTwoMaxAmmon;
	ATTRIBUTE_ACCESSORS(ULevel2AttributeSet, WeaponTwoMaxAmmon)

		UPROPERTY(BlueprintReadOnly, Category = "Ammo")
	FGameplayAttributeData WeaponTwoLoadAmmunition;
	ATTRIBUTE_ACCESSORS(ULevel2AttributeSet, WeaponTwoLoadAmmunition)

		UPROPERTY(BlueprintReadOnly, Category = "Ammo")
	FGameplayAttributeData WeaponTwoNewAmmon;
	ATTRIBUTE_ACCESSORS(ULevel2AttributeSet, WeaponTwoNewAmmon)


};

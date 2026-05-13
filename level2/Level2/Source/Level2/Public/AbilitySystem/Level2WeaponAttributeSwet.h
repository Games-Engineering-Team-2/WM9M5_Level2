// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "GameplayEffectExtension.h"

#include "AbilitySystemComponent.h"
#include "Level2WeaponAttributeSwet.generated.h"
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2WeaponAttributeSwet : public UAttributeSet
{
	GENERATED_BODY()
public:
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;

	// 当前生命值。
	UPROPERTY(BlueprintReadOnly, Category = "Ammon")
	FGameplayAttributeData CurrentAmmon;
	ATTRIBUTE_ACCESSORS(ULevel2WeaponAttributeSwet, CurrentAmmon)

		UPROPERTY(BlueprintReadOnly, Category = "Ammon")
	FGameplayAttributeData ReadyAmmunition;
	ATTRIBUTE_ACCESSORS(ULevel2WeaponAttributeSwet, ReadyAmmunition)

		UPROPERTY(BlueprintReadOnly, Category = "Ammon")
	FGameplayAttributeData Newammon;
	ATTRIBUTE_ACCESSORS(ULevel2WeaponAttributeSwet, Newammon)

		UPROPERTY(BlueprintReadOnly, Category = "Ammo")
	FGameplayAttributeData WeaponMaxAmmon;
	ATTRIBUTE_ACCESSORS(ULevel2WeaponAttributeSwet, WeaponMaxAmmon)

	

	
	
};

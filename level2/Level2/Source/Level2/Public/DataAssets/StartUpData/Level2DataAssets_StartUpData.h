// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Level2DataAssets_StartUpData.generated.h"
class ULevel2AbilitySystemComponent;
class ULevel2GameplayAbility;
class UGameplayEffect;
/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2DataAssets_StartUpData : public UDataAsset
{
	GENERATED_BODY()
public:
	virtual void GiveToAbilitySystemComponent(ULevel2AbilitySystemComponent* InASCToGive, int32 ApplyLevel = 1);

	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray< TSubclassOf < ULevel2GameplayAbility > > ActivateOnGivenAbilities;

	
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray< TSubclassOf < ULevel2GameplayAbility > > ReactiveAbilities;

	
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray< TSubclassOf < UGameplayEffect > > StartUpGameplayEffects;


	void GrantAbilities(const TArray< TSubclassOf < ULevel2GameplayAbility > >& InAbilitiesToGive, ULevel2AbilitySystemComponent* InASCToGive, int32 ApplyLevel = 1);

	
};

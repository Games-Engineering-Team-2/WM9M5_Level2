// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAssets/StartUpData/Level2DataAssets_StartUpData.h"

#include "Level2DataAssets_EnemyStartUpDat.generated.h"
class ULevel2GameplayAbility;
/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2DataAssets_EnemyStartUpDat : public ULevel2DataAssets_StartUpData
{
	GENERATED_BODY()
public:
	virtual void GiveToAbilitySystemComponent(ULevel2AbilitySystemComponent* InASCToGive, int32 ApplyLevel = 1) override;
private:

	UPROPERTY(EditDefaultsOnly, Category = "StartUpData", meta = (TitleProperty = "InputTag"))
	TArray<TSubclassOf<ULevel2GameplayAbility>> EnemyStartUpAbilitySets;
	
};

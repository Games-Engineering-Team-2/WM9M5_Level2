// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAssets/StartUpData/Level2DataAssets_StartUpData.h"
#include "Level2Types/Level2StryctTypes.h"
#include "DataAssets_HeroStartUpData.generated.h"
/**
 * 
 */
UCLASS()
class LEVEL2_API UDataAssets_HeroStartUpData : public ULevel2DataAssets_StartUpData
{
	GENERATED_BODY()
public:
	virtual void GiveToAbilitySystemComponent(ULevel2AbilitySystemComponent* InASCToGive, int32 ApplyLevel = 1) override;
private:
	
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData", meta = (TitleProperty = "InputTag"))
	TArray<FLevel2AbilitySet> HeroStartUpAbilitySets;

};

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
	// 主角开局能力配置。
	// 每一项都包含 InputTag 和 AbilityToGrant，运行时会把 InputTag 加到 AbilitySpec.DynamicAbilityTags。
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData", meta = (TitleProperty = "InputTag"))
	TArray<FLevel2AbilitySet> HeroStartUpAbilitySets;

};

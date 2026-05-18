#pragma once

#include "CoreMinimal.h"
#include "DataAssets/StartUpData/Level2DataAssets_StartUpData.h"
#include "Level2DataAssets_DroneStartUpData.generated.h"

class ULevel2GameplayAbility;

UCLASS()
class LEVEL2_API ULevel2DataAssets_DroneStartUpData : public ULevel2DataAssets_StartUpData
{
	GENERATED_BODY()

public:
	virtual void GiveToAbilitySystemComponent(ULevel2AbilitySystemComponent* InASCToGive, int32 ApplyLevel = 1) override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "StartUpData")
	TArray<TSubclassOf<ULevel2GameplayAbility>> DroneStartUpAbilitySets;
};

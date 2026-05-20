// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "Level2EnemyRegionData.generated.h"

class ALevel2EnemyCharacter;

/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2EnemyRegionData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, Category = "Spawning")
	UEnvQuery* spawnQuery = nullptr;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float minDist = 0;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float maxDist = 0;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float desiredDist = 0;
};

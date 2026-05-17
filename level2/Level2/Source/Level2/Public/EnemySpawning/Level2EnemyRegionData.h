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
	float spawnRate;
	UPROPERTY(EditAnywhere, Category = "Spawning")
	unsigned int clusterSize;
	UPROPERTY(EditAnywhere, Category = "Spawning")
	unsigned int targetCount;
	UPROPERTY(EditAnywhere, Category = "Spawning")
	unsigned int maxCount;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	TMap<TSoftClassPtr<ALevel2EnemyCharacter>, float> enemyWeights;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	TMap<TSoftClassPtr<ALevel2EnemyCharacter>, unsigned int> enemyCaps;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	UEnvQuery* spawnQuery;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float minDist;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float maxDist;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float desiredDist;
};

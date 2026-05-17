// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Level2SpawnProfile.generated.h"

class ALevel2EnemyCharacter;

/**
 * 
 */
UCLASS()
class ULevel2SpawnProfile : public UPrimaryDataAsset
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
};
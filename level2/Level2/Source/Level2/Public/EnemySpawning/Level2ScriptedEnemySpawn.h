// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "Level2ScriptedEnemySpawn.generated.h"

class ALevel2EnemyCharacter;

USTRUCT(BlueprintType)
struct FLevel2Spawn
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	TSoftClassPtr<ALevel2EnemyCharacter> enemy = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	FVector position = {};
};

/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2ScriptedEnemySpawn : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, Category = "Spawning")
	TArray<FLevel2Spawn> spawns;
	UPROPERTY(EditAnywhere, Category = "Spawning")
	UEnvQuery* spawnQuery;
};

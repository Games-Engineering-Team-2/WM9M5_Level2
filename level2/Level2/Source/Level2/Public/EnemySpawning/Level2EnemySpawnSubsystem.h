// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Level2EnemyRegionData.h"
#include "Level2ScriptedEnemySpawn.h"
#include "Engine/StreamableManager.h"
#include "Level2EnemySpawnSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2EnemySpawnSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

private:
	TWeakObjectPtr<APawn> cachedPlayerPtr;
	ULevel2EnemyRegionData* currentRegionData;

	TMap<TSoftClassPtr<ALevel2EnemyCharacter>, unsigned int> currentEnemyCountByType;
	unsigned int currentEnemyCount;
	FTimerHandle timerHandle;

	void spawnEnemy(TSubclassOf<ALevel2EnemyCharacter> enemy, FVector position);
	TSoftClassPtr<ALevel2EnemyCharacter> getRandomEnemy();
	void spawnCluster(unsigned int clusterSize);
	void handleTimer();
	APawn* getPlayerPtr();

	void preloadEnemyType(TSoftClassPtr<ALevel2EnemyCharacter> type);

	void startSpawning();
	void stopSpawning();

	TSet<TWeakObjectPtr<ALevel2EnemyCharacter>> enemySet;

public:
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void updateSpawnValues(ULevel2EnemyRegionData* data);
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void handleScriptedSpawns(ULevel2ScriptedEnemySpawn* data);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void pauseSpawning(bool newState);
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void enemyDied(TWeakObjectPtr<ALevel2EnemyCharacter> enemy);

	const TSet<TWeakObjectPtr<ALevel2EnemyCharacter>>& getAllEnemies();
};

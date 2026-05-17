// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Level2EnemyRegionData.h"
#include "Level2SpawnRegion.h"
#include "Level2SpawnProfile.h"
#include "Level2ScriptedEnemySpawn.h"
#include "Engine/StreamableManager.h"
#include "Level2EnemySpawnSubsystem.generated.h"

struct ActiveRegion
{
	TObjectPtr<ULevel2SpawnProfile> spawnProfile;
	FTimerHandle timerHandle;

	TMap<TSoftClassPtr<ALevel2EnemyCharacter>, unsigned int> enemyCountByType;
	unsigned int enemyCount;
};

/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2EnemySpawnSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

private:
	TWeakObjectPtr<APawn> cachedPlayerPtr;
	APawn* getPlayerPtr();

	//spawning regions
	ActiveRegion ambientRegion;
	TObjectPtr<ULevel2EnemyRegionData> ambientRegionData;
	TMap<TWeakObjectPtr<ALevel2SpawnRegion>, ActiveRegion> activeRegions;

	//enemy tracking
	TSet<TWeakObjectPtr<ALevel2EnemyCharacter>> enemySet;
	TMap<TWeakObjectPtr<ALevel2EnemyCharacter>, ActiveRegion*> enemyRegions;
	TMap<TSoftClassPtr<ALevel2EnemyCharacter>, unsigned int> enemyCountByType;
	unsigned int enemyCount;

	TSet<TObjectPtr<ULevel2ScriptedEnemySpawn>> triggeredSpawns;

	void spawnEnemy(TSubclassOf<ALevel2EnemyCharacter> enemy, FVector position, ActiveRegion& region);
	void spawnAmbientCluster(unsigned int clusterSize);
	void spawnCluster(unsigned int clusterSize, TWeakObjectPtr<ALevel2SpawnRegion> region);
	void handleScriptedSpawns(ULevel2ScriptedEnemySpawn* data, ActiveRegion& region);

	TSoftClassPtr<ALevel2EnemyCharacter> getRandomEnemy(ActiveRegion& region);

	void handleAmbientTimer();
	void handleRegionTimer(TWeakObjectPtr<ALevel2SpawnRegion> region);

	void preloadEnemyType(TSoftClassPtr<ALevel2EnemyCharacter> type);

public:
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void updateAmbientRegion(ULevel2EnemyRegionData* region);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void updateAmbientProfile(ULevel2SpawnProfile* profile);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void updateAmbientSpawns(ULevel2EnemyRegionData* region, ULevel2SpawnProfile* profile);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void updateRegion(ALevel2SpawnRegion* region, ULevel2SpawnProfile* profile);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void handleAmbientScriptedSpawns(ULevel2ScriptedEnemySpawn* data);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void handleRegionScriptedSpawns(ULevel2ScriptedEnemySpawn* data, ALevel2SpawnRegion* region);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void pauseSpawning(bool newState);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void startSpawning(ALevel2SpawnRegion* region);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void stopSpawning(ALevel2SpawnRegion* region);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void startAmbientSpawning();

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void stopAmbientSpawning();

	void enemyDied(TWeakObjectPtr<ALevel2EnemyCharacter> enemy);

	const TSet<TWeakObjectPtr<ALevel2EnemyCharacter>>& getAllEnemies();
};

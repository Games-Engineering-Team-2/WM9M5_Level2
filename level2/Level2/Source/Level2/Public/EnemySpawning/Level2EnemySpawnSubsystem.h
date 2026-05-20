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
	unsigned int myID;

	ActiveRegion(unsigned int id) : myID(id), enemyCount(0)
	{

	}
};

/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2EnemySpawnSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

private:
	FStreamableManager streamableManager;
	TMap<FSoftObjectPath, TSubclassOf<ALevel2EnemyCharacter>> loadedAssets;
	TMap<FSoftObjectPath, TSoftClassPtr<ALevel2EnemyCharacter>> loadingAssets;

	TWeakObjectPtr<APawn> cachedPlayerPtr;
	APawn* getPlayerPtr();

	//spawning regions
	TObjectPtr<ULevel2EnemyRegionData> ambientRegionData;
	TMap<TWeakObjectPtr<ALevel2SpawnRegion>, unsigned int> regionMap;
	TArray<ActiveRegion> loadedRegions;

	ActiveRegion& getOrCreateRegion(TWeakObjectPtr<ALevel2SpawnRegion> region);

	//enemy tracking
	TSet<TWeakObjectPtr<ALevel2EnemyCharacter>> enemySet;
	TMap<TWeakObjectPtr<ALevel2EnemyCharacter>, unsigned int> enemyRegions;
	TMap<TSoftClassPtr<ALevel2EnemyCharacter>, unsigned int> enemyCountByType;
	unsigned int enemyCount;

	//region integer mapping
	static inline TMap<TWeakObjectPtr<ALevel2SpawnRegion>, int32> regionToInt;
	static inline TMap<int32, TWeakObjectPtr<ALevel2SpawnRegion>> intToRegion;
	static inline int32 regionCount = 0;

	TSet<TObjectPtr<ULevel2ScriptedEnemySpawn>> triggeredSpawns;

	void spawnEnemy(TSubclassOf<ALevel2EnemyCharacter> enemy, FVector position, int regionID);
	void spawnAmbientCluster(unsigned int clusterSize);
	void spawnCluster(unsigned int clusterSize, TWeakObjectPtr<ALevel2SpawnRegion> region, bool ignoreScore = false);
	void handleScriptedSpawns(ULevel2ScriptedEnemySpawn* data, ActiveRegion& region);

	TSoftClassPtr<ALevel2EnemyCharacter> getRandomEnemy(ActiveRegion& region);

	void handleAmbientTimer();
	void handleRegionTimer(TWeakObjectPtr<ALevel2SpawnRegion> region);

	void handlePreloadedEnemy(FSoftObjectPath loadedEnemy);

public:
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void updateAmbientRegion(ULevel2EnemyRegionData* region);

	void updateAmbientRegionAsync(TSoftObjectPtr<ULevel2EnemyRegionData> region);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void updateAmbientProfile(ULevel2SpawnProfile* profile);

	void updateAmbientProfileAsync(TSoftObjectPtr<ULevel2SpawnProfile> profile);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void updateAmbientSpawns(ULevel2EnemyRegionData* region, ULevel2SpawnProfile* profile);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void updateRegion(ALevel2SpawnRegion* region, ULevel2SpawnProfile* profile, int32 startingSpawns);

	void updateRegionAsync(TWeakObjectPtr<ALevel2SpawnRegion> region, TSoftObjectPtr<ULevel2SpawnProfile> profile, int32 startingSpawns);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void handleAmbientScriptedSpawns(ULevel2ScriptedEnemySpawn* data);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void handleRegionScriptedSpawns(ULevel2ScriptedEnemySpawn* data, ALevel2SpawnRegion* region);

	void handleScriptedSpawnsAsync(TSoftObjectPtr<ULevel2ScriptedEnemySpawn> data, TWeakObjectPtr<ALevel2SpawnRegion> region);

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

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void cleanupEnemies(int32 cleanupRadius = 2000);

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void preloadEnemyType(TSoftClassPtr<ALevel2EnemyCharacter> type);

	void enemyDied(TWeakObjectPtr<ALevel2EnemyCharacter> enemy);

	const TSet<TWeakObjectPtr<ALevel2EnemyCharacter>>& getAllEnemies();

	static TWeakObjectPtr<ALevel2SpawnRegion> getRegion(int32 index);

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void reset();
};

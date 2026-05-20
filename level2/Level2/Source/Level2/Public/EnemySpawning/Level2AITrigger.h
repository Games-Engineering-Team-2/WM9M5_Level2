// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/TriggerBox.h"
#include "EnemySpawning/Level2EnemyRegionData.h"
#include "EnemySpawning/Level2SpawnProfile.h"
#include "EnemySpawning/Level2ScriptedEnemySpawn.h"
#include "EnemySpawning/Level2SpawnRegion.h"

#include "Level2AITrigger.generated.h"

USTRUCT()
struct FRegionChange
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, Category = "Spawning")
    TWeakObjectPtr<ALevel2SpawnRegion> region;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    TSoftObjectPtr<ULevel2SpawnProfile> profile;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    int32 startingSpawns;
};

USTRUCT()
struct FScriptedSpawn
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, Category = "Spawning")
    TWeakObjectPtr<ALevel2SpawnRegion> region;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    TSoftObjectPtr<ULevel2ScriptedEnemySpawn> spawn;
};

/**
 * 
 */
UCLASS()
class LEVEL2_API ALevel2AITrigger : public ATriggerBox
{
	GENERATED_BODY()

public:
    ALevel2AITrigger();

    UPROPERTY(EditAnywhere, Category = "Spawning")
    bool modifyAmbientRegion;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    bool modifyAmbientProfile;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    TSoftObjectPtr<ULevel2EnemyRegionData> ambientRegion;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    TSoftObjectPtr<ULevel2SpawnProfile> ambientProfile;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    TArray<FScriptedSpawn> scriptedSpawns;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    TArray<FRegionChange> regionChanges;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    TArray<TSoftClassPtr<ALevel2EnemyCharacter>> enemiesToPreload;

protected:

    UFUNCTION()
    void OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor);

    void Apply();

    void BeginPlay() override;
};

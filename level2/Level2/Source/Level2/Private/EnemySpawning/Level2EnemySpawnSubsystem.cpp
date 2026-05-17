// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySpawning/Level2EnemySpawnSubsystem.h"
#include <Engine/StreamableManager.h>
#include "EnvironmentQuery/EnvQueryManager.h"
#include "Character/Level2EnemyCharacter.h"
#include "Components/CapsuleComponent.h"

void ULevel2EnemySpawnSubsystem::spawnEnemy(TSubclassOf<ALevel2EnemyCharacter> enemy, FVector position, ActiveRegion& region)
{
    FActorSpawnParameters spawnParams;
    spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, TEXT("Spawning enemy " + enemy->GetName() + " at " + position.ToString()));
    }

    ALevel2EnemyCharacter* spawned = this->GetWorld()->SpawnActor<ALevel2EnemyCharacter>(
        enemy,
        position,
        FRotator::ZeroRotator,
        spawnParams
    );

    enemySet.Add(spawned);

    auto enemyType = TSoftClassPtr<ALevel2EnemyCharacter>(enemy);

    enemyCount++;
    if (!enemyCountByType.Contains(enemyType))
        enemyCountByType.Add(enemyType, 0);
    enemyCountByType[enemyType]++;

    region.enemyCount++;
    if (!region.enemyCountByType.Contains(enemyType))
        region.enemyCountByType.Add(enemyType, 0);
    region.enemyCountByType[TSoftClassPtr<ALevel2EnemyCharacter>(enemy)]++;
}

TSoftClassPtr<ALevel2EnemyCharacter> ULevel2EnemySpawnSubsystem::getRandomEnemy(ActiveRegion& region)
{
    float totalWeight = 0;
    for (auto& weightPair : region.spawnProfile->enemyWeights)
    {
        TSoftClassPtr<ALevel2EnemyCharacter>& type = weightPair.Key;
        if (!region.spawnProfile->enemyCaps.Contains(type) || region.enemyCountByType[type] < region.spawnProfile->enemyCaps[type])
        {
            totalWeight += weightPair.Value;
        }
    }

    float selector = FMath::FRandRange(0, totalWeight);

    for (auto& weightPair : region.spawnProfile->enemyWeights)
    {
        TSoftClassPtr<ALevel2EnemyCharacter>& type = weightPair.Key;
        if (!region.spawnProfile->enemyCaps.Contains(type) || region.enemyCountByType[type] < region.spawnProfile->enemyCaps[type])
        {
            if (selector <= weightPair.Value)
                return type;
            selector -= weightPair.Value;
        }
    }

    return nullptr;
}

void ULevel2EnemySpawnSubsystem::spawnCluster(unsigned int clusterSize, TWeakObjectPtr<ALevel2SpawnRegion> region)
{
    TArray<TSoftClassPtr<ALevel2EnemyCharacter>> chosenTypes;

    ActiveRegion& activeRegion = activeRegions[region];

    for (unsigned int i = 0; i < clusterSize; i++)
    {
        if (activeRegion.enemyCount >= activeRegion.spawnProfile->maxCount)
            break;

        TSoftClassPtr<ALevel2EnemyCharacter> type = getRandomEnemy(activeRegion);
        if (type.IsNull())
            continue;
        chosenTypes.Add(type);
    }

    FEnvQueryRequest request{ region->spawnQuery, getPlayerPtr()};

    FBox bounds = region->GetComponentsBoundingBox();;
    request.SetFloatParam(FName("GridX"), bounds.GetSize()[0]);
    request.SetFloatParam(FName("GridY"), bounds.GetSize()[1]);
    request.SetFloatParam(FName("MinDist"), region->minDist);
    request.SetFloatParam(FName("DesiredDist"), region->desiredDist);
    request.SetFloatParam("x", bounds.GetCenter()[0]);
    request.SetFloatParam("y", bounds.GetCenter()[1]);
    request.SetFloatParam("z", bounds.GetCenter()[2]);

    TWeakObjectPtr<ULevel2EnemySpawnSubsystem> weakThis(this);
    auto handleQueryResult = [chosenTypes, weakThis, &activeRegion](TSharedPtr<FEnvQueryResult> result)
        {
            ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
            if (!thisPtr || !result.IsValid() || !result->IsSuccessful())
                return;

            TArray<FVector> locations;
            for (int i = 0; i < chosenTypes.Num(); i++)
            {
                thisPtr->spawnEnemy(chosenTypes[i].LoadSynchronous(), result->GetItemAsLocation(i), activeRegion);
            }
        };

    request.Execute(EEnvQueryRunMode::AllMatching, FQueryFinishedSignature::CreateLambda(handleQueryResult));
}

void ULevel2EnemySpawnSubsystem::spawnAmbientCluster(unsigned int clusterSize)
{
    TArray<TSoftClassPtr<ALevel2EnemyCharacter>> chosenTypes;

    ActiveRegion& activeRegion = ambientRegion;

    for (unsigned int i = 0; i < clusterSize; i++)
    {
        if (activeRegion.enemyCount >= activeRegion.spawnProfile->maxCount)
            break;

        TSoftClassPtr<ALevel2EnemyCharacter> type = getRandomEnemy(activeRegion);
        if (type.IsNull())
            continue;
        chosenTypes.Add(type);
    }

    FEnvQueryRequest request{ ambientRegionData->spawnQuery, getPlayerPtr() };

    request.SetFloatParam(FName("MinDist"), ambientRegionData->minDist);
    request.SetFloatParam(FName("MaxDist"), ambientRegionData->maxDist);
    request.SetFloatParam(FName("DesiredDist"), ambientRegionData->desiredDist);

    TWeakObjectPtr<ULevel2EnemySpawnSubsystem> weakThis(this);
    auto handleQueryResult = [chosenTypes, weakThis, &activeRegion](TSharedPtr<FEnvQueryResult> result)
        {
            ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
            if (!thisPtr || !result.IsValid() || !result->IsSuccessful())
                return;

            TArray<FVector> locations;
            for (int i = 0; i < chosenTypes.Num(); i++)
            {
                thisPtr->spawnEnemy(chosenTypes[i].LoadSynchronous(), result->GetItemAsLocation(i), activeRegion);
            }
        };

    request.Execute(EEnvQueryRunMode::AllMatching, FQueryFinishedSignature::CreateLambda(handleQueryResult));
}

void ULevel2EnemySpawnSubsystem::handleAmbientTimer()
{
    if (ambientRegion.enemyCount < ambientRegion.spawnProfile->targetCount)
    {
        float bias = ambientRegion.enemyCount / (float)ambientRegion.spawnProfile->targetCount;
        spawnAmbientCluster(ambientRegion.spawnProfile->clusterSize);
        if (bias < FMath::FRand())
            spawnAmbientCluster(ambientRegion.spawnProfile->clusterSize); //chance of spawning 2 clusters per trigger if current enemy count is below target count
    }
    else
    {
        float bias = 1 - (ambientRegion.spawnProfile->maxCount - ambientRegion.enemyCount) / (float)(ambientRegion.spawnProfile->maxCount - ambientRegion.spawnProfile->targetCount);
        if (bias < FMath::FRand())
            spawnAmbientCluster(ambientRegion.spawnProfile->clusterSize); //chance of skipping spawn per trigger if current enemy count is above target count
    }
}

void ULevel2EnemySpawnSubsystem::handleRegionTimer(TWeakObjectPtr<ALevel2SpawnRegion> region)
{
    if (!region.IsValid() || !activeRegions.Contains(region))
    {
        //TODO: handle invalid regions
        return;
    }

    ActiveRegion& activeRegion = activeRegions[region];

    if (activeRegion.enemyCount < activeRegion.spawnProfile->targetCount)
    {
        float bias = activeRegion.enemyCount / (float)activeRegion.spawnProfile->targetCount;
        spawnCluster(activeRegion.spawnProfile->clusterSize, region);
        if (bias < FMath::FRand())
            spawnCluster(activeRegion.spawnProfile->clusterSize, region); //chance of spawning 2 clusters per trigger if current enemy count is below target count
    }
    else
    {
        float bias = 1 - (activeRegion.spawnProfile->maxCount - activeRegion.enemyCount) / (float)(activeRegion.spawnProfile->maxCount - activeRegion.spawnProfile->targetCount);
        if (bias < FMath::FRand())
            spawnCluster(activeRegion.spawnProfile->clusterSize, region); //chance of skipping spawn per trigger if current enemy count is above target count
    }
}

APawn* ULevel2EnemySpawnSubsystem::getPlayerPtr()
{
    if (!cachedPlayerPtr.IsValid())
    {
        if (APlayerController* playerController = GetWorld()->GetFirstPlayerController())
        {
            cachedPlayerPtr = playerController->GetPawn();
        }
    }
    return cachedPlayerPtr.Get();
}

void ULevel2EnemySpawnSubsystem::updateAmbientRegion(ULevel2EnemyRegionData* region)
{
    ambientRegionData = region;
}

void ULevel2EnemySpawnSubsystem::updateAmbientProfile(ULevel2SpawnProfile* profile)
{
    ambientRegion.spawnProfile = profile;
    for (auto& enemyType : profile->enemyWeights)
    {
        preloadEnemyType(enemyType.Key);
    }

    if (profile->spawnRate > 0)
        startAmbientSpawning();
    else
        stopAmbientSpawning();
}

void ULevel2EnemySpawnSubsystem::updateAmbientSpawns(ULevel2EnemyRegionData* region, ULevel2SpawnProfile* profile)
{
    updateAmbientRegion(region);
    updateAmbientProfile(profile);
}

void ULevel2EnemySpawnSubsystem::updateRegion(ALevel2SpawnRegion* region, ULevel2SpawnProfile* profile)
{
    if (!activeRegions.Contains(region))
    {
        activeRegions.Add(region);
        activeRegions[region].spawnProfile = profile;
        startSpawning(region);
    }

    for (auto& enemyType : profile->enemyWeights)
    {
        preloadEnemyType(enemyType.Key);
    }
}

void ULevel2EnemySpawnSubsystem::preloadEnemyType(TSoftClassPtr<ALevel2EnemyCharacter> type)
{
    //TODO: implement preloading
}

void ULevel2EnemySpawnSubsystem::handleAmbientScriptedSpawns(ULevel2ScriptedEnemySpawn* data)
{
    handleScriptedSpawns(data, ambientRegion);
}

void ULevel2EnemySpawnSubsystem::handleRegionScriptedSpawns(ULevel2ScriptedEnemySpawn* data, ALevel2SpawnRegion* region)
{
    handleScriptedSpawns(data, activeRegions[region]);
}

void ULevel2EnemySpawnSubsystem::handleScriptedSpawns(ULevel2ScriptedEnemySpawn* data, ActiveRegion& region)
{
    if (triggeredSpawns.Contains(data))
        return;

    triggeredSpawns.Add(data);
    for (auto& instance : data->spawns)
    {
        TSubclassOf<ALevel2EnemyCharacter> loadedClass = instance.enemy.LoadSynchronous();
        if (!loadedClass)
            continue;

        FEnvQueryRequest request{ data->spawnQuery, getPlayerPtr()};
        request.SetFloatParam("x", instance.position[0]);
        request.SetFloatParam("y", instance.position[1]);
        request.SetFloatParam("z", instance.position[2]);
        TWeakObjectPtr<ULevel2EnemySpawnSubsystem> weakThis(this);

        auto handleQueryResult = [loadedClass, weakThis, &region](TSharedPtr<FEnvQueryResult> result)
            {
                if (GEngine)
                {
                    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, TEXT("Scripted lambda returned"));
                }
                ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
                if (!thisPtr || !result.IsValid() || !result->IsSuccessful())
                    return;

                TArray<FVector> locations;
                thisPtr->spawnEnemy(loadedClass, result->GetItemAsLocation(0), region);
            };

        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, TEXT("Spawning scripted enemy " + loadedClass->GetName()));
        }

        request.Execute(EEnvQueryRunMode::SingleResult, FQueryFinishedSignature::CreateLambda(handleQueryResult));
    }
}

void ULevel2EnemySpawnSubsystem::startAmbientSpawning()
{
    if (UWorld* world = GetWorld())
    {
        world->GetTimerManager().SetTimer(ambientRegion.timerHandle, this, &ULevel2EnemySpawnSubsystem::handleAmbientTimer, ambientRegion.spawnProfile->spawnRate, true);
    }
}

void ULevel2EnemySpawnSubsystem::stopAmbientSpawning()
{
    if (UWorld* world = GetWorld())
    {
        world->GetTimerManager().ClearTimer(ambientRegion.timerHandle);
    }
}

void ULevel2EnemySpawnSubsystem::startSpawning(ALevel2SpawnRegion* region)
{
    if (UWorld* world = GetWorld())
    {
        ActiveRegion activeRegion = activeRegions[region];

        FTimerDelegate delegate;
        delegate.BindUObject(
            this,
            &ULevel2EnemySpawnSubsystem::handleRegionTimer,
            TWeakObjectPtr<ALevel2SpawnRegion>(region)
        );

        world->GetTimerManager().SetTimer(activeRegion.timerHandle, delegate, activeRegion.spawnProfile->spawnRate, true);
    }
}

void ULevel2EnemySpawnSubsystem::stopSpawning(ALevel2SpawnRegion* region)
{
    if (UWorld* world = GetWorld())
    {
        world->GetTimerManager().ClearTimer(activeRegions[region].timerHandle);
    }
}

void ULevel2EnemySpawnSubsystem::pauseSpawning(bool newState)
{
    if (UWorld* World = GetWorld())
    {
        if (ambientRegion.timerHandle.IsValid())
        {
            if (newState)
                World->GetTimerManager().PauseTimer(ambientRegion.timerHandle);
            else
                World->GetTimerManager().UnPauseTimer(ambientRegion.timerHandle);
        }

        for (auto& region : activeRegions)
        {
            if (region.Value.timerHandle.IsValid())
            {
                if (newState)
                    World->GetTimerManager().PauseTimer(region.Value.timerHandle);
                else
                    World->GetTimerManager().UnPauseTimer(region.Value.timerHandle);
            }
        }
    }
}

void ULevel2EnemySpawnSubsystem::enemyDied(TWeakObjectPtr<ALevel2EnemyCharacter> enemy)
{
    if (enemySet.Contains(enemy))
    {
        enemySet.Remove(enemy);

        ActiveRegion* region = enemyRegions[enemy];
        TSoftClassPtr<ALevel2EnemyCharacter> type{ enemy->GetClass() };

        enemyCount--;
        enemyCountByType[type]--;

        region->enemyCount--;
        region->enemyCountByType[type]--;
    }
}

const TSet<TWeakObjectPtr<ALevel2EnemyCharacter>>& ULevel2EnemySpawnSubsystem::getAllEnemies()
{
    return enemySet;
}

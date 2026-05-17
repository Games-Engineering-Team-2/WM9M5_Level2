// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySpawning/Level2EnemySpawnSubsystem.h"
#include <Engine/StreamableManager.h>
#include "EnvironmentQuery/EnvQueryManager.h"
#include "Character/Level2EnemyCharacter.h"
#include "Components/CapsuleComponent.h"

void ULevel2EnemySpawnSubsystem::spawnEnemy(TSubclassOf<ALevel2EnemyCharacter> enemy, FVector position)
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

    currentEnemyCount++;
    currentEnemyCountByType[TSoftClassPtr<ALevel2EnemyCharacter>(enemy)]++;
}

TSoftClassPtr<ALevel2EnemyCharacter> ULevel2EnemySpawnSubsystem::getRandomEnemy()
{
    float totalWeight = 0;
    for (auto& weightPair : currentRegionData->enemyWeights)
    {
        TSoftClassPtr<ALevel2EnemyCharacter>& type = weightPair.Key;
        if (!currentRegionData->enemyCaps.Contains(type) || currentEnemyCountByType[type] < currentRegionData->enemyCaps[type])
        {
            totalWeight += weightPair.Value;
        }
    }

    float selector = FMath::FRandRange(0, totalWeight);

    for (auto& weightPair : currentRegionData->enemyWeights)
    {
        TSoftClassPtr<ALevel2EnemyCharacter>& type = weightPair.Key;
        if (!currentRegionData->enemyCaps.Contains(type) || currentEnemyCountByType[type] < currentRegionData->enemyCaps[type])
        {
            if (selector <= weightPair.Value)
                return type;
            selector -= weightPair.Value;
        }
    }

    return nullptr;
}

void ULevel2EnemySpawnSubsystem::spawnCluster(unsigned int clusterSize)
{
    TArray<TSoftClassPtr<ALevel2EnemyCharacter>> chosenTypes;
    for (unsigned int i = 0; i < clusterSize; i++)
    {
        if (currentEnemyCount >= currentRegionData->maxCount)
            break;

        TSoftClassPtr<ALevel2EnemyCharacter> type = getRandomEnemy();
        if (type.IsNull())
            continue;
        chosenTypes.Add(type);
    }

    FEnvQueryRequest request{ currentRegionData->spawnQuery, getPlayerPtr()};
    request.SetFloatParam(FName("MinDist"), currentRegionData->minDist);
    request.SetFloatParam(FName("MaxDist"), currentRegionData->maxDist);
    request.SetFloatParam(FName("DesiredDist"), currentRegionData->desiredDist);
    TWeakObjectPtr<ULevel2EnemySpawnSubsystem> weakThis(this);

    auto handleQueryResult = [chosenTypes, weakThis](TSharedPtr<FEnvQueryResult> result)
        {
            ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
            if (!thisPtr || !result.IsValid() || !result->IsSuccessful())
                return;

            TArray<FVector> locations;
            for (int i = 0; i < chosenTypes.Num(); i++)
            {
                thisPtr->spawnEnemy(chosenTypes[i].LoadSynchronous(), result->GetItemAsLocation(i));
            }
        };

    request.Execute(EEnvQueryRunMode::AllMatching, FQueryFinishedSignature::CreateLambda(handleQueryResult));
}

void ULevel2EnemySpawnSubsystem::handleTimer()
{
    if (currentEnemyCount < currentRegionData->targetCount)
    {
        float bias = currentEnemyCount / (float)currentRegionData->targetCount;
        spawnCluster(currentRegionData->clusterSize);
        if (bias < FMath::FRand())
            spawnCluster(currentRegionData->clusterSize); //chance of spawning 2 clusters per trigger if current enemy count is below target count
    }
    else
    {
        float bias = 1 - (currentRegionData->maxCount - currentEnemyCount) / (float)(currentRegionData->maxCount - currentRegionData->targetCount);
        if (bias < FMath::FRand())
            spawnCluster(currentRegionData->clusterSize); //chance of skipping spawn per trigger if current enemy count is above target count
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

void ULevel2EnemySpawnSubsystem::updateSpawnValues(ULevel2EnemyRegionData* data)
{
    currentRegionData = data;

    for (auto& enemyType : data->enemyWeights)
    {
        preloadEnemyType(enemyType.Key);
    }

    if (data->spawnRate > 0)
        startSpawning();
    else
        stopSpawning();
}

void ULevel2EnemySpawnSubsystem::preloadEnemyType(TSoftClassPtr<ALevel2EnemyCharacter> type)
{
    //TODO: implement preloading
    if (!currentEnemyCountByType.Contains(type))
        currentEnemyCountByType.Add(type, 0);
}

void ULevel2EnemySpawnSubsystem::handleScriptedSpawns(ULevel2ScriptedEnemySpawn* data)
{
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

        auto handleQueryResult = [loadedClass, weakThis](TSharedPtr<FEnvQueryResult> result)
            {
                if (GEngine)
                {
                    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, TEXT("Scripted lambda returned"));
                }
                ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
                if (!thisPtr || !result.IsValid() || !result->IsSuccessful())
                    return;

                TArray<FVector> locations;
                thisPtr->spawnEnemy(loadedClass, result->GetItemAsLocation(0));
            };

        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, TEXT("Spawning scripted enemy " + loadedClass->GetName()));
        }

        request.Execute(EEnvQueryRunMode::SingleResult, FQueryFinishedSignature::CreateLambda(handleQueryResult));
    }
}

void ULevel2EnemySpawnSubsystem::startSpawning()
{
    if (UWorld* world = GetWorld())
    {
        world->GetTimerManager().SetTimer(timerHandle, this, &ULevel2EnemySpawnSubsystem::handleTimer, currentRegionData->spawnRate, true);
    }
}

void ULevel2EnemySpawnSubsystem::stopSpawning()
{
    if (UWorld* world = GetWorld())
    {
        world->GetTimerManager().ClearTimer(timerHandle);
    }
}

void ULevel2EnemySpawnSubsystem::pauseSpawning(bool newState)
{
    if (UWorld* World = GetWorld())
    {
        if (timerHandle.IsValid())
        {
            if (newState)
                World->GetTimerManager().PauseTimer(timerHandle);
            else
                World->GetTimerManager().UnPauseTimer(timerHandle);
        }
    }
}

void ULevel2EnemySpawnSubsystem::enemyDied(TWeakObjectPtr<ALevel2EnemyCharacter> enemy)
{
    if (enemySet.Contains(enemy))
    {
        enemySet.Remove(enemy);
        currentEnemyCount--;
        currentEnemyCountByType[TSoftClassPtr<ALevel2EnemyCharacter>(enemy->GetClass())]--;
    }
}

const TSet<TWeakObjectPtr<ALevel2EnemyCharacter>>& ULevel2EnemySpawnSubsystem::getAllEnemies()
{
    return enemySet;
}

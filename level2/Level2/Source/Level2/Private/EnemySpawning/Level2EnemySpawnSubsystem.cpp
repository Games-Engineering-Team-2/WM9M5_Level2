// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySpawning/Level2EnemySpawnSubsystem.h"
#include <Engine/StreamableManager.h>
#include "EnvironmentQuery/EnvQueryManager.h"
#include "Character/Level2EnemyCharacter.h"
#include "Components/CapsuleComponent.h"
#include <vector>

void ULevel2EnemySpawnSubsystem::spawnEnemy(TSubclassOf<ALevel2EnemyCharacter> enemy, FVector position, int regionID)
{
    FActorSpawnParameters spawnParams;
    spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    ALevel2EnemyCharacter* spawned = this->GetWorld()->SpawnActor<ALevel2EnemyCharacter>(
        enemy,
        position,
        FRotator::ZeroRotator,
        spawnParams
    );

    auto enemyType = TSoftClassPtr<ALevel2EnemyCharacter>(enemy);

    enemyCount++;
    if (!enemyCountByType.Contains(enemyType))
        enemyCountByType.Add(enemyType, 0);
    enemyCountByType[enemyType]++;

    ActiveRegion& region = loadedRegions[regionID];
    region.enemyCount++;
    if (!region.enemyCountByType.Contains(enemyType))
        region.enemyCountByType.Add(enemyType, 0);
    region.enemyCountByType[TSoftClassPtr<ALevel2EnemyCharacter>(enemy)]++;

    enemySet.Add(spawned);
    enemyRegions.Add(spawned, regionID);
}

TSoftClassPtr<ALevel2EnemyCharacter> ULevel2EnemySpawnSubsystem::getRandomEnemy(ActiveRegion& region)
{
    float totalWeight = 0;
    for (auto& weightPair : region.spawnProfile->enemyWeights)
    {
        TSoftClassPtr<ALevel2EnemyCharacter>& type = weightPair.Key;

        if (!region.spawnProfile->enemyCaps.Contains(type) || !region.enemyCountByType.Contains(type) || region.enemyCountByType[type] < region.spawnProfile->enemyCaps[type])
        {
            totalWeight += weightPair.Value;
        }
    }

    float selector = FMath::FRandRange(0, totalWeight);

    for (auto& weightPair : region.spawnProfile->enemyWeights)
    {
        TSoftClassPtr<ALevel2EnemyCharacter>& type = weightPair.Key;
        if (!region.spawnProfile->enemyCaps.Contains(type) || !region.enemyCountByType.Contains(type) || region.enemyCountByType[type] < region.spawnProfile->enemyCaps[type])
        {
            if (selector <= weightPair.Value)
                return type;
            selector -= weightPair.Value;
        }
    }

    return nullptr;
}

#include "Components/BrushComponent.h"
#include <numeric>
#include <random>

void ULevel2EnemySpawnSubsystem::spawnCluster(unsigned int clusterSize, TWeakObjectPtr<ALevel2SpawnRegion> region, bool ignoreScore)
{
    TArray<TSoftClassPtr<ALevel2EnemyCharacter>> chosenTypes;

    int regionID = regionMap[region];
    ActiveRegion& activeRegion = loadedRegions[regionID];

    for (unsigned int i = 0; i < clusterSize; i++)
    {
        if (!ignoreScore && activeRegion.enemyCount >= activeRegion.spawnProfile->maxCount)
            break;

        TSoftClassPtr<ALevel2EnemyCharacter> type = getRandomEnemy(activeRegion);
        if (type.IsNull())
            continue;
        chosenTypes.Add(type);
    }

    FEnvQueryRequest request{ region->spawnQuery, getPlayerPtr()};

    FBox bounds = region->GetBrushComponent()->Bounds.GetBox();
    float radius = bounds.GetSize().GetAbsMax() / 2;
    request.SetFloatParam(FName("GridRadius"), radius);
    request.SetFloatParam(FName("GridStep"), region->stepSize);
    request.SetFloatParam(FName("MinDist"), region->minDist);
    request.SetFloatParam(FName("DesiredDist"), region->desiredDist);
    request.SetFloatParam(FName("RegionIndex"), regionToInt[region]);
    request.SetFloatParam("x", bounds.GetCenter()[0]);
    request.SetFloatParam("y", bounds.GetCenter()[1]);
    request.SetFloatParam("z", bounds.GetCenter()[2]);

    TWeakObjectPtr<ULevel2EnemySpawnSubsystem> weakThis(this);
    auto handleQueryResult = [chosenTypes, weakThis, regionID, ignoreScore](TSharedPtr<FEnvQueryResult> result)
        {
            ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
            if (!thisPtr || !result.IsValid() || !result->IsSuccessful())
                return;

            std::vector<int> indexes;
            if (ignoreScore)
            {
                indexes.resize(result->Items.Num());
                std::iota(indexes.begin(), indexes.end(), 0);
                std::random_device rd;
                std::mt19937 g(rd());
                std::shuffle(indexes.begin(), indexes.end(), g);
            }
            else
            {
                indexes.resize(chosenTypes.Num());
                std::iota(indexes.begin(), indexes.end(), 0);
            }

            for (int i = 0; i < chosenTypes.Num(); i++)
            {
                auto name = chosenTypes[i].GetUniqueID();
                if (thisPtr->loadedAssets.Contains(name))
                    thisPtr->spawnEnemy(thisPtr->loadedAssets[name], result->GetItemAsLocation(i), 0);
                else
                {
                    FVector location = result->GetItemAsLocation(i);
                    auto loadLambda = [weakThis, name, location]()
                        {
                            ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
                            if (!thisPtr)
                                return;

                            thisPtr->handlePreloadedEnemy(name);
                            thisPtr->spawnEnemy(thisPtr->loadedAssets[name], location, 0);
                        };
                    thisPtr->loadingAssets.Add(name, chosenTypes[i]);
                    thisPtr->streamableManager.RequestAsyncLoad(name, FStreamableDelegate::CreateLambda(loadLambda));
                }
            }
        };

    request.Execute(EEnvQueryRunMode::AllMatching, FQueryFinishedSignature::CreateLambda(handleQueryResult));
}

void ULevel2EnemySpawnSubsystem::spawnAmbientCluster(unsigned int clusterSize)
{
    TArray<TSoftClassPtr<ALevel2EnemyCharacter>> chosenTypes;

    ActiveRegion& activeRegion = loadedRegions[0];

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

            for (int i = 0; i < chosenTypes.Num(); i++)
            {
                auto name = chosenTypes[i].GetUniqueID();
                if (thisPtr->loadedAssets.Contains(name))
                    thisPtr->spawnEnemy(thisPtr->loadedAssets[name], result->GetItemAsLocation(i), 0);
                else
                {
                    FVector location = result->GetItemAsLocation(i);
                    auto loadLambda = [weakThis, name, location]()
                        {
                            ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
                            if (!thisPtr)
                                return;

                            thisPtr->handlePreloadedEnemy(name);
                            thisPtr->spawnEnemy(thisPtr->loadedAssets[name], location, 0);
                        };
                    thisPtr->loadingAssets.Add(name, chosenTypes[i]);
                    thisPtr->streamableManager.RequestAsyncLoad(name, FStreamableDelegate::CreateLambda(loadLambda));
                }
            }
        };

    request.Execute(EEnvQueryRunMode::AllMatching, FQueryFinishedSignature::CreateLambda(handleQueryResult));
}

void ULevel2EnemySpawnSubsystem::handleAmbientTimer()
{
    ActiveRegion& ambientRegion = loadedRegions[0];

    if (ambientRegion.spawnProfile == nullptr || ambientRegionData == nullptr)
        return;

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
    if (!region.IsValid() || !regionMap.Contains(region))
    {
        //TODO: handle invalid regions
        return;
    }

    ActiveRegion& activeRegion = loadedRegions[regionMap[region]];

    if (activeRegion.spawnProfile == nullptr)
        return;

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

void ULevel2EnemySpawnSubsystem::handlePreloadedEnemy(FSoftObjectPath loadedEnemy)
{
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, FString("Preloaded ") + loadedEnemy.GetAssetName());
    }

    if (!loadedAssets.Contains(loadedEnemy))
        loadedAssets.Add(loadedEnemy, loadingAssets[loadedEnemy].Get());
    loadingAssets.Remove(loadedEnemy);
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

ActiveRegion& ULevel2EnemySpawnSubsystem::getOrCreateRegion(TWeakObjectPtr<ALevel2SpawnRegion> region)
{
    if (!regionMap.Contains(region))
    {
        loadedRegions.Add({ (unsigned int)loadedRegions.Num() });
        regionMap.Add(region, loadedRegions.Num() - 1);
        return loadedRegions.Last();
    }
    else
    {
        return loadedRegions[regionMap[region]];
    }
}

void ULevel2EnemySpawnSubsystem::updateAmbientRegion(ULevel2EnemyRegionData* region)
{
    ambientRegionData = region;
    if (region == nullptr)
        stopAmbientSpawning();
}

void ULevel2EnemySpawnSubsystem::updateAmbientRegionAsync(TSoftObjectPtr<ULevel2EnemyRegionData> region)
{
    if (region.IsNull())
        return;

    TWeakObjectPtr<ULevel2EnemySpawnSubsystem> weakThis(this);
    auto lambda = [region, weakThis]()
        {
            ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
            if (!thisPtr)
                return;

            if (region.IsValid())
                thisPtr->updateAmbientRegion(region.Get());
        };
    streamableManager.RequestAsyncLoad(region.GetUniqueID(), FStreamableDelegate::CreateLambda(lambda));
}

void ULevel2EnemySpawnSubsystem::updateAmbientProfile(ULevel2SpawnProfile* profile)
{
    loadedRegions[0].spawnProfile = profile;

    if (profile == nullptr)
        return stopAmbientSpawning();

    for (auto& enemyType : profile->enemyWeights)
    {
        preloadEnemyType(enemyType.Key);
    }

    if (profile->spawnRate > 0)
        startAmbientSpawning();
    else
        stopAmbientSpawning();
}

void ULevel2EnemySpawnSubsystem::updateAmbientProfileAsync(TSoftObjectPtr<ULevel2SpawnProfile> profile)
{
    if (profile.IsNull())
        return;

    TWeakObjectPtr<ULevel2EnemySpawnSubsystem> weakThis(this);
    auto lambda = [profile, weakThis]()
        {
            ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
            if (!thisPtr)
                return;

            if (profile.IsValid())
                thisPtr->updateAmbientProfile(profile.Get());
        };
    streamableManager.RequestAsyncLoad(profile.GetUniqueID(), FStreamableDelegate::CreateLambda(lambda));
}

void ULevel2EnemySpawnSubsystem::updateAmbientSpawns(ULevel2EnemyRegionData* region, ULevel2SpawnProfile* profile)
{
    updateAmbientRegion(region);
    updateAmbientProfile(profile);
}

void ULevel2EnemySpawnSubsystem::updateRegion(ALevel2SpawnRegion* region, ULevel2SpawnProfile* profile, int32 startingSpawns)
{
    if (region == nullptr)
        return;

    if (profile == nullptr)
        return stopSpawning(region);

    getOrCreateRegion(region).spawnProfile = profile;
    startSpawning(region);

    if (startingSpawns > 0)
        spawnCluster(startingSpawns, region, true);
}

void ULevel2EnemySpawnSubsystem::updateRegionAsync(TWeakObjectPtr<ALevel2SpawnRegion> region, TSoftObjectPtr<ULevel2SpawnProfile> profile, int32 startingSpawns)
{
    if (!region.IsValid())
        return;

    TWeakObjectPtr<ULevel2EnemySpawnSubsystem> weakThis(this);
    auto lambda = [region, profile, startingSpawns, weakThis]()
        {
            ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
            if (!thisPtr)
                return;

            if (profile.IsValid())
                thisPtr->updateRegion(region.Get(), profile.Get(), startingSpawns);
        };
    if (profile.IsNull())
        stopSpawning(region.Get());
    else
        streamableManager.RequestAsyncLoad(profile.GetUniqueID(), FStreamableDelegate::CreateLambda(lambda));
}

void ULevel2EnemySpawnSubsystem::preloadEnemyType(TSoftClassPtr<ALevel2EnemyCharacter> type)
{
    //TODO: implement preloading
    auto name = type.GetUniqueID();
    if (!loadingAssets.Contains(name) && !loadedAssets.Contains(name))
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, FString("Preloading ") + name.GetAssetName());
        }
        loadingAssets.Add(name, type);
        streamableManager.RequestAsyncLoad(type.ToSoftObjectPath(), FStreamableDelegate::CreateUObject(this, &ULevel2EnemySpawnSubsystem::handlePreloadedEnemy, name));
    }
}

void ULevel2EnemySpawnSubsystem::handleAmbientScriptedSpawns(ULevel2ScriptedEnemySpawn* data)
{
    handleScriptedSpawns(data, loadedRegions[0]);
}

void ULevel2EnemySpawnSubsystem::handleRegionScriptedSpawns(ULevel2ScriptedEnemySpawn* data, ALevel2SpawnRegion* region)
{
    if (region == nullptr)
        return;

    handleScriptedSpawns(data, getOrCreateRegion(region));
}

void ULevel2EnemySpawnSubsystem::handleScriptedSpawnsAsync(TSoftObjectPtr<ULevel2ScriptedEnemySpawn> data, TWeakObjectPtr<ALevel2SpawnRegion> region)
{
    TWeakObjectPtr<ULevel2EnemySpawnSubsystem> weakThis(this);
    auto lambda = [data, region, weakThis]()
        {
            ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
            if (!thisPtr)
                return;

            if (data.IsValid())
            {
                if (region.IsValid())
                    thisPtr->handleRegionScriptedSpawns(data.Get(), region.Get());
                else
                    thisPtr->handleAmbientScriptedSpawns(data.Get());
            }
        };
    streamableManager.RequestAsyncLoad(data.GetUniqueID(), FStreamableDelegate::CreateLambda(lambda));
}

void ULevel2EnemySpawnSubsystem::handleScriptedSpawns(ULevel2ScriptedEnemySpawn* data, ActiveRegion& region)
{
    if (triggeredSpawns.Contains(data))
        return;

    int regionID = region.myID;

    triggeredSpawns.Add(data);
    for (auto& instance : data->spawns)
    {
        if (instance.enemy.IsNull())
            continue;

        FEnvQueryRequest request{ data->spawnQuery, getPlayerPtr()};
        request.SetFloatParam("x", instance.position[0]);
        request.SetFloatParam("y", instance.position[1]);
        request.SetFloatParam("z", instance.position[2]);
        TWeakObjectPtr<ULevel2EnemySpawnSubsystem> weakThis(this);

        auto enemy = instance.enemy;

        auto handleQueryResult = [enemy, weakThis, regionID](TSharedPtr<FEnvQueryResult> result)
            {
                ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
                if (!thisPtr || !result.IsValid() || !result->IsSuccessful())
                    return;

                FVector location = result->GetItemAsLocation(0);

                auto name = enemy.GetUniqueID();
                if (thisPtr->loadedAssets.Contains(name))
                    thisPtr->spawnEnemy(enemy.Get(), location, regionID);
                else
                {
                    auto spawnLambda = [location, regionID, enemy, weakThis]()
                        {
                            ULevel2EnemySpawnSubsystem* thisPtr = weakThis.Get();
                            if (!thisPtr)
                                return;
                            thisPtr->handlePreloadedEnemy(enemy.GetUniqueID());
                            thisPtr->spawnEnemy(enemy.Get(), location, regionID);
                        };
                    thisPtr->loadingAssets.Add(name, enemy);
                    thisPtr->streamableManager.RequestAsyncLoad(name, FStreamableDelegate::CreateLambda(spawnLambda));
                }
            };

        request.Execute(EEnvQueryRunMode::SingleResult, FQueryFinishedSignature::CreateLambda(handleQueryResult));
    }
}

void ULevel2EnemySpawnSubsystem::startAmbientSpawning()
{
    if (UWorld* world = GetWorld())
    {
        world->GetTimerManager().SetTimer(loadedRegions[0].timerHandle, this, &ULevel2EnemySpawnSubsystem::handleAmbientTimer, loadedRegions[0].spawnProfile->spawnRate, true);
    }
}

void ULevel2EnemySpawnSubsystem::stopAmbientSpawning()
{
    if (UWorld* world = GetWorld())
    {
        world->GetTimerManager().ClearTimer(loadedRegions[0].timerHandle);
    }
}

void ULevel2EnemySpawnSubsystem::cleanupEnemies(int32 cleanupRadius)
{
    APawn* player = getPlayerPtr();
    FVector playerPos = player->GetActorLocation();

    TSet<TWeakObjectPtr<ALevel2EnemyCharacter>> toCull = {};

    for (auto& enemy : enemySet)
    {
        if (!enemy.IsValid())
            toCull.Add(enemy);
        else
        {
            FVector enemyPos = enemy->GetActorLocation();
            float distSq = enemyPos.DistSquared2D(enemyPos, playerPos);
            if (distSq > cleanupRadius * cleanupRadius && loadedRegions[enemyRegions[enemy]].spawnProfile == nullptr)
            {
                toCull.Add(enemy);
            }
        }
    }

    for (auto& enemy : toCull)
    {
        enemySet.Remove(enemy);
        enemy->EndSelf();
    }
}

void ULevel2EnemySpawnSubsystem::startSpawning(ALevel2SpawnRegion* region)
{
    if (UWorld* world = GetWorld())
    {
        ActiveRegion activeRegion = loadedRegions[regionMap[region]];

        TWeakObjectPtr<ALevel2SpawnRegion> regionPtr{ region };

        FTimerDelegate delegate;
        delegate.BindUObject(
            this,
            &ULevel2EnemySpawnSubsystem::handleRegionTimer,
            regionPtr
        );

        world->GetTimerManager().SetTimer(activeRegion.timerHandle, delegate, activeRegion.spawnProfile->spawnRate, true);

        int32 regionInt = regionCount++;
        regionToInt.Add(regionPtr, regionInt);
        intToRegion.Add(regionInt, regionPtr);
    }
}

void ULevel2EnemySpawnSubsystem::stopSpawning(ALevel2SpawnRegion* region)
{
    if (!regionMap.Contains(region))
        return;

    int regionID = regionMap[region];
    ActiveRegion& aRegion = loadedRegions[regionID];
    if (aRegion.spawnProfile == nullptr && !aRegion.timerHandle.IsValid())
    {
        return;
    }

    if (UWorld* world = GetWorld())
    {
        world->GetTimerManager().ClearTimer(aRegion.timerHandle);
        aRegion.timerHandle.Invalidate();
    }

    //int32 regionInt = regionToInt[region];
    //regionToInt.Remove(region);
    //intToRegion.Remove(regionInt);

    aRegion.spawnProfile = nullptr;

    cleanupEnemies();
}

void ULevel2EnemySpawnSubsystem::pauseSpawning(bool newState)
{
    if (UWorld* World = GetWorld())
    {
        for (auto& region : loadedRegions)
        {
            if (region.timerHandle.IsValid())
            {
                if (newState)
                    World->GetTimerManager().PauseTimer(region.timerHandle);
                else
                    World->GetTimerManager().UnPauseTimer(region.timerHandle);
            }
        }
    }
}

void ULevel2EnemySpawnSubsystem::enemyDied(TWeakObjectPtr<ALevel2EnemyCharacter> enemy)
{
    if (enemySet.Contains(enemy))
    {
        enemySet.Remove(enemy);

        int regionID = enemyRegions[enemy];
        ActiveRegion& region = loadedRegions[regionID];
        TSoftClassPtr<ALevel2EnemyCharacter> type{ enemy->GetClass() };

        enemyCount--;
        enemyCountByType[type]--;

        region.enemyCount--;
        region.enemyCountByType[type]--;
    }
}

const TSet<TWeakObjectPtr<ALevel2EnemyCharacter>>& ULevel2EnemySpawnSubsystem::getAllEnemies()
{
    return enemySet;
}


TWeakObjectPtr<ALevel2SpawnRegion> ULevel2EnemySpawnSubsystem::getRegion(int32 index)
{
    //if (GEngine)
    //{
    //    FString indexStr = FString::FromInt(index);
    //    FString name = intToRegion.Contains(index) ? intToRegion[index]->GetActorNameOrLabel() : "???";
    //    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, FString("Region index ") + indexStr + FString(" maps to ") + name);
    //}
    if (intToRegion.Contains(index))
    {
        auto toReturn = intToRegion[index];
        if (toReturn.IsValid())
            return toReturn;
        else
            return nullptr;
    }
    return nullptr;
}

void ULevel2EnemySpawnSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    intToRegion = {};
    regionToInt = {};
    regionCount = 0;
    loadedRegions.Add({0});
}

void ULevel2EnemySpawnSubsystem::Deinitialize()
{
    intToRegion = {};
    regionToInt = {};
    regionCount = 0;
}

void ULevel2EnemySpawnSubsystem::reset()
{
    intToRegion = {};
    regionToInt = {};
    regionCount = 0;

    stopAmbientSpawning();
    for (auto& region : regionMap)
    {
        if (region.Key.IsValid())
            stopSpawning(region.Key.Get());
    }

    for (auto& enemy : enemySet)
    {
        if (enemy.IsValid())
            enemy->EndSelf();
    }

    cachedPlayerPtr = nullptr;
    ambientRegionData = nullptr;
    regionMap.Empty();
    triggeredSpawns.Empty();
    loadedRegions.Empty();
    enemySet.Empty();
    enemyRegions.Empty();
    enemyCountByType.Empty();

    loadedRegions.Add({ 0 });
}

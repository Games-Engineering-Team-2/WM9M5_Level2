// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemySpawning/Level2VolumeContext.h"
#include "EnemySpawning/Level2EnemySpawnSubsystem.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Actor.h"

void ULevel2VolumeContext::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
    float volumeIndex = QueryInstance.NamedParams["RegionIndex"];

    UEnvQueryItemType_Actor::SetContextHelper(ContextData, ULevel2EnemySpawnSubsystem::getRegion(volumeIndex).Get());
}
// Fill out your copyright notice in the Description page of Project Settings.
#include "EnemySpawning/ScriptedSpawnEnvQueryContext.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include <EnvironmentQuery/Items/EnvQueryItemType_Point.h>

void UScriptedSpawnEnvQueryContext::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
    FVector position;
    position = FVector(QueryInstance.NamedParams["x"], QueryInstance.NamedParams["y"], QueryInstance.NamedParams["z"]);
	UEnvQueryItemType_Point::SetContextHelper(ContextData, position);
}
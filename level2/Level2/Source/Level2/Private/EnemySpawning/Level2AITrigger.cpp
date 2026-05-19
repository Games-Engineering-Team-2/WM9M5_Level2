// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySpawning/Level2AITrigger.h"
#include "EnemySpawning/Level2EnemySpawnSubsystem.h"
#include "Kismet/GameplayStatics.h"

ALevel2AITrigger::ALevel2AITrigger() : ATriggerBox()
{
}

void ALevel2AITrigger::OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
    if (OtherActor && OtherActor == UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
    {
        Apply();
    }
}

void ALevel2AITrigger::Apply()
{
    UWorld* world = GetWorld();
    if (world)
    {
        ULevel2EnemySpawnSubsystem* spawnSubsystem = world->GetSubsystem<ULevel2EnemySpawnSubsystem>();
        if (spawnSubsystem)
        {
            if (modifyAmbientRegion && ambientRegion.IsValid())
            {
                ambientRegion.LoadSynchronous();
                spawnSubsystem->updateAmbientRegion(ambientRegion.Get());
            }

            if (modifyAmbientProfile && ambientProfile.IsValid())
            {
                ambientProfile.LoadSynchronous();
                spawnSubsystem->updateAmbientProfile(ambientProfile.Get());
            }

            for (auto& scriptedSpawn : scriptedSpawns)
            {
                scriptedSpawn.spawn.LoadSynchronous();

                if (!scriptedSpawn.spawn.IsValid())
                    continue;

                if (scriptedSpawn.region.IsValid())
                    spawnSubsystem->handleRegionScriptedSpawns(scriptedSpawn.spawn.Get(), scriptedSpawn.region.Get());
                else
                    spawnSubsystem->handleAmbientScriptedSpawns(scriptedSpawn.spawn.Get());
            }

            for (auto& regionChange : regionChanges)
            {
                if (!regionChange.region.IsValid())
                    continue;

                regionChange.profile.LoadSynchronous();

                if (regionChange.profile.IsValid())
                    spawnSubsystem->updateRegion(regionChange.region.Get(), regionChange.profile.Get(), regionChange.startingSpawns);
                else if (regionChange.profile.IsNull())
                    spawnSubsystem->stopSpawning(regionChange.region.Get());
            }
        }
    }
}

void ALevel2AITrigger::BeginPlay()
{
    OnActorBeginOverlap.AddDynamic(this, &ALevel2AITrigger::OnOverlapBegin);
}

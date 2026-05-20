// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySpawning/Level2AITrigger.h"
#include "EnemySpawning/Level2EnemySpawnSubsystem.h"
#include "Kismet/GameplayStatics.h"

#define ASYNCSPAWNS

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
#ifdef ASYNCSPAWNS
            if (modifyAmbientRegion && ambientRegion.IsValid())
            {
                if (GEngine)
                    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, FString("Updating ambient region"));
                spawnSubsystem->updateAmbientRegionAsync(ambientRegion);
            }

            if (modifyAmbientProfile && ambientProfile.IsValid())
            {
                if (GEngine)
                    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, FString("Updating ambient profile"));
                spawnSubsystem->updateAmbientProfileAsync(ambientProfile);
            }

            for (auto& scriptedSpawn : scriptedSpawns)
            {
                if (GEngine)
                    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, FString("Handling scripted spawns"));
                spawnSubsystem->handleScriptedSpawnsAsync(scriptedSpawn.spawn, scriptedSpawn.region);
            }

            for (auto& regionChange : regionChanges)
            {
                if (GEngine)
                    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, FString("Updating region"));
                spawnSubsystem->updateRegionAsync(regionChange.region, regionChange.profile, regionChange.startingSpawns);
            }

            for (auto& enemyToPreload : enemiesToPreload)
            {
                if (GEngine)
                    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, FString("Preloading enemy"));
                spawnSubsystem->preloadEnemyType(enemyToPreload);
            }
#else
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
#endif
        }
    }
}

void ALevel2AITrigger::BeginPlay()
{
    Super::BeginPlay();

    OnActorBeginOverlap.AddDynamic(this, &ALevel2AITrigger::OnOverlapBegin);
}

#ifdef ASYNCSPAWNS
#undef ASYNCSPAWNS
#endif
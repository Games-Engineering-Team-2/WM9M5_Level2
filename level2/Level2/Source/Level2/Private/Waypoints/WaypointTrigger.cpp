// Fill out your copyright notice in the Description page of Project Settings.


#include "Waypoints/WaypointTrigger.h"
#include <Waypoints/WaypointSubsystem.h>
#include <Engine/TriggerBase.h>
#include <Kismet/GameplayStatics.h>

// Sets default values for this component's properties
AWaypointTrigger::AWaypointTrigger() : ATriggerBox()
{
    spawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("SpawnPoint"));
    spawnPoint->SetupAttachment(RootComponent);
}


void AWaypointTrigger::OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
    if (!OtherActor || OtherActor != UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
    {
        return;
    }

    UWorld* world = GetWorld();
    if (world)
    {
        UWaypointSubsystem* waypointSubsystem = world->GetSubsystem<UWaypointSubsystem>();

        if (waypointSubsystem)
        {
            FVector location;
            if (nextWaypoint.IsValid())
                location = nextWaypoint.Get()->GetActorLocation();
            else
                location = spawnPoint->GetComponentLocation();
            waypointSubsystem->setWaypoint(this, location, colour, text);
        }
    }
}

// Called when the game starts
void AWaypointTrigger::BeginPlay()
{
    Super::BeginPlay();

    OnActorBeginOverlap.AddDynamic(this, &AWaypointTrigger::OnOverlapBegin);
}

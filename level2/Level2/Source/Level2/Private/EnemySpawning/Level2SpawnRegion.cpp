// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemySpawning/Level2SpawnRegion.h"

// Sets default values
ALevel2SpawnRegion::ALevel2SpawnRegion()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ALevel2SpawnRegion::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALevel2SpawnRegion::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


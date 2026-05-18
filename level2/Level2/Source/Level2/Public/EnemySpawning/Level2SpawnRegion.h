// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <EnvironmentQuery/EnvQuery.h>
#include "Level2SpawnRegion.generated.h"

UCLASS()
class LEVEL2_API ALevel2SpawnRegion : public AVolume
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Spawning")
	UEnvQuery* spawnQuery;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float minDist;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float desiredDist;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float stepSize;
	
public:	
	// Sets default values for this actor's properties
	ALevel2SpawnRegion();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

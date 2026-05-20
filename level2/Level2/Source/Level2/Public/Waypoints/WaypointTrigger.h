// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/TriggerBox.h"
#include "WaypointTrigger.generated.h"


UCLASS()
class LEVEL2_API AWaypointTrigger : public ATriggerBox
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	AWaypointTrigger();

	UPROPERTY(EditAnywhere, Category = "Waypoint")
	FColor colour;

	UPROPERTY(EditAnywhere, Category = "Waypoint")
	FString text;

	UPROPERTY(VisibleAnywhere, Category = "Waypoint")
	USceneComponent* spawnPoint;

	UPROPERTY(EditAnywhere, Category = "Waypoint")
	TWeakObjectPtr<AWaypointTrigger> nextWaypoint;

	UFUNCTION()
	void OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
};

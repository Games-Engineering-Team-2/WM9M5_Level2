// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "WaypointSubsystem.generated.h"

class AWaypointTrigger;

/**
 * 
 */
UCLASS()
class LEVEL2_API UWaypointSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	TSoftClassPtr<AActor> waypointClass;
	TObjectPtr<AActor> waypoint;

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, Category = "Waypoints")
	void setWaypoint(AWaypointTrigger* caller, FVector position, FColor colour, FString text);

	UFUNCTION(BlueprintCallable, Category = "Waypoints")
	void setWaypointActor(AWaypointTrigger* caller, AActor* parent, FVector offset, FColor colour, FString text);
};

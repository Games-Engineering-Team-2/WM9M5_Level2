// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "WaypointSettings.generated.h"

/**
 * 
 */
UCLASS(Config = Game, DefaultConfig)
class LEVEL2_API UWaypointSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, Config, Category = "Waypoints")
	TSoftClassPtr<AActor> waypointClass;
};

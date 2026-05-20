// Fill out your copyright notice in the Description page of Project Settings.


#include "Waypoints/WaypointSubsystem.h"
#include <Waypoints/WaypointSettings.h>
#include <Components/WidgetComponent.h>

void UWaypointSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	const UWaypointSettings* Settings =
		GetDefault<UWaypointSettings>();

	waypointClass = Settings->waypointClass;
}

void UWaypointSubsystem::setWaypoint(AWaypointTrigger* caller, FVector position, FColor colour, FString text)
{
	if (waypoint.IsNull())
	{
		UClass* loaded = waypointClass.LoadSynchronous();
		FActorSpawnParameters spawnParams;
		spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		//create waypoint
		waypoint = this->GetWorld()->SpawnActor<AActor>(
			loaded,
			position,
			FRotator::ZeroRotator,
			spawnParams
		);
	}
	waypoint->SetActorLocation(position);
	UWidgetComponent* widget = waypoint->GetComponentByClass<UWidgetComponent>();
	if (widget)
	{
		auto object = widget->GetUserWidgetObject();
		if (object)
			object->SetColorAndOpacity(colour);
	}
}

void UWaypointSubsystem::setWaypointActor(AWaypointTrigger* caller, AActor* parent, FVector offset, FColor colour, FString text)
{
	if (waypoint.IsNull())
	{
		UClass* loaded = waypointClass.LoadSynchronous();
		FActorSpawnParameters spawnParams;
		spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		//create waypoint
		waypoint = this->GetWorld()->SpawnActor<AActor>(
			loaded,
			parent->GetActorLocation() + offset,
			FRotator::ZeroRotator,
			spawnParams
		);
	}

	waypoint->SetActorLocation(parent->GetActorLocation() + offset);
	waypoint->AttachToActor(parent, FAttachmentTransformRules::KeepWorldTransform);
	UWidgetComponent* widget = waypoint->GetComponentByClass<UWidgetComponent>();
	if (widget)
	{
		auto object = widget->GetUserWidgetObject();
		if (object)
			object->SetColorAndOpacity(colour);
	}
}

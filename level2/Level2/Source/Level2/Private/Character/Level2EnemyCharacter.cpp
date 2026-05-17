// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Level2EnemyCharacter.h"
#include "AI/EnemyAIController.h"
#include "DataAssets/StartUpData/Level2DataAssets_EnemyStartUpDat.h"
#include "BrainComponent.h"
#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include <EnemySpawning/Level2EnemySpawnSubsystem.h>

ALevel2EnemyCharacter::ALevel2EnemyCharacter()
{
	AIControllerClass = AEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void ALevel2EnemyCharacter::EndSelf()
{
	if (IsPendingKillPending())
	{
		return;
	}
	
	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->StopMovement();
		AIController->ClearFocus(EAIFocusPriority::Gameplay);

		if (UBrainComponent* BrainComponent = AIController->GetBrainComponent())
		{
			BrainComponent->StopLogic(TEXT("Enemy EndSelf"));
		}
	}

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->StopMovementImmediately();
		MoveComp->DisableMovement();
	}

	UWorld* world = GetWorld();
	if (world)
	{
		ULevel2EnemySpawnSubsystem* spawnSubsystem = world->GetSubsystem<ULevel2EnemySpawnSubsystem>();
		if (spawnSubsystem)
			spawnSubsystem->enemyDied(this);
	}

	bUseControllerRotationYaw = false;
	SetActorRotation(GetActorRotation());

	SetActorEnableCollision(false);
	SetLifeSpan(0.01f);
}

void ALevel2EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (!EnemyStartUpData.IsNull() && Level2AbilitySystemComponent)
	{
		if (ULevel2DataAssets_EnemyStartUpDat* LoadedData = EnemyStartUpData.LoadSynchronous())
		{
			LoadedData->GiveToAbilitySystemComponent(Level2AbilitySystemComponent);
		}
	}

	// Apply size scale to the whole actor (capsule + mesh)
	if (!FMath::IsNearlyEqual(MeshScale, 1.f))
	{
		SetActorScale3D(FVector(MeshScale));
	}

	// Push move speed into CharacterMovement
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->MaxWalkSpeed = MoveSpeed;
	}
}

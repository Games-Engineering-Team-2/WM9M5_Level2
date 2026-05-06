// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Level2EnemyCharacter.h"
#include "AI/EnemyAIController.h"
#include "GameFramework/CharacterMovementComponent.h"

ALevel2EnemyCharacter::ALevel2EnemyCharacter()
{
	AIControllerClass = AEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void ALevel2EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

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

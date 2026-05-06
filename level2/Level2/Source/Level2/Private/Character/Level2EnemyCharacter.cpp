// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Level2EnemyCharacter.h"
#include "AI/EnemyAIController.h"
#include "GameFramework/CharacterMovementComponent.h"

ALevel2EnemyCharacter::ALevel2EnemyCharacter()
{
	// 默认挂自家 AI 控制器，子 BP 不用再设
	// Default to our AI controller; child BPs don't need to set it
	AIControllerClass = AEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void ALevel2EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	// 应用体型缩放（整个 Actor，包括胶囊体和网格）
	// Apply size scale to the whole actor (capsule + mesh)
	if (!FMath::IsNearlyEqual(MeshScale, 1.f))
	{
		SetActorScale3D(FVector(MeshScale));
	}

	// 应用移动速度到 CharacterMovement
	// Push move speed into CharacterMovement
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->MaxWalkSpeed = MoveSpeed;
	}
}

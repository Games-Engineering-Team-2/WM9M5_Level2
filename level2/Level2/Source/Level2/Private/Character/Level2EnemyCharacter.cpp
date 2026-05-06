// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Level2EnemyCharacter.h"
#include "AI/EnemyAIController.h"

ALevel2EnemyCharacter::ALevel2EnemyCharacter()
{
	// 默认挂自家 AI 控制器，子 BP 不用再设
	// Default to our AI controller; child BPs don't need to set it
	AIControllerClass = AEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

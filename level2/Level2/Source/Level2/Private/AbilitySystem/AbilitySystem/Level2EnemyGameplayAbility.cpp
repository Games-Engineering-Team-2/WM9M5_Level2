// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AbilitySystem/Level2EnemyGameplayAbility.h"
#include "AbilitySystem/AbilitySystem/Level2GameplayAbility.h"
#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include "Character/Level2EnemyCharacter.h"
ALevel2EnemyCharacter* ULevel2EnemyGameplayAbility::GetEnemyCharacterFromActorInfo()
{
	if (!CachedLevel2EnemyCharacter.IsValid())
	{
		CachedLevel2EnemyCharacter = Cast<ALevel2EnemyCharacter>(CurrentActorInfo->AvatarActor);
		
	}
	return CachedLevel2EnemyCharacter.Get();
	
}

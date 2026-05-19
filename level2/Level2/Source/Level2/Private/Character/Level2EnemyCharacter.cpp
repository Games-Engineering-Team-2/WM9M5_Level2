// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Level2EnemyCharacter.h"
#include "AI/EnemyAIController.h"
#include "AbilitySystem/Level2AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "Level2GameplayTags.h"
#include "DataAssets/StartUpData/Level2DataAssets_EnemyStartUpDat.h"
#include "BrainComponent.h"
#include "AIController.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include <EnemySpawning/Level2EnemySpawnSubsystem.h>
#include "Components/BoxComponent.h"
#include "TimerManager.h"

ALevel2EnemyCharacter::ALevel2EnemyCharacter()
{
	AIControllerClass = AEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	// Hitbox off by default, toggled by BP via Enable/Disable
	AttackHitbox = CreateDefaultSubobject<UBoxComponent>(TEXT("AttackHitbox"));
	AttackHitbox->SetupAttachment(GetMesh());
	AttackHitbox->SetBoxExtent(FVector(50.f, 50.f, 50.f));
	AttackHitbox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AttackHitbox->SetCollisionObjectType(ECC_WorldDynamic);
	AttackHitbox->SetCollisionResponseToAllChannels(ECR_Ignore);
	AttackHitbox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	AttackHitbox->SetGenerateOverlapEvents(false);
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

	// Attach hitbox to BP-configured socket
	if (AttackHitbox && AttackHitboxSocket != NAME_None)
	{
		AttackHitbox->AttachToComponent(GetMesh(),
			FAttachmentTransformRules::SnapToTargetNotIncludingScale, AttackHitboxSocket);
	}

	// Bind overlap delegate
	if (AttackHitbox)
	{
		AttackHitbox->OnComponentBeginOverlap.AddDynamic(this, &ALevel2EnemyCharacter::HandleHitboxOverlap);
	}
}

void ALevel2EnemyCharacter::EnableAttackHitbox()
{
	if (!AttackHitbox) return;
	HitVictims.Empty();  // new swing, clear hit list
	AttackHitbox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	AttackHitbox->SetGenerateOverlapEvents(true);
}

void ALevel2EnemyCharacter::DisableAttackHitbox()
{
	if (!AttackHitbox) return;
	AttackHitbox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AttackHitbox->SetGenerateOverlapEvents(false);
}

void ALevel2EnemyCharacter::HandleHitboxOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this) return;
	if (HitVictims.Contains(OtherActor)) return;  // already hit this swing
	HitVictims.Add(OtherActor);
	OnAttackHitConfirmed(OtherActor);  // BP applies damage
}

void ALevel2EnemyCharacter::SetInvincible(bool bNew)
{
	if (bIsInvincible == bNew)
	{
		return;
	}
	bIsInvincible = bNew;

	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	UWorld* World = GetWorld();

	if (bNew)
	{
		// Snapshot HP, lock to this value during invincibility
		if (ASC)
		{
			StoredHealthOnInvincibility = ASC->GetNumericAttribute(
				ULevel2AttributeSet::GetCurrentHealthAttribute());
		}
		if (World)
		{
			World->GetTimerManager().SetTimer(InvincibilityTimerHandle, this,
				&ALevel2EnemyCharacter::TickInvincibilityHealthLock, 0.05f, true);
		}
	}
	else
	{
		if (World)
		{
			World->GetTimerManager().ClearTimer(InvincibilityTimerHandle);
		}
	}
}

void ALevel2EnemyCharacter::TickInvincibilityHealthLock()
{
	if (!bIsInvincible)
	{
		return;
	}
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC)
	{
		return;
	}

	const float Current = ASC->GetNumericAttribute(ULevel2AttributeSet::GetCurrentHealthAttribute());
	// Stop locking if dying naturally (HP <= 0)
	if (Current > 0.f && Current < StoredHealthOnInvincibility)
	{
		ASC->SetNumericAttributeBase(ULevel2AttributeSet::GetCurrentHealthAttribute(),
			StoredHealthOnInvincibility);
	}
}

void ALevel2EnemyCharacter::SetUndying(bool bNew)
{
	if (bIsUndying == bNew)
	{
		return;
	}
	bIsUndying = bNew;

	if (bNew)
	{
		AddGameplayTagToActorIfNone(Level2GameplayTags::Boss_Status_Undying);
	}
	else
	{
		RemoveGameplayTagFromActorIfFound(Level2GameplayTags::Boss_Status_Undying);
	}
}

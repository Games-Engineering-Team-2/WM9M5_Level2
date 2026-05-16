// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Level2EnemyCharacter.h"
#include "AI/EnemyAIController.h"
#include "DataAssets/StartUpData/Level2DataAssets_EnemyStartUpDat.h"
#include "BrainComponent.h"
#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/BoxComponent.h"

ALevel2EnemyCharacter::ALevel2EnemyCharacter()
{
	AIControllerClass = AEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	// 攻击碰撞箱默认关闭，挥击时由 BP 调 Enable 开启 / Hitbox off by default, toggled by BP via Enable/Disable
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

	// 把碰撞箱挂到 BP 配置的 socket / Attach hitbox to BP-configured socket
	if (AttackHitbox && AttackHitboxSocket != NAME_None)
	{
		AttackHitbox->AttachToComponent(GetMesh(),
			FAttachmentTransformRules::SnapToTargetNotIncludingScale, AttackHitboxSocket);
	}

	// 绑 overlap 回调 / Bind overlap delegate
	if (AttackHitbox)
	{
		AttackHitbox->OnComponentBeginOverlap.AddDynamic(this, &ALevel2EnemyCharacter::HandleHitboxOverlap);
	}
}

void ALevel2EnemyCharacter::EnableAttackHitbox()
{
	if (!AttackHitbox) return;
	HitVictims.Empty();  // 新一轮挥击，清已命中列表 / new swing, clear hit list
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
	if (HitVictims.Contains(OtherActor)) return;  // 已命中过本次挥击 / already hit this swing
	HitVictims.Add(OtherActor);
	OnAttackHitConfirmed(OtherActor);  // 让 BP 实现伤害 / BP applies damage
}

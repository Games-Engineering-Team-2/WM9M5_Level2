// Fill out your copyright notice in the Description page of Project Settings.

#include "Character/Level2DroneCharacter.h"

#include "AIController.h"
#include "Character/Level2EnemyCharacter.h"
#include "Character/Level2HeroCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DataAssets/StartUpData/Level2DataAssets_DroneStartUpData.h"
#include "EnemySpawning/Level2EnemySpawnSubsystem.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

ALevel2DroneCharacter::ALevel2DroneCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	DroneAIControllerClass = AAIController::StaticClass();
	AIControllerClass = DroneAIControllerClass;
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 42.f);
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->GravityScale = 1.f;
		MoveComp->BrakingDecelerationWalking = 2048.f;
		MoveComp->MaxWalkSpeed = MaxFollowSpeed;
		MoveComp->SetMovementMode(MOVE_Walking);
		MoveComp->bOrientRotationToMovement = true;
		MoveComp->AirControl = 0.2f;
		MoveComp->bUseControllerDesiredRotation = false;
	}

	GetMesh()->SetHiddenInGame(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetVisibility(false);

	DroneVisualRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DroneVisualRoot"));
	DroneVisualRoot->SetupAttachment(GetRootComponent());
	DroneVisualRoot->SetRelativeLocation(FVector(0.f, 0.f, VisualHeightOffset));

	DroneBodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DroneBodyMesh"));
	DroneBodyMesh->SetupAttachment(DroneVisualRoot);
	DroneBodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	MuzzlePoint = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzlePoint"));
	MuzzlePoint->SetupAttachment(DroneVisualRoot);

	DetectionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("DetectionSphere"));
	DetectionSphere->SetupAttachment(GetRootComponent());
	DetectionSphere->InitSphereRadius(1200.f);
	DetectionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	DetectionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	DetectionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void ALevel2DroneCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->MaxWalkSpeed = MaxFollowSpeed;
		MoveComp->SetMovementMode(MOVE_Walking);
	}

	UpdateVisualRootOffset();
	TargetVisualHeightOffset = VisualHeightOffset;

	if (bEnableRandomHeightChange)
	{
		ScheduleNextRandomHeightChange();
	}

	GrantDroneStartupAbilities();

	if (bAutoFollowHero)
	{
		RefreshFollowTargetToHero();
	}

	UpdateHeroCollisionIgnore();
}

void ALevel2DroneCharacter::PostInitializeComponents()
{
	ApplyDroneAIControllerClass();

	Super::PostInitializeComponents();
}

void ALevel2DroneCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	GrantDroneStartupAbilities();
}

void ALevel2DroneCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UpdateFriendlyFlight(DeltaSeconds);
	UpdateCurrentTargetEnemy();
	UpdateRandomHeightOffset(DeltaSeconds);
	FaceCurrentTargetEnemy(DeltaSeconds);
}

void ALevel2DroneCharacter::SetFollowTarget(AActor* NewFollowTarget)
{
	FollowTargetActor = NewFollowTarget;
	UpdateHeroCollisionIgnore();
}

void ALevel2DroneCharacter::ClearFollowTarget()
{
	FollowTargetActor.Reset();
	CurrentMoveVelocity = FVector::ZeroVector;
}

void ALevel2DroneCharacter::RefreshFollowTargetToHero()
{
	if (AActor* HeroActor = UGameplayStatics::GetActorOfClass(this, ALevel2HeroCharacter::StaticClass()))
	{
		FollowTargetActor = HeroActor;
		UpdateHeroCollisionIgnore();
	}
}

void ALevel2DroneCharacter::FaceTargetActor(AActor* TargetActor, float DeltaSeconds)
{
	if (!IsValid(TargetActor))
	{
		return;
	}

	FaceWorldLocation(TargetActor->GetActorLocation(), DeltaSeconds);
}

void ALevel2DroneCharacter::FaceWorldLocation(const FVector& TargetLocation, float DeltaSeconds)
{
	const FVector ToTarget = TargetLocation - GetActorLocation();
	const FVector FlatDirection(ToTarget.X, ToTarget.Y, 0.f);
	if (FlatDirection.IsNearlyZero())
	{
		return;
	}

	const FRotator DesiredRotation = FlatDirection.Rotation();
	const FRotator SmoothedRotation = FMath::RInterpTo(GetActorRotation(), DesiredRotation, DeltaSeconds, RotationInterpSpeed);
	SetActorRotation(SmoothedRotation);
}

void ALevel2DroneCharacter::ApplyDroneAIControllerClass()
{
	if (DroneAIControllerClass)
	{
		AIControllerClass = DroneAIControllerClass;
	}
}

void ALevel2DroneCharacter::GrantDroneStartupAbilities()
{
	if (bDroneStartupAbilitiesGranted || DroneStartUpData.IsNull() || !Level2AbilitySystemComponent)
	{
		return;
	}

	if (ULevel2DataAssets_DroneStartUpData* LoadedData = DroneStartUpData.LoadSynchronous())
	{
		LoadedData->GiveToAbilitySystemComponent(Level2AbilitySystemComponent);
		bDroneStartupAbilitiesGranted = true;
	}
}

void ALevel2DroneCharacter::UpdateFriendlyFlight(float DeltaSeconds)
{
	if (!bEnableFollow)
	{
		return;
	}

	AActor* TargetActor = FollowTargetActor.Get();
	if (!IsValid(TargetActor))
	{
		if (bAutoFollowHero)
		{
			RefreshFollowTargetToHero();
			TargetActor = FollowTargetActor.Get();
		}

		if (!IsValid(TargetActor))
		{
			return;
		}
	}

	UpdateVisualRootOffset();

	const FVector CurrentLocation = GetActorLocation();
	const FVector DesiredLocation = GetDesiredFollowLocation();
	FVector OffsetToTarget = DesiredLocation - CurrentLocation;

	if (OffsetToTarget.SizeSquared() <= FMath::Square(AcceptanceRadius))
	{
		if (bEnableHoverMotion)
		{
			const FVector HoverLocation = DesiredLocation + FVector(0.f, 0.f, FMath::Sin(GetWorld()->TimeSeconds * HoverFrequency) * HoverAmplitude);
			SetActorLocation(FMath::VInterpTo(CurrentLocation, HoverLocation, DeltaSeconds, FollowInterpSpeed), true);
		}
		return;
	}

	const FVector NewLocation = FMath::VInterpTo(CurrentLocation, DesiredLocation, DeltaSeconds, FollowInterpSpeed);
	CurrentMoveVelocity = (NewLocation - CurrentLocation) / FMath::Max(DeltaSeconds, KINDA_SMALL_NUMBER);
	SetActorLocation(NewLocation, true);

	FaceWorldLocation(CurrentLocation + OffsetToTarget, DeltaSeconds);
}

FVector ALevel2DroneCharacter::GetDesiredFollowLocation() const
{
	AActor* TargetActor = FollowTargetActor.Get();
	if (!IsValid(TargetActor))
	{
		return GetActorLocation();
	}

	const FVector BaseLocation = TargetActor->GetActorLocation();
	FVector DesiredLocation = BaseLocation;

	if (bFollowInFrontOfView)
	{
		if (const ALevel2HeroCharacter* HeroCharacter = Cast<ALevel2HeroCharacter>(TargetActor))
		{
			if (HeroCharacter->FollowCamera)
			{
				const FVector CameraLocation = HeroCharacter->FollowCamera->GetComponentLocation();
				const FVector CameraForward = HeroCharacter->FollowCamera->GetForwardVector();
				const FVector CameraRight = HeroCharacter->FollowCamera->GetRightVector();

				DesiredLocation = CameraLocation;
				DesiredLocation += CameraForward * ViewForwardDistance;
				DesiredLocation += CameraRight * FollowOffset.Y;
				DesiredLocation.Z += FollowOffset.Z;
			}
			else
			{
				const FVector TargetForward = TargetActor->GetActorForwardVector();
				const FVector TargetRight = TargetActor->GetActorRightVector();
				DesiredLocation += TargetForward * ViewForwardDistance;
				DesiredLocation += TargetRight * FollowOffset.Y;
				DesiredLocation.Z += FollowOffset.Z;
			}
		}
		else
		{
			const FVector TargetForward = TargetActor->GetActorForwardVector();
			const FVector TargetRight = TargetActor->GetActorRightVector();
			DesiredLocation += TargetForward * ViewForwardDistance;
			DesiredLocation += TargetRight * FollowOffset.Y;
			DesiredLocation.Z += FollowOffset.Z;
		}
	}
	else
	{
		const FVector TargetForward = TargetActor->GetActorForwardVector();
		const FVector TargetRight = TargetActor->GetActorRightVector();
		DesiredLocation += TargetForward * FollowDistance;
		DesiredLocation += TargetRight * FollowOffset.Y;
		DesiredLocation.Z += FollowOffset.Z;
	}

	if (bEnableHoverMotion)
	{
		DesiredLocation.Z += FMath::Sin(GetWorld()->TimeSeconds * HoverFrequency) * HoverAmplitude;
	}

	return DesiredLocation;
}

FVector ALevel2DroneCharacter::GetFollowAnchorLocation() const
{
	return GetDesiredFollowLocation();
}

float ALevel2DroneCharacter::GetCurrentHeight() const
{
	return GetActorLocation().Z;
}

TArray<ALevel2EnemyCharacter*> ALevel2DroneCharacter::GetAllEnemies() const
{
	TArray<ALevel2EnemyCharacter*> Enemies;

	UWorld* World = GetWorld();
	if (!World)
	{
		return Enemies;
	}

	ULevel2EnemySpawnSubsystem* SpawnSubsystem = World->GetSubsystem<ULevel2EnemySpawnSubsystem>();
	if (!SpawnSubsystem)
	{
		return Enemies;
	}

	for (const TWeakObjectPtr<ALevel2EnemyCharacter>& EnemyPtr : SpawnSubsystem->getAllEnemies())
	{
		if (ALevel2EnemyCharacter* Enemy = EnemyPtr.Get())
		{
			Enemies.Add(Enemy);
		}
	}

	return Enemies;
}

ALevel2EnemyCharacter* ALevel2DroneCharacter::RefreshCurrentTargetEnemy()
{
	CurrentTargetEnemy = nullptr;

	const FVector DroneLocation = GetActorLocation();
	const float MaxDistanceSquared = FMath::Square(TargetSearchRadius);
	float BestDistanceSquared = MaxDistanceSquared;

	for (ALevel2EnemyCharacter* Enemy : GetAllEnemies())
	{
		if (!IsValid(Enemy))
		{
			continue;
		}

		const float DistanceSquared = FVector::DistSquared(DroneLocation, Enemy->GetActorLocation());
		if (DistanceSquared <= BestDistanceSquared)
		{
			BestDistanceSquared = DistanceSquared;
			CurrentTargetEnemy = Enemy;
		}
	}

	return CurrentTargetEnemy;
}

void ALevel2DroneCharacter::UpdateCurrentTargetEnemy()
{
	if (!IsValid(CurrentTargetEnemy))
	{
		RefreshCurrentTargetEnemy();
		return;
	}

	const float DistanceSquared = FVector::DistSquared(GetActorLocation(), CurrentTargetEnemy->GetActorLocation());
	if (DistanceSquared > FMath::Square(TargetSearchRadius))
	{
		RefreshCurrentTargetEnemy();
	}
}

void ALevel2DroneCharacter::FaceCurrentTargetEnemy(float DeltaSeconds)
{
	if (!IsValid(CurrentTargetEnemy))
	{
		return;
	}

	FaceWorldLocation(CurrentTargetEnemy->GetActorLocation(), DeltaSeconds);
}

void ALevel2DroneCharacter::PickNewRandomHeightOffset()
{
	if (!bEnableRandomHeightChange)
	{
		return;
	}

	const float MinHeight = FMath::Min(MinRandomVisualHeightOffset, MaxRandomVisualHeightOffset);
	const float MaxHeight = FMath::Max(MinRandomVisualHeightOffset, MaxRandomVisualHeightOffset);
	TargetVisualHeightOffset = FMath::FRandRange(MinHeight, MaxHeight);

	ScheduleNextRandomHeightChange();
}

void ALevel2DroneCharacter::UpdateRandomHeightOffset(float DeltaSeconds)
{
	if (!bEnableRandomHeightChange)
	{
		UpdateVisualRootOffset();
		return;
	}

	VisualHeightOffset = FMath::FInterpTo(VisualHeightOffset, TargetVisualHeightOffset, DeltaSeconds, HeightInterpSpeed);
	UpdateVisualRootOffset();
}

void ALevel2DroneCharacter::ScheduleNextRandomHeightChange()
{
	UWorld* World = GetWorld();
	if (!World || !bEnableRandomHeightChange)
	{
		return;
	}

	const float MinInterval = FMath::Min(RandomHeightIntervalMin, RandomHeightIntervalMax);
	const float MaxInterval = FMath::Max(RandomHeightIntervalMin, RandomHeightIntervalMax);
	const float Interval = FMath::FRandRange(MinInterval, MaxInterval);

	World->GetTimerManager().SetTimer(
		RandomHeightTimerHandle,
		this,
		&ALevel2DroneCharacter::PickNewRandomHeightOffset,
		FMath::Max(Interval, 0.1f),
		false
	);
}

void ALevel2DroneCharacter::UpdateHeroCollisionIgnore()
{
	UCapsuleComponent* CapsuleComp = GetCapsuleComponent();
	if (!CapsuleComp)
	{
		return;
	}

	CapsuleComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CapsuleComp->SetCollisionResponseToAllChannels(ECR_Block);

	if (AActor* HeroActor = FollowTargetActor.Get())
	{
		CapsuleComp->IgnoreActorWhenMoving(HeroActor, true);
	}
}

void ALevel2DroneCharacter::UpdateVisualRootOffset()
{
	if (!DroneVisualRoot)
	{
		return;
	}

	DroneVisualRoot->SetRelativeLocation(FVector(0.f, 0.f, VisualHeightOffset));
}

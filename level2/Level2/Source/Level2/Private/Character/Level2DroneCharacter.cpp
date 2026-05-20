// Fill out your copyright notice in the Description page of Project Settings.

#include "Character/Level2DroneCharacter.h"

#include "AIController.h"
#include "AI/Level2DroneAIController.h"
#include "AbilitySystem/Level2DroneAttributeSet.h"
#include "BehaviorTree/BlackboardComponent.h"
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
#include "GameFramework/Pawn.h"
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
		MoveComp->bOrientRotationToMovement = false;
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

	Level2DroneAttributeSet = CreateDefaultSubobject<ULevel2DroneAttributeSet>(TEXT("Level2DroneAttributeSet"));
}

void ALevel2DroneCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->MaxWalkSpeed = MaxFollowSpeed;
		MoveComp->SetMovementMode(MOVE_Walking);
		MoveComp->bOrientRotationToMovement = false;
		MoveComp->bUseControllerDesiredRotation = false;
	}

	UpdateVisualRootOffset();
	TargetVisualHeightOffset = VisualHeightOffset;

	if (bEnableRandomHeightChange)
	{
		ScheduleNextRandomHeightChange();
	}

	PickNewRandomFacingDirection();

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

	ResetBehindInstigatorIfTooFar();
	UpdateFriendlyFlight(DeltaSeconds);
	UpdateCurrentTargetEnemy();
	UpdateRandomHeightOffset(DeltaSeconds);
	FaceTargetOrRandomDirection(DeltaSeconds);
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

void ALevel2DroneCharacter::FaceVisualRootWorldLocation(const FVector& TargetLocation, float DeltaSeconds)
{
	if (!DroneVisualRoot)
	{
		return;
	}

	const FVector VisualLocation = DroneVisualRoot->GetComponentLocation();
	const FVector ToTarget = TargetLocation - VisualLocation;
	if (ToTarget.IsNearlyZero())
	{
		return;
	}

	const FVector FlatDirection(ToTarget.X, ToTarget.Y, 0.f);
	if (!FlatDirection.IsNearlyZero())
	{
		const FRotator DesiredActorRotation = FlatDirection.Rotation();
		const FRotator SmoothedActorRotation = FMath::RInterpTo(
			GetActorRotation(),
			FRotator(0.f, DesiredActorRotation.Yaw, 0.f),
			DeltaSeconds,
			RotationInterpSpeed
		);
		SetActorRotation(FRotator(0.f, SmoothedActorRotation.Yaw, 0.f));
	}

	FRotator DesiredRotation = ToTarget.Rotation();
	if (!bAimVisualRootWithPitch)
	{
		DesiredRotation.Pitch = 0.f;
	}
	else if (bClampVisualAimPitch)
	{
		const float MinPitch = FMath::Min(MinVisualAimPitch, MaxVisualAimPitch);
		const float MaxPitch = FMath::Max(MinVisualAimPitch, MaxVisualAimPitch);
		DesiredRotation.Pitch = FMath::Clamp(DesiredRotation.Pitch, MinPitch, MaxPitch);
	}

	DesiredRotation.Roll = 0.f;
	DesiredRotation += VisualAimRotationOffset;

	const FRotator SmoothedRotation = FMath::RInterpTo(
		DroneVisualRoot->GetComponentRotation(),
		DesiredRotation,
		DeltaSeconds,
		RotationInterpSpeed
	);

	DroneVisualRoot->SetWorldRotation(SmoothedRotation);

	if (DroneBodyMesh)
	{
		DroneBodyMesh->SetWorldRotation(SmoothedRotation);
	}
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
	const float VisualRootHeight = DroneVisualRoot ? DroneVisualRoot->GetRelativeLocation().Z : 0.f;
	return GetActorLocation().Z + VisualRootHeight;
}

TArray<ALevel2EnemyCharacter*> ALevel2DroneCharacter::GetAllEnemies() const
{
	TArray<ALevel2EnemyCharacter*> Enemies;
	TSet<ALevel2EnemyCharacter*> UniqueEnemies;

	UWorld* World = GetWorld();
	if (!World)
	{
		return Enemies;
	}

	ULevel2EnemySpawnSubsystem* SpawnSubsystem = World->GetSubsystem<ULevel2EnemySpawnSubsystem>();
	if (SpawnSubsystem)
	{
		for (const TWeakObjectPtr<ALevel2EnemyCharacter>& EnemyPtr : SpawnSubsystem->getAllEnemies())
		{
			if (ALevel2EnemyCharacter* Enemy = EnemyPtr.Get())
			{
				UniqueEnemies.Add(Enemy);
			}
		}
	}

	if (bIncludeWorldEnemiesWhenQueryingTargets)
	{
		TArray<AActor*> FoundEnemies;
		UGameplayStatics::GetAllActorsOfClass(this, ALevel2EnemyCharacter::StaticClass(), FoundEnemies);

		for (AActor* FoundEnemy : FoundEnemies)
		{
			if (ALevel2EnemyCharacter* Enemy = Cast<ALevel2EnemyCharacter>(FoundEnemy))
			{
				UniqueEnemies.Add(Enemy);
			}
		}
	}

	UniqueEnemies.Remove(nullptr);
	Enemies = UniqueEnemies.Array();

	return Enemies;
}

ALevel2EnemyCharacter* ALevel2DroneCharacter::RefreshCurrentTargetEnemy()
{
	CurrentTargetEnemy = nullptr;

	const FVector DroneLocation = DroneVisualRoot ? DroneVisualRoot->GetComponentLocation() : GetActorLocation();
	const float MaxDistanceSquared = FMath::Square(TargetSearchRadius);
	float BestDistanceSquared = MaxDistanceSquared;

	for (ALevel2EnemyCharacter* Enemy : GetAllEnemies())
	{
		if (!IsValid(Enemy))
		{
			continue;
		}

		if (!HasLineOfSightToEnemy(Enemy))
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

	SyncCurrentTargetEnemyToBlackboard();
	return CurrentTargetEnemy;
}

float ALevel2DroneCharacter::GetDistanceToCurrentTargetEnemy() const
{
	if (!IsValid(CurrentTargetEnemy))
	{
		return -1.f;
	}

	return FVector::Dist(GetActorLocation(), CurrentTargetEnemy->GetActorLocation());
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
		return;
	}

	if (!HasLineOfSightToEnemy(CurrentTargetEnemy))
	{
		RefreshCurrentTargetEnemy();
		return;
	}

	SyncCurrentTargetEnemyToBlackboard();
}

bool ALevel2DroneCharacter::HasLineOfSightToEnemy(const ALevel2EnemyCharacter* Enemy) const
{
	if (!IsValid(Enemy))
	{
		return false;
	}

	const UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}

	const FVector StartLocation = DroneVisualRoot ? DroneVisualRoot->GetComponentLocation() : GetActorLocation();
	const FVector EndLocation = Enemy->GetActorLocation();

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(DroneEnemyLineOfSight), false);
	QueryParams.AddIgnoredActor(this);

	if (AActor* FollowTarget = FollowTargetActor.Get())
	{
		QueryParams.AddIgnoredActor(FollowTarget);
	}

	FHitResult HitResult;
	const bool bHit = World->LineTraceSingleByChannel(
		HitResult,
		StartLocation,
		EndLocation,
		ECC_Visibility,
		QueryParams
	);

	if (!bHit)
	{
		return true;
	}

	return HitResult.GetActor() == Enemy;
}

void ALevel2DroneCharacter::SyncCurrentTargetEnemyToBlackboard()
{
	AAIController* DroneAIController = Cast<AAIController>(GetController());
	if (!DroneAIController)
	{
		return;
	}

	UBlackboardComponent* BlackboardComp = DroneAIController->GetBlackboardComponent();
	if (!BlackboardComp)
	{
		return;
	}

	if (IsValid(CurrentTargetEnemy))
	{
		BlackboardComp->SetValueAsVector(ALevel2DroneAIController::TargetLocationKey, CurrentTargetEnemy->GetActorLocation());
	}
	else
	{
		BlackboardComp->ClearValue(ALevel2DroneAIController::TargetLocationKey);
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

void ALevel2DroneCharacter::FaceTargetOrRandomDirection(float DeltaSeconds)
{
	if (!bFaceTargetEveryTick)
	{
		return;
	}

	if (IsValid(CurrentTargetEnemy))
	{
		if (bAimVisualRootInsteadOfActor)
		{
			FaceVisualRootWorldLocation(CurrentTargetEnemy->GetActorLocation(), DeltaSeconds);
		}
		else
		{
			FaceWorldLocation(CurrentTargetEnemy->GetActorLocation(), DeltaSeconds);
		}
		return;
	}

	if (bAimVisualRootInsteadOfActor && DroneVisualRoot)
	{
		const FRotator ActorTargetRotation(0.f, RandomFacingRotation.Yaw, 0.f);
		const FRotator SmoothedActorRotation = FMath::RInterpTo(
			GetActorRotation(),
			ActorTargetRotation,
			DeltaSeconds,
			RotationInterpSpeed
		);
		SetActorRotation(FRotator(0.f, SmoothedActorRotation.Yaw, 0.f));

		const FRotator SmoothedRotation = FMath::RInterpTo(
			DroneVisualRoot->GetComponentRotation(),
			RandomFacingRotation + VisualAimRotationOffset,
			DeltaSeconds,
			RotationInterpSpeed
		);
		DroneVisualRoot->SetWorldRotation(SmoothedRotation);

		if (DroneBodyMesh)
		{
			DroneBodyMesh->SetWorldRotation(SmoothedRotation);
		}
	}
	else
	{
		const FRotator SmoothedRotation = FMath::RInterpTo(GetActorRotation(), RandomFacingRotation, DeltaSeconds, RotationInterpSpeed);
		SetActorRotation(FRotator(0.f, SmoothedRotation.Yaw, 0.f));
	}
}

void ALevel2DroneCharacter::PickNewRandomFacingDirection()
{
	RandomFacingRotation = FRotator(0.f, FMath::FRandRange(-180.f, 180.f), 0.f);
	ScheduleNextRandomFacingDirection();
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

void ALevel2DroneCharacter::DestroyDrone()
{
	Destroy();
}

void ALevel2DroneCharacter::LaunchDroneInDirection(FVector Direction, float Strength, bool bOverrideXY, bool bOverrideZ)
{
	if (Direction.IsNearlyZero() || Strength <= 0.f)
	{
		return;
	}

	Direction.Normalize();
	LaunchCharacter(Direction * Strength, bOverrideXY, bOverrideZ);
}

bool ALevel2DroneCharacter::ResetBehindInstigatorIfTooFar()
{
	if (!bResetBehindInstigatorWhenTooFar || InstigatorResetDistanceThreshold <= 0.f)
	{
		return false;
	}

	APawn* InstigatorPawn = GetInstigator();
	if (!IsValid(InstigatorPawn))
	{
		return false;
	}

	const float DistanceSquared = FVector::DistSquared(GetActorLocation(), InstigatorPawn->GetActorLocation());
	if (DistanceSquared <= FMath::Square(InstigatorResetDistanceThreshold))
	{
		return false;
	}

	const float MinBehindDistance = FMath::Min(InstigatorResetBehindDistanceMin, InstigatorResetBehindDistanceMax);
	const float MaxBehindDistance = FMath::Max(InstigatorResetBehindDistanceMin, InstigatorResetBehindDistanceMax);
	const float BehindDistance = FMath::FRandRange(MinBehindDistance, MaxBehindDistance);

	const FVector InstigatorForward = InstigatorPawn->GetActorForwardVector();
	FVector ResetLocation = InstigatorPawn->GetActorLocation() - InstigatorForward * BehindDistance;
	ResetLocation.Z += FollowOffset.Z;

	CurrentMoveVelocity = FVector::ZeroVector;

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->StopMovementImmediately();
	}

	if (AAIController* DroneAIController = Cast<AAIController>(GetController()))
	{
		DroneAIController->StopMovement();
	}

	SetActorLocation(ResetLocation, false, nullptr, ETeleportType::TeleportPhysics);
	return true;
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

void ALevel2DroneCharacter::ScheduleNextRandomFacingDirection()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const float MinInterval = FMath::Min(RandomFacingIntervalMin, RandomFacingIntervalMax);
	const float MaxInterval = FMath::Max(RandomFacingIntervalMin, RandomFacingIntervalMax);
	const float Interval = FMath::FRandRange(MinInterval, MaxInterval);

	World->GetTimerManager().SetTimer(
		RandomFacingTimerHandle,
		this,
		&ALevel2DroneCharacter::PickNewRandomFacingDirection,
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

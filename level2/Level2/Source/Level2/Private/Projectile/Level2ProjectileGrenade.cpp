// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile/Level2ProjectileGrenade.h"
#include "AbilitySystemComponent.h"
#include "Character/Level2BasicFighter.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/EngineTypes.h"
#include "Engine/OverlapResult.h"
#include "GameplayEffectTypes.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Engine/World.h"

ALevel2ProjectileGrenade::ALevel2ProjectileGrenade()
{
	GrenadeSkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("GrenadeSkeletalMeshComponent"));
	GrenadeSkeletalMeshComponent->SetupAttachment(GetRootComponent());
	GrenadeSkeletalMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GrenadeSkeletalMeshComponent->SetGenerateOverlapEvents(false);

	if (ProjectileMeshComponent)
	{
		ProjectileMeshComponent->SetVisibility(false);
		ProjectileMeshComponent->SetHiddenInGame(true);
	}

	if (ProjectileMovementComponent)
	{
		ProjectileMovementComponent->InitialSpeed = 0.0f;
		ProjectileMovementComponent->MaxSpeed = LaunchSpeed;
		ProjectileMovementComponent->bRotationFollowsVelocity = true;
		ProjectileMovementComponent->bShouldBounce = true;
		ProjectileMovementComponent->Bounciness = 0.35f;
		ProjectileMovementComponent->Velocity = FVector::ZeroVector;
	}

	InitialLifeSpan = 0.0f;
}

void ALevel2ProjectileGrenade::BeginPlay()
{
	Super::BeginPlay();

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(
			ExplosionTimerHandle,
			this,
			&ALevel2ProjectileGrenade::ExplodeAndDestroy,
			FMath::Max(ExplosionDelaySeconds, 0.0f),
			false
		);
	}
}

void ALevel2ProjectileGrenade::LaunchGrenadeInForwardDirection()
{
	LaunchGrenadeWithVelocity(GetActorForwardVector() * LaunchSpeed);
}

void ALevel2ProjectileGrenade::LaunchGrenadeInDirection(const FVector& Direction, float SpeedOverride)
{
	const FVector NormalizedDirection = Direction.GetSafeNormal();
	if (NormalizedDirection.IsNearlyZero())
	{
		return;
	}

	const float LaunchSpeedToUse = SpeedOverride > 0.0f ? SpeedOverride : LaunchSpeed;
	LaunchGrenadeWithVelocity(NormalizedDirection * LaunchSpeedToUse);
}

void ALevel2ProjectileGrenade::LaunchGrenadeWithVelocity(const FVector& InVelocity)
{
	if (!ProjectileMovementComponent)
	{
		return;
	}

	ProjectileMovementComponent->SetUpdatedComponent(GetRootComponent());
	ProjectileMovementComponent->InitialSpeed = InVelocity.Size();
	ProjectileMovementComponent->MaxSpeed = FMath::Max(LaunchSpeed, InVelocity.Size());
	ProjectileMovementComponent->Velocity = InVelocity;
	ProjectileMovementComponent->Activate(true);
}

void ALevel2ProjectileGrenade::ExplodeAndDestroy()
{
	ApplyExplosionEffectInRadius();

	DrawDebugSphere(GetWorld(), GetActorLocation(), ExplosionRadius, 24, FColor::Orange, false, 2.0f, 0, 2.0f);

	Destroy();
}

void ALevel2ProjectileGrenade::OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!OtherActor || OtherActor == this)
	{
		return;
	}
}

void ALevel2ProjectileGrenade::ApplyExplosionEffectInRadius()
{
	if (!GetWorld() || !ExplosionGameplayEffect)
	{
		return;
	}

	TArray<FOverlapResult> OverlapResults;
	FCollisionObjectQueryParams ObjectQueryParams;
	ObjectQueryParams.AddObjectTypesToQuery(ECC_Pawn);

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(GrenadeExplosionOverlap), false, this);
	QueryParams.AddIgnoredActor(this);

	if (AActor* OwnerActor = GetOwner())
	{
		QueryParams.AddIgnoredActor(OwnerActor);
	}

	if (APawn* InstigatorPawn = GetInstigator())
	{
		QueryParams.AddIgnoredActor(InstigatorPawn);
	}

	const bool bHasOverlap = GetWorld()->OverlapMultiByObjectType(
		OverlapResults,
		GetActorLocation(),
		FQuat::Identity,
		ObjectQueryParams,
		FCollisionShape::MakeSphere(ExplosionRadius),
		QueryParams
	);

	if (!bHasOverlap)
	{
		return;
	}

	for (const FOverlapResult& OverlapResult : OverlapResults)
	{
		ALevel2BasicFighter* HitFighter = Cast<ALevel2BasicFighter>(OverlapResult.GetActor());
		if (!HitFighter)
		{
			continue;
		}

		UAbilitySystemComponent* TargetASC = HitFighter->GetAbilitySystemComponent();
		if (!TargetASC)
		{
			continue;
		}

		FGameplayEffectContextHandle EffectContext = TargetASC->MakeEffectContext();
		EffectContext.AddSourceObject(this);
		EffectContext.AddInstigator(GetInstigator(), this);

		const FGameplayEffectSpecHandle SpecHandle = TargetASC->MakeOutgoingSpec(ExplosionGameplayEffect, 1.0f, EffectContext);
		if (SpecHandle.IsValid())
		{
			TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
		}
	}
}

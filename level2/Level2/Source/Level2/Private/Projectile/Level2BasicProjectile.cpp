#include "Projectile/Level2BasicProjectile.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "DrawDebugHelpers.h"
ALevel2BasicProjectile::ALevel2BasicProjectile()
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
	CollisionComponent->InitSphereRadius(8.0f);
	CollisionComponent->SetCollisionProfileName(TEXT("Projectile"));
	CollisionComponent->SetNotifyRigidBodyCollision(true);
	CollisionComponent->SetWalkableSlopeOverride(FWalkableSlopeOverride(WalkableSlope_Unwalkable, 0.0f));
	CollisionComponent->CanCharacterStepUpOn = ECB_No;
	CollisionComponent->OnComponentHit.AddDynamic(this, &ThisClass::OnProjectileHit);
	SetRootComponent(CollisionComponent);

	ProjectileMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMeshComponent"));
	ProjectileMeshComponent->SetupAttachment(CollisionComponent);
	ProjectileMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);


	

	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));

	CollisionComponent->BodyInstance.bUseCCD = true;
	ProjectileMovementComponent->bSweepCollision = true;
	ProjectileMovementComponent->bForceSubStepping = true;
	ProjectileMovementComponent->MaxSimulationTimeStep = 0.005f;
	ProjectileMovementComponent->MaxSimulationIterations = 8;

	ProjectileMovementComponent->UpdatedComponent = CollisionComponent;
	ProjectileMovementComponent->InitialSpeed = 14000.0f;
	ProjectileMovementComponent->MaxSpeed = 14000.0f;
	ProjectileMovementComponent->bRotationFollowsVelocity = true;
	ProjectileMovementComponent->bShouldBounce = false;

	InitialLifeSpan = 5.0f;
}

void ALevel2BasicProjectile::BeginPlay()
{
	Super::BeginPlay();
}

void ALevel2BasicProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ALevel2BasicProjectile::OnProjectileHit(UPrimitiveComponent* HitComp,AActor* OtherActor,UPrimitiveComponent* OtherComp,FVector NormalImpulse,const FHitResult& Hit)
{
	if (!OtherActor || OtherActor == this)
	{
		return;
	}

	Destroy();
}


#include "Projectile/BossEnergyBallProjectile.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

ABossEnergyBallProjectile::ABossEnergyBallProjectile()
{
	// Override base defaults for slow, dodgeable projectile
	if (CollisionComponent)
	{
		CollisionComponent->SetSphereRadius(20.f);
		// Don't physically block other energy balls (only filter in OnHit handler)
		CollisionComponent->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
	}
	if (ProjectileMovementComponent)
	{
		ProjectileMovementComponent->InitialSpeed = 900.f;
		ProjectileMovementComponent->MaxSpeed = 900.f;
		ProjectileMovementComponent->ProjectileGravityScale = 0.f;  // no gravity
		ProjectileMovementComponent->Friction = 0.f;
		ProjectileMovementComponent->Bounciness = 0.f;
	}
	InitialLifeSpan = 5.f;
}

void ABossEnergyBallProjectile::OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!OtherActor || OtherActor == this)
	{
		return;
	}

	// Don't let energy balls destroy each other
	if (OtherActor->IsA<ABossEnergyBallProjectile>())
	{
		return;
	}

	// Don't destroy on the shooter (Boss who fired us)
	if (OtherActor == GetOwner() || OtherActor == GetInstigator())
	{
		return;
	}

	if (DamageEffect)
	{
		UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor);

		AActor* SourceActor = GetInstigator();
		if (!SourceActor)
		{
			SourceActor = GetOwner();
		}
		UAbilitySystemComponent* SourceASC = SourceActor
			? UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(SourceActor)
			: nullptr;

		if (TargetASC && SourceASC)
		{
			FGameplayEffectContextHandle Context = SourceASC->MakeEffectContext();
			FGameplayEffectSpecHandle Spec = SourceASC->MakeOutgoingSpec(DamageEffect, 1.f, Context);
			if (Spec.IsValid())
			{
				SourceASC->ApplyGameplayEffectSpecToTarget(*Spec.Data, TargetASC);
			}
		}
	}

	Destroy();
}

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
		CollisionComponent->SetSphereRadius(40.f);
	}
	if (ProjectileMovementComponent)
	{
		ProjectileMovementComponent->InitialSpeed = 800.f;
		ProjectileMovementComponent->MaxSpeed = 800.f;
		ProjectileMovementComponent->ProjectileGravityScale = 0.f;  // no gravity
	}
	InitialLifeSpan = 8.f;
}

void ABossEnergyBallProjectile::OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!OtherActor || OtherActor == this)
	{
		return;
	}

	if (DamageEffect)
	{
		if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor))
		{
			FGameplayEffectContextHandle Context = TargetASC->MakeEffectContext();
			FGameplayEffectSpecHandle Spec = TargetASC->MakeOutgoingSpec(DamageEffect, 1.f, Context);
			if (Spec.IsValid())
			{
				TargetASC->ApplyGameplayEffectSpecToSelf(*Spec.Data);
			}
		}
	}

	Destroy();
}

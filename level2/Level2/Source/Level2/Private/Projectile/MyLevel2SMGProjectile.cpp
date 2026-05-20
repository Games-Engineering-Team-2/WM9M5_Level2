// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile/MyLevel2SMGProjectile.h"
#include"AbilitySystem/Level2AttributeSet.h"
#include "Character/Level2BasicFighter.h"
#include "GameplayEffectTypes.h"
#include "AbilitySystemComponent.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

void AMyLevel2SMGProjectile::OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (ShouldIgnoreProjectileHitActor(OtherActor))
	{
		return;
	}

	ALevel2BasicFighter* HitFighter = Cast<ALevel2BasicFighter>(OtherActor);
	if (HitFighter)
	{
		if (DefaultAttributeEffect)
		{
			if (!HitFighter->GetAbilitySystemComponent()) {
				 UE_LOG(LogTemp, Warning, TEXT("HitFighter %s does not have AbilitySystemComponent"), *HitFighter->GetName());
				 return;
			}
				
			FGameplayEffectContextHandle EffectContext = HitFighter->GetAbilitySystemComponent()->MakeEffectContext();
			EffectContext.AddSourceObject(this);
			FGameplayEffectSpecHandle SpecHandle = HitFighter->GetAbilitySystemComponent()->MakeOutgoingSpec(DefaultAttributeEffect, 1.0f, EffectContext);
			if (SpecHandle.IsValid())
			{
				HitFighter->GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
			}
		}
	}

	//DrawDebugSphere(GetWorld(),Hit.ImpactPoint,12.f,16,FColor::Red,false,3.f);
	//DrawDebugLine(GetWorld(),Hit.TraceStart,Hit.ImpactPoint,FColor::Green,false,3.f,0,2.f);
	SpawnSMGImpactParticleEffect(Hit, OtherActor);
	Destroy();
}

void AMyLevel2SMGProjectile::SpawnSMGImpactParticleEffect(const FHitResult& Hit, AActor* OtherActor) const
{
	const bool bHitPawn = OtherActor && OtherActor->IsA<APawn>();
	if (!bHitPawn || !PawnImpactParticleEffect)
	{
		SpawnImpactParticleEffect(Hit);
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	FVector SpawnLocation = FVector(Hit.ImpactPoint);
	if (SpawnLocation.IsNearlyZero())
	{
		SpawnLocation = GetActorLocation();
	}

	const FRotator SpawnRotation = Hit.ImpactNormal.IsNearlyZero()
		? GetActorRotation()
		: Hit.ImpactNormal.Rotation();

	UGameplayStatics::SpawnEmitterAtLocation(
		World,
		PawnImpactParticleEffect,
		SpawnLocation,
		SpawnRotation,
		PawnImpactParticleScale,
		true
	);
}

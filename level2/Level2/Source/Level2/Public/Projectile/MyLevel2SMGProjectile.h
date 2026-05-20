// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Projectile/Level2BasicProjectile.h"
#include "MyLevel2SMGProjectile.generated.h"
class UGameplayEffect;
class UParticleSystem;
/**
 * 
 */
UCLASS()
class LEVEL2_API AMyLevel2SMGProjectile : public ALevel2BasicProjectile
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GAS")
	TSubclassOf<UGameplayEffect> DefaultAttributeEffect;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile|Impact")
	UParticleSystem* PawnImpactParticleEffect = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile|Impact")
	FVector PawnImpactParticleScale = FVector(1.f, 1.f, 1.f);

	virtual void OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit) override;

private:
	void SpawnSMGImpactParticleEffect(const FHitResult& Hit, AActor* OtherActor) const;
};

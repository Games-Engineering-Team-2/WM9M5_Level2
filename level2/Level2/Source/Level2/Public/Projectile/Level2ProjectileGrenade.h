// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Projectile/Level2BasicProjectile.h"
#include "Level2ProjectileGrenade.generated.h"

class UGameplayEffect;
class UPrimitiveComponent;
class USkeletalMeshComponent;

/**
 * 
 */
UCLASS()
class LEVEL2_API ALevel2ProjectileGrenade : public ALevel2BasicProjectile
{
	GENERATED_BODY()

public:
	ALevel2ProjectileGrenade();

	UFUNCTION(BlueprintCallable, Category = "Grenade")
	void LaunchGrenadeInForwardDirection();

	UFUNCTION(BlueprintCallable, Category = "Grenade")
	void LaunchGrenadeInDirection(const FVector& Direction, float SpeedOverride = -1.0f);

	UFUNCTION(BlueprintCallable, Category = "Grenade")
	void LaunchGrenadeWithVelocity(const FVector& InVelocity);

	UFUNCTION(BlueprintCallable, Category = "Grenade")
	void ExplodeAndDestroy();

	virtual void OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Grenade", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* GrenadeSkeletalMeshComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade")
	float LaunchSpeed = 1800.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade")
	float ExplosionDelaySeconds = 5.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade")
	float ExplosionRadius = 300.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade|GAS")
	TSubclassOf<UGameplayEffect> ExplosionGameplayEffect;

private:
	void ApplyExplosionEffectInRadius();

	FTimerHandle ExplosionTimerHandle;
};

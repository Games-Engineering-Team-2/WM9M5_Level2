// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Projectile/Level2BasicProjectile.h"
#include "Level2ProjectileGrenade.generated.h"

class UGameplayEffect;
class UPhysicalMaterial;
class USoundAttenuation;
class USoundBase;
class UPrimitiveComponent;
class UParticleSystem;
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

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Grenade")
	void ExplodeAndDestroy();
	virtual void ExplodeAndDestroy_Implementation();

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

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade|Physics")
	float LaunchImpulseMultiplier = 1.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade|Physics")
	FVector AngularImpulseDegrees = FVector(200.0f, 50.0f, 600.0f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade|Physics")
	float LinearDamping = 2.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade|Physics")
	float AngularDamping = 2.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade|Physics")
	float PhysicsBounciness = 0.15f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade|Physics")
	bool bEnableGravity = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade|Physics")
	UPhysicalMaterial* CollisionPhysicalMaterialOverride;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade|FX")
	UParticleSystem* ExplosionParticleEffect;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade|FX")
	FVector ExplosionParticleScale = FVector(1.5f, 1.5f, 1.5f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade|Audio")
	USoundBase* ExplosionSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade|Audio")
	USoundAttenuation* ExplosionAttenuationSettings;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Grenade|GAS")
	TSubclassOf<UGameplayEffect> ExplosionGameplayEffect;

private:
	void ApplyExplosionEffectInRadius();

	FTimerHandle ExplosionTimerHandle;
};

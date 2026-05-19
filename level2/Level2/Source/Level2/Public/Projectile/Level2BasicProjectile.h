// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Level2BasicProjectile.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;
class UPrimitiveComponent;
class UParticleSystem;

UCLASS()
class LEVEL2_API ALevel2BasicProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	ALevel2BasicProjectile();

	UFUNCTION()
	virtual void OnProjectileHit(UPrimitiveComponent* HitComp,AActor* OtherActor,UPrimitiveComponent* OtherComp,FVector NormalImpulse,const FHitResult& Hit) ;

	FORCEINLINE USphereComponent* GetCollisionComponent() const { return CollisionComponent; }
	FORCEINLINE UProjectileMovementComponent* GetProjectileMovementComponent() const { return ProjectileMovementComponent; }

protected:
	virtual void BeginPlay() override;

	bool ShouldIgnoreProjectileHitActor(AActor* OtherActor) const;
	void SpawnImpactParticleEffect(const FHitResult& Hit) const;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Projectile", meta = (AllowPrivateAccess = "true"))
	USphereComponent* CollisionComponent;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Projectile", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* ProjectileMeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile", meta = (AllowPrivateAccess = "true"))
	UProjectileMovementComponent* ProjectileMovementComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile|Collision")
	bool bCanCollideWithHero = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile|Impact")
	UParticleSystem* ImpactParticleEffect = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile|Impact")
	FVector ImpactParticleScale = FVector(1.f, 1.f, 1.f);

public:	
	virtual void Tick(float DeltaTime) override;

};

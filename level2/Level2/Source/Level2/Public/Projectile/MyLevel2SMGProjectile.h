// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Projectile/Level2BasicProjectile.h"
#include "MyLevel2SMGProjectile.generated.h"
class UGameplayEffect;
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
	virtual void OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit) override;
};

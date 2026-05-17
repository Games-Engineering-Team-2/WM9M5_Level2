#pragma once

#include "CoreMinimal.h"
#include "Projectile/Level2BasicProjectile.h"
#include "BossEnergyBallProjectile.generated.h"

class UGameplayEffect;

// Slow energy ball used by Boss's basic attack.
// On hit, applies DamageEffect (a GameplayEffect class set in BP defaults) to the hit actor's ASC.
UCLASS()
class LEVEL2_API ABossEnergyBallProjectile : public ALevel2BasicProjectile
{
	GENERATED_BODY()

public:
	ABossEnergyBallProjectile();

	virtual void OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit) override;

protected:
	// GameplayEffect applied to the hit target on impact
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Boss|EnergyBall")
	TSubclassOf<UGameplayEffect> DamageEffect;
};

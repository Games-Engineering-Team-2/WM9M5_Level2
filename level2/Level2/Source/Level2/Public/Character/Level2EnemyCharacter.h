// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/Level2BasicFighter.h"
#include "Level2EnemyCharacter.generated.h"

class ALevel2BasicProjectile;
class ULevel2DataAssets_EnemyStartUpDat;
class UBoxComponent;
class UPrimitiveComponent;

/**
 *
 */
UCLASS()
class LEVEL2_API ALevel2EnemyCharacter : public ALevel2BasicFighter
{
	GENERATED_BODY()
public:
	ALevel2EnemyCharacter();

	UFUNCTION(BlueprintPure, Category = "Enemy")
	float GetMaxHealth() const { return MaxHealth; }

	UFUNCTION(BlueprintPure, Category = "Enemy")
	float GetAttackRange() const { return AttackRange; }

	UFUNCTION(BlueprintPure, Category = "Enemy")
	float GetAttackDamage() const { return AttackDamage; }

	UFUNCTION(BlueprintPure, Category = "Enemy")
	float GetAttackCooldown() const { return AttackCooldown; }

	UFUNCTION(BlueprintPure, Category = "Enemy")
	TSubclassOf<ALevel2BasicProjectile> GetProjectileClass() const { return ProjectileClass; }

	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void EndSelf();

	// Enable melee hitbox, call from AnimNotify or GA
	UFUNCTION(BlueprintCallable, Category = "Enemy|Combat")
	void EnableAttackHitbox();

	// Disable melee hitbox
	UFUNCTION(BlueprintCallable, Category = "Enemy|Combat")
	void DisableAttackHitbox();

	// Hit confirmed, BP implements damage logic
	UFUNCTION(BlueprintImplementableEvent, Category = "Enemy|Combat")
	void OnAttackHitConfirmed(AActor* Victim);

	// Invincibility (HP-lock): any damage taken while active gets restored to value at activation
	UFUNCTION(BlueprintCallable, Category = "Enemy|Combat")
	void SetInvincible(bool bNew);

	UFUNCTION(BlueprintPure, Category = "Enemy|Combat")
	bool IsInvincible() const { return bIsInvincible; }

protected:
	virtual void BeginPlay() override;

	// Melee hitbox component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy|Combat")
	TObjectPtr<UBoxComponent> AttackHitbox;

	// Socket to attach hitbox to (empty = mesh root)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Combat")
	FName AttackHitboxSocket = NAME_None;

	// Stats
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Stats", meta = (ClampMin = "0"))
	float MaxHealth = 100.f;

	// Movement
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Movement", meta = (ClampMin = "0"))
	float MoveSpeed = 400.f;

	// Visual scale, applied to whole actor on BeginPlay
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Visual", meta = (ClampMin = "0.1"))
	float MeshScale = 1.f;

	// Attack range (cm)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Combat", meta = (ClampMin = "0"))
	float AttackRange = 1000.f;

	// Damage per attack
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Combat", meta = (ClampMin = "0"))
	float AttackDamage = 15.f;

	// Attack cooldown (seconds)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Combat", meta = (ClampMin = "0"))
	float AttackCooldown = 1.5f;

	// Projectile class for ranged attack BTTask
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Combat")
	TSubclassOf<ALevel2BasicProjectile> ProjectileClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|CharacterData")
	TSoftObjectPtr<ULevel2DataAssets_EnemyStartUpDat> EnemyStartUpData;

private:
	// Overlap callback bound in BeginPlay
	UFUNCTION()
	void HandleHitboxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
		const FHitResult& SweepResult);

	// Already-hit actors this swing, prevents duplicate hits
	UPROPERTY()
	TSet<TObjectPtr<AActor>> HitVictims;

	// Invincibility state + HP-lock timer
	bool bIsInvincible = false;
	float StoredHealthOnInvincibility = 0.f;
	FTimerHandle InvincibilityTimerHandle;

	void TickInvincibilityHealthLock();
};

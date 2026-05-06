// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/Level2BasicFighter.h"
#include "Level2EnemyCharacter.generated.h"

class ALevel2BasicProjectile;
class ULevel2DataAssets_EnemyStartUpDat;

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

protected:
	virtual void BeginPlay() override;

	// 数值 / Stats
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Stats", meta = (ClampMin = "0"))
	float MaxHealth = 100.f;

	// 移动 / Movement
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Movement", meta = (ClampMin = "0"))
	float MoveSpeed = 400.f;

	// 视觉缩放，BeginPlay 应用到整个 Actor / Visual scale, applied to whole actor on BeginPlay
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Visual", meta = (ClampMin = "0.1"))
	float MeshScale = 1.f;

	// 攻击范围（cm）/ Attack range (cm)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Combat", meta = (ClampMin = "0"))
	float AttackRange = 1000.f;

	// 单次伤害 / Damage per attack
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Combat", meta = (ClampMin = "0"))
	float AttackDamage = 15.f;

	// 攻击冷却（秒）/ Attack cooldown (seconds)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Combat", meta = (ClampMin = "0"))
	float AttackCooldown = 1.5f;

	// 投射物类，远程攻击 BTTask 用 / Projectile class for ranged attack BTTask
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Combat")
	TSubclassOf<ALevel2BasicProjectile> ProjectileClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|CharacterData")
	TSoftObjectPtr<ULevel2DataAssets_EnemyStartUpDat> EnemyStartUpData;
};

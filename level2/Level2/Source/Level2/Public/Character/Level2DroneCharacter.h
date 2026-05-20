// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/Level2BasicFighter.h"
#include "Level2DroneCharacter.generated.h"

class AActor;
class AAIController;
class ALevel2EnemyCharacter;
class ULevel2DroneAttributeSet;
class ULevel2DataAssets_DroneStartUpData;
class USceneComponent;
class USphereComponent;
class UStaticMeshComponent;

/**
 * Friendly AI-controlled drone that follows the hero in flying mode.
 */
UCLASS()
class LEVEL2_API ALevel2DroneCharacter : public ALevel2BasicFighter
{
	GENERATED_BODY()

public:
	ALevel2DroneCharacter();

	virtual void PostInitializeComponents() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void PossessedBy(AController* NewController) override;

	UFUNCTION(BlueprintCallable, Category = "Drone|Follow")
	void SetFollowTarget(AActor* NewFollowTarget);

	UFUNCTION(BlueprintCallable, Category = "Drone|Follow")
	void ClearFollowTarget();

	UFUNCTION(BlueprintCallable, Category = "Drone|Follow")
	void RefreshFollowTargetToHero();

	UFUNCTION(BlueprintCallable, Category = "Drone|Rotation")
	void FaceTargetActor(AActor* TargetActor, float DeltaSeconds);

	UFUNCTION(BlueprintCallable, Category = "Drone|Rotation")
	void FaceWorldLocation(const FVector& TargetLocation, float DeltaSeconds);

	UFUNCTION(BlueprintCallable, Category = "Drone|Rotation")
	void FaceVisualRootWorldLocation(const FVector& TargetLocation, float DeltaSeconds);

	UFUNCTION(BlueprintPure, Category = "Drone|Follow")
	AActor* GetFollowTarget() const { return FollowTargetActor.Get(); }

	UFUNCTION(BlueprintPure, Category = "Drone|Follow")
	FVector GetFollowAnchorLocation() const;

	UFUNCTION(BlueprintPure, Category = "Drone|Movement")
	float GetCurrentHeight() const;

	UFUNCTION(BlueprintPure, Category = "Drone|Targeting")
	TArray<ALevel2EnemyCharacter*> GetAllEnemies() const;

	UFUNCTION(BlueprintCallable, Category = "Drone|Targeting")
	ALevel2EnemyCharacter* RefreshCurrentTargetEnemy();

	UFUNCTION(BlueprintPure, Category = "Drone|Targeting")
	float GetDistanceToCurrentTargetEnemy() const;

	UFUNCTION(BlueprintCallable, Category = "Drone|Targeting")
	void FaceCurrentTargetEnemy(float DeltaSeconds);

	UFUNCTION(BlueprintCallable, Category = "Drone|Rotation")
	void FaceTargetOrRandomDirection(float DeltaSeconds);

	UFUNCTION(BlueprintCallable, Category = "Drone|Rotation")
	void PickNewRandomFacingDirection();

	UFUNCTION(BlueprintCallable, Category = "Drone|Height")
	void PickNewRandomHeightOffset();

	UFUNCTION(BlueprintCallable, Category = "Drone")
	void DestroyDrone();

	UFUNCTION(BlueprintCallable, Category = "Drone|Movement")
	void LaunchDroneInDirection(FVector Direction, float Strength = 1200.f, bool bOverrideXY = true, bool bOverrideZ = true);

	UFUNCTION(BlueprintCallable, Category = "Drone|Follow")
	bool ResetBehindInstigatorIfTooFar();


	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Drone")
	TObjectPtr<USceneComponent> DroneVisualRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Drone")
	TObjectPtr<UStaticMeshComponent> DroneBodyMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Drone")
	TObjectPtr<USceneComponent> MuzzlePoint;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Drone")
	TObjectPtr<USphereComponent> DetectionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	TObjectPtr<ULevel2DroneAttributeSet> Level2DroneAttributeSet;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow")
	bool bAutoFollowHero = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow")
	bool bEnableFollow = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|AI")
	TSubclassOf<AAIController> DroneAIControllerClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|AI")
	bool bIsLeft = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|AI")
	int mode = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Drone|CharacterData")
	TSoftObjectPtr<ULevel2DataAssets_DroneStartUpData> DroneStartUpData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Targeting", meta = (ClampMin = "0.0"))
	float TargetSearchRadius = 500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Targeting")
	bool bIncludeWorldEnemiesWhenQueryingTargets = true;

	UPROPERTY(BlueprintReadWrite, Category = "Drone|Targeting")
	TObjectPtr<ALevel2EnemyCharacter> CurrentTargetEnemy;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow", meta = (ClampMin = "0.0"))
	float FollowDistance = 250.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow")
	FVector FollowOffset = FVector(0.f, 0.f, 120.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow")
	bool bFollowInFrontOfView = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow", meta = (ClampMin = "0.0"))
	float ViewForwardDistance = 220.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow", meta = (ClampMin = "0.0"))
	float FollowInterpSpeed = 3.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow", meta = (ClampMin = "0.0"))
	float RotationInterpSpeed = 5.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Rotation")
	bool bFaceTargetEveryTick = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Rotation", meta = (ClampMin = "0.0"))
	float RandomFacingIntervalMin = 2.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Rotation", meta = (ClampMin = "0.0"))
	float RandomFacingIntervalMax = 4.f;

	UPROPERTY(BlueprintReadOnly, Category = "Drone|Rotation")
	FRotator RandomFacingRotation = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Rotation")
	bool bAimVisualRootInsteadOfActor = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Rotation")
	bool bAimVisualRootWithPitch = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Rotation")
	bool bClampVisualAimPitch = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Rotation", meta = (EditCondition = "bClampVisualAimPitch", ClampMin = "-89.0", ClampMax = "89.0"))
	float MinVisualAimPitch = -45.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Rotation", meta = (EditCondition = "bClampVisualAimPitch", ClampMin = "-89.0", ClampMax = "89.0"))
	float MaxVisualAimPitch = 45.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Rotation")
	FRotator VisualAimRotationOffset = FRotator(0.f, -90.f, 0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow", meta = (ClampMin = "0.0"))
	float MaxFollowSpeed = 500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow", meta = (ClampMin = "0.0"))
	float AcceptanceRadius = 35.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow")
	bool bResetBehindInstigatorWhenTooFar = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow", meta = (ClampMin = "0.0"))
	float InstigatorResetDistanceThreshold = 4000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow", meta = (ClampMin = "0.0"))
	float InstigatorResetBehindDistanceMin = 500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Follow", meta = (ClampMin = "0.0"))
	float InstigatorResetBehindDistanceMax = 700.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Visual", meta = (ClampMin = "0.0"))
	float VisualHeightOffset = 120.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Height")
	bool bEnableRandomHeightChange = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Height", meta = (ClampMin = "0.0"))
	float MinRandomVisualHeightOffset = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Height", meta = (ClampMin = "0.0"))
	float MaxRandomVisualHeightOffset = 220.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Height", meta = (ClampMin = "0.0"))
	float RandomHeightIntervalMin = 5.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Height", meta = (ClampMin = "0.0"))
	float RandomHeightIntervalMax = 7.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Height", meta = (ClampMin = "0.0"))
	float HeightInterpSpeed = 1.5f;

	UPROPERTY(BlueprintReadOnly, Category = "Drone|Height")
	float TargetVisualHeightOffset = 120.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Hover")
	bool bEnableHoverMotion = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Hover", meta = (ClampMin = "0.0"))
	float HoverAmplitude = 18.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drone|Hover", meta = (ClampMin = "0.0"))
	float HoverFrequency = 1.8f;

	UPROPERTY(BlueprintReadOnly, Category = "Drone|Follow")
	TWeakObjectPtr<AActor> FollowTargetActor;

	UPROPERTY(BlueprintReadOnly, Category = "Drone|Follow")
	FVector CurrentMoveVelocity = FVector::ZeroVector;

private:
	void ApplyDroneAIControllerClass();
	void GrantDroneStartupAbilities();
	void UpdateFriendlyFlight(float DeltaSeconds);
	void UpdateCurrentTargetEnemy();
	void UpdateRandomHeightOffset(float DeltaSeconds);
	void ScheduleNextRandomHeightChange();
	void ScheduleNextRandomFacingDirection();
	FVector GetDesiredFollowLocation() const;
	bool HasLineOfSightToEnemy(const ALevel2EnemyCharacter* Enemy) const;
	void SyncCurrentTargetEnemyToBlackboard();
	void UpdateHeroCollisionIgnore();
	void UpdateVisualRootOffset();

	bool bDroneStartupAbilitiesGranted = false;
	FTimerHandle RandomHeightTimerHandle;
	FTimerHandle RandomFacingTimerHandle;
};

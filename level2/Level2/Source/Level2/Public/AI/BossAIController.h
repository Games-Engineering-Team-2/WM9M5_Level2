#pragma once

#include "CoreMinimal.h"
#include "AI/EnemyAIController.h"
#include "BossAIController.generated.h"

class UCameraShakeBase;
class USoundBase;
class UAudioComponent;

// Boss-only AI controller: uses BT_Boss, never drops target, wider sight, auto-faces player.
UCLASS()
class LEVEL2_API ABossAIController : public AEnemyAIController
{
	GENERATED_BODY()

public:
	ABossAIController();

	// Called by arena trigger to start boss fight
	UFUNCTION(BlueprintCallable, Category = "Boss")
	void StartBossFight(AActor* PlayerActor);

	UFUNCTION(BlueprintPure, Category = "Boss")
	bool IsFightStarted() const { return bFightStarted; }

	// Arena center world position, used by Nova etc.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Boss|Arena")
	FVector ArenaCenter = FVector(23270.f, 3530.f, 88.f);

	UFUNCTION(BlueprintPure, Category = "Boss|Arena")
	FVector GetArenaCenter() const { return ArenaCenter; }

	// Animate target actor's scale over Duration seconds (driven by Boss controller Tick)
	UFUNCTION(BlueprintCallable, Category = "Boss|Animation")
	void StartScaleAnimation(AActor* Target, FVector StartScale, FVector EndScale, float Duration);

	// Cancel ongoing scale animation
	UFUNCTION(BlueprintCallable, Category = "Boss|Animation")
	void StopScaleAnimation();

	// Nova detonation: scale-spike dome + camera shake + linetrace damage. Covered = safe; clear = apply KillEffect.
	UFUNCTION(BlueprintCallable, Category = "Boss|Nova")
	void TriggerNovaExplosion(FVector ExplosionCenter, TSubclassOf<UGameplayEffect> KillEffect,
		AActor* DomeActor = nullptr,
		TSubclassOf<UCameraShakeBase> ShakeClass = nullptr,
		float ShakeScale = 2.0f,
		float ScaleSpike = 80.0f);

	// Pause the BT so Boss stops choosing skills / moving (call during Nova charge)
	UFUNCTION(BlueprintCallable, Category = "Boss|Control")
	void PauseBossBT();

	// Resume the BT after Nova ends
	UFUNCTION(BlueprintCallable, Category = "Boss|Control")
	void ResumeBossBT();

	// Returns true only if Boss is properly initialized AND CurrentHealth/MaxHealth < Threshold.
	// Returns false on uninitialized / null state to avoid premature triggers.
	UFUNCTION(BlueprintPure, Category = "Boss|Nova")
	bool IsBossBelowHealthRatio(float Threshold = 0.5f) const;

	// Safer static helper: pass ASC directly, no null derefs on CDO.
	UFUNCTION(BlueprintPure, Category = "Boss|Nova", meta = (DisplayName = "Is ASC Below Health Ratio"))
	static bool IsASCBelowHealthRatio(UAbilitySystemComponent* ASC, float Threshold = 0.5f);

	// === BGM controls ===
	// Spawn Phase 1 BGM and fade in. Call once on boss spawn.
	UFUNCTION(BlueprintCallable, Category = "Boss|BGM")
	void StartPhase1BGM(USoundBase* Phase1Sound, float Volume = 0.5f, float FadeInDuration = 2.0f);

	// Silence current BGM (without destroying). Use at Nova start.
	UFUNCTION(BlueprintCallable, Category = "Boss|BGM")
	void PauseBGMForNova(float FadeOutDuration = 0.3f);

	// Call at Nova end / after tinnitus. First call: swaps to Phase 2 BGM. Later calls: just fades current back in.
	UFUNCTION(BlueprintCallable, Category = "Boss|BGM")
	void ResumeBGMAfterNova(USoundBase* Phase2Sound, float Volume = 0.5f, float FadeInDuration = 2.0f);

	// Fade out and destroy BGM. Use on Boss death.
	UFUNCTION(BlueprintCallable, Category = "Boss|BGM")
	void StopBGM(float FadeOutDuration = 3.0f);

	UFUNCTION(BlueprintPure, Category = "Boss|BGM")
	bool IsPhase2BGMActive() const { return bPhase2BGMActive; }

	// Spawn Count storms in a horizontal ring around Center, cycling through StormClassPool for colors.
	// Returns spawned actors (BP stores in array, destroys later via ForEachLoop + DestroyActor).
	UFUNCTION(BlueprintCallable, Category = "Boss|Storm")
	TArray<AActor*> SpawnStormRing(
		FVector Center,
		float Radius,
		int32 Count,
		const TArray<TSubclassOf<AActor>>& StormClassPool,
		AActor* StormOwner = nullptr);

	// Spawn Count storms scattered randomly in a donut [MinRadius, MaxRadius] around Center.
	// At each candidate spot, sphere overlap test (ClearanceRadius) against WorldStatic; if blocked, retry up to MaxRetriesPerStorm.
	// Storms that exhaust retries are skipped (returned array may be shorter than Count).
	UFUNCTION(BlueprintCallable, Category = "Boss|Storm")
	TArray<AActor*> SpawnStormScatter(
		FVector Center,
		float MinRadius,
		float MaxRadius,
		int32 Count,
		const TArray<TSubclassOf<AActor>>& StormClassPool,
		AActor* StormOwner = nullptr,
		float ClearanceRadius = 150.f,
		int32 MaxRetriesPerStorm = 12);

protected:
	virtual void Tick(float DeltaTime) override;
	virtual void OnPossess(APawn* InPawn) override;

	// Whether fight has been triggered
	UPROPERTY()
	bool bFightStarted = false;

	// Scale animation state
	UPROPERTY()
	TObjectPtr<AActor> ScalingTarget;

	FVector ScalingStartScale = FVector::OneVector;
	FVector ScalingEndScale = FVector::OneVector;
	float ScalingDuration = 0.f;
	float ScalingElapsed = 0.f;
	bool bScalingActive = false;

	// BGM state
	UPROPERTY()
	TObjectPtr<UAudioComponent> CurrentBGMComponent;

	float StoredBGMVolume = 0.5f;
	bool bPhase2BGMActive = false;
};

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/AbilitySystem/Level2HeroGameplayAbility.h"
#include "GameplayTagContainer.h"
#include "Level2BreathRecoveryAbility.generated.h"

class ALevel2BasicFighter;
class UGameplayEffect;

UCLASS()
class LEVEL2_API ULevel2BreathRecoveryAbility : public ULevel2HeroGameplayAbility
{
	GENERATED_BODY()

public:
	ULevel2BreathRecoveryAbility();

	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled) override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recovery")
	TSubclassOf<UGameplayEffect> RecoveryGameplayEffect;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recovery", meta = (ClampMin = "0.0"))
	float RecoveryDelaySeconds = 5.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recovery", meta = (ClampMin = "0.01"))
	float RecoveryCheckInterval = 0.1f;

private:
	void HandleBeHitEvent(const FGameplayEventData* Payload);
	void HandleRecoveryDelayFinished();
	void EvaluateRecoveryState();
	void ApplyRecoveryEffect();
	void RemoveRecoveryEffect();

	bool CanRecoverHealth() const;
	ALevel2BasicFighter* GetOwningFighter() const;
	UWorld* GetAbilityWorld() const;

	FDelegateHandle BeHitEventHandle;
	FActiveGameplayEffectHandle ActiveRecoveryEffectHandle;
	FTimerHandle RecoveryDelayTimerHandle;
	FTimerHandle RecoveryMonitorTimerHandle;
};

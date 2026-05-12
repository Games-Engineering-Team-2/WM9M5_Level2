#include "AbilitySystem/AbilitySystem/Level2BreathRecoveryAbility.h"

#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include "AbilitySystem/Level2AttributeSet.h"
#include "Character/Level2BasicFighter.h"
#include "GameplayEffect.h"
#include "Level2GameplayTags.h"
#include "TimerManager.h"

ULevel2BreathRecoveryAbility::ULevel2BreathRecoveryAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void ULevel2BreathRecoveryAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);

	if (ActorInfo && ActorInfo->AbilitySystemComponent.IsValid() && !Spec.IsActive())
	{
		ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle);
	}
}

void ULevel2BreathRecoveryAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ULevel2AbilitySystemComponent* Level2ASC = GetLevel2AbilitySystemComponentFromActorInfo();
	if (!Level2ASC)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, true);
		return;
	}

	if (!BeHitEventHandle.IsValid())
	{
		BeHitEventHandle = Level2ASC->GenericGameplayEventCallbacks
			.FindOrAdd(Level2GameplayTags::Player_Event_Behit)
			.AddUObject(this, &ThisClass::HandleBeHitEvent);
	}

	if (UWorld* World = GetAbilityWorld())
	{
		World->GetTimerManager().ClearTimer(RecoveryMonitorTimerHandle);
		World->GetTimerManager().SetTimer(
			RecoveryMonitorTimerHandle,
			this,
			&ThisClass::EvaluateRecoveryState,
			FMath::Max(RecoveryCheckInterval, 0.01f),
			true);
	}

	EvaluateRecoveryState();
}

void ULevel2BreathRecoveryAbility::EndAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled)
{
	if (ULevel2AbilitySystemComponent* Level2ASC = GetLevel2AbilitySystemComponentFromActorInfo())
	{
		if (BeHitEventHandle.IsValid())
		{
			Level2ASC->GenericGameplayEventCallbacks
				.FindOrAdd(Level2GameplayTags::Player_Event_Behit)
				.Remove(BeHitEventHandle);
			BeHitEventHandle.Reset();
		}
	}

	if (UWorld* World = GetAbilityWorld())
	{
		World->GetTimerManager().ClearTimer(RecoveryDelayTimerHandle);
		World->GetTimerManager().ClearTimer(RecoveryMonitorTimerHandle);
	}

	RemoveRecoveryEffect();

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void ULevel2BreathRecoveryAbility::HandleBeHitEvent(const FGameplayEventData* Payload)
{
	RemoveRecoveryEffect();

	if (UWorld* World = GetAbilityWorld())
	{
		World->GetTimerManager().ClearTimer(RecoveryDelayTimerHandle);
		World->GetTimerManager().SetTimer(
			RecoveryDelayTimerHandle,
			this,
			&ThisClass::HandleRecoveryDelayFinished,
			FMath::Max(RecoveryDelaySeconds, 0.0f),
			false);
	}
}

void ULevel2BreathRecoveryAbility::HandleRecoveryDelayFinished()
{
	EvaluateRecoveryState();
}

void ULevel2BreathRecoveryAbility::EvaluateRecoveryState()
{
	if (!CanRecoverHealth())
	{
		RemoveRecoveryEffect();
		return;
	}

	if (UWorld* World = GetAbilityWorld())
	{
		if (World->GetTimerManager().IsTimerActive(RecoveryDelayTimerHandle))
		{
			RemoveRecoveryEffect();
			return;
		}
	}

	ApplyRecoveryEffect();
}

void ULevel2BreathRecoveryAbility::ApplyRecoveryEffect()
{
	if (ActiveRecoveryEffectHandle.IsValid() || !RecoveryGameplayEffect)
	{
		return;
	}

	ULevel2AbilitySystemComponent* Level2ASC = GetLevel2AbilitySystemComponentFromActorInfo();
	if (!Level2ASC)
	{
		return;
	}

	FGameplayEffectContextHandle EffectContext = Level2ASC->MakeEffectContext();
	EffectContext.AddSourceObject(this);

	const FGameplayEffectSpecHandle SpecHandle = Level2ASC->MakeOutgoingSpec(RecoveryGameplayEffect, 1.0f, EffectContext);
	if (SpecHandle.IsValid())
	{
		ActiveRecoveryEffectHandle = Level2ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
}

void ULevel2BreathRecoveryAbility::RemoveRecoveryEffect()
{
	ULevel2AbilitySystemComponent* Level2ASC = GetLevel2AbilitySystemComponentFromActorInfo();
	if (Level2ASC && ActiveRecoveryEffectHandle.IsValid())
	{
		Level2ASC->RemoveActiveGameplayEffect(ActiveRecoveryEffectHandle);
	}

	ActiveRecoveryEffectHandle = FActiveGameplayEffectHandle();
}

bool ULevel2BreathRecoveryAbility::CanRecoverHealth() const
{
	const ALevel2BasicFighter* OwningFighter = GetOwningFighter();
	const ULevel2AbilitySystemComponent* Level2ASC = GetLevel2AbilitySystemComponentFromActorInfo();
	if (!OwningFighter || !Level2ASC)
	{
		return false;
	}

	if (Level2ASC->HasMatchingGameplayTag(Level2GameplayTags::Shared_Status_Dead))
	{
		return false;
	}

	const float CurrentHealth = Level2ASC->GetNumericAttribute(ULevel2AttributeSet::GetCurrentHealthAttribute());
	const float MaxHealth = Level2ASC->GetNumericAttribute(ULevel2AttributeSet::GetMaxHealthAttribute());

	return CurrentHealth < MaxHealth - KINDA_SMALL_NUMBER;
}

ALevel2BasicFighter* ULevel2BreathRecoveryAbility::GetOwningFighter() const
{
	return Cast<ALevel2BasicFighter>(GetAvatarActorFromActorInfo());
}

UWorld* ULevel2BreathRecoveryAbility::GetAbilityWorld() const
{
	const AActor* AvatarActor = GetAvatarActorFromActorInfo();
	return AvatarActor ? AvatarActor->GetWorld() : nullptr;
}

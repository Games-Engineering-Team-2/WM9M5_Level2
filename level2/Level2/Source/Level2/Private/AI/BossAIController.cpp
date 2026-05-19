#include "AI/BossAIController.h"

#include "AbilitySystem/Level2AttributeSet.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BrainComponent.h"
#include "Camera/CameraShakeBase.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameplayEffect.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISense_Sight.h"
#include "Perception/AISenseConfig_Sight.h"
#include "UObject/ConstructorHelpers.h"

DEFINE_LOG_CATEGORY_STATIC(LogBossAI, Log, All);

ABossAIController::ABossAIController()
{
	// Override parent's BT_Enemy with BT_Boss
	static ConstructorHelpers::FObjectFinder<UBehaviorTree> BossBTFinder(
		TEXT("/Game/EnemyAI/BT_Boss"));
	if (BossBTFinder.Succeeded())
	{
		BehaviorTreeAsset = BossBTFinder.Object;
	}

	// Never lose target by distance
	LoseTargetDistance = 999999.f;

	// Wider sight to cover whole arena
	if (SightConfig)
	{
		SightConfig->SightRadius = 4000.f;
		SightConfig->LoseSightRadius = 5000.f;
		SightConfig->PeripheralVisionAngleDegrees = 90.f;
	}
}

void ABossAIController::StartBossFight(AActor* PlayerActor)
{
	if (bFightStarted || !PlayerActor)
	{
		return;
	}
	bFightStarted = true;

	// Wake sight
	if (AIPerceptionComp)
	{
		AIPerceptionComp->SetSenseEnabled(UAISense_Sight::StaticClass(), true);
	}

	// Set target directly, don't wait for perception
	if (UBlackboardComponent* BB = GetBlackboardComponent())
	{
		BB->SetValueAsObject(TargetActorKey, PlayerActor);
	}

	UE_LOG(LogBossAI, Log, TEXT("Boss fight started against %s"), *PlayerActor->GetName());
}

void ABossAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// Force-configure rotation flags, don't rely on BP defaults
	if (ACharacter* BossChar = Cast<ACharacter>(InPawn))
	{
		BossChar->bUseControllerRotationYaw = true;

		if (UCharacterMovementComponent* MoveComp = BossChar->GetCharacterMovement())
		{
			MoveComp->bOrientRotationToMovement = false;
			MoveComp->bUseControllerDesiredRotation = false;
			MoveComp->RotationRate = FRotator(0.f, 540.f, 0.f);
		}

		UE_LOG(LogBossAI, Log, TEXT("BossAIController possessed %s, rotation config applied"), *BossChar->GetName());
	}
}

void ABossAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Keep SetFocus to face player every tick
	if (UBlackboardComponent* BB = GetBlackboardComponent())
	{
		AActor* FocusTarget = Cast<AActor>(BB->GetValueAsObject(TargetActorKey));
		if (FocusTarget)
		{
			if (GetFocusActor() != FocusTarget)
			{
				SetFocus(FocusTarget);
				UE_LOG(LogBossAI, Verbose, TEXT("BossAIController SetFocus on %s"), *FocusTarget->GetName());
			}
		}
		else if (GetFocusActor() != nullptr)
		{
			ClearFocus(EAIFocusPriority::Gameplay);
		}
	}

	// Advance scale animation
	if (bScalingActive && IsValid(ScalingTarget) && ScalingDuration > 0.f)
	{
		ScalingElapsed += DeltaTime;
		const float Alpha = FMath::Clamp(ScalingElapsed / ScalingDuration, 0.f, 1.f);
		const FVector NewScale = FMath::Lerp(ScalingStartScale, ScalingEndScale, Alpha);
		ScalingTarget->SetActorScale3D(NewScale);
		if (Alpha >= 1.f)
		{
			bScalingActive = false;
		}
	}
}

void ABossAIController::StartScaleAnimation(AActor* Target, FVector StartScale, FVector EndScale, float Duration)
{
	if (!Target || Duration <= 0.f)
	{
		UE_LOG(LogBossAI, Warning, TEXT("StartScaleAnimation rejected: Target=%s Duration=%f"),
			Target ? *Target->GetName() : TEXT("null"), Duration);
		return;
	}
	ScalingTarget = Target;
	ScalingStartScale = StartScale;
	ScalingEndScale = EndScale;
	ScalingDuration = Duration;
	ScalingElapsed = 0.f;
	bScalingActive = true;
	Target->SetActorScale3D(StartScale);
	UE_LOG(LogBossAI, Log, TEXT("StartScaleAnimation: %s from %s to %s over %fs"),
		*Target->GetName(), *StartScale.ToString(), *EndScale.ToString(), Duration);
}

void ABossAIController::StopScaleAnimation()
{
	bScalingActive = false;
	ScalingTarget = nullptr;
}

bool ABossAIController::IsBossBelowHealthRatio(float Threshold) const
{
	APawn* Boss = GetPawn();
	if (!Boss)
	{
		return false;
	}

	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Boss);
	if (!ASC)
	{
		return false;
	}

	const float MaxHP = ASC->GetNumericAttribute(ULevel2AttributeSet::GetMaxHealthAttribute());
	if (MaxHP <= 0.f)
	{
		UE_LOG(LogBossAI, Verbose, TEXT("IsBossBelowHealthRatio: MaxHP not initialized, returning false"));
		return false;
	}

	const float CurrentHP = ASC->GetNumericAttribute(ULevel2AttributeSet::GetCurrentHealthAttribute());
	const float Ratio = CurrentHP / MaxHP;
	const bool bBelow = Ratio < Threshold;

	if (bBelow)
	{
		UE_LOG(LogBossAI, Log, TEXT("IsBossBelowHealthRatio: TRIGGER! HP=%.1f / Max=%.1f = %.2f < %.2f"),
			CurrentHP, MaxHP, Ratio, Threshold);
	}
	return bBelow;
}

bool ABossAIController::IsASCBelowHealthRatio(UAbilitySystemComponent* ASC, float Threshold)
{
	if (!ASC)
	{
		UE_LOG(LogBossAI, Log, TEXT("IsASCBelowHealthRatio: ASC=null -> false"));
		return false;
	}
	const float MaxHP = ASC->GetNumericAttribute(ULevel2AttributeSet::GetMaxHealthAttribute());
	const float CurrentHP = ASC->GetNumericAttribute(ULevel2AttributeSet::GetCurrentHealthAttribute());
	UE_LOG(LogBossAI, Log, TEXT("IsASCBelowHealthRatio: HP=%.2f Max=%.2f Threshold=%.2f"),
		CurrentHP, MaxHP, Threshold);
	if (MaxHP <= 0.f)
	{
		return false;
	}
	return (CurrentHP / MaxHP) < Threshold;
}

void ABossAIController::PauseBossBT()
{
	if (UBrainComponent* Brain = GetBrainComponent())
	{
		Brain->PauseLogic(TEXT("Nova casting"));
	}
}

void ABossAIController::ResumeBossBT()
{
	if (UBrainComponent* Brain = GetBrainComponent())
	{
		Brain->ResumeLogic(TEXT("Nova casting"));
	}
}

void ABossAIController::TriggerNovaExplosion(FVector ExplosionCenter, TSubclassOf<UGameplayEffect> KillEffect,
	AActor* DomeActor, TSubclassOf<UCameraShakeBase> ShakeClass, float ShakeScale, float ScaleSpike)
{
	if (!KillEffect)
	{
		UE_LOG(LogBossAI, Warning, TEXT("TriggerNovaExplosion: KillEffect not provided"));
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	APawn* Player = UGameplayStatics::GetPlayerPawn(World, 0);
	APawn* Boss = GetPawn();
	if (!Player || !Boss)
	{
		return;
	}

	// Visual explosion: scale-spike the dome to feel the burst
	if (IsValid(DomeActor) && ScaleSpike > 0.f)
	{
		DomeActor->SetActorScale3D(FVector(ScaleSpike));
	}

	// Camera shake on player
	if (ShakeClass)
	{
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(World, 0))
		{
			PC->ClientStartCameraShake(ShakeClass, ShakeScale);
		}
	}

	// LOS check: if blocked by something other than player, player has cover
	const FVector Start = ExplosionCenter + FVector(0.f, 0.f, 80.f);
	const FVector End = Player->GetActorLocation() + FVector(0.f, 0.f, 80.f);

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Boss);

	FHitResult Hit;
	const bool bBlocked = World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

	// Visualize the cover trace for 3s (useful for tuning the explosion)
	const FColor LineColor = (bBlocked && Hit.GetActor() != Player) ? FColor::Green : FColor::Red;
	DrawDebugLine(World, Start, End, LineColor, false, 3.f, 0, 5.f);
	if (bBlocked)
	{
		DrawDebugSphere(World, Hit.ImpactPoint, 40.f, 12, FColor::Yellow, false, 3.f, 0, 3.f);
	}

	// Clear shot if trace reached player or didn't hit anything
	const bool bClearShot = !bBlocked || Hit.GetActor() == Player;

	if (!bClearShot)
	{
		UE_LOG(LogBossAI, Log, TEXT("Nova: player behind cover, safe"));
		return;
	}

	// Direct hit: apply kill GE
	UAbilitySystemComponent* PlayerASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Player);
	UAbilitySystemComponent* BossASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Boss);

	if (PlayerASC && BossASC)
	{
		FGameplayEffectContextHandle Context = BossASC->MakeEffectContext();
		FGameplayEffectSpecHandle Spec = BossASC->MakeOutgoingSpec(KillEffect, 1.f, Context);
		if (Spec.IsValid())
		{
			BossASC->ApplyGameplayEffectSpecToTarget(*Spec.Data, PlayerASC);
			UE_LOG(LogBossAI, Log, TEXT("Nova: player exposed, applied kill effect"));
		}
	}
}

// === BGM ===

void ABossAIController::StartPhase1BGM(USoundBase* Phase1Sound, float Volume, float FadeInDuration)
{
	if (!Phase1Sound)
	{
		return;
	}
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	if (CurrentBGMComponent)
	{
		CurrentBGMComponent->Stop();
		CurrentBGMComponent = nullptr;
	}

	StoredBGMVolume = Volume;
	bPhase2BGMActive = false;

	// Spawn at target volume to avoid silent-virtualization culling.
	CurrentBGMComponent = UGameplayStatics::SpawnSound2D(
		World, Phase1Sound, Volume, /*PitchMultiplier=*/1.0f,
		/*StartTime=*/0.0f, /*Concurrency=*/nullptr,
		/*bPersistAcrossLevelTransition=*/false, /*bAutoDestroy=*/false);

	if (CurrentBGMComponent && FadeInDuration > 0.f)
	{
		// Drop to silent and ramp back up for fade-in effect.
		CurrentBGMComponent->SetVolumeMultiplier(0.0f);
		CurrentBGMComponent->FadeIn(FadeInDuration, Volume);
	}
}

void ABossAIController::PauseBGMForNova(float FadeOutDuration)
{
	if (CurrentBGMComponent)
	{
		CurrentBGMComponent->FadeOut(FadeOutDuration, 0.0f);
	}
}

void ABossAIController::ResumeBGMAfterNova(USoundBase* Phase2Sound, float Volume, float FadeInDuration)
{
	if (!bPhase2BGMActive)
	{
		// First time: kill Phase 1, spawn Phase 2
		if (CurrentBGMComponent)
		{
			CurrentBGMComponent->Stop();
			CurrentBGMComponent = nullptr;
		}

		UWorld* World = GetWorld();
		if (Phase2Sound && World)
		{
			StoredBGMVolume = Volume;
			CurrentBGMComponent = UGameplayStatics::SpawnSound2D(
				World, Phase2Sound, Volume, 1.0f, 0.0f, nullptr, false, false);
			if (CurrentBGMComponent)
			{
				if (FadeInDuration > 0.f)
				{
					CurrentBGMComponent->SetVolumeMultiplier(0.0f);
					CurrentBGMComponent->FadeIn(FadeInDuration, Volume);
				}
				bPhase2BGMActive = true;
			}
		}
	}
	else
	{
		// Subsequent Nova: just unmute current BGM
		if (CurrentBGMComponent)
		{
			CurrentBGMComponent->FadeIn(FadeInDuration, StoredBGMVolume);
		}
	}
}

void ABossAIController::StopBGM(float FadeOutDuration)
{
	if (CurrentBGMComponent)
	{
		CurrentBGMComponent->FadeOut(FadeOutDuration, 0.0f);
	}
}

TArray<AActor*> ABossAIController::SpawnStormScatter(FVector Center, float MinRadius, float MaxRadius,
	int32 Count, const TArray<TSubclassOf<AActor>>& StormClassPool, AActor* StormOwner,
	float ClearanceRadius, int32 MaxRetriesPerStorm)
{
	TArray<AActor*> SpawnedActors;

	UWorld* World = GetWorld();
	if (!World || StormClassPool.Num() == 0 || Count <= 0 || MaxRadius <= 0.f)
	{
		return SpawnedActors;
	}

	const float MinR = FMath::Max(MinRadius, 0.f);
	const float MaxR = FMath::Max(MaxRadius, MinR + 1.f);

	for (int32 i = 0; i < Count; ++i)
	{
		TSubclassOf<AActor> Class = StormClassPool[i % StormClassPool.Num()];
		if (!Class)
		{
			continue;
		}

		FVector ChosenLocation = Center;
		bool bFoundClearSpot = false;

		for (int32 Retry = 0; Retry < MaxRetriesPerStorm; ++Retry)
		{
			const float RandomYaw = FMath::FRandRange(0.f, 360.f);
			const float RandomDist = FMath::FRandRange(MinR, MaxR);
			const FRotator RotForOffset(0.f, RandomYaw, 0.f);
			const FVector Offset = RotForOffset.RotateVector(FVector::ForwardVector) * RandomDist;
			const FVector Candidate = Center + Offset;

			bool bBlocked = false;

			// Lift the overlap check well above the floor so the sphere does not catch the arena ground.
			// Containers are typically taller than this; the floor itself sits below this lifted sphere.
			if (ClearanceRadius > 0.f)
			{
				const FVector CheckLocation = Candidate + FVector(0.f, 0.f, ClearanceRadius + 100.f);

				FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(StormScatterClearance));
				if (StormOwner)
				{
					QueryParams.AddIgnoredActor(StormOwner);
				}

				bBlocked = World->OverlapAnyTestByChannel(
					CheckLocation, FQuat::Identity, ECC_WorldStatic,
					FCollisionShape::MakeSphere(ClearanceRadius), QueryParams);
			}

			if (!bBlocked)
			{
				ChosenLocation = Candidate;
				bFoundClearSpot = true;
				break;
			}
		}

		if (!bFoundClearSpot)
		{
			continue;
		}

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		SpawnParams.Owner = StormOwner;
		if (APawn* OwnerPawn = Cast<APawn>(StormOwner))
		{
			SpawnParams.Instigator = OwnerPawn;
		}

		if (AActor* Spawned = World->SpawnActor<AActor>(Class, ChosenLocation, FRotator::ZeroRotator, SpawnParams))
		{
			SpawnedActors.Add(Spawned);
		}
	}

	return SpawnedActors;
}

TArray<AActor*> ABossAIController::SpawnStormRing(FVector Center, float Radius, int32 Count,
	const TArray<TSubclassOf<AActor>>& StormClassPool, AActor* StormOwner)
{
	TArray<AActor*> SpawnedActors;

	UWorld* World = GetWorld();
	if (!World || StormClassPool.Num() == 0 || Count <= 0 || Radius <= 0.f)
	{
		return SpawnedActors;
	}

	const float AngleStep = 360.f / static_cast<float>(Count);

	for (int32 i = 0; i < Count; ++i)
	{
		TSubclassOf<AActor> Class = StormClassPool[i % StormClassPool.Num()];
		if (!Class)
		{
			continue;
		}

		const float YawDeg = AngleStep * static_cast<float>(i);
		const FRotator RotForOffset(0.f, YawDeg, 0.f);
		const FVector Offset = RotForOffset.RotateVector(FVector::ForwardVector) * Radius;
		const FVector SpawnLocation = Center + Offset;

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		SpawnParams.Owner = StormOwner;
		if (APawn* OwnerPawn = Cast<APawn>(StormOwner))
		{
			SpawnParams.Instigator = OwnerPawn;
		}

		if (AActor* Spawned = World->SpawnActor<AActor>(Class, SpawnLocation, FRotator::ZeroRotator, SpawnParams))
		{
			SpawnedActors.Add(Spawned);
		}
	}

	return SpawnedActors;
}

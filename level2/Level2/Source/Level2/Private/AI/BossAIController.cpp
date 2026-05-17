#include "AI/BossAIController.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameplayEffect.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISense_Sight.h"
#include "Perception/AISenseConfig_Sight.h"
#include "UObject/ConstructorHelpers.h"

DEFINE_LOG_CATEGORY_STATIC(LogBossAI, Log, All);

ABossAIController::ABossAIController()
{
	// 用 BT_Boss 覆盖父类的 BT_Enemy / Override parent's BT_Enemy with BT_Boss
	static ConstructorHelpers::FObjectFinder<UBehaviorTree> BossBTFinder(
		TEXT("/Game/EnemyAI/BT_Boss"));
	if (BossBTFinder.Succeeded())
	{
		BehaviorTreeAsset = BossBTFinder.Object;
	}

	// 永远不因距离丢失目标 / Never lose target by distance
	LoseTargetDistance = 999999.f;

	// 视野放大覆盖整个 Arena / Wider sight to cover whole arena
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

	// 打开视觉感知 / Wake sight
	if (AIPerceptionComp)
	{
		AIPerceptionComp->SetSenseEnabled(UAISense_Sight::StaticClass(), true);
	}

	// 直接把玩家塞进黑板（不用等感知触发）/ Set target directly, don't wait for perception
	if (UBlackboardComponent* BB = GetBlackboardComponent())
	{
		BB->SetValueAsObject(TargetActorKey, PlayerActor);
	}

	UE_LOG(LogBossAI, Log, TEXT("Boss fight started against %s"), *PlayerActor->GetName());
}

void ABossAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// 强制配置 Boss 角色的旋转参数，不依赖 BP 默认值 / Force-configure rotation flags, don't rely on BP defaults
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

	// 持续 SetFocus 让 Boss 朝向玩家 / Keep SetFocus to face player every tick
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

	// 缩放动画推进 / Advance scale animation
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
		return;
	}
	ScalingTarget = Target;
	ScalingStartScale = StartScale;
	ScalingEndScale = EndScale;
	ScalingDuration = Duration;
	ScalingElapsed = 0.f;
	bScalingActive = true;
	Target->SetActorScale3D(StartScale);
}

void ABossAIController::StopScaleAnimation()
{
	bScalingActive = false;
	ScalingTarget = nullptr;
}

void ABossAIController::TriggerNovaExplosion(FVector ExplosionCenter, TSubclassOf<UGameplayEffect> KillEffect)
{
	if (!KillEffect)
	{
		UE_LOG(LogBossAI, Warning, TEXT("TriggerNovaExplosion: KillEffect 未提供"));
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

	// 视线检查：被挡 = 玩家有掩体 / LOS check
	const FVector Start = ExplosionCenter + FVector(0.f, 0.f, 80.f);
	const FVector End = Player->GetActorLocation() + FVector(0.f, 0.f, 80.f);

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Boss);

	FHitResult Hit;
	const bool bBlocked = World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

	// 命中的是玩家本人 = 没掩体 / If hit actor is player → no cover
	// 命中的是别的（container/wall）= 有掩体 / If hit something else → covered
	const bool bClearShot = !bBlocked || Hit.GetActor() == Player;

	if (!bClearShot)
	{
		UE_LOG(LogBossAI, Log, TEXT("Nova: 玩家在掩体后，免疫"));
		return;
	}

	// 直接命中：施加秒杀 GE / Direct hit: apply kill GE
	UAbilitySystemComponent* PlayerASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Player);
	UAbilitySystemComponent* BossASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Boss);

	if (PlayerASC && BossASC)
	{
		FGameplayEffectContextHandle Context = BossASC->MakeEffectContext();
		FGameplayEffectSpecHandle Spec = BossASC->MakeOutgoingSpec(KillEffect, 1.f, Context);
		if (Spec.IsValid())
		{
			BossASC->ApplyGameplayEffectSpecToTarget(*Spec.Data, PlayerASC);
			UE_LOG(LogBossAI, Log, TEXT("Nova: 玩家暴露，施加秒杀效果"));
		}
	}
}

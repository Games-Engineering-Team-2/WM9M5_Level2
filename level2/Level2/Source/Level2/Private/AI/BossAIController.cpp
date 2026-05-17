#include "AI/BossAIController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "UObject/ConstructorHelpers.h"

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

void ABossAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 持续 SetFocus 让 Boss 朝向玩家（Tick 频率即可，比 BTService 简洁）
	// Keep SetFocus to face player every tick (cleaner than a BTService)
	UBlackboardComponent* BB = GetBlackboardComponent();
	if (!BB)
	{
		return;
	}

	AActor* Target = Cast<AActor>(BB->GetValueAsObject(TargetActorKey));
	if (Target)
	{
		if (GetFocusActor() != Target)
		{
			SetFocus(Target);
		}
	}
	else if (GetFocusActor() != nullptr)
	{
		ClearFocus(EAIFocusPriority::Gameplay);
	}
}

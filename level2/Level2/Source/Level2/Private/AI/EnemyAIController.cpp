#include "AI/EnemyAIController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "UObject/ConstructorHelpers.h"
#include"Character/Level2HeroCharacter.h"

const FName AEnemyAIController::TargetActorKey = TEXT("TargetActor");

AEnemyAIController::AEnemyAIController()
{
	PrimaryActorTick.bCanEverTick = true;

	AIPerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));

	// 视距 1500 / 失视 2000 / 视野角 ±60° / 全阵营都看
	// Sight 1500 / lose 2000 / FOV ±60° / detect all affiliations
	SightConfig->SightRadius = 1500.f;
	SightConfig->LoseSightRadius = 2000.f;
	SightConfig->PeripheralVisionAngleDegrees = 60.f;
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

	AIPerceptionComp->ConfigureSense(*SightConfig);
	AIPerceptionComp->SetDominantSense(SightConfig->GetSenseImplementation());

	// 路径写死指向 Content/EnemyAI/BT_Enemy
	// Hard-coded path to Content/EnemyAI/BT_Enemy
	static ConstructorHelpers::FObjectFinder<UBehaviorTree> BTFinder(
		TEXT("/Game/EnemyAI/BT_Enemy"));
	if (BTFinder.Succeeded())
	{
		BehaviorTreeAsset = BTFinder.Object;
	}
}

void AEnemyAIController::BeginPlay()
{
	Super::BeginPlay();

	// 跑行为树（顺带创建黑板组件）
	// Run BT (also creates the blackboard component)
	if (BehaviorTreeAsset)
	{
		RunBehaviorTree(BehaviorTreeAsset);
	}

	if (AIPerceptionComp)
	{
		AIPerceptionComp->OnTargetPerceptionUpdated.AddDynamic(
			this, &AEnemyAIController::HandleTargetPerceptionUpdated);
	}
}

void AEnemyAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 有目标且距离超阈值 → 清空黑板键，行为树切回巡逻
	// Have target and out of range → clear key, BT falls back to patrol
	UBlackboardComponent* BB = GetBlackboardComponent();
	APawn* MyPawn = GetPawn();
	if (!BB || !MyPawn)
	{
		return;
	}

	AActor* Target = Cast<AActor>(BB->GetValueAsObject(TargetActorKey));
	if (!Target)
	{
		return;
	}

	if (MyPawn->GetDistanceTo(Target) > LoseTargetDistance)
	{
		BB->ClearValue(TargetActorKey);
		ClearFocus(EAIFocusPriority::Gameplay);
	}
}

void AEnemyAIController::HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!Actor)
	{
		return;
	}
	if (!Actor->IsA<ALevel2HeroCharacter>())
	{
		return;
	}

	UBlackboardComponent* BB = GetBlackboardComponent();
	if (!BB)
	{
		return;
	}

	// 看到玩家就写黑板，丢失视野不立即清空（让 Tick 距离判断接管）
	// Seen → write key. Lost sight → leave it; Tick handles drop by distance.
	if (Stimulus.WasSuccessfullySensed())
	{
		BB->SetValueAsObject(TargetActorKey, Actor);
		SetFocus(Actor, EAIFocusPriority::Gameplay);
	}
}

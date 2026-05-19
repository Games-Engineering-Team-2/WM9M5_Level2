#include "AI/Level2DroneAIController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Character/Level2DroneCharacter.h"
#include "Character/Level2EnemyCharacter.h"

const FName ALevel2DroneAIController::FollowTargetActorKey = TEXT("FollowTargetActor");
const FName ALevel2DroneAIController::DesiredMoveLocationKey = TEXT("DesiredMoveLocation");
const FName ALevel2DroneAIController::TargetLocationKey = TEXT("targetlocation");

ALevel2DroneAIController::ALevel2DroneAIController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ALevel2DroneAIController::BeginPlay()
{
	Super::BeginPlay();

	if (BehaviorTreeAsset)
	{
		RunBehaviorTree(BehaviorTreeAsset);
	}
}

void ALevel2DroneAIController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UBlackboardComponent* BlackboardComp = GetBlackboardComponent();
	ALevel2DroneCharacter* DroneCharacter = Cast<ALevel2DroneCharacter>(GetPawn());
	if (!BlackboardComp || !DroneCharacter)
	{
		return;
	}

	if (AActor* FollowTarget = DroneCharacter->GetFollowTarget())
	{
		BlackboardComp->SetValueAsObject(FollowTargetActorKey, FollowTarget);
		BlackboardComp->SetValueAsVector(DesiredMoveLocationKey, DroneCharacter->GetFollowAnchorLocation());
	}
	else
	{
		BlackboardComp->ClearValue(FollowTargetActorKey);
		BlackboardComp->ClearValue(DesiredMoveLocationKey);
	}

	const ALevel2EnemyCharacter* TargetEnemy = DroneCharacter->CurrentTargetEnemy.Get();
	if (IsValid(TargetEnemy))
	{
		BlackboardComp->SetValueAsVector(TargetLocationKey, TargetEnemy->GetActorLocation());
	}
	else
	{
		BlackboardComp->ClearValue(TargetLocationKey);
	}
}

#include "AI/BTService_UpdateDroneTargetInfo.h"

#include "AIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardData.h"
#include "Character/Level2DroneCharacter.h"
#include "Character/Level2EnemyCharacter.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

UBTService_UpdateDroneTargetInfo::UBTService_UpdateDroneTargetInfo()
{
	NodeName = TEXT("Update Drone Target Info");
	Interval = 0.2f;
	RandomDeviation = 0.05f;

	TargetDistanceKey.SelectedKeyName = TEXT("targetdistance");
	TargetDistanceKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateDroneTargetInfo, TargetDistanceKey));

	TargetLocationKey.SelectedKeyName = TEXT("targetlocation");
	TargetLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateDroneTargetInfo, TargetLocationKey));
}

void UBTService_UpdateDroneTargetInfo::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);

	if (UBlackboardData* BlackboardAsset = GetBlackboardAsset())
	{
		TargetDistanceKey.ResolveSelectedKey(*BlackboardAsset);
		TargetLocationKey.ResolveSelectedKey(*BlackboardAsset);
	}
}

void UBTService_UpdateDroneTargetInfo::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	const AAIController* AIController = OwnerComp.GetAIOwner();
	if (!BlackboardComp || !AIController)
	{
		return;
	}

	const ALevel2DroneCharacter* DroneCharacter = Cast<ALevel2DroneCharacter>(AIController->GetPawn());
	if (!DroneCharacter)
	{
		return;
	}

	const ALevel2EnemyCharacter* TargetEnemy = DroneCharacter->CurrentTargetEnemy.Get();
	if (IsValid(TargetEnemy))
	{
		BlackboardComp->SetValueAsFloat(TargetDistanceKey.SelectedKeyName, DroneCharacter->GetDistanceToCurrentTargetEnemy());
		BlackboardComp->SetValueAsVector(TargetLocationKey.SelectedKeyName, TargetEnemy->GetActorLocation());
		return;
	}

	BlackboardComp->SetValueAsFloat(TargetDistanceKey.SelectedKeyName, BIG_NUMBER);

	AActor* HeroActor = DroneCharacter->GetFollowTarget();
	if (!IsValid(HeroActor))
	{
		HeroActor = UGameplayStatics::GetPlayerCharacter(DroneCharacter, 0);
	}

	if (IsValid(HeroActor))
	{
		BlackboardComp->SetValueAsVector(TargetLocationKey.SelectedKeyName, HeroActor->GetActorLocation());
	}
	else
	{
		BlackboardComp->ClearValue(TargetLocationKey.SelectedKeyName);
	}
}

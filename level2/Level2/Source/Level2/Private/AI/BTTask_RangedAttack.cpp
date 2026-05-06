#include "AI/BTTask_RangedAttack.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Character/Level2EnemyCharacter.h"
#include "Projectile/Level2BasicProjectile.h"

UBTTask_RangedAttack::UBTTask_RangedAttack()
{
	NodeName = TEXT("Ranged Attack");

	// 默认黑板键名 = TargetActor，BT 编辑器里也可改
	// Default blackboard key = TargetActor; can be changed in BT editor
	BlackboardKey.SelectedKeyName = TEXT("TargetActor");
}

EBTNodeResult::Type UBTTask_RangedAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AICon = OwnerComp.GetAIOwner();
	if (!AICon)
	{
		return EBTNodeResult::Failed;
	}

	ALevel2EnemyCharacter* MyChar = Cast<ALevel2EnemyCharacter>(AICon->GetPawn());
	if (!MyChar)
	{
		return EBTNodeResult::Failed;
	}

	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB)
	{
		return EBTNodeResult::Failed;
	}

	AActor* Target = Cast<AActor>(BB->GetValueAsObject(BlackboardKey.SelectedKeyName));
	if (!Target)
	{
		return EBTNodeResult::Failed;
	}

	// 没配投射物类的敌人（比如 Tank）走这里早返回，BT 跳到别的分支
	// Enemies without projectile class (e.g. Tank) early return; BT falls through
	TSubclassOf<ALevel2BasicProjectile> Cls = MyChar->GetProjectileClass();
	if (!Cls)
	{
		return EBTNodeResult::Failed;
	}

	UWorld* World = MyChar->GetWorld();
	if (!World)
	{
		return EBTNodeResult::Failed;
	}

	// 从胸口位置瞄准对方胸口，避免射脚下
	// Aim chest-to-chest, not foot-to-foot
	const FVector MuzzleLoc = MyChar->GetActorLocation() + FVector(0.f, 0.f, MuzzleHeight);
	const FVector TargetLoc = Target->GetActorLocation() + FVector(0.f, 0.f, TargetAimHeight);
	FVector ToTarget = TargetLoc - MuzzleLoc;

	if (ToTarget.IsNearlyZero())
	{
		return EBTNodeResult::Failed;
	}

	const FRotator AimRot = ToTarget.Rotation();

	// 瞬时转身（只转 Yaw，不让身体仰角）
	// Snap body to face target (yaw only, keep body upright)
	FRotator BodyRot = AimRot;
	BodyRot.Pitch = 0.f;
	BodyRot.Roll = 0.f;
	MyChar->SetActorRotation(BodyRot);

	// 投射物从枪口位置朝瞄准方向生成
	// Spawn projectile at muzzle, aimed at target
	const FVector SpawnLoc = MuzzleLoc + AimRot.Vector() * MuzzleForwardOffset;

	FActorSpawnParameters Params;
	Params.Owner = MyChar;
	Params.Instigator = MyChar;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	World->SpawnActor<ALevel2BasicProjectile>(Cls, SpawnLoc, AimRot, Params);

	return EBTNodeResult::Succeeded;
}

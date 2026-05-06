#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_RangedAttack.generated.h"

// 远程攻击：朝目标转身 + 生成投射物，单帧完成
// Ranged attack: snap-rotate to face target + spawn projectile, completes in one tick
UCLASS()
class LEVEL2_API UBTTask_RangedAttack : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTTask_RangedAttack();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	// 投射物生成位置高度偏移（以 Pawn Location 为基准）
	// Spawn height offset above pawn location
	UPROPERTY(EditAnywhere, Category = "Attack")
	float MuzzleHeight = 30.f;

	// 投射物生成位置朝前偏移（避免和自身碰撞）
	// Spawn forward offset to avoid self-collision
	UPROPERTY(EditAnywhere, Category = "Attack")
	float MuzzleForwardOffset = 100.f;

	// 瞄准点高度（玩家身上偏移，避免射脚下）
	// Aim point height offset on target (avoid aiming at feet)
	UPROPERTY(EditAnywhere, Category = "Attack")
	float TargetAimHeight = 50.f;
};

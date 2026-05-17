#pragma once

#include "CoreMinimal.h"
#include "AI/EnemyAIController.h"
#include "BossAIController.generated.h"

// Boss 专属 AI 控制器
// - 用 BT_Boss 而不是 BT_Enemy
// - 永远不丢失目标（LoseTargetDistance 拉到极大）
// - 视野扩大覆盖整个 Arena
// - Tick 里持续 SetFocus(Target) 让 Boss 一直朝向玩家
//
// Boss-only AI controller: uses BT_Boss, never drops target, wider sight, auto-faces player.
UCLASS()
class LEVEL2_API ABossAIController : public AEnemyAIController
{
	GENERATED_BODY()

public:
	ABossAIController();

	// 由 Arena trigger 调用，启动 boss 战 / Called by arena trigger to start boss fight
	UFUNCTION(BlueprintCallable, Category = "Boss")
	void StartBossFight(AActor* PlayerActor);

	UFUNCTION(BlueprintPure, Category = "Boss")
	bool IsFightStarted() const { return bFightStarted; }

	// Arena 中心世界坐标，给 Nova / 大招 用 / Arena center world position, used by Nova etc.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Boss|Arena")
	FVector ArenaCenter = FVector(23270.f, 3530.f, 88.f);

	UFUNCTION(BlueprintPure, Category = "Boss|Arena")
	FVector GetArenaCenter() const { return ArenaCenter; }

protected:
	virtual void Tick(float DeltaTime) override;
	virtual void OnPossess(APawn* InPawn) override;

	// 战斗是否已开始 / Whether fight has been triggered
	UPROPERTY()
	bool bFightStarted = false;
};

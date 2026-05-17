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

protected:
	virtual void Tick(float DeltaTime) override;
};

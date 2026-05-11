#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyAIController.generated.h"


class UAIPerceptionComponent;
class UAISenseConfig_Sight;
class UBehaviorTree;
struct FAIStimulus;

// 敌人 AI 控制器：跑行为树 + 视觉感知 + 距离脱战
// Enemy AI controller: runs BT, sees player, drops chase by distance
UCLASS()
class LEVEL2_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()

public:
	AEnemyAIController();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// 行为树资产，构造函数里硬编码路径加载 / BT asset, hard-coded path in ctor
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTreeAsset;

	UPROPERTY(VisibleDefaultsOnly, Category = "AI")
	TObjectPtr<UAIPerceptionComponent> AIPerceptionComp;

	UPROPERTY(VisibleDefaultsOnly, Category = "AI")
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	// 超过这个距离就放弃追击 / Drop chase past this distance (cm)
	UPROPERTY(EditDefaultsOnly, Category = "AI", meta = (ClampMin = "0"))
	float LoseTargetDistance = 2500.f;

	// 感知事件回调，UFUNCTION 必须 / Perception callback, UFUNCTION required for AddDynamic
	UFUNCTION()
	void HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	// 黑板键名，避免到处写字符串 / Blackboard key name, single source of truth
	static const FName TargetActorKey;
};

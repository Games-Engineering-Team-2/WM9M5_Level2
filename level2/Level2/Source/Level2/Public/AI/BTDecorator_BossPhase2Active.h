#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTDecorator_BossPhase2Active.generated.h"

// BT decorator: passes only when the BossAIController is in Phase 2 (BGM has switched).
// Use this on Phase-2-exclusive skill branches in BT_Boss.
UCLASS()
class LEVEL2_API UBTDecorator_BossPhase2Active : public UBTDecorator
{
	GENERATED_BODY()

public:
	UBTDecorator_BossPhase2Active();

protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
};

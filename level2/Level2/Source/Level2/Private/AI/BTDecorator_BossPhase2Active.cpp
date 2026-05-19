#include "AI/BTDecorator_BossPhase2Active.h"

#include "AI/BossAIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"

UBTDecorator_BossPhase2Active::UBTDecorator_BossPhase2Active()
{
	NodeName = "Boss Phase 2 Active";
}

bool UBTDecorator_BossPhase2Active::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	const ABossAIController* BossAI = Cast<ABossAIController>(OwnerComp.GetAIOwner());
	if (!BossAI)
	{
		return false;
	}
	return BossAI->IsPhase2BGMActive();
}

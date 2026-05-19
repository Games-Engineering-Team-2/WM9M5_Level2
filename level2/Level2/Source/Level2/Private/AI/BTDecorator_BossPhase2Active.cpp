#include "AI/BTDecorator_BossPhase2Active.h"

#include "AI/BossAIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "Engine/Engine.h"

UBTDecorator_BossPhase2Active::UBTDecorator_BossPhase2Active()
{
	NodeName = "Boss Phase 2 Active";
}

bool UBTDecorator_BossPhase2Active::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	const AAIController* AIOwner = OwnerComp.GetAIOwner();
	if (!AIOwner)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(801, 1.f, FColor::Red, TEXT("[Phase2Decorator] AIOwner is NULL"));
		}
		return false;
	}

	const ABossAIController* BossAI = Cast<ABossAIController>(AIOwner);
	if (!BossAI)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(801, 1.f, FColor::Orange,
				FString::Printf(TEXT("[Phase2Decorator] AIOwner is %s, not BossAIController"),
					*AIOwner->GetClass()->GetName()));
		}
		return false;
	}

	const bool bResult = BossAI->IsPhase2BGMActive();
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(801, 0.5f,
			bResult ? FColor::Green : FColor::Cyan,
			FString::Printf(TEXT("[Phase2Decorator] IsPhase2BGMActive=%s"), bResult ? TEXT("true") : TEXT("false")));
	}
	return bResult;
}

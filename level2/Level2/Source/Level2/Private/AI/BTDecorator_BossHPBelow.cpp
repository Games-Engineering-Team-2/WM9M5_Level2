#include "AI/BTDecorator_BossHPBelow.h"

#include "AbilitySystem/Level2AttributeSet.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "GameFramework/Pawn.h"

UBTDecorator_BossHPBelow::UBTDecorator_BossHPBelow()
{
	NodeName = "Boss HP Below";
}

bool UBTDecorator_BossHPBelow::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	const AAIController* AIC = OwnerComp.GetAIOwner();
	if (!AIC)
	{
		return false;
	}
	APawn* Pawn = AIC->GetPawn();
	if (!Pawn)
	{
		return false;
	}

	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Pawn);
	if (!ASC)
	{
		return false;
	}

	const float MaxHP = ASC->GetNumericAttribute(ULevel2AttributeSet::GetMaxHealthAttribute());
	if (MaxHP <= 0.f)
	{
		return false;
	}
	const float CurrentHP = ASC->GetNumericAttribute(ULevel2AttributeSet::GetCurrentHealthAttribute());
	return (CurrentHP / MaxHP) < Threshold;
}

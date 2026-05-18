#include "AI/BTTask_ActivateDroneAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "GameFramework/Pawn.h"

UBTTask_ActivateDroneAbility::UBTTask_ActivateDroneAbility()
{
	NodeName = TEXT("Activate Drone Ability");
}

EBTNodeResult::Type UBTTask_ActivateDroneAbility::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	const AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController)
	{
		return EBTNodeResult::Failed;
	}

	APawn* ControlledPawn = AIController->GetPawn();
	if (!ControlledPawn)
	{
		return EBTNodeResult::Failed;
	}

	if (!AbilityTag.IsValid())
	{
		return EBTNodeResult::Failed;
	}

	UAbilitySystemComponent* AbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(ControlledPawn);
	if (!AbilitySystemComponent)
	{
		return EBTNodeResult::Failed;
	}

	FGameplayTagContainer AbilityTags;
	AbilityTags.AddTag(AbilityTag);

	return AbilitySystemComponent->TryActivateAbilitiesByTag(AbilityTags)
		? EBTNodeResult::Succeeded
		: EBTNodeResult::Failed;
}

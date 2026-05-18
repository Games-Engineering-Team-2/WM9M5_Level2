#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "GameplayTagContainer.h"
#include "BTTask_ActivateDroneAbility.generated.h"

UCLASS()
class LEVEL2_API UBTTask_ActivateDroneAbility : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_ActivateDroneAbility();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	FGameplayTag AbilityTag;
};

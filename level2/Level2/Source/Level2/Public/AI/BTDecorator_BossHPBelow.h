#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTDecorator_BossHPBelow.generated.h"

// BT decorator: passes only when the controlled pawn's HP ratio is below Threshold.
// Reads pawn's ASC directly so it works on the live instance (avoids GA CDO issues).
UCLASS()
class LEVEL2_API UBTDecorator_BossHPBelow : public UBTDecorator
{
	GENERATED_BODY()

public:
	UBTDecorator_BossHPBelow();

	UPROPERTY(EditAnywhere, Category = "Condition", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float Threshold = 0.5f;

protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
};

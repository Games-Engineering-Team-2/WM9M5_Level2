#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Level2DroneAIController.generated.h"

class UBehaviorTree;

UCLASS()
class LEVEL2_API ALevel2DroneAIController : public AAIController
{
	GENERATED_BODY()

public:
	ALevel2DroneAIController();

	static const FName FollowTargetActorKey;
	static const FName DesiredMoveLocationKey;
	static const FName TargetLocationKey;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTreeAsset;
};

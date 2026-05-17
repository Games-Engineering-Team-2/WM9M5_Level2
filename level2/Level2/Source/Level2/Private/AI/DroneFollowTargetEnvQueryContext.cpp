#include "AI/DroneFollowTargetEnvQueryContext.h"

#include "AIController.h"
#include "Character/Level2DroneCharacter.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Point.h"

void UDroneFollowTargetEnvQueryContext::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
	UObject* OwnerObject = QueryInstance.Owner.Get();
	AActor* OwnerActor = Cast<AActor>(OwnerObject);
	AAIController* OwnerController = Cast<AAIController>(OwnerObject);

	ALevel2DroneCharacter* DroneCharacter = nullptr;
	if (OwnerController)
	{
		DroneCharacter = Cast<ALevel2DroneCharacter>(OwnerController->GetPawn());
	}
	else if (OwnerActor)
	{
		DroneCharacter = Cast<ALevel2DroneCharacter>(OwnerActor);
	}

	const FVector ContextLocation = DroneCharacter ? DroneCharacter->GetFollowAnchorLocation() : FVector::ZeroVector;
	UEnvQueryItemType_Point::SetContextHelper(ContextData, ContextLocation);
}

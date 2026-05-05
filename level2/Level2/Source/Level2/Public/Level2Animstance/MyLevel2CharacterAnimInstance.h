// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Level2Animstance/Level2BaiscAnimInstance.h"
#include "MyLevel2CharacterAnimInstance.generated.h"

class ALevel2BasicFighter;
class UCharacterMovementComponent;
/**
 * 
 */
UCLASS()
class LEVEL2_API UMyLevel2CharacterAnimInstance : public ULevel2BaiscAnimInstance
{
	GENERATED_BODY()
public:
	virtual void NativeInitializeAnimation() override;

	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;
protected:

	UPROPERTY()
	ALevel2BasicFighter* OwningCharacter;


	UPROPERTY()
	UCharacterMovementComponent* OwningMovementComponent;

	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float GroundSpeed;

	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	bool bHasAcceleration;

	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float LocomotionDirection;
};

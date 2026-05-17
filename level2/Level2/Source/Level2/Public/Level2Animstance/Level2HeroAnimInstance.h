// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Level2Animstance/MyLevel2CharacterAnimInstance.h"
#include "Level2HeroAnimInstance.generated.h"
class ALevel2BasicFighter;
/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2HeroAnimInstance : public UMyLevel2CharacterAnimInstance
{
	GENERATED_BODY()
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	UFUNCTION(BlueprintCallable)
	void UpdateIsEquiped(bool equip);
protected:
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|Refrences")
	ALevel2BasicFighter* OwningHeroCharacter;

	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	bool bShouldEnterRelaxState;

	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float EnterRelaxtStateThreshold = 5.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	bool IsEquiped = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float AimYaw = 5.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float AimPitch = 5.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float NormalPitch = 5.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "AnimData|LocomotionData")
	float DynamicPitch = 5.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "AnimData|LocomotionData")
	bool ShouldChangePitch = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float RunningAdd = 15;

	
	float IdleElpasedTime;
	
};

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

	// 是否应该进入放松待机状态。
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	bool bShouldEnterRelaxState;

	// 停止移动超过这个时间后进入 Relax 状态。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float EnterRelaxtStateThreshold = 5.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	bool IsEquiped = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float AimYaw = 5.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float AimPitch = 5.f;

	// 已经保持 Idle 的时间。
	float IdleElpasedTime;
	
};

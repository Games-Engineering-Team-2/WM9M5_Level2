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
	// 线程安全动画更新，适合计算动画蓝图每帧需要的轻量数据。
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;
protected:
	// 当前动画实例对应的角色。
	UPROPERTY()
	ALevel2BasicFighter* OwningCharacter;

	// 当前角色的移动组件，用于读取加速度等移动数据。
	UPROPERTY()
	UCharacterMovementComponent* OwningMovementComponent;

	// 水平移动速度，通常用于 BlendSpace。
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float GroundSpeed;

	// 当前是否有移动输入/加速度。
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	bool bHasAcceleration;

	// 移动方向，用于方向性移动动画。
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float LocomotionDirection;
};

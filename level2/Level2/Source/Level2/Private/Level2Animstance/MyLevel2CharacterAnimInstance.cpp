// Fill out your copyright notice in the Description page of Project Settings.


#include "Level2Animstance/MyLevel2CharacterAnimInstance.h"
#include"Character/Level2BasicFighter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"
void UMyLevel2CharacterAnimInstance::NativeInitializeAnimation()
{
	// TryGetPawnOwner 是 AnimInstance 获取所属 Pawn 的标准方式。
	OwningCharacter = Cast<ALevel2BasicFighter>(TryGetPawnOwner());

	if (OwningCharacter)
	{
		// 缓存移动组件，避免后续每帧重复查找。
		OwningMovementComponent = OwningCharacter->GetCharacterMovement();
	}
}

void UMyLevel2CharacterAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	if (!OwningCharacter || !OwningMovementComponent)
	{
		return;
	}

	// 只取水平速度，避免跳跃/下落的 Z 速度影响地面移动动画。
	GroundSpeed = OwningCharacter->GetVelocity().Size2D();

	// 有加速度通常表示玩家/AI 正在主动移动。
	bHasAcceleration = OwningMovementComponent->GetCurrentAcceleration().SizeSquared2D() > 0.f;

	// 根据速度方向和角色朝向计算移动方向角度。
	LocomotionDirection = UKismetAnimationLibrary::CalculateDirection(OwningCharacter->GetVelocity(), OwningCharacter->GetActorRotation());

}

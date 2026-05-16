// Fill out your copyright notice in the Description page of Project Settings.


#include "Level2Animstance/Level2HeroAnimInstance.h"
#include "Character/Level2HeroCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Level2GameplayTags.h"
void ULevel2HeroAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	if (OwningCharacter)
	{
		// 基类缓存的是通用角色，这里转成主角类型。
		OwningHeroCharacter = Cast<ALevel2HeroCharacter>(OwningCharacter);
		FRotator ControlRot = OwningHeroCharacter->GetControlRotation();
		FRotator ActorRot = OwningHeroCharacter->GetActorRotation();

		FRotator DeltaRot = UKismetMathLibrary::NormalizedDeltaRotator(ControlRot, ActorRot);


		AimYaw = DeltaRot.Yaw;
		AimPitch = DeltaRot.Pitch;

	}
}

void ULevel2HeroAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);
	if (bHasAcceleration)
	{
		// 一旦角色开始移动，就退出 Relax 判断。
		IdleElpasedTime = 0.f;
		bShouldEnterRelaxState = false;
	}
	else
	{
		// 没有加速度时累计静止时间。
		IdleElpasedTime += DeltaSeconds;

		// 静止超过阈值后，动画蓝图可以切入放松待机动画。
		bShouldEnterRelaxState = (IdleElpasedTime >= EnterRelaxtStateThreshold);
	}
	

}

void ULevel2HeroAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!OwningHeroCharacter)
	{
		OwningHeroCharacter = Cast<ALevel2HeroCharacter>(TryGetPawnOwner());
	}

	if (!OwningHeroCharacter)
	{
		return;
	}

	FRotator ControlRot = OwningHeroCharacter->GetControlRotation();
	FRotator ActorRot = OwningHeroCharacter->GetActorRotation();

	FRotator DeltaRot = UKismetMathLibrary::NormalizedDeltaRotator(ControlRot, ActorRot);

	AimYaw = DeltaRot.Yaw;
	AimPitch = DeltaRot.Pitch;
	NormalPitch = 0.f;
	if(OwningHeroCharacter->DoesActorHaveTag(Level2GameplayTags::Player_Status_Running))
	{
		//AimPitch += RunningAdd;
		NormalPitch = DynamicPitch;
	}
	if (OwningHeroCharacter->DoesActorHaveTag(Level2GameplayTags::Player_Status_Reloading)) {
		NormalPitch = 0.f;
	}
	if (!OwningHeroCharacter->bIsRunning)
	{
		//AimPitch += RunningAdd;
		NormalPitch = 0.f;
	}
	if(!ShouldChangePitch)
	{
		AimPitch = 0;
	}
}

void ULevel2HeroAnimInstance::UpdateIsEquiped(bool equip)
{
	IsEquiped = equip;
}

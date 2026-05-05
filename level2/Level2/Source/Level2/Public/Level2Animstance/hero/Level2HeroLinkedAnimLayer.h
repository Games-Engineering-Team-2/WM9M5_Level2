// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Level2Animstance/Level2BaiscAnimInstance.h"
#include "Level2HeroLinkedAnimLayer.generated.h"
class ULevel2HeroAnimInstance;
/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2HeroLinkedAnimLayer : public ULevel2BaiscAnimInstance
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintPure, meta = (BlueprintThreadSafe))
	// Linked Anim Layer 中获取主动画实例。
	// 武器动画层可以通过它读取主角 Locomotion 或状态数据。
	ULevel2HeroAnimInstance* GetHeroAnimInstance() const;
};

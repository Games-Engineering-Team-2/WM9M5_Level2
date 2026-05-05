// Fill out your copyright notice in the Description page of Project Settings.


#include "Level2Animstance/hero/Level2HeroLinkedAnimLayer.h"
#include "Level2Animstance/Level2HeroAnimInstance.h"
ULevel2HeroAnimInstance* ULevel2HeroLinkedAnimLayer::GetHeroAnimInstance() const
{
	return Cast<ULevel2HeroAnimInstance>(GetOwningComponent()->GetAnimInstance());
}

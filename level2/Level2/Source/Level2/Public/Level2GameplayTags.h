// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "NativeGameplayTags.h"
namespace Level2GameplayTags
{
	// input tag
	DLLEXPORT UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move);
	DLLEXPORT UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look);

	DLLEXPORT UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_MustBeHeld);
	DLLEXPORT UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_EquipMSG);
	DLLEXPORT UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Shot);
	//STATUS TAG
	DLLEXPORT UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Status_Equiped);

	//players ability tags
	DLLEXPORT UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_Equip_MSG);
	DLLEXPORT UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_Unequip_MSG);
	DLLEXPORT UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_Shot);

}


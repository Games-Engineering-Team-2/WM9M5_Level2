// Fill out your copyright notice in the Description page of Project Settings.


#include "Level2GameplayTags.h"

namespace Level2GameplayTags {
	// input tag
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Move, "Input.Move");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Look, "Input.Look");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_MustBeHeld, "Input.MustBeHeld");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_EquipMSG, "Input.EquipMSG");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Shot, "Input.Shot");

	//STATUS TAG
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Equiped, "Player.Status.Equiped");

	//players ability tags
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Equip_MSG, "Player.Ability.EquipMSG");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Unequip_MSG, "Player.Ability.UnequipMSG");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Shot, "Player.Ability.Shot");


}
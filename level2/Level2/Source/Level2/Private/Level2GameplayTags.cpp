// Fill out your copyright notice in the Description page of Project Settings.


#include "Level2GameplayTags.h"

namespace Level2GameplayTags {
	// input tag
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Move, "Input.Move");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Look, "Input.Look");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_MustBeHeld, "Input.MustBeHeld");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_EquipMSG, "Input.EquipMSG");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Shot, "Input.Shot");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Reload, "Input.Reload");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Equip_Weapon1, "Input.Equip.Weapon1")
		UE_DEFINE_GAMEPLAY_TAG(InputTag_Equip_Weapon2, "Input.Equip.Weapon2");
	
	//STATUS TAG
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Equiped, "Player.Status.Equiped");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_EmptyAmmo, "Player.Status.EmptyAmmo");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_EmptyAmmunition, "Player.Status.EmptyAmmunition");
	

	//players ability tags
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Equip_MSG, "Player.Ability.EquipMSG");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Unequip_MSG, "Player.Ability.UnequipMSG");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Shot, "Player.Ability.Shot");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Equip_CurrentWeapon, "Player.Ability.Equip.CurrentWeapon");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Reload, "Player.Ability.Reload");
	

}
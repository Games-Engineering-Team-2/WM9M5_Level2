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
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Running, "Input.Running");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Grenade, "Input.Grenade");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Jump, "Input.Jump");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Crouch, "Input.Crouch");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Invincible, "Input.Invincible");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Draft, "Input.Draft");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_ThrowDrone, "Input.ThrowDrone");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_ThrowPulseDrone, "Input.ThrowPulseDrone");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Equip_Weapon1, "Input.Equip.Weapon1");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Equip_Weapon2, "Input.Equip.Weapon2");

	//STATUS TAG
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Equiped, "Player.Status.Equiped");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_EmptyAmmo, "Player.Status.EmptyAmmo");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Reloading, "Player.Status.Reloading");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_EmptyAmmunition, "Player.Status.EmptyAmmunition");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Running, "Player.Status.Running");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_FullHealth, "Player.Status.FullHealth");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_ThrowingGrenade, "Player.Status.ThrowingGrenade");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_EmptyGrenade, "Player.Status.EmptyGrenade");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Jumping, "Player.Status.Jumping");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Crouching, "Player.Status.Crouching");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Invincible, "Player.Status.Invincible");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Drafting, "Player.Status.Drafting");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_ThrowingDrone, "Player.Status.ThrowingDrone");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_ThrowingPulseDrone, "Player.Status.ThrowingPulseDrone");

	//player event tag
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_Equip_CurrentWeapon, "Player.Event.Equip.CurrentWeapon");
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_Reload, "Player.Event.Reload");
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_Shot, "Player.Event.Shot");
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_Behit, "Player.Event.Behit");
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_Grenade, "Player.Event.Grenade");
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_Jump, "Player.Event.Jump");
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_Crouch, "Player.Event.Crouch");
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_Draft, "Player.Event.Draft");
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_ThrowDrone, "Player.Event.ThrowDrone");
	UE_DEFINE_GAMEPLAY_TAG(Player_Event_ThrowPulseDrone, "Player.Event.ThrowPulseDrone");

	//players ability tags
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Equip_MSG, "Player.Ability.EquipMSG");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Unequip_MSG, "Player.Ability.UnequipMSG");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Shot, "Player.Ability.Shot");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Dartle, "Player.Ability.Dartle");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Equip_CurrentWeapon, "Player.Ability.Equip.CurrentWeapon");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Reload, "Player.Ability.Reload");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Running, "Player.Ability.Running");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Grenade, "Player.Ability.Grenade");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Jump, "Player.Ability.Jump");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Crouch, "Player.Ability.Crouch");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Invincible, "Player.Ability.Invincible");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Draft, "Player.Ability.Draft");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_ThrowDrone, "Player.Ability.ThrowDrone");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_ThrowPulseDrone, "Player.Ability.ThrowPulseDrone");
	UE_DEFINE_GAMEPLAY_TAG(Weapon_Ability_Shot, "Weapon.Ability.Shot");
	UE_DEFINE_GAMEPLAY_TAG(Weapon_Ability_Equip_CurrentWeapon, "Weapon.Ability.Equip.CurrentWeapon");
	UE_DEFINE_GAMEPLAY_TAG(Weapon_Ability_Reload, "Weapon.Ability.Reload");
	UE_DEFINE_GAMEPLAY_TAG(Weapon_Ability_Grenade, "Weapon.Ability.Grenade");

	//players cooldown tags
	UE_DEFINE_GAMEPLAY_TAG(Weapon_Cooldown_Shotgun_Shot, "Weapon.Cooldown.Shotgun.Shot");
	UE_DEFINE_GAMEPLAY_TAG(Weapon_Cooldown_Grenade, "Weapon.Cooldown.Grenade");
	UE_DEFINE_GAMEPLAY_TAG(Player_Cooldown_Draft, "Player.Cooldown.Draft");
	UE_DEFINE_GAMEPLAY_TAG(Player_Cooldown_Invincible, "Player.Cooldown.Invincible");
	UE_DEFINE_GAMEPLAY_TAG(Player_Cooldown_ThrowDrone, "Player.Cooldown.ThrowDrone");
	UE_DEFINE_GAMEPLAY_TAG(Player_Cooldown_ThrowPulseDrone, "Player.Cooldown.ThrowPulseDrone");

	//drone input tags
	UE_DEFINE_GAMEPLAY_TAG(Drone_Input_Shot, "Drone.Input.Shot");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Input_Reload, "Drone.Input.Reload");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Input_Draft, "Drone.Input.Draft");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Input_SuicideAttack, "Drone.Input.SuicideAttack");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Input_Pulse, "Drone.Input.Pulse");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Input_PulseAttach, "Drone.Input.PulseAttach");

	//drone ability tags
	UE_DEFINE_GAMEPLAY_TAG(Drone_Ability_Shot, "Drone.Ability.Shot");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Ability_Reload, "Drone.Ability.Reload");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Ability_Draft, "Drone.Ability.Draft");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Ability_SuicideAttack, "Drone.Ability.SuicideAttack");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Ability_Pulse, "Drone.Ability.Pulse");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Ability_PulseAttach, "Drone.Ability.PulseAttach");

	//drone event tags
	UE_DEFINE_GAMEPLAY_TAG(Drone_Event_Shot, "Drone.Event.Shot");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Event_Reload, "Drone.Event.Reload");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Event_Draft, "Drone.Event.Draft");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Event_SuicideAttack, "Drone.Event.SuicideAttack");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Event_Pulse, "Drone.Event.Pulse");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Event_PulseAttach, "Drone.Event.PulseAttach");

	//drone status tags
	UE_DEFINE_GAMEPLAY_TAG(Drone_Status_Reloading, "Drone.Status.Reloading");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Status_EmptyAmmo, "Drone.Status.EmptyAmmo");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Status_EmptyAmmunition, "Drone.Status.EmptyAmmunition");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Status_NoAmmo, "Drone.Status.NoAmmo");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Status_Drafting, "Drone.Status.Drafting");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Status_SuicideAttacking, "Drone.Status.SuicideAttacking");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Status_Pulsing, "Drone.Status.Pulsing");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Status_PulseAttached, "Drone.Status.PulseAttached");

	//drone ammo tags
	UE_DEFINE_GAMEPLAY_TAG(Drone_Ammo_Current, "Drone.Ammo.Current");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Ammo_Max, "Drone.Ammo.Max");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Ammo_Reserve, "Drone.Ammo.Reserve");

	//drone cooldown tags
	UE_DEFINE_GAMEPLAY_TAG(Drone_Cooldown_Shot, "Drone.Cooldown.Shot");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Cooldown_Reload, "Drone.Cooldown.Reload");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Cooldown_Draft, "Drone.Cooldown.Draft");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Cooldown_SuicideAttack, "Drone.Cooldown.SuicideAttack");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Cooldown_Pulse, "Drone.Cooldown.Pulse");
	UE_DEFINE_GAMEPLAY_TAG(Drone_Cooldown_PulseAttach, "Drone.Cooldown.PulseAttach");
	
	//shared ability tags
	UE_DEFINE_GAMEPLAY_TAG(Shared_Ability_Death, "Shared.Ability.Death");
	UE_DEFINE_GAMEPLAY_TAG(Shared_Ability_HitReact, "Shared.Ability.HitReact");
	UE_DEFINE_GAMEPLAY_TAG(Shared_Ability_Rebirth, "Shared.Ability.Rebirth");
	
	//Shared event tags
	UE_DEFINE_GAMEPLAY_TAG(Shared_Event_Rebirth, "Shared.Event.Rebirth");

	//Shared status tags
	
	UE_DEFINE_GAMEPLAY_TAG(Shared_Status_Dead, "Shared.Status.Dead");
	UE_DEFINE_GAMEPLAY_TAG(Shared_Status_HitReact, "Shared.Status.HitReact");
	UE_DEFINE_GAMEPLAY_TAG(Shared_Status_Rebirthing, "Shared.Status.Rebirthing");

	//Boss status tags
	UE_DEFINE_GAMEPLAY_TAG(Boss_Status_Phase2DamageReduction, "Boss.Status.Phase2DamageReduction");
	UE_DEFINE_GAMEPLAY_TAG(Boss_Status_Undying, "Boss.Status.Undying");
}

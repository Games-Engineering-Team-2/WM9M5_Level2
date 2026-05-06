#include "Weapon/Level2HeroWeapon.h"

void ALevel2HeroWeapon::SetWeaponActive(bool _active)
{
	SetActorHiddenInGame(!_active);
	//SetActorEnableCollision(_active);
	//SetActorTickEnabled(bActive);

	//bCanFire = bActive;
}

void ALevel2HeroWeapon::AssignGrantedAbilitySpecHandles(const TArray<FGameplayAbilitySpecHandle>& InSpecHandles)
{
	GrantedAbilitySpecHandles = InSpecHandles;
}

TArray<FGameplayAbilitySpecHandle> ALevel2HeroWeapon::GetGrantedAbilitySpecHandles() const
{
	return GrantedAbilitySpecHandles;
}

void ALevel2HeroWeapon::ClearGrantedAbilitySpecHandles()
{
	GrantedAbilitySpecHandles.Reset();
}

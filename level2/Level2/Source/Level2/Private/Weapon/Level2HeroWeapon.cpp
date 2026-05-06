#include "Weapon/Level2HeroWeapon.h"
#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include "AbilitySystem/Level2WeaponAttributeSwet.h"
#include "Level2Types/Level2StryctTypes.h"
#include "Level2GameplayTags.h"
#include "AbilitySystem/AbilitySystem/Level2HeroGameplayAbility.h"
#include "Abilities/GameplayAbility.h"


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
void ALevel2HeroWeapon::GrantWeaponAbilities()
{
    if (!Level2AbilitySystemComponent)
    {
        return;
    }

    for (const TSubclassOf<ULevel2HeroGameplayAbility>& AbilityClass : HeroWeaponData.AbilityWeaponSelf)
    {
        UClass* AbilityClassPtr = AbilityClass.Get();
        if (!AbilityClassPtr)
        {
            continue;
        }

        FGameplayAbilitySpec AbilitySpec(TSubclassOf<UGameplayAbility>(AbilityClassPtr), 1);
        AbilitySpec.SourceObject = this;

        Level2AbilitySystemComponent->GiveAbility(AbilitySpec);
    }
}



void ALevel2HeroWeapon::BeginPlay()
{
    Super::BeginPlay();
    GrantWeaponAbilities();
    DebugPrintWeaponAbilities();
   
}

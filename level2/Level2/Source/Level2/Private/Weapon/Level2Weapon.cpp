#include "Weapon/Level2Weapon.h"
#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include "AbilitySystem/Level2WeaponAttributeSwet.h"
#include "Character/Level2BasicFighter.h"
#include "GameplayEffectTypes.h"

void ALevel2Weapon::DebugPrintWeaponAbilities()
{
	if (!Level2AbilitySystemComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("Weapon ASC is null"));
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("Weapon ASC is valid"));
	for (const FGameplayAbilitySpec& Spec : Level2AbilitySystemComponent->GetActivatableAbilities())
	{
		UE_LOG(LogTemp, Warning, TEXT("Weapon Ability: %s"),
			*GetNameSafe(Spec.Ability));
	}
}


ALevel2Weapon::ALevel2Weapon()
{
	PrimaryActorTick.bCanEverTick = false;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	SetRootComponent(WeaponMesh);

	Level2AbilitySystemComponent = CreateDefaultSubobject<ULevel2AbilitySystemComponent>(TEXT("Level2AbilitySystemComponent"));
	Level2WeaponAttributeSwet = CreateDefaultSubobject<ULevel2WeaponAttributeSwet>(TEXT("Level2WeaponAttributeSwet"));
}

void ALevel2Weapon::SetWeaponOwnerCharacter(ALevel2BasicFighter* InOwnerCharacter)
{
	WeaponOwnerCharacter = InOwnerCharacter;
}

ALevel2BasicFighter* ALevel2Weapon::GetWeaponOwnerCharacter() const
{
	return WeaponOwnerCharacter;
}

UAbilitySystemComponent* ALevel2Weapon::GetAbilitySystemComponent() const
{
	return Level2AbilitySystemComponent;
}

void ALevel2Weapon::BeginPlay()
{
	Super::BeginPlay();

	if (Level2AbilitySystemComponent)
	{
		Level2AbilitySystemComponent->InitAbilityActorInfo(this, this);
	}

	InitializerAttributes();
	//DebugPrintWeaponAbilities();
}

void ALevel2Weapon::InitializerAttributes()
{
	if (!Level2AbilitySystemComponent || !DefaultAttributeEffect)
	{
		return;
	}

	FGameplayEffectContextHandle EffectContext = Level2AbilitySystemComponent->MakeEffectContext();
	EffectContext.AddSourceObject(this);

	FGameplayEffectSpecHandle SpecHandle = Level2AbilitySystemComponent->MakeOutgoingSpec(DefaultAttributeEffect, 1.0f, EffectContext);
	if (SpecHandle.IsValid())
	{
		Level2AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
}

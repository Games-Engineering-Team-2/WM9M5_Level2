// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Level2BasicFighter.h"
#include "AbilitySystem/Level2AbilitySystemComponent.h"
#include"AbilitySystem/Level2AttributeSet.h"
#include"MotionWarpingComponent.h"
// Sets default values
ALevel2BasicFighter::ALevel2BasicFighter()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	// 关闭 Mesh 的 Decal 接收，通常是为了减少不必要的投影/贴花影响。
	GetMesh()->bReceivesDecals = false;
	Level2AbilitySystemComponent = CreateDefaultSubobject<ULevel2AbilitySystemComponent>(TEXT("Level2AbilitySystemComponent"));
	Level2AttributeSet = CreateDefaultSubobject<ULevel2AttributeSet>(TEXT("Level2AttributeSet"));
	MotionWarpingComponent = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarpingComponent"));

}

UAbilitySystemComponent* ALevel2BasicFighter::GetAbilitySystemComponent() const
{
	return Level2AbilitySystemComponent;
}

// Called when the game starts or when spawned
void ALevel2BasicFighter::BeginPlay()
{
	Super::BeginPlay();
	InitializerAttributes();
}

void ALevel2BasicFighter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (Level2AbilitySystemComponent)
	{
		// 告诉 GAS:
		// OwnerActor 是谁，AvatarActor 又是谁。
		// 当前项目里二者都使用 this，表示“这个角色既拥有能力也承载能力表现”。
		Level2AbilitySystemComponent->InitAbilityActorInfo(this, this);

		// 基类只检查是否配置了开局数据，真正发放能力的时机可以在子类里继续扩展。
		ensureMsgf(!CharacterStartUpData.IsNull(), TEXT("Forgot to assign start up data to %s"), *GetName());
	}
}




void ALevel2BasicFighter::AddGameplayTagToActorIfNone(FGameplayTag TagToAdd)
{
	if (Level2AbilitySystemComponent) {
		if(!Level2AbilitySystemComponent->HasMatchingGameplayTag(TagToAdd))
		{
			Level2AbilitySystemComponent->AddLooseGameplayTag(TagToAdd);
		}
		
	}
}

void ALevel2BasicFighter::RemoveGameplayTagFromActorIfFound(FGameplayTag TagToRemove)
{
	if (Level2AbilitySystemComponent) {
		if (Level2AbilitySystemComponent->HasMatchingGameplayTag(TagToRemove))
		{
			Level2AbilitySystemComponent->RemoveLooseGameplayTag(TagToRemove);
		}

	}
}

bool ALevel2BasicFighter::DoesActorHaveTag(FGameplayTag TagToCheck)
{
	if (Level2AbilitySystemComponent) {
		if (Level2AbilitySystemComponent->HasMatchingGameplayTag(TagToCheck))
		{
			return true;
		}

	}
	return false;
}

float ALevel2BasicFighter::GetCurrentHealthValue() const
{
    return Level2AbilitySystemComponent
        ? Level2AbilitySystemComponent->GetNumericAttribute(ULevel2AttributeSet::GetCurrentHealthAttribute())
        : 0.0f;
}

float ALevel2BasicFighter::GetMaxHealthValue() const
{
    return Level2AbilitySystemComponent
        ? Level2AbilitySystemComponent->GetNumericAttribute(ULevel2AttributeSet::GetMaxHealthAttribute())
        : 0.0f;
}

bool ALevel2BasicFighter::IsAtFullHealth() const
{
    return GetCurrentHealthValue() >= GetMaxHealthValue() - KINDA_SMALL_NUMBER;
}

void ALevel2BasicFighter::InitializerAttributes()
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

// Called to bind functionality to input
void ALevel2BasicFighter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}


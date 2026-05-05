// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "MotionWarpingComponent.h"


#include "Level2BasicFighter.generated.h"
class ULevel2AbilitySystemComponent;
class ULevel2AttributeSet;
class UMotionWarpingComponent;
class ULevel2DataAssets_StartUpData;
UCLASS()
class LEVEL2_API ALevel2BasicFighter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ALevel2BasicFighter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void PossessedBy(AController* NewController) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	ULevel2AbilitySystemComponent* Level2AbilitySystemComponent;

	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	ULevel2AttributeSet* Level2AttributeSet;

	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionWarping")
	UMotionWarpingComponent* MotionWarpingComponent;

	// 角色开局数据。通常会在这里面配置默认能力、默认效果等内容。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharacterData")
	TSoftObjectPtr<ULevel2DataAssets_StartUpData> CharacterStartUpData;

public:	


	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};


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
class UGameplayEffect;
UCLASS()
class LEVEL2_API ALevel2BasicFighter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GAS")
	TSubclassOf<UGameplayEffect> DefaultAttributeEffect;

	// Sets default values for this character's properties
	ALevel2BasicFighter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	UFUNCTION(BlueprintCallable, Category = "HelpFunction")
	void AddGameplayTagToActorIfNone(FGameplayTag TagToAdd);


	UFUNCTION(BlueprintCallable, Category = "HelpFunction")
	void RemoveGameplayTagFromActorIfFound(FGameplayTag TagToRemove);


	UFUNCTION(BlueprintCallable, Category = "HelpFunction")
	bool DoesActorHaveTag(FGameplayTag TagToCheck);

	UFUNCTION(BlueprintCallable, Category = "StartupEffect")
	virtual void InitializerAttributes() ;

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetCurrentHealthValue() const;

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetMaxHealthValue() const;

	UFUNCTION(BlueprintPure, Category = "Health")
	bool IsAtFullHealth() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	bool bIsRunning = false;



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

	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharacterData")
	TSoftObjectPtr<ULevel2DataAssets_StartUpData> CharacterStartUpData;

	
	


public:	


	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};


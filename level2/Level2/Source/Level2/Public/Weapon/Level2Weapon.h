// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AbilitySystemInterface.h"
#include "Components/SkeletalMeshComponent.h"

#include "Level2Weapon.generated.h"
class ULevel2AbilitySystemComponent;
class ULevel2WeaponAttributeSwet;
class UGameplayEffect;
class ALevel2BasicFighter;

UCLASS()
class LEVEL2_API ALevel2Weapon : public AActor, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:	

	ALevel2Weapon();

	UFUNCTION(BlueprintCallable)
	void DebugPrintWeaponAbilities();
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void SetWeaponOwnerCharacter(ALevel2BasicFighter* InOwnerCharacter);

	UFUNCTION(BlueprintPure, Category = "Weapon")
	ALevel2BasicFighter* GetWeaponOwnerCharacter() const;

	

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
	USkeletalMeshComponent* WeaponMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GAS")
	TSubclassOf<UGameplayEffect> DefaultAttributeEffect;

protected:
	
	virtual void BeginPlay() override;
	virtual void InitializerAttributes();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<ALevel2BasicFighter> WeaponOwnerCharacter = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	ULevel2AbilitySystemComponent* Level2AbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	ULevel2WeaponAttributeSwet* Level2WeaponAttributeSwet;

public:	


};

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Character/Level2BasicFighter.h"
#include "InputActionValue.h"
#include "Level2HeroCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class ULevel2DataAsset_inputConfig;
class UInputMappingContext;
class UInputAction;
class UGameplayEffect;
class ALevel2HeroWeapon;
/**
 *
 */
UCLASS()
class LEVEL2_API ALevel2HeroCharacter : public ALevel2BasicFighter
{
	GENERATED_BODY()
public:
	ALevel2HeroCharacter();

	UFUNCTION(BlueprintPure, Category = "Weapon")
	ALevel2HeroWeapon* GetCurrentWeapon();


	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	TSubclassOf<ALevel2HeroWeapon> PrimaryWeapon;



	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	TSubclassOf<ALevel2HeroWeapon> SecondaryWeapon;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	ALevel2HeroWeapon* CurrentPrimaryWeapon;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	ALevel2HeroWeapon* CurrentSecondaryWeapon;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Weapon", meta = (AllowPrivateAccess = "true"))
	ALevel2HeroWeapon* CurrentWeapon;


	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void EquipWeapon(ALevel2HeroWeapon* WeaponToEquip);

	UFUNCTION(BlueprintPure, Category = "Weapon")
	FTransform GetShotPosition();

protected:
	virtual void InitializerAttributes() override;
	virtual void PossessedBy(AController* NewController) override;
	//~ End APawn Interface
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;
private:


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharacterData", meta = (AllowPrivateAccess = "true"))
	ULevel2DataAsset_inputConfig* InputConfigDataAsset;




	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* LookAction;
	void Input_Move(const FInputActionValue& InputActionValue);
	void Input_Look(const FInputActionValue& InputActionValue);

	void Input_AbilityInputPressed(FGameplayTag InInputTag);
	void Input_AbilityInputReleased(FGameplayTag InInputTag);
	void AddWeaponInputMappingContext(ALevel2HeroWeapon* WeaponToAdd, int32 MappingPriority = 1);
	void RemoveWeaponInputMappingContext(ALevel2HeroWeapon* WeaponToRemove);
	void GrantWeaponAbilities(ALevel2HeroWeapon* WeaponToGrant);
	void RemoveWeaponAbilities(ALevel2HeroWeapon* WeaponToRemove);

};

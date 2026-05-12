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
class ULevel2CrosshairWidget;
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

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Aim")
	FVector GetTargetLocation(float TraceDistance = 10000.0f) const;

	UFUNCTION(BlueprintCallable, Category = "View")
	void AddYawViewInput(float ScaleValue);

	UFUNCTION(BlueprintCallable, Category = "View")
	void AddPitchViewInput(float ScaleValue);

	UFUNCTION(BlueprintCallable, Category = "View")
	void RecoverViewInput();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void RegisterShotFired(int32 ShotCount = 1);

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void ResetShotsFired();

	UFUNCTION(BlueprintPure, Category = "Weapon")
	int32 GetShotsFired() const { return ShotsFired; }

	UFUNCTION(BlueprintPure, Category = "Weapon")
	float GetCurrentBulletSpreadOffset() const;

	UFUNCTION(BlueprintPure, Category = "UI")
	ULevel2CrosshairWidget* GetCrosshairWidget() const { return CrosshairWidgetInstance; }

	UFUNCTION(BlueprintCallable, Category = "UI")
	void TriggerCrosshairAlphaFade();

	UFUNCTION(BlueprintCallable, Category = "Movement")
	void DelayRemoveRunningStatus(float DelaySeconds = 0.2f);

	UFUNCTION(BlueprintCallable, Category = "Movement")
	void SetMaxMovementSpeed(float NewMaxWalkSpeed);

	

protected:
	virtual void InitializerAttributes() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void Tick(float DeltaSeconds) override;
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
	void CreateCrosshairWidget();
	void UpdateCrosshairWidgetSpread();
	void RemoveRunningStatus();

	UPROPERTY(EditDefaultsOnly, Category = "View")
	float ViewOffsetInterpSpeed = 18.0f;

	UPROPERTY(EditDefaultsOnly, Category = "View")
	float ViewOffsetRecoverySpeed = 12.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Spread", meta = (AllowPrivateAccess = "true"))
	float BaseBulletSpreadOffset = 0.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Spread", meta = (AllowPrivateAccess = "true"))
	float BulletSpreadIncreasePerShot = 0.15f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Spread", meta = (AllowPrivateAccess = "true"))
	float MaxBulletSpreadOffset = 2.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<ULevel2CrosshairWidget> CrosshairWidgetClass;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "UI", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<ULevel2CrosshairWidget> CrosshairWidgetInstance = nullptr;

	

	float TargetViewYawOffset = 0.0f;
	float TargetViewPitchOffset = 0.0f;
	float CurrentViewYawOffset = 0.0f;
	float CurrentViewPitchOffset = 0.0f;
	float AppliedViewYawOffset = 0.0f;
	float AppliedViewPitchOffset = 0.0f;
	bool bRecoverViewInput = false;
	int32 ShotsFired = 0;
	FTimerHandle RemoveRunningStatusTimerHandle;

};

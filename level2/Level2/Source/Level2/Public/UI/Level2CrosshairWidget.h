#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Level2CrosshairWidget.generated.h"

UCLASS(Blueprintable)
class LEVEL2_API ULevel2CrosshairWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Crosshair")
	void UpdateCrosshairSpread(float InSpreadOffset);

	UFUNCTION(BlueprintCallable, Category = "Crosshair")
	void TriggerCrosshairAlphaFade();

	UFUNCTION(BlueprintPure, Category = "Crosshair")
	float GetCurrentSpreadOffset() const { return CurrentSpreadOffset; }

	UFUNCTION(BlueprintPure, Category = "Crosshair")
	float GetTargetSpreadOffset() const { return TargetSpreadOffset; }

	UFUNCTION(BlueprintPure, Category = "Crosshair")
	float GetCurrentCrosshairAlpha() const { return CurrentCrosshairAlpha; }

	UFUNCTION(BlueprintCallable, Category = "Crosshair|Cooldown")
	void SetInvincibleShieldOnCooldown(bool bInOnCooldown);

	UFUNCTION(BlueprintCallable, Category = "Crosshair|Cooldown")
	void SetThrowDroneOnCooldown(bool bInOnCooldown);

	UFUNCTION(BlueprintPure, Category = "Crosshair|Cooldown")
	bool IsInvincibleShieldOnCooldown() const { return bInvincibleShieldOnCooldown; }

	UFUNCTION(BlueprintPure, Category = "Crosshair|Cooldown")
	bool IsThrowDroneOnCooldown() const { return bThrowDroneOnCooldown; }

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(BlueprintReadOnly, Category = "Crosshair")
	float CurrentSpreadOffset = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Crosshair")
	float TargetSpreadOffset = 0.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Crosshair")
	float SpreadInterpSpeed = 14.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Crosshair")
	float CurrentCrosshairAlpha = 0.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Crosshair")
	float AlphaFadeInterpSpeed = 6.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crosshair|Cooldown")
	bool bInvincibleShieldOnCooldown = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crosshair|Cooldown")
	bool bThrowDroneOnCooldown = false;



	UFUNCTION(BlueprintImplementableEvent, Category = "Crosshair")
	void OnCrosshairSpreadUpdated(float InSpreadOffset);

	UFUNCTION(BlueprintImplementableEvent, Category = "Crosshair")
	void OnCrosshairAlphaUpdated(float InAlpha);

	UFUNCTION(BlueprintImplementableEvent, Category = "Crosshair|Cooldown")
	void OnInvincibleShieldCooldownChanged(bool bInOnCooldown);

	UFUNCTION(BlueprintImplementableEvent, Category = "Crosshair|Cooldown")
	void OnThrowDroneCooldownChanged(bool bInOnCooldown);
};

#include "UI/Level2CrosshairWidget.h"

void ULevel2CrosshairWidget::NativeConstruct()
{
	Super::NativeConstruct();
	CurrentSpreadOffset = TargetSpreadOffset;
	OnCrosshairSpreadUpdated(CurrentSpreadOffset);
	OnCrosshairAlphaUpdated(CurrentCrosshairAlpha);
}

void ULevel2CrosshairWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	const float PreviousSpreadOffset = CurrentSpreadOffset;
	CurrentSpreadOffset = FMath::FInterpTo(CurrentSpreadOffset, TargetSpreadOffset, InDeltaTime, SpreadInterpSpeed);

	if (!FMath::IsNearlyEqual(PreviousSpreadOffset, CurrentSpreadOffset, KINDA_SMALL_NUMBER))
	{
		OnCrosshairSpreadUpdated(CurrentSpreadOffset);
	}

	const float PreviousAlpha = CurrentCrosshairAlpha;
	CurrentCrosshairAlpha = FMath::FInterpTo(CurrentCrosshairAlpha, 0.0f, InDeltaTime, AlphaFadeInterpSpeed);

	if (!FMath::IsNearlyEqual(PreviousAlpha, CurrentCrosshairAlpha, KINDA_SMALL_NUMBER))
	{
		OnCrosshairAlphaUpdated(CurrentCrosshairAlpha);
	}
}

void ULevel2CrosshairWidget::UpdateCrosshairSpread(float InSpreadOffset)
{
	TargetSpreadOffset = InSpreadOffset;
}

void ULevel2CrosshairWidget::TriggerCrosshairAlphaFade()
{
	CurrentCrosshairAlpha = 1.0f;
	OnCrosshairAlphaUpdated(CurrentCrosshairAlpha);
}

void ULevel2CrosshairWidget::SetInvincibleShieldOnCooldown(bool bInOnCooldown)
{
	if (bInvincibleShieldOnCooldown == bInOnCooldown)
	{
		return;
	}

	bInvincibleShieldOnCooldown = bInOnCooldown;
	OnInvincibleShieldCooldownChanged(bInvincibleShieldOnCooldown);
}

void ULevel2CrosshairWidget::SetThrowDroneOnCooldown(bool bInOnCooldown)
{
	if (bThrowDroneOnCooldown == bInOnCooldown)
	{
		return;
	}

	bThrowDroneOnCooldown = bInOnCooldown;
	OnThrowDroneCooldownChanged(bThrowDroneOnCooldown);
}

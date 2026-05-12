#include "UI/Level2CrosshairWidget.h"

void ULevel2CrosshairWidget::NativeConstruct()
{
	Super::NativeConstruct();
	CurrentSpreadOffset = TargetSpreadOffset;
	OnCrosshairSpreadUpdated(CurrentSpreadOffset);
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
}

void ULevel2CrosshairWidget::UpdateCrosshairSpread(float InSpreadOffset)
{
	TargetSpreadOffset = InSpreadOffset;
}

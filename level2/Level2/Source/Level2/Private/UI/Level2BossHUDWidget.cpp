// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Level2BossHUDWidget.h"

#include "AbilitySystem/Level2AttributeSet.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "TimerManager.h"

void ULevel2BossHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// BossNameText: leave whatever the WBP designer set (no override)
	// WarningText: hide until ShowWarning() triggers it

	if (WarningText)
	{
		WarningText->SetVisibility(ESlateVisibility::Hidden);
	}

	DisplayedHealthPercent = 1.f;
	if (HealthBar)
	{
		HealthBar->SetPercent(1.f);
	}
}

void ULevel2BossHUDWidget::SetBossActor(AActor* InBossActor)
{
	BossActor = InBossActor;
	CachedBossASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(InBossActor);
}

void ULevel2BossHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!HealthBar)
	{
		return;
	}

	UAbilitySystemComponent* ASC = CachedBossASC.Get();
	if (!ASC && BossActor.IsValid())
	{
		ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(BossActor.Get());
		CachedBossASC = ASC;
	}

	if (!ASC)
	{
		return;
	}

	const float MaxHP = ASC->GetNumericAttribute(ULevel2AttributeSet::GetMaxHealthAttribute());
	if (MaxHP <= 0.f)
	{
		return;
	}

	const float CurrentHP = ASC->GetNumericAttribute(ULevel2AttributeSet::GetCurrentHealthAttribute());
	const float TargetPercent = FMath::Clamp(CurrentHP / MaxHP, 0.f, 1.f);

	DisplayedHealthPercent = FMath::FInterpTo(DisplayedHealthPercent, TargetPercent, InDeltaTime, HealthBarInterpSpeed);
	HealthBar->SetPercent(DisplayedHealthPercent);
}

void ULevel2BossHUDWidget::ShowWarning(const FText& InText, float Duration)
{
	if (!WarningText)
	{
		return;
	}

	// Empty text -> keep whatever was set in WBP designer / last call
	if (!InText.IsEmpty())
	{
		WarningText->SetText(InText);
	}
	WarningText->SetVisibility(ESlateVisibility::HitTestInvisible);

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(HideWarningTimerHandle);
		if (Duration > 0.f)
		{
			World->GetTimerManager().SetTimer(
				HideWarningTimerHandle, this, &ULevel2BossHUDWidget::HideWarning, Duration, false);
		}
	}
}

void ULevel2BossHUDWidget::HideWarning()
{
	if (WarningText)
	{
		WarningText->SetVisibility(ESlateVisibility::Hidden);
	}

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(HideWarningTimerHandle);
	}
}

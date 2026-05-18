// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Level2BossHUDWidget.generated.h"

class UProgressBar;
class UTextBlock;
class UAbilitySystemComponent;

/**
 * Boss HUD widget: HP bar + warning subtitle.
 * Reparent WBP_BossHUD to this class. Bind widget names:
 *   - ProgressBar -> HealthBar
 *   - TextBlock   -> WarningText (optional)
 *   - TextBlock   -> BossNameText (optional)
 */
UCLASS()
class LEVEL2_API ULevel2BossHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Boss HUD")
	void SetBossActor(AActor* InBossActor);

	UFUNCTION(BlueprintCallable, Category = "Boss HUD")
	void ShowWarning(const FText& InText, float Duration = 2.f);

	UFUNCTION(BlueprintCallable, Category = "Boss HUD")
	void HideWarning();

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> WarningText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> BossNameText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss HUD")
	FText BossDisplayName = FText::FromString(TEXT("COMMANDER"));

	UPROPERTY()
	TWeakObjectPtr<AActor> BossActor;

	UPROPERTY()
	TWeakObjectPtr<UAbilitySystemComponent> CachedBossASC;

	FTimerHandle HideWarningTimerHandle;
};

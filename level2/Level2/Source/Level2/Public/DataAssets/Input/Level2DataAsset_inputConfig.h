// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "GameplayTagContainer.h"

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "Level2DataAsset_inputConfig.generated.h"
class UInputAction;
class UInputMappingContext;
USTRUCT(BlueprintType)
struct FLevel2InputActionConfig
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (Categories = "InputTag"))
	FGameplayTag InputTag;

	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputAction* InputAction;

	
	bool IsValid() const
	{
		return InputTag.IsValid() && InputAction;
	}
};

/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2DataAsset_inputConfig : public UDataAsset
{
	GENERATED_BODY()
public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputMappingContext* DefultMappingContext;


	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (TitleProerty = "InputTag"))
	TArray<FLevel2InputActionConfig> NativeInputActions;

	
	UInputAction* FindNativeInputActionByTag(const FGameplayTag& InInputTag) const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (TitleProperty = "InputTag"))
	TArray<FLevel2InputActionConfig> AbilityInputActions;

	
};

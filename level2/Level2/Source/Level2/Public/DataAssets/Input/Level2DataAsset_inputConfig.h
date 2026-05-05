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
	// 用 GameplayTag 给输入动作取一个稳定的“逻辑名字”。
	// 这样 C++ 代码可以通过 Tag 找输入，而不是直接依赖某个 InputAction 资源名。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (Categories = "InputTag"))
	FGameplayTag InputTag;

	// Enhanced Input 里的输入动作资源。
	// 例如 Move、Look、LightAttack、Block 等。
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputAction* InputAction;

	// 只有 Tag 和 Action 都有效，这条输入配置才算可用。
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
	// 默认输入映射上下文。
	// 角色初始化输入时会把它添加到 EnhancedInputLocalPlayerSubsystem。
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputMappingContext* DefultMappingContext;

	// 原生输入配置。
	// 这类输入会直接绑定到 C++ 函数，例如移动、视角、切换目标。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (TitleProerty = "InputTag"))
	TArray<FLevel2InputActionConfig> NativeInputActions;

	// 按 InputTag 查找 NativeInputActions 里的 InputAction。
	UInputAction* FindNativeInputActionByTag(const FGameplayTag& InInputTag) const;

	// 能力输入配置。
	// 这类输入不会直接调用具体技能，而是把 InputTag 交给 ASC 去激活 Ability。
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (TitleProperty = "InputTag"))
	TArray<FLevel2InputActionConfig> AbilityInputActions;

	
};

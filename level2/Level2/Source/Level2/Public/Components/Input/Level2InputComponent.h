// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "DataAssets/Input/Level2DataAsset_inputConfig.h"
#include "GameplayTagContainer.h"
#include "Level2InputComponent.generated.h"

/**
 * 
 */
UCLASS()
class LEVEL2_API ULevel2InputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()
public:
	//// 绑定原生输入。
	//// 通过 InputTag 在 DataAsset 中找到对应 InputAction，然后绑定到传入的 C++ 函数。
	//template<class UserObject, typename CallbackFunc>
	//void BindNativeInputAction(const ULevel2DataAsset_inputConfig* InInputConfig, const FGameplayTag& InInputTag, ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunc Func);

	//// 绑定能力输入。
	//// 每个 AbilityInputAction 都会在 Started 时传 InputTag 给 Pressed 回调，
	//// 在 Completed 时传 InputTag 给 Released 回调。
	//template<class UserObject, typename CallbackFunc>
	//void BindAbilityInputAction(const ULevel2DataAsset_inputConfig*  InInputConfig, UserObject* ContextObject, CallbackFunc InputPressedFunc, CallbackFunc InputRelasedFunc);

};
//template<class UserObject, typename CallbackFunc>
//inline void ULevel2InputComponent::BindNativeInputAction(const ULevel2DataAsset_inputConfig*  InInputConfig, const FGameplayTag& InInputTag, ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunc Func)
//{
//	checkf(InInputConfig, TEXT("Input config data asset is null,can not proceed with binding"));
//
//	if (UInputAction* FoundAction = InInputConfig->FindNativeInputActionByTag(InInputTag))
//	{
//		// 找到 InputAction 后，才真正调用 EnhancedInputComponent 的 BindAction。
//		BindAction(FoundAction, TriggerEvent, ContextObject, Func);
//	}
//}
//
//template<class UserObject, typename CallbackFunc>
//inline void ULevel2InputComponent::BindAbilityInputAction(const ULevel2DataAsset_inputConfig*  InInputConfig, UserObject* ContextObject, CallbackFunc InputPressedFunc, CallbackFunc InputRelasedFunc)
//{
//	checkf(InInputConfig, TEXT("Input config data asset is null,can not proceed with binding"));
//
//	for (const FLevel2InputActionConfig& AbilityInputActionConfig : InInputConfig->AbilityInputActions)
//	{
//		if (!AbilityInputActionConfig.IsValid()) continue;
//
//		// Started 对应“按下/开始触发”，把 InputTag 作为额外参数传给回调。
//		BindAction(AbilityInputActionConfig.InputAction, ETriggerEvent::Started, ContextObject, InputPressedFunc, AbilityInputActionConfig.InputTag);
//		// Completed 对应“松开/结束触发”，用于结束按住型技能。
//		BindAction(AbilityInputActionConfig.InputAction, ETriggerEvent::Completed, ContextObject, InputRelasedFunc, AbilityInputActionConfig.InputTag);
//	}
//}

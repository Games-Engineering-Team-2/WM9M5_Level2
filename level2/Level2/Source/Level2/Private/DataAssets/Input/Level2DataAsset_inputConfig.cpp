// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/Input/Level2DataAsset_inputConfig.h"

UInputAction* ULevel2DataAsset_inputConfig::FindNativeInputActionByTag(const FGameplayTag& InInputTag) const
{
	// 遍历 NativeInputActions，找到和传入 Tag 完全相同的配置。
		for (const FLevel2InputActionConfig& InputActionConfig : NativeInputActions) {
			if (InputActionConfig.InputTag == InInputTag && InputActionConfig.InputAction) {
				return InputActionConfig.InputAction;
			}
		}
	// 找不到时返回空，调用方不会绑定这个输入。
	return nullptr;
}

// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Level2 : ModuleRules
{
	public Level2(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks",
            "MotionWarping", "AnimGraphRuntime",
            "AIModule", "NavigationSystem"   // 敌人 AI 用 / Required for enemy AI
        });
	}
}

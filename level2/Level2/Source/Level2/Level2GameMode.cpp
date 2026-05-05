// Copyright Epic Games, Inc. All Rights Reserved.

#include "Level2GameMode.h"
#include "Level2Character.h"
#include "UObject/ConstructorHelpers.h"

ALevel2GameMode::ALevel2GameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;

}

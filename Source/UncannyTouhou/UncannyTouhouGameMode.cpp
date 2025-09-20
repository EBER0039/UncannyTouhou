// Copyright Epic Games, Inc. All Rights Reserved.

#include "UncannyTouhouGameMode.h"
#include "UncannyTouhouCharacter.h"
#include "UObject/ConstructorHelpers.h"

AUncannyTouhouGameMode::AUncannyTouhouGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}

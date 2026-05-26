// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GamePhaseTypes.generated.h"

UENUM(BlueprintType)
enum class EGamePhase : uint8
{
	MainMenu  UMETA(DisplayName = "Main Menu"),
	Lobby     UMETA(DisplayName = "Lobby (Bar Walking)"),
	PoolMatch UMETA(DisplayName = "Pool Match"),
	MatchEnd  UMETA(DisplayName = "Match End"),
};

UENUM(BlueprintType)
enum class EDrinkType : uint8
{
	None     UMETA(DisplayName = "None"),
	Beer     UMETA(DisplayName = "Beer (+15 Drunk)"),
	Whiskey  UMETA(DisplayName = "Whiskey (+35 Drunk)"),
	Coffee   UMETA(DisplayName = "Coffee (-20 Drunk)"),
	Water    UMETA(DisplayName = "Water (-10 Drunk)"),
};

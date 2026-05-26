// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "MatchResultTypes.generated.h"

UENUM(BlueprintType)
enum class EMatchResult : uint8
{
	Win        UMETA(DisplayName = "Win"),
	Lose       UMETA(DisplayName = "Lose"),
	Forfeit    UMETA(DisplayName = "Forfeit"),
};

/** Summary of the just-finished match, fed to the Match End screen. */
USTRUCT(BlueprintType)
struct FMatchSummary
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Match")
	EMatchResult Result = EMatchResult::Lose;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Match")
	int32 BallsPocketedThisMatch = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Match")
	int32 DrunkLevelAtEnd = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Match")
	float MatchDurationSeconds = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Match")
	FString FlavorText;
};

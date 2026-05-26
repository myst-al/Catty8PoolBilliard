// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "DailyChallengeTypes.generated.h"

UENUM(BlueprintType)
enum class EDailyChallengeType : uint8
{
	WinMatch          UMETA(DisplayName = "Win a Match"),
	PocketNBalls      UMETA(DisplayName = "Pocket N balls today"),
	PetNCats          UMETA(DisplayName = "Pet N cats today"),
	WinDrunk          UMETA(DisplayName = "Win a match while drunk"),
	WinSober          UMETA(DisplayName = "Win a match while sober"),
	WinHardOrAbove    UMETA(DisplayName = "Win on Hard or CHAOS"),
	ScoreOverN        UMETA(DisplayName = "Score N+ points in a match"),
	ComboShot         UMETA(DisplayName = "Pocket 3+ balls in a single shot"),
};

USTRUCT(BlueprintType)
struct FDailyChallenge
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Challenge")
	EDailyChallengeType Type = EDailyChallengeType::WinMatch;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Challenge")
	int32 Target = 1;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Challenge")
	int32 Progress = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Challenge")
	bool bCompleted = false;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Challenge")
	FString DisplayText;
};

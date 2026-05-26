// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "ScoringTypes.generated.h"

USTRUCT(BlueprintType)
struct FShotScore
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Scoring")
	int32 BallsThisShot = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Scoring")
	float ComboMultiplier = 1.f;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Scoring")
	int32 BasePoints = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Scoring")
	int32 TotalPoints = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Scoring")
	FString FlavorText;
};

namespace Catty8Scoring
{
	constexpr int32 PointsPerBall = 100;

	inline float GetComboMultiplier(int32 BallsThisShot)
	{
		switch (BallsThisShot)
		{
			case 0: return 0.f;
			case 1: return 1.0f;
			case 2: return 1.5f;
			case 3: return 2.0f;
			default: return 3.0f;
		}
	}

	inline FString GetComboFlavor(int32 BallsThisShot)
	{
		switch (BallsThisShot)
		{
			case 0: return TEXT("");
			case 1: return TEXT("Nice shot!");
			case 2: return TEXT("Double!");
			case 3: return TEXT("Triple combo!");
			case 4: return TEXT("Quadruple — savage.");
			default: return TEXT("HOLY CHAOS!");
		}
	}
}

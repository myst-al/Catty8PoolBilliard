// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "UObject/ObjectMacros.h"
#include "CatTypes.generated.h"

UENUM(BlueprintType)
enum class ECatState : uint8
{
	Idle      UMETA(DisplayName = "Idle"),
	Wander    UMETA(DisplayName = "Wander"),
	Sleep     UMETA(DisplayName = "Sleep"),
	Anticipate UMETA(DisplayName = "Anticipate"),
	Interfere UMETA(DisplayName = "Interfere"),
	FakeCalm  UMETA(DisplayName = "FakeCalm"),
	Aggressive UMETA(DisplayName = "Aggressive"),
};

UENUM(BlueprintType)
enum class ECatDifficulty : uint8
{
	VeryEasy  UMETA(DisplayName = "Very Easy"),
	Easy      UMETA(DisplayName = "Easy"),
	Normal    UMETA(DisplayName = "Normal"),
	Hard      UMETA(DisplayName = "Hard"),
	VeryHard  UMETA(DisplayName = "Very Hard"),
};

UENUM(BlueprintType)
enum class ECatSize : uint8
{
	Kitten   UMETA(DisplayName = "Kitten"),
	YoungCat UMETA(DisplayName = "Young Cat"),
	AdultCat UMETA(DisplayName = "Adult Cat"),
	Chonk    UMETA(DisplayName = "Chonk"),
};

/** Lightweight predicted-path payload broadcast by UCatTrajectoryService. */
USTRUCT(BlueprintType)
struct FCatPredictedPath
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|AI")
	TArray<FVector> Points;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|AI")
	FVector StartLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|AI")
	FVector InitialDirection = FVector::ForwardVector;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|AI")
	float Power = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|AI")
	double GeneratedAtServerTime = 0.0;
};

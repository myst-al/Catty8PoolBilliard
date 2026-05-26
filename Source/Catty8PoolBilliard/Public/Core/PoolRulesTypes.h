// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "PoolRulesTypes.generated.h"

/** Which rules set is in play. Phase J ships EightBall fully; others are stubs. */
UENUM(BlueprintType)
enum class EGameRulesMode : uint8
{
	EightBall      UMETA(DisplayName = "8-Ball (Authentic)"),
	NineBall       UMETA(DisplayName = "9-Ball (TODO)"),
	StraightPool   UMETA(DisplayName = "Straight Pool (TODO)"),
	StyleArcade    UMETA(DisplayName = "Style Arcade (Combo Score)"),
};

/** Player's group assignment in 8-Ball. "None" = open table (before first legal pocket). */
UENUM(BlueprintType)
enum class EPlayerBallGroup : uint8
{
	None     UMETA(DisplayName = "Open Table"),
	Solids   UMETA(DisplayName = "Solids (1-7)"),
	Stripes  UMETA(DisplayName = "Stripes (9-15)"),
};

UENUM(BlueprintType)
enum class EFoulType : uint8
{
	None              UMETA(DisplayName = "Clean Shot"),
	CueScratch        UMETA(DisplayName = "Cue Ball Scratch"),
	WrongGroupFirst   UMETA(DisplayName = "Hit Wrong Group First"),
	NoRailNoPocket    UMETA(DisplayName = "No Rail / No Pocket"),
	JumpedEightEarly  UMETA(DisplayName = "Pocketed 8-Ball Early"),
	FoulOnEight       UMETA(DisplayName = "Foul on 8-Ball"),
};

/** Per-shot summary used by GameMode rule arbitration. */
USTRUCT(BlueprintType)
struct FBilliardShotResult
{
	GENERATED_BODY()

	/** Ball indices pocketed during this shot (in order). 0 = cue scratch. */
	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Rules")
	TArray<int32> PocketedThisShot;

	/** First non-cue ball the cue ball contacted this shot (255 = none registered). */
	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Rules")
	int32 FirstHitBallIndex = -1;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Rules")
	EFoulType Foul = EFoulType::None;

	/** True if this shot ended the match (win or loss). */
	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Rules")
	bool bMatchEnded = false;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Rules")
	bool bWon = false;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Rules")
	FString Reason;
};

namespace Catty8Rules
{
	inline EPlayerBallGroup GroupForBallIndex(int32 BallIndex)
	{
		if (BallIndex >= 1 && BallIndex <= 7)  { return EPlayerBallGroup::Solids; }
		if (BallIndex >= 9 && BallIndex <= 15) { return EPlayerBallGroup::Stripes; }
		return EPlayerBallGroup::None; // 0 (cue) or 8
	}

	inline FString GroupLabel(EPlayerBallGroup Group)
	{
		switch (Group)
		{
			case EPlayerBallGroup::Solids:  return TEXT("Solids 🟡");
			case EPlayerBallGroup::Stripes: return TEXT("Stripes 🟢");
			default:                         return TEXT("Open Table");
		}
	}

	inline FString FoulLabel(EFoulType Foul)
	{
		switch (Foul)
		{
			case EFoulType::CueScratch:       return TEXT("Cue ball scratched");
			case EFoulType::WrongGroupFirst:  return TEXT("Hit wrong group first");
			case EFoulType::NoRailNoPocket:   return TEXT("No rail contact");
			case EFoulType::JumpedEightEarly: return TEXT("Pocketed 8-ball too early");
			case EFoulType::FoulOnEight:      return TEXT("Foul on the 8-ball");
			default:                           return TEXT("Clean shot");
		}
	}
}

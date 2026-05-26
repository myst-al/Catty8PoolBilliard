// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "UObject/ObjectMacros.h"
#include "PoolGameTypes.generated.h"

/** Cue ball is index 0; solids 1-7; eight ball 8; stripes 9-15. */
UENUM(BlueprintType)
enum class EBallGroup : uint8
{
	Cue       UMETA(DisplayName = "Cue"),
	Solid     UMETA(DisplayName = "Solid"),
	Eight     UMETA(DisplayName = "Eight"),
	Stripe    UMETA(DisplayName = "Stripe"),
};

UENUM(BlueprintType)
enum class EPoolShotResult : uint8
{
	None,
	LegalPocket,
	CueScratch,
	OpponentBallPocketed,
	EightPocketedEarly,
	EightPocketedToWin,
	NoContact,
};

/** Lightweight summary of one ball's state at rest, used for turn evaluation and replays. */
USTRUCT(BlueprintType)
struct FBallRestSnapshot
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Pool")
	uint8 BallIndex = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Pool")
	FVector Location = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Pool")
	bool bPocketed = false;
};

USTRUCT(BlueprintType)
struct FPoolShotInput
{
	GENERATED_BODY()

	/** Yaw of the cue, world space. */
	UPROPERTY(BlueprintReadWrite, Category = "Pool")
	float AimYaw = 0.f;

	/** Pitch of the cue (for masse shots), world space. */
	UPROPERTY(BlueprintReadWrite, Category = "Pool")
	float AimPitch = 0.f;

	/** [0..1] power scale, applied to MaxShotImpulse on the cue stick. */
	UPROPERTY(BlueprintReadWrite, Category = "Pool", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float Power = 0.f;

	/** Offset from ball center, in cue-stick local space, for spin / english. */
	UPROPERTY(BlueprintReadWrite, Category = "Pool")
	FVector2D SpinOffset = FVector2D::ZeroVector;
};

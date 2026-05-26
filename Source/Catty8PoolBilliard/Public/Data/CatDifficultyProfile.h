// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "AI/CatTypes.h"
#include "CatDifficultyProfile.generated.h"

class UStateTree;

/**
 * Tuning data for a difficulty tier. Drives perception, anticipation,
 * deception, and which State Tree asset is used as the cat's brain.
 */
UCLASS(BlueprintType)
class CATTY8POOLBILLIARD_API UCatDifficultyProfile : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Difficulty|Identity")
	ECatDifficulty DifficultyEnum = ECatDifficulty::Normal;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Difficulty|Perception")
	float SightRadius = 400.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Difficulty|Perception")
	float BallMotionThreshold = 75.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Difficulty|Tactics")
	bool bTracksAimVector = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Difficulty|Tactics")
	bool bUsesDeception = false;

	// Calm meter knobs.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Difficulty|Petting")
	float PettingMultiplier = 8.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Difficulty|Petting")
	float CalmDecayRate = 4.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Difficulty|Petting",
		meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float ShotCalmPenalty = 0.25f;

	/** State Tree asset that defines the brain for this difficulty tier. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Difficulty|AI")
	TSoftObjectPtr<UStateTree> StateTreeAsset;
};

// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "BilliardPhysicsLibrary.generated.h"

class ABilliardBall;

/**
 * Stateless math/utility helpers for the billiard system.
 *
 * Notes:
 * - Predicted trajectories use UGameplayStatics::PredictProjectilePath as a cheap baseline.
 *   For ball-on-ball spread, run a simplified custom step (TODO Phase 3).
 */
UCLASS()
class CATTY8POOLBILLIARD_API UBilliardPhysicsLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Convert a [0..1] power scalar to an impulse vector in cm * (kg cm/s) units. */
	UFUNCTION(BlueprintPure, Category = "Pool|Physics")
	static FVector ComputeShotImpulse(const FVector& Direction, float Power01, float MaxImpulse);

	/**
	 * Predicts the cue ball's path along the felt, including N cushion reflections.
	 * Does NOT account for ball-on-ball collisions; cheap and good enough for AI targeting.
	 * Returns the polyline of predicted positions.
	 */
	UFUNCTION(BlueprintCallable, Category = "Pool|Physics")
	static TArray<FVector> PredictCueBallPath(
		const UObject* WorldContext,
		const FVector& StartLocation,
		const FVector& Direction,
		float ImpulseMagnitude,
		float CushionRestitution = 0.85f,
		int32 MaxReflections = 3,
		float MaxSegmentDistance = 1500.f);

	/** True when every ball in the array has its rigid body sleeping. */
	UFUNCTION(BlueprintPure, Category = "Pool|Physics")
	static bool AreAllBallsAtRest(const TArray<ABilliardBall*>& Balls);
};

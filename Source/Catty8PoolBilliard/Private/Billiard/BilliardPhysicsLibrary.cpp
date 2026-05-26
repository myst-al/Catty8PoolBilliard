// Copyright Catty8 Pool Billiard.

#include "Billiard/BilliardPhysicsLibrary.h"
#include "Billiard/BilliardBall.h"
#include "Components/PrimitiveComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Catty8PoolBilliard.h"

FVector UBilliardPhysicsLibrary::ComputeShotImpulse(const FVector& Direction, float Power01, float MaxImpulse)
{
	const float Clamped = FMath::Clamp(Power01, 0.f, 1.f);
	return Direction.GetSafeNormal() * (MaxImpulse * Clamped);
}

TArray<FVector> UBilliardPhysicsLibrary::PredictCueBallPath(
	const UObject* WorldContext,
	const FVector& StartLocation,
	const FVector& Direction,
	float ImpulseMagnitude,
	float CushionRestitution,
	int32 MaxReflections,
	float MaxSegmentDistance)
{
	TArray<FVector> Path;
	Path.Reserve(MaxReflections + 2);
	Path.Add(StartLocation);

	if (!WorldContext || ImpulseMagnitude <= KINDA_SMALL_NUMBER)
	{
		return Path;
	}

	UWorld* World = WorldContext->GetWorld();
	if (!World)
	{
		return Path;
	}

	FVector CurrentLocation = StartLocation;
	FVector CurrentDirection = Direction.GetSafeNormal();
	float RemainingEnergy = ImpulseMagnitude;

	const FCollisionQueryParams Params(SCENE_QUERY_STAT(PredictCueBallPath), /*bTraceComplex*/ false);

	for (int32 ReflectionIndex = 0; ReflectionIndex <= MaxReflections; ++ReflectionIndex)
	{
		const FVector SegmentEnd = CurrentLocation + CurrentDirection * MaxSegmentDistance;

		FHitResult Hit;
		const bool bHit = World->LineTraceSingleByChannel(
			Hit, CurrentLocation, SegmentEnd, ECC_WorldStatic, Params);

		if (!bHit)
		{
			Path.Add(SegmentEnd);
			break;
		}

		Path.Add(Hit.ImpactPoint);

		RemainingEnergy *= CushionRestitution;
		if (RemainingEnergy <= 50.f)
		{
			break;
		}

		CurrentDirection = FMath::GetReflectionVector(CurrentDirection, Hit.ImpactNormal).GetSafeNormal();
		CurrentLocation = Hit.ImpactPoint + CurrentDirection * 1.f;
	}

	return Path;
}

bool UBilliardPhysicsLibrary::AreAllBallsAtRest(const TArray<ABilliardBall*>& Balls)
{
	for (const ABilliardBall* Ball : Balls)
	{
		if (!IsValid(Ball))
		{
			continue;
		}
		const UPrimitiveComponent* Prim = Ball->GetBallPrimitive();
		if (!Prim)
		{
			continue;
		}
		if (!Prim->RigidBodyIsAwake())
		{
			continue;
		}
		return false;
	}
	return true;
}

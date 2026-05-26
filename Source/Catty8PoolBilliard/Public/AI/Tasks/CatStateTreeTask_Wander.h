// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "StateTreeTaskBase.h"
#include "CatStateTreeTask_Wander.generated.h"

class AAIController;

/**
 * Minimal stub for "wander on the tabletop". Picks a random point within Radius
 * of the cat and moves there using AAIController::MoveToLocation.
 *
 * Demonstrates the task pattern; the other tasks (MoveToIntercept, PawSwat, FakeCalm)
 * follow the same shape — left as TODO until the State Tree assets are authored.
 */
USTRUCT()
struct FCatStateTreeTask_WanderInstanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Wander")
	float Radius = 80.f;

	UPROPERTY(EditAnywhere, Category = "Wander")
	float AcceptanceRadius = 5.f;

	UPROPERTY(EditAnywhere, Category = "Wander")
	float DwellSecondsMin = 0.5f;

	UPROPERTY(EditAnywhere, Category = "Wander")
	float DwellSecondsMax = 2.0f;

	UPROPERTY()
	double NextPickTime = 0.0;

	UPROPERTY()
	FVector CurrentTarget = FVector::ZeroVector;
};

USTRUCT(meta = (DisplayName = "Cat Wander"))
struct CATTY8POOLBILLIARD_API FCatStateTreeTask_Wander : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()

	using FInstanceDataType = FCatStateTreeTask_WanderInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override;
};

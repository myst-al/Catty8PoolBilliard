// Copyright Catty8 Pool Billiard.

#include "AI/Tasks/CatStateTreeTask_Wander.h"
#include "StateTreeExecutionContext.h"
#include "AIController.h"
#include "Navigation/PathFollowingComponent.h"
#include "GameFramework/Pawn.h"
#include "Catty8PoolBilliard.h"

EStateTreeRunStatus FCatStateTreeTask_Wander::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& /*Transition*/) const
{
	FInstanceDataType& Data = Context.GetInstanceData(*this);
	Data.NextPickTime = 0.0;
	Data.CurrentTarget = FVector::ZeroVector;
	return EStateTreeRunStatus::Running;
}

EStateTreeRunStatus FCatStateTreeTask_Wander::Tick(FStateTreeExecutionContext& Context, const float /*DeltaTime*/) const
{
	FInstanceDataType& Data = Context.GetInstanceData(*this);

	AAIController* Controller = Cast<AAIController>(Context.GetOwner());
	if (!Controller) { return EStateTreeRunStatus::Failed; }

	APawn* Pawn = Controller->GetPawn();
	if (!Pawn) { return EStateTreeRunStatus::Failed; }

	const UWorld* World = Pawn->GetWorld();
	if (!World) { return EStateTreeRunStatus::Failed; }
	const double Now = World->GetTimeSeconds();

	const FVector Pos = Pawn->GetActorLocation();
	const float Reached = FVector::Dist2D(Pos, Data.CurrentTarget);

	const bool bNeedsNewTarget = Data.CurrentTarget.IsZero() || Reached < Data.AcceptanceRadius;
	if (bNeedsNewTarget && Now >= Data.NextPickTime)
	{
		const FVector2D RandOffset = FMath::RandPointInCircle(Data.Radius);
		Data.CurrentTarget = Pos + FVector(RandOffset.X, RandOffset.Y, 0.f);
		Data.NextPickTime = Now + FMath::FRandRange(Data.DwellSecondsMin, Data.DwellSecondsMax);
		Controller->MoveToLocation(Data.CurrentTarget, Data.AcceptanceRadius, /*bStopOnOverlap*/ false);
	}

	return EStateTreeRunStatus::Running;
}

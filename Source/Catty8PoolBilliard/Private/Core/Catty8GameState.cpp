// Copyright Catty8 Pool Billiard.

#include "Core/Catty8GameState.h"
#include "Billiard/BilliardBall.h"
#include "Net/UnrealNetwork.h"
#include "Catty8PoolBilliard.h"

ACatty8GameState::ACatty8GameState()
{
	bReplicates = true;
}

void ACatty8GameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ACatty8GameState, BallsInMotion);
	DOREPLIFETIME(ACatty8GameState, bShotInProgress);
}

void ACatty8GameState::RegisterBall(ABilliardBall* Ball)
{
	if (!HasAuthority() || !Ball) { return; }
	Ball->OnMotionChanged.AddDynamic(this, &ACatty8GameState::HandleBallMotionChanged);
}

void ACatty8GameState::UnregisterBall(ABilliardBall* Ball)
{
	if (!Ball) { return; }
	Ball->OnMotionChanged.RemoveDynamic(this, &ACatty8GameState::HandleBallMotionChanged);
}

void ACatty8GameState::HandleBallMotionChanged(bool bNowMoving)
{
	if (!HasAuthority()) { return; }

	if (bNowMoving)
	{
		++BallsInMotion;
		if (!bShotInProgress)
		{
			SetShotInProgress(true);
		}
	}
	else
	{
		BallsInMotion = FMath::Max(0, BallsInMotion - 1);
		if (BallsInMotion == 0 && bShotInProgress)
		{
			SetShotInProgress(false);
			OnShotComplete.Broadcast();
			UE_LOG(LogCatty8Physics, Log, TEXT("Shot complete: all balls at rest."));
		}
	}
}

void ACatty8GameState::SetShotInProgress(bool bInProgress)
{
	if (bShotInProgress == bInProgress) { return; }
	bShotInProgress = bInProgress;
	OnShotInProgressChanged.Broadcast(bShotInProgress);
}

void ACatty8GameState::OnRep_BallsInMotion()
{
	// Reserved for client-side UI hookups.
}

void ACatty8GameState::OnRep_ShotInProgress()
{
	OnShotInProgressChanged.Broadcast(bShotInProgress);
}

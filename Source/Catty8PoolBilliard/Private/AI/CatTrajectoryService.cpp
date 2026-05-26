// Copyright Catty8 Pool Billiard.

#include "AI/CatTrajectoryService.h"
#include "Billiard/CueStick.h"
#include "Billiard/BilliardPhysicsLibrary.h"
#include "Catty8PoolBilliard.h"

void UCatTrajectoryService::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UE_LOG(LogCatty8AI, Log, TEXT("CatTrajectoryService initialized."));
}

void UCatTrajectoryService::Deinitialize()
{
	if (ACueStick* Stick = BoundCueStick.Get())
	{
		Stick->OnCueAimChanged.RemoveDynamic(this, &UCatTrajectoryService::HandleCueAimChanged);
	}
	Super::Deinitialize();
}

void UCatTrajectoryService::BindCueStick(ACueStick* InCueStick)
{
	if (ACueStick* Existing = BoundCueStick.Get())
	{
		Existing->OnCueAimChanged.RemoveDynamic(this, &UCatTrajectoryService::HandleCueAimChanged);
	}

	BoundCueStick = InCueStick;

	if (InCueStick)
	{
		InCueStick->OnCueAimChanged.AddDynamic(this, &UCatTrajectoryService::HandleCueAimChanged);
	}
}

void UCatTrajectoryService::HandleCueAimChanged(FVector AimDirection, float Power)
{
	const float Angle = FMath::Acos(FMath::Clamp(FVector::DotProduct(AimDirection.GetSafeNormal(), LastPath.InitialDirection.GetSafeNormal()), -1.f, 1.f));
	const bool bDirChanged = Angle > MinDirectionDeltaRad;
	const bool bPowerChanged = !FMath::IsNearlyEqual(Power, LastPath.Power, MinPowerDelta);
	if (!bDirChanged && !bPowerChanged) { return; }

	ACueStick* Stick = BoundCueStick.Get();
	if (!Stick) { return; }

	const FVector Start = Stick->GetActorLocation();
	const float Impulse = 60000.f * Power;

	LastPath.Points = UBilliardPhysicsLibrary::PredictCueBallPath(this, Start, AimDirection, Impulse);
	LastPath.StartLocation = Start;
	LastPath.InitialDirection = AimDirection;
	LastPath.Power = Power;
	LastPath.GeneratedAtServerTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0;

	OnTrajectoryChanged.Broadcast(LastPath);
}

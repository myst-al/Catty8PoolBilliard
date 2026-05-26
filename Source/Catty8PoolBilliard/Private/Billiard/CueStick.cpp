// Copyright Catty8 Pool Billiard.

#include "Billiard/CueStick.h"
#include "Billiard/BilliardBall.h"
#include "Billiard/BilliardPhysicsLibrary.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Core/Catty8AssetConfig.h"
#include "Catty8PoolBilliard.h"

ACueStick::ACueStick()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	SetReplicateMovement(true);

	CueRoot = CreateDefaultSubobject<USceneComponent>(TEXT("CueRoot"));
	SetRootComponent(CueRoot);

	StickMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StickMesh"));
	StickMesh->SetupAttachment(CueRoot);
	StickMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Prefer the imported cc0_cue_stick.glb. The glTF asset already has correct
	// proportions, so it just needs orienting + positioning behind the cue ball.
	// Fall back to a stretched engine cylinder if the import hasn't happened yet.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ImportedCueFinder(Catty8AssetPaths::CueStick);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderFinder(Catty8AssetPaths::FallbackCylinder);
	if (ImportedCueFinder.Succeeded())
	{
		StickMesh->SetStaticMesh(ImportedCueFinder.Object);
		// glTF typically authored along -X, butt-toward-origin. If your cue points
		// the wrong way after import, flip Yaw 180 here.
		StickMesh->SetRelativeRotation(FRotator(0.f, 0.f, 0.f));
		StickMesh->SetRelativeScale3D(FVector(1.0f));
		StickMesh->SetRelativeLocation(FVector(-60.f, 0.f, 4.f));
	}
	else if (CylinderFinder.Succeeded())
	{
		StickMesh->SetStaticMesh(CylinderFinder.Object);
		StickMesh->SetRelativeRotation(FRotator(90.f, 0.f, 0.f));
		StickMesh->SetRelativeScale3D(FVector(0.02f, 0.02f, 1.2f));
		StickMesh->SetRelativeLocation(FVector(-60.f, 0.f, 4.f));
	}

	TipSocket = CreateDefaultSubobject<USceneComponent>(TEXT("TipSocket"));
	TipSocket->SetupAttachment(StickMesh);
}

void ACueStick::SetTargetCueBall(ABilliardBall* InCueBall)
{
	TargetCueBall = InCueBall;
}

void ACueStick::SetAim(float NewYaw, float NewPitch, float NewPower)
{
	const float ClampedPower = FMath::Clamp(NewPower, 0.f, 1.f);

	const bool bChanged =
		!FMath::IsNearlyEqual(NewYaw, AimYaw, 1e-3f) ||
		!FMath::IsNearlyEqual(NewPitch, AimPitch, 1e-3f) ||
		!FMath::IsNearlyEqual(ClampedPower, Power, 1e-3f);

	AimYaw = NewYaw;
	AimPitch = NewPitch;
	Power = ClampedPower;

	if (bChanged)
	{
		OnCueAimChanged.Broadcast(GetAimDirection(), Power);
	}
}

FVector ACueStick::GetAimDirection() const
{
	return FRotator(FMath::RadiansToDegrees(AimPitch), FMath::RadiansToDegrees(AimYaw), 0.f).Vector();
}

void ACueStick::FireShot()
{
	if (!HasAuthority())
	{
		UE_LOG(LogCatty8Physics, Warning, TEXT("FireShot called on client; ignoring."));
		return;
	}

	ABilliardBall* CueBall = TargetCueBall.Get();
	if (!CueBall)
	{
		UE_LOG(LogCatty8Physics, Warning, TEXT("FireShot with no target cue ball."));
		return;
	}

	const FVector Impulse = UBilliardPhysicsLibrary::ComputeShotImpulse(GetAimDirection(), Power, MaxShotImpulse);
	CueBall->ApplyShotImpulse(Impulse);

	UE_LOG(LogCatty8Physics, Log, TEXT("Fired cue: dir=%s power=%.2f |impulse|=%.0f"),
		*GetAimDirection().ToCompactString(), Power, Impulse.Size());

	OnCueFired.Broadcast();
}

// Copyright Catty8 Pool Billiard.

#include "Billiard/BilliardBall.h"
#include "Components/StaticMeshComponent.h"
#include "PhysicsEngine/BodyInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"
#include "Core/Catty8AssetConfig.h"
#include "Catty8PoolBilliard.h"

ABilliardBall::ABilliardBall()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	SetReplicateMovement(true);

	BallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BallMesh"));
	SetRootComponent(BallMesh);

	BallMesh->SetMobility(EComponentMobility::Movable);
	BallMesh->SetSimulatePhysics(true);
	BallMesh->SetEnableGravity(true);
	BallMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	BallMesh->SetCollisionObjectType(ECC_PhysicsBody);
	BallMesh->SetCollisionResponseToAllChannels(ECR_Block);
	BallMesh->SetGenerateOverlapEvents(true);

	// Continuous collision detection is essential at billiard-ball velocities.
	BallMesh->BodyInstance.bUseCCD = true;
	BallMesh->BodyInstance.SleepFamily = ESleepFamily::Sensitive;

	// Prefer the imported 8ball.glb mesh if present in the Content Browser.
	// Fall back to the engine sphere primitive so the actor is renderable
	// even before the user finishes the editor import step.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ImportedBallFinder(Catty8AssetPaths::BilliardBall);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereFinder(Catty8AssetPaths::FallbackSphere);
	if (ImportedBallFinder.Succeeded())
	{
		BallMesh->SetStaticMesh(ImportedBallFinder.Object);
		// glTF balls are usually authored ~5 cm diameter; tune to match table scale.
		BallMesh->SetRelativeScale3D(FVector(1.0f));
	}
	else if (SphereFinder.Succeeded())
	{
		BallMesh->SetStaticMesh(SphereFinder.Object);
		BallMesh->SetRelativeScale3D(FVector(0.08f));
	}
}

void ABilliardBall::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	ConfigurePhysicsDefaults();
}

void ABilliardBall::BeginPlay()
{
	Super::BeginPlay();

	if (BallMesh)
	{
		BallMesh->OnComponentWake.AddDynamic(this, &ABilliardBall::HandleComponentWake);
		BallMesh->OnComponentSleep.AddDynamic(this, &ABilliardBall::HandleComponentSleep);
		BallMesh->OnComponentHit.AddDynamic(this, &ABilliardBall::HandleComponentHit);
	}

	// Tint per ball index — cue=white, 1-7 solids, 8=black, 9-15 stripes (same hue as 1-7).
	static const FLinearColor PoolPalette[8] = {
		FLinearColor(1.0f, 1.0f, 1.0f),     // 0 cue — white
		FLinearColor(1.0f, 0.85f, 0.10f),   // 1 yellow
		FLinearColor(0.05f, 0.20f, 0.75f),  // 2 blue
		FLinearColor(0.85f, 0.10f, 0.10f),  // 3 red
		FLinearColor(0.40f, 0.10f, 0.55f),  // 4 purple
		FLinearColor(1.0f, 0.45f, 0.05f),   // 5 orange
		FLinearColor(0.05f, 0.45f, 0.15f),  // 6 green
		FLinearColor(0.55f, 0.10f, 0.10f),  // 7 maroon
	};
	FLinearColor MyColor;
	if (BallIndex == 0)
	{
		MyColor = PoolPalette[0]; // white
	}
	else if (BallIndex == 8)
	{
		MyColor = FLinearColor(0.05f, 0.05f, 0.05f); // black 8-ball
	}
	else if (BallIndex >= 1 && BallIndex <= 7)
	{
		MyColor = PoolPalette[BallIndex]; // solid
	}
	else
	{
		// Stripes 9-15 — lighter tint of the matching solid (1->9, 2->10, ..., 7->15).
		const int32 SolidIndex = BallIndex - 8;
		FLinearColor Base = (SolidIndex >= 1 && SolidIndex <= 7) ? PoolPalette[SolidIndex] : FLinearColor::White;
		// Mix 60% base + 40% white for a "striped, mostly-white" feel since we can't paint a real stripe procedurally.
		MyColor = FMath::Lerp(Base, FLinearColor::White, 0.4f);
	}

	if (BallMesh)
	{
		BallMesh->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(MyColor.R, MyColor.G, MyColor.B));
		BallMesh->SetVectorParameterValueOnMaterials(TEXT("BaseColor"), FVector(MyColor.R, MyColor.G, MyColor.B));
	}
}

void ABilliardBall::EndPlay(const EEndPlayReason::Type Reason)
{
	if (BallMesh)
	{
		BallMesh->OnComponentWake.RemoveDynamic(this, &ABilliardBall::HandleComponentWake);
		BallMesh->OnComponentSleep.RemoveDynamic(this, &ABilliardBall::HandleComponentSleep);
	}
	Super::EndPlay(Reason);
}

void ABilliardBall::ConfigurePhysicsDefaults()
{
	if (!BallMesh)
	{
		return;
	}

	if (FBodyInstance* Body = BallMesh->GetBodyInstance())
	{
		// SleepFamily=Sensitive is set in the constructor; that drives Chaos's
		// per-body sleep thresholds without us needing to poke individual values
		// (the old PhysX-style SetSleepThresholds API was removed in UE 5.x Chaos).
		Body->bUseCCD = true;
	}
}

void ABilliardBall::ApplyShotImpulse(const FVector& Impulse, const FVector& OffsetFromCenter)
{
	if (!HasAuthority() || bIsPocketed || !BallMesh)
	{
		return;
	}

	FVector ClampedImpulse = Impulse;
	const float Magnitude = ClampedImpulse.Size();
	if (Magnitude > MaxIncomingImpulse)
	{
		ClampedImpulse *= (MaxIncomingImpulse / Magnitude);
		UE_LOG(LogCatty8Physics, Verbose, TEXT("Clamped impulse on %s: %.0f -> %.0f"), *GetName(), Magnitude, MaxIncomingImpulse);
	}

	if (OffsetFromCenter.IsNearlyZero())
	{
		BallMesh->AddImpulse(ClampedImpulse, NAME_None, /*bVelChange*/ false);
	}
	else
	{
		BallMesh->AddImpulseAtLocation(ClampedImpulse, GetActorLocation() + OffsetFromCenter);
	}
}

void ABilliardBall::Pocket()
{
	if (!HasAuthority() || bIsPocketed)
	{
		return;
	}

	if (PocketSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PocketSound, GetActorLocation());
	}

	bIsPocketed = true;

	if (BallMesh)
	{
		BallMesh->SetSimulatePhysics(false);
		BallMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);

	OnPocketed.Broadcast(this);
	UE_LOG(LogCatty8Physics, Log, TEXT("Ball %u pocketed."), BallIndex);
}

void ABilliardBall::RespotAt(const FVector& Location)
{
	if (!HasAuthority())
	{
		return;
	}

	bIsPocketed = false;
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);

	if (BallMesh)
	{
		BallMesh->SetSimulatePhysics(false);
		SetActorLocation(Location, /*bSweep*/ false, nullptr, ETeleportType::ResetPhysics);
		BallMesh->SetSimulatePhysics(true);
		BallMesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
		BallMesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
	}
}

EBallGroup ABilliardBall::GetBallGroup() const
{
	if (BallIndex == 0) return EBallGroup::Cue;
	if (BallIndex == 8) return EBallGroup::Eight;
	if (BallIndex >= 1 && BallIndex <= 7) return EBallGroup::Solid;
	return EBallGroup::Stripe;
}

bool ABilliardBall::IsAtRest() const
{
	if (!BallMesh) { return true; }
	return !BallMesh->RigidBodyIsAwake();
}

UPrimitiveComponent* ABilliardBall::GetBallPrimitive() const
{
	return BallMesh;
}

void ABilliardBall::HandleComponentWake(UPrimitiveComponent* WakingComponent, FName BoneName)
{
	OnMotionChanged.Broadcast(true);
}

void ABilliardBall::HandleComponentSleep(UPrimitiveComponent* SleepingComponent, FName BoneName)
{
	OnMotionChanged.Broadcast(false);
}

void ABilliardBall::HandleComponentHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (NormalImpulse.IsNearlyZero()) { return; }

	ABilliardBall* OtherBall = Cast<ABilliardBall>(OtherActor);

	// Pick which cue based on what we hit — another billiard ball or anything else.
	USoundBase* CueToPlay = OtherBall ? BallCollideSound : CueHitSound;
	if (CueToPlay)
	{
		const float Volume = FMath::Clamp(NormalImpulse.Size() / 5000.f, 0.05f, 1.5f);
		UGameplayStatics::PlaySoundAtLocation(this, CueToPlay, GetActorLocation(), Volume);
	}

	// If we ARE the cue ball, and this is our first contact with another ball this shot,
	// fire OnCueFirstContact so GameMode can apply the wrong-group-first foul rule.
	if (IsCueBall() && OtherBall && !bFiredCueFirstContact)
	{
		bFiredCueFirstContact = true;
		OnCueFirstContact.Broadcast(this, OtherBall);
	}
}

// Copyright Catty8 Pool Billiard.

#include "Core/PoolViewPawn.h"
#include "Components/SceneComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Pet/PettingComponent.h"
#include "Lobby/DrunkComponent.h"
#include "Lobby/LobbyPawn.h"
#include "Billiard/BilliardBall.h"
#include "Billiard/CueStick.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "EngineUtils.h"
#include "Catty8PoolBilliard.h"

APoolViewPawn::APoolViewPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	RootSceneComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComp"));
	SetRootComponent(RootSceneComp);

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootSceneComp);
	SpringArm->TargetArmLength = 350.f;            // ~3.5 m above the table center
	SpringArm->SetRelativeRotation(FRotator(-75.f, 0.f, 0.f)); // angled overhead
	SpringArm->bDoCollisionTest = false;
	SpringArm->bEnableCameraLag = false;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;

	PettingComp = CreateDefaultSubobject<UPettingComponent>(TEXT("PettingComp"));
}

void APoolViewPawn::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		PC->bShowMouseCursor = true;
		PC->bEnableClickEvents = true;
		PC->bEnableMouseOverEvents = true;
		FInputModeGameAndUI Mode;
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		Mode.SetHideCursorDuringCapture(false);
		PC->SetInputMode(Mode);
	}
}

void APoolViewPawn::SetCueBallAndStick(ABilliardBall* InCueBall, ACueStick* InStick)
{
	CueBall = InCueBall;
	CueStick = InStick;

	if (ACueStick* Stick = CueStick.Get())
	{
		Stick->SetTargetCueBall(InCueBall);
	}

	// Position camera over the cue ball / table center.
	if (InCueBall)
	{
		SetActorLocation(InCueBall->GetActorLocation());
	}
}

void APoolViewPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UpdateAimFromMouse();

	if (bChargingPower)
	{
		CurrentPower = FMath::Clamp(CurrentPower + DeltaSeconds * PowerChargeRate, 0.f, 1.f);
		if (ACueStick* Stick = CueStick.Get())
		{
			const FVector AimDir = Stick->GetAimDirection();
			const FRotator R = AimDir.Rotation();
			Stick->SetAim(FMath::DegreesToRadians(R.Yaw), FMath::DegreesToRadians(R.Pitch), CurrentPower);
		}
	}

	// Drunk-driven post-process on the pool camera too (read from lobby pawn).
	if (!Camera) { return; }
	float Frac = 0.f;
	for (TActorIterator<ALobbyPawn> It(GetWorld()); It; ++It)
	{
		if (UDrunkComponent* DC = (*It)->GetDrunkComponent())
		{
			Frac = DC->GetDrunkFraction01();
		}
		break;
	}
	FPostProcessSettings& PP = Camera->PostProcessSettings;
	PP.bOverride_SceneFringeIntensity = true;
	PP.SceneFringeIntensity = Frac * 3.5f;
	PP.bOverride_VignetteIntensity = true;
	PP.VignetteIntensity = FMath::Lerp(0.3f, 1.0f, Frac);
}

bool APoolViewPawn::TraceMouseToTablePlane(FVector& OutHitOnPlane) const
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) { return false; }

	FVector WorldOrigin, WorldDir;
	if (!PC->DeprojectMousePositionToWorld(WorldOrigin, WorldDir)) { return false; }

	if (FMath::IsNearlyZero(WorldDir.Z)) { return false; }
	const float T = (TablePlaneZ - WorldOrigin.Z) / WorldDir.Z;
	if (T < 0.f) { return false; }

	OutHitOnPlane = WorldOrigin + WorldDir * T;
	return true;
}

void APoolViewPawn::UpdateAimFromMouse()
{
	ABilliardBall* Ball = CueBall.Get();
	ACueStick* Stick = CueStick.Get();
	if (!Ball || !Stick) { return; }

	FVector Hit;
	if (!TraceMouseToTablePlane(Hit)) { return; }

	const FVector BallPos = Ball->GetActorLocation();
	FVector AimDir = (Hit - BallPos).GetSafeNormal2D();
	if (AimDir.IsNearlyZero()) { return; }

	// --- Drunk wobble: read the lobby pawn's DrunkComponent (if it exists) and
	// rotate the aim direction by a noisy random yaw scaled by drunkness.
	float DrunkLevel = 0.f;
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		// Find the lobby pawn — it owns the persistent UDrunkComponent.
		for (TActorIterator<ALobbyPawn> It(GetWorld()); It; ++It)
		{
			if (UDrunkComponent* DC = (*It)->GetDrunkComponent())
			{
				DrunkLevel = DC->GetDrunkLevel();
			}
			break;
		}
	}
	if (DrunkLevel > 1.f)
	{
		const float Frac = DrunkLevel * 0.01f;
		// Up to ±15° wobble at fully wasted, ±3° at tipsy.
		const float MaxWobbleDeg = FMath::Lerp(0.f, 15.f, Frac);
		// Time-varying sine + noise so the wobble feels alive, not random per-frame.
		const double T = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0;
		const float Wobble = MaxWobbleDeg * FMath::Sin(T * 1.7f) + FMath::FRandRange(-MaxWobbleDeg, MaxWobbleDeg) * 0.3f;
		AimDir = AimDir.RotateAngleAxis(Wobble, FVector::UpVector);
	}

	const FRotator AimRot = AimDir.Rotation();
	Stick->SetActorLocation(BallPos);
	Stick->SetActorRotation(AimRot);
	Stick->SetAim(FMath::DegreesToRadians(AimRot.Yaw), 0.f, CurrentPower);
}

void APoolViewPawn::OnFirePressed()
{
	bChargingPower = true;
	CurrentPower = 0.f;
}

void APoolViewPawn::OnFireReleased()
{
	bChargingPower = false;

	if (ACueStick* Stick = CueStick.Get())
	{
		Stick->FireShot();
		UE_LOG(LogCatty8, Log, TEXT("Cue fired at power %.2f"), CurrentPower);
	}
	CurrentPower = 0.f;
}

void APoolViewPawn::OnResetCuePressed()
{
	if (ABilliardBall* Ball = CueBall.Get())
	{
		// Bring the cue ball back to the camera's current target location with zero velocity.
		Ball->RespotAt(GetActorLocation() + FVector(-80.f, 0.f, 5.f));
	}
}

void APoolViewPawn::OnPetPressed()
{
	bPettingHeld = true;
	if (PettingComp) { PettingComp->StartPetting(); }
}

void APoolViewPawn::OnPetReleased()
{
	bPettingHeld = false;
	if (PettingComp) { PettingComp->StopPetting(); }
}

void APoolViewPawn::SetupPlayerInputComponent(UInputComponent* InComponent)
{
	Super::SetupPlayerInputComponent(InComponent);
	if (!InComponent) { return; }

	// Legacy bindings — UE 5.x still supports these alongside Enhanced Input.
	InComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &APoolViewPawn::OnFirePressed);
	InComponent->BindAction(TEXT("Fire"), IE_Released, this, &APoolViewPawn::OnFireReleased);
	InComponent->BindAction(TEXT("ResetCue"), IE_Pressed, this, &APoolViewPawn::OnResetCuePressed);
	InComponent->BindAction(TEXT("Pet"), IE_Pressed, this, &APoolViewPawn::OnPetPressed);
	InComponent->BindAction(TEXT("Pet"), IE_Released, this, &APoolViewPawn::OnPetReleased);
}

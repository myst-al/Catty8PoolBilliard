// Copyright Catty8 Pool Billiard.

#include "Lobby/LobbyPawn.h"
#include "Lobby/DrunkComponent.h"
#include "Lobby/InteractionComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstance.h"
#include "Engine/SkeletalMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "Catty8PoolBilliard.h"

ALobbyPawn::ALobbyPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->InitCapsuleSize(34.f, 88.f);
	}
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->bOrientRotationToMovement = true;
		Move->RotationRate = FRotator(0.f, 540.f, 0.f);
		Move->MaxWalkSpeed = 320.f;
		Move->BrakingDecelerationWalking = 2000.f;
		Move->JumpZVelocity = 420.f;
		Move->AirControl = 0.35f;
	}

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 350.f;
	SpringArm->SetRelativeRotation(FRotator(-20.f, 0.f, 0.f));
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->bEnableCameraLag = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);

	Drunk = CreateDefaultSubobject<UDrunkComponent>(TEXT("Drunk"));
	Interaction = CreateDefaultSubobject<UInteractionComponent>(TEXT("Interaction"));

	// Try to load the ThirdPerson template's mannequin + AnimBP. If missing, the capsule
	// will still walk correctly; we just don't have visible legs.
	USkeletalMeshComponent* MeshComp = GetMesh();
	if (MeshComp)
	{
		MeshComp->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
		MeshComp->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));

		static ConstructorHelpers::FObjectFinder<USkeletalMesh> MannyMeshFinder(
			TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny.SKM_Manny"));
		if (MannyMeshFinder.Succeeded())
		{
			MeshComp->SetSkeletalMesh(MannyMeshFinder.Object);
		}
		static ConstructorHelpers::FClassFinder<UAnimInstance> AnimBPFinder(
			TEXT("/Game/Characters/Mannequins/Animations/ABP_Manny"));
		if (AnimBPFinder.Succeeded())
		{
			MeshComp->SetAnimInstanceClass(AnimBPFinder.Class);
		}
	}
}

void ALobbyPawn::BeginPlay()
{
	Super::BeginPlay();
}

void ALobbyPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Modulate camera post-process by drunk level — chromatic aberration + vignette
	// + slight saturation drop the drunker we get.
	if (!Camera || !Drunk) { return; }
	const float Frac = Drunk->GetDrunkFraction01();

	FPostProcessSettings& PP = Camera->PostProcessSettings;
	PP.bOverride_SceneFringeIntensity = true;
	PP.SceneFringeIntensity = Frac * 4.f; // 0..4
	PP.bOverride_VignetteIntensity = true;
	PP.VignetteIntensity = FMath::Lerp(0.4f, 1.0f, Frac);
	PP.bOverride_MotionBlurAmount = true;
	PP.MotionBlurAmount = FMath::Lerp(0.5f, 1.0f, Frac);
	PP.bOverride_ColorSaturation = true;
	PP.ColorSaturation = FVector4(FMath::Lerp(1.f, 0.7f, Frac), FMath::Lerp(1.f, 0.7f, Frac), FMath::Lerp(1.f, 0.7f, Frac), 1.f);

	// Slight camera roll wobble when wasted (>75%).
	if (Drunk->IsWasted())
	{
		const double T = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0;
		const float Roll = FMath::Sin(T * 1.2f) * 3.0f;
		Camera->SetRelativeRotation(FRotator(0.f, 0.f, Roll));
	}
	else if (Drunk->IsTipsy())
	{
		const double T = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0;
		const float Roll = FMath::Sin(T * 0.8f) * 1.2f;
		Camera->SetRelativeRotation(FRotator(0.f, 0.f, Roll));
	}
	else
	{
		Camera->SetRelativeRotation(FRotator::ZeroRotator);
	}
}

void ALobbyPawn::SetupPlayerInputComponent(UInputComponent* InComponent)
{
	Super::SetupPlayerInputComponent(InComponent);
	if (!InComponent) { return; }

	InComponent->BindAxis(TEXT("MoveForward"), this, &ALobbyPawn::MoveForward);
	InComponent->BindAxis(TEXT("MoveRight"),   this, &ALobbyPawn::MoveRight);
	InComponent->BindAxis(TEXT("LookYaw"),     this, &ALobbyPawn::LookYaw);
	InComponent->BindAxis(TEXT("LookPitch"),   this, &ALobbyPawn::LookPitch);
	InComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &ALobbyPawn::OnInteractPressed);
}

void ALobbyPawn::MoveForward(float Axis)
{
	if (!FMath::IsNearlyZero(Axis) && Controller)
	{
		const FRotator YawOnly(0.f, Controller->GetControlRotation().Yaw, 0.f);
		AddMovementInput(FRotationMatrix(YawOnly).GetUnitAxis(EAxis::X), Axis);
	}
}

void ALobbyPawn::MoveRight(float Axis)
{
	if (!FMath::IsNearlyZero(Axis) && Controller)
	{
		const FRotator YawOnly(0.f, Controller->GetControlRotation().Yaw, 0.f);
		AddMovementInput(FRotationMatrix(YawOnly).GetUnitAxis(EAxis::Y), Axis);
	}
}

void ALobbyPawn::LookYaw(float Axis)   { AddControllerYawInput(Axis); }
void ALobbyPawn::LookPitch(float Axis) { AddControllerPitchInput(Axis); }

void ALobbyPawn::OnInteractPressed()
{
	if (Interaction) { Interaction->TryInteract(); }
}

// Copyright Catty8 Pool Billiard.

#include "Core/Catty8PlayerPawn.h"
#include "Core/Catty8PlayerController.h"
#include "Billiard/CueStick.h"
#include "Pet/PettingComponent.h"
#include "EnhancedInputComponent.h"
#include "Catty8PoolBilliard.h"

ACatty8PlayerPawn::ACatty8PlayerPawn()
{
	PrimaryActorTick.bCanEverTick = false;

	PettingComp = CreateDefaultSubobject<UPettingComponent>(TEXT("PettingComp"));
}

void ACatty8PlayerPawn::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void ACatty8PlayerPawn::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority() && CueStickClass.IsValid())
	{
		FActorSpawnParameters Params;
		Params.Owner = this;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		UClass* ResolvedClass = CueStickClass.LoadSynchronous();
		if (ACueStick* Stick = GetWorld()->SpawnActor<ACueStick>(ResolvedClass, GetActorLocation(), GetActorRotation(), Params))
		{
			Stick->AttachToActor(this, FAttachmentTransformRules::KeepRelativeTransform);
			CueStick = Stick;
		}
	}
}

void ACatty8PlayerPawn::SetAimDisabled(bool bDisabled)
{
	bAimDisabled = bDisabled;
}

void ACatty8PlayerPawn::SetupPlayerInputComponent(UInputComponent* InComponent)
{
	Super::SetupPlayerInputComponent(InComponent);

	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InComponent);
	if (!EIC)
	{
		UE_LOG(LogCatty8, Warning, TEXT("Enhanced InputComponent not attached; check project settings."));
		return;
	}

	ACatty8PlayerController* PC = Cast<ACatty8PlayerController>(GetController());
	if (!PC) { return; }

	if (UInputAction* Aim = PC->IA_Aim.LoadSynchronous())
	{
		EIC->BindAction(Aim, ETriggerEvent::Triggered, this, &ACatty8PlayerPawn::OnAimInput);
	}
	if (UInputAction* Power = PC->IA_Power.LoadSynchronous())
	{
		EIC->BindAction(Power, ETriggerEvent::Triggered, this, &ACatty8PlayerPawn::OnPowerInput);
	}
	if (UInputAction* Fire = PC->IA_Fire.LoadSynchronous())
	{
		EIC->BindAction(Fire, ETriggerEvent::Started, this, &ACatty8PlayerPawn::OnFireInput);
	}
	if (UInputAction* Pet = PC->IA_Pet.LoadSynchronous())
	{
		EIC->BindAction(Pet, ETriggerEvent::Started, this, &ACatty8PlayerPawn::OnPetPressed);
		EIC->BindAction(Pet, ETriggerEvent::Completed, this, &ACatty8PlayerPawn::OnPetReleased);
	}
}

void ACatty8PlayerPawn::OnAimInput(const FInputActionValue& Value)
{
	if (bAimDisabled || !CueStick.IsValid()) { return; }
	const FVector2D Axis = Value.Get<FVector2D>();
	// TODO: convert raw input to cumulative Yaw/Pitch; current call only forwards delta.
	CueStick->SetAim(Axis.X, Axis.Y, CueStick->GetPower());
}

void ACatty8PlayerPawn::OnPowerInput(const FInputActionValue& Value)
{
	if (bAimDisabled || !CueStick.IsValid()) { return; }
	const float Power = FMath::Clamp(Value.Get<float>(), 0.f, 1.f);
	CueStick->SetAim(0.f, 0.f, Power); // TODO: keep existing Yaw/Pitch when updating power only.
}

void ACatty8PlayerPawn::OnFireInput(const FInputActionValue& /*Value*/)
{
	if (bAimDisabled || !CueStick.IsValid()) { return; }
	CueStick->FireShot();
}

void ACatty8PlayerPawn::OnPetPressed(const FInputActionValue& /*Value*/)
{
	if (PettingComp) { PettingComp->StartPetting(); }
}

void ACatty8PlayerPawn::OnPetReleased(const FInputActionValue& /*Value*/)
{
	if (PettingComp) { PettingComp->StopPetting(); }
}

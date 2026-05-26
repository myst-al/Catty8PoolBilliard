// Copyright Catty8 Pool Billiard.

#include "Env/TimeOfDayController.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "EngineUtils.h"
#include "Catty8PoolBilliard.h"

ATimeOfDayController::ATimeOfDayController()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ATimeOfDayController::BeginPlay()
{
	Super::BeginPlay();
	Apply();
}

void ATimeOfDayController::SetTimeOfDay(ETimeOfDay NewTime)
{
	CurrentTime = NewTime;
	Apply();
}

void ATimeOfDayController::CycleNext()
{
	const ETimeOfDay Next = (CurrentTime == ETimeOfDay::LateNight)
		? ETimeOfDay::Day
		: static_cast<ETimeOfDay>(static_cast<uint8>(CurrentTime) + 1);
	SetTimeOfDay(Next);
}

void ATimeOfDayController::Apply()
{
	struct FProfile
	{
		float Intensity = 1.5f;
		FLinearColor Color = FLinearColor::White;
		FRotator SunRot = FRotator(-30.f, 200.f, 0.f);
	};
	FProfile P; // defaults to Night-ish if enum is unexpected
	switch (CurrentTime)
	{
		case ETimeOfDay::Day:       P = { 8.0f, FLinearColor(1.0f, 0.95f, 0.85f, 1.f), FRotator(-60.f, 30.f, 0.f) }; break;
		case ETimeOfDay::Dusk:      P = { 4.0f, FLinearColor(1.0f, 0.55f, 0.30f, 1.f), FRotator(-15.f, 90.f, 0.f) }; break;
		case ETimeOfDay::Night:     P = { 1.5f, FLinearColor(0.35f, 0.45f, 0.75f, 1.f), FRotator(-30.f, 200.f, 0.f) }; break;
		case ETimeOfDay::LateNight: P = { 0.5f, FLinearColor(0.25f, 0.30f, 0.55f, 1.f), FRotator(-45.f, 240.f, 0.f) }; break;
		default: break;
	}

	for (TActorIterator<ADirectionalLight> It(GetWorld()); It; ++It)
	{
		ADirectionalLight* Sun = *It;
		if (!Sun) { continue; }
		if (UDirectionalLightComponent* Comp = Cast<UDirectionalLightComponent>(Sun->GetLightComponent()))
		{
			Comp->SetIntensity(P.Intensity);
			Comp->SetLightColor(P.Color);
		}
		Sun->SetActorRotation(P.SunRot);
	}

	UE_LOG(LogCatty8, Log, TEXT("Time of Day set: %d"), (int32)CurrentTime);
}

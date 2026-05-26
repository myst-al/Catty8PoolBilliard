// Copyright Catty8 Pool Billiard.

#include "Pet/CatCalmComponent.h"
#include "Data/CatDifficultyProfile.h"
#include "Core/Catty8GameInstance.h"
#include "AI/CatPawn.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"
#include "Catty8PoolBilliard.h"

namespace
{
	constexpr float kCalmMin = 0.f;
	constexpr float kCalmMax = 100.f;
	constexpr float kPettingTickRate = 0.1f;   // 10 Hz for petting updates
	constexpr float kDecayTickRate = 0.25f;    // 4 Hz for decay
}

UCatCalmComponent::UCatCalmComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UCatCalmComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* Owner = GetOwner();
	if (Owner && Owner->HasAuthority())
	{
		// Start decay ticker on a timer rather than every frame.
		Owner->GetWorldTimerManager().SetTimer(
			DecayTickHandle,
			FTimerDelegate::CreateWeakLambda(this, [this]()
			{
				TickPettingDecay(kDecayTickRate);
			}),
			kDecayTickRate,
			/*bLoop*/ true);
	}
}

void UCatCalmComponent::EndPlay(const EEndPlayReason::Type Reason)
{
	if (AActor* Owner = GetOwner())
	{
		Owner->GetWorldTimerManager().ClearTimer(OverPetTimerHandle);
		Owner->GetWorldTimerManager().ClearTimer(PettingTickHandle);
		Owner->GetWorldTimerManager().ClearTimer(DecayTickHandle);
	}
	Super::EndPlay(Reason);
}

void UCatCalmComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UCatCalmComponent, CalmMeter);
}

void UCatCalmComponent::AddCalm(float DeltaAmount)
{
	AActor* Owner = GetOwner();
	if (!Owner || !Owner->HasAuthority()) { return; }

	const float Previous = CalmMeter;
	CalmMeter = FMath::Clamp(CalmMeter + DeltaAmount, kCalmMin, kCalmMax);

	if (!FMath::IsNearlyEqual(Previous, CalmMeter, 0.01f))
	{
		OnCalmMeterChanged.Broadcast(CalmMeter);
	}

	if (CalmMeter >= kCalmMax && bIsBeingPetted && !OverPetTimerHandle.IsValid())
	{
		StartOverPetTimer();
	}
}

void UCatCalmComponent::ApplyShotPenalty()
{
	AActor* Owner = GetOwner();
	if (!Owner || !Owner->HasAuthority()) { return; }
	if (CalmMeter >= 75.f) { return; } // Shooting only penalises when meter is below 75% (per brief).

	const float PenaltyFraction = DifficultyProfile ? DifficultyProfile->ShotCalmPenalty : 0.25f;
	AddCalm(-kCalmMax * PenaltyFraction);
	UE_LOG(LogCatty8Pet, Log, TEXT("Shot penalty applied: %.0f%%"), PenaltyFraction * 100.f);
}

void UCatCalmComponent::StartPettingTick()
{
	AActor* Owner = GetOwner();
	if (!Owner || !Owner->HasAuthority()) { return; }
	if (IsRefusingPetting())
	{
		UE_LOG(LogCatty8Pet, Verbose, TEXT("Cat refuses petting (cooldown active)."));
		return;
	}

	// Increment lifetime "cats pet" stat (only count first pet of a session per cat).
	if (!bIsBeingPetted)
	{
		if (UWorld* W = Owner->GetWorld())
		{
			if (UCatty8GameInstance* GI = Cast<UCatty8GameInstance>(W->GetGameInstance()))
			{
				GI->TotalCatsPet++;
				GI->ProgressChallenge(EDailyChallengeType::PetNCats, 1);
				// Per-cat tracking if the owner exposes an identifier.
				if (ACatPawn* CatOwner = Cast<ACatPawn>(Owner))
				{
					GI->RegisterCatPet(CatOwner->GetCatIdentifier());
				}
				// CatWhisperer: 10+ lifetime pets.
				if (GI->TotalCatsPet >= 10)
				{
					GI->TryUnlockAchievement(EAchievementId::CatWhisperer);
				}
				// CatCollector: encountered all 5 cats (across lifetime).
				if (GI->GetEncounteredCats().Num() >= 5)
				{
					GI->TryUnlockAchievement(EAchievementId::CatCollector);
				}
			}
		}
	}

	bIsBeingPetted = true;
	Owner->GetWorldTimerManager().SetTimer(
		PettingTickHandle,
		FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			const float Multiplier = DifficultyProfile ? DifficultyProfile->PettingMultiplier : 8.f;
			AddCalm(Multiplier * kPettingTickRate);
		}),
		kPettingTickRate,
		/*bLoop*/ true);
}

void UCatCalmComponent::StopPettingTick()
{
	AActor* Owner = GetOwner();
	if (!Owner) { return; }

	bIsBeingPetted = false;
	Owner->GetWorldTimerManager().ClearTimer(PettingTickHandle);
	ClearOverPetTimer();
}

void UCatCalmComponent::TickPettingDecay(float DeltaTime)
{
	if (bIsBeingPetted) { return; }
	if (CalmMeter <= kCalmMin) { return; }

	const float Rate = DifficultyProfile ? DifficultyProfile->CalmDecayRate : 4.f;
	AddCalm(-Rate * DeltaTime);
}

void UCatCalmComponent::StartOverPetTimer()
{
	AActor* Owner = GetOwner();
	if (!Owner) { return; }
	Owner->GetWorldTimerManager().SetTimer(
		OverPetTimerHandle, this, &UCatCalmComponent::HandleOverPetTimerExpired,
		OverPetGraceSeconds, /*bLoop*/ false);
}

void UCatCalmComponent::ClearOverPetTimer()
{
	AActor* Owner = GetOwner();
	if (!Owner) { return; }
	Owner->GetWorldTimerManager().ClearTimer(OverPetTimerHandle);
}

void UCatCalmComponent::HandleOverPetTimerExpired()
{
	if (bIsBeingPetted && CalmMeter >= kCalmMax)
	{
		TriggerAggressive();
	}
}

void UCatCalmComponent::TriggerAggressive()
{
	CalmMeter = PostAggressiveResetValue;
	bIsBeingPetted = false;
	World_RefusalUntilSeconds = GetOwnerServerTime() + AggressiveRefusalCooldown;
	OnAggressive.Broadcast();
	OnCalmMeterChanged.Broadcast(CalmMeter);
	UE_LOG(LogCatty8Pet, Log, TEXT("Cat aggressive! Reset to %.0f; refusing pets for %.1fs."),
		PostAggressiveResetValue, AggressiveRefusalCooldown);
}

double UCatCalmComponent::GetOwnerServerTime() const
{
	const UWorld* W = GetWorld();
	return W ? W->GetTimeSeconds() : 0.0;
}

void UCatCalmComponent::OnRep_CalmMeter()
{
	OnCalmMeterChanged.Broadcast(CalmMeter);
}

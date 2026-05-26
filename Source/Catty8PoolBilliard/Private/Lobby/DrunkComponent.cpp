// Copyright Catty8 Pool Billiard.

#include "Lobby/DrunkComponent.h"
#include "Catty8PoolBilliard.h"

UDrunkComponent::UDrunkComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.2f; // 5 Hz is plenty for decay
}

void UDrunkComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UDrunkComponent::EndPlay(const EEndPlayReason::Type Reason)
{
	Super::EndPlay(Reason);
}

void UDrunkComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (DrunkLevel <= 0.f) { return; }
	AddDrunkDelta(-DrunkDecayPerSecond * DeltaTime);
}

void UDrunkComponent::AddDrunkDelta(float Delta)
{
	const float Previous = DrunkLevel;
	DrunkLevel = FMath::Clamp(DrunkLevel + Delta, 0.f, 100.f);

	if (!FMath::IsNearlyEqual(Previous, DrunkLevel, 0.01f))
	{
		OnDrunkLevelChanged.Broadcast(DrunkLevel);
	}
}

// Copyright Catty8 Pool Billiard.

#include "Pet/PettingComponent.h"
#include "Pet/Pettable.h"
#include "Pet/CatCalmComponent.h"
#include "GameFramework/Pawn.h"
#include "EngineUtils.h"
#include "Catty8PoolBilliard.h"

UPettingComponent::UPettingComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UPettingComponent::StartPetting()
{
	AActor* Target = FindNearestPettable();
	if (!Target)
	{
		UE_LOG(LogCatty8Pet, Verbose, TEXT("No pettable in range."));
		return;
	}

	APawn* Petter = Cast<APawn>(GetOwner());
	if (Petter && Target->Implements<UPettable>())
	{
		if (!IPettable::Execute_CanBePetBy(Target, Petter))
		{
			return;
		}
	}

	CurrentTarget = Target;
	bIsPetting = true;
	OnPettingTargetChanged.Broadcast(Target);
	ServerStartPetting(Target);
}

void UPettingComponent::StopPetting()
{
	if (!bIsPetting) { return; }
	bIsPetting = false;
	OnPettingTargetChanged.Broadcast(nullptr);
	ServerStopPetting();
	CurrentTarget = nullptr;
}

AActor* UPettingComponent::FindNearestPettable() const
{
	AActor* Owner = GetOwner();
	if (!Owner) { return nullptr; }

	const FVector Origin = Owner->GetActorLocation();
	const float RadiusSq = InteractionRadius * InteractionRadius;

	AActor* Best = nullptr;
	float BestDistSq = RadiusSq;

	for (TActorIterator<AActor> It(Owner->GetWorld()); It; ++It)
	{
		AActor* Candidate = *It;
		if (!Candidate || Candidate == Owner) { continue; }
		if (!Candidate->Implements<UPettable>()) { continue; }

		const float DistSq = FVector::DistSquared(Origin, Candidate->GetActorLocation());
		if (DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			Best = Candidate;
		}
	}
	return Best;
}

void UPettingComponent::ServerStartPetting_Implementation(AActor* Target)
{
	if (!Target) { return; }

	UCatCalmComponent* Calm = Target->FindComponentByClass<UCatCalmComponent>();
	if (Calm)
	{
		Calm->StartPettingTick();
	}
}

void UPettingComponent::ServerStopPetting_Implementation()
{
	AActor* Target = CurrentTarget.Get();
	if (!Target) { return; }

	if (UCatCalmComponent* Calm = Target->FindComponentByClass<UCatCalmComponent>())
	{
		Calm->StopPettingTick();
	}
}

// Copyright Catty8 Pool Billiard.

#include "Lobby/InteractionComponent.h"
#include "Lobby/Interactable.h"
#include "GameFramework/Pawn.h"
#include "Camera/CameraComponent.h"
#include "EngineUtils.h"
#include "Catty8PoolBilliard.h"

UInteractionComponent::UInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.1f; // 10 Hz — plenty for hover detection
}

void UInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	UpdateFocusedActor();
}

void UInteractionComponent::UpdateFocusedActor()
{
	AActor* Owner = GetOwner();
	if (!Owner) { return; }

	// Origin: prefer camera if present, otherwise actor location.
	FVector Origin = Owner->GetActorLocation();
	FVector Direction = Owner->GetActorForwardVector();
	if (UCameraComponent* Cam = Owner->FindComponentByClass<UCameraComponent>())
	{
		Origin = Cam->GetComponentLocation();
		Direction = Cam->GetForwardVector();
	}

	// Cheap radial check first: find nearest IInteractable within MaxInteractDistance.
	AActor* Best = nullptr;
	float BestDistSq = MaxInteractDistance * MaxInteractDistance;

	for (TActorIterator<AActor> It(Owner->GetWorld()); It; ++It)
	{
		AActor* Candidate = *It;
		if (!Candidate || Candidate == Owner) { continue; }
		if (!Candidate->Implements<UInteractable>()) { continue; }

		const float DistSq = FVector::DistSquared(Origin, Candidate->GetActorLocation());
		if (DistSq < BestDistSq)
		{
			// Prefer things roughly in front of the player.
			const FVector ToActor = (Candidate->GetActorLocation() - Origin).GetSafeNormal();
			const float Dot = FVector::DotProduct(ToActor, Direction);
			if (Dot > 0.f)
			{
				BestDistSq = DistSq;
				Best = Candidate;
			}
		}
	}

	if (FocusedActor.Get() != Best)
	{
		FocusedActor = Best;
		OnFocusedActorChanged.Broadcast(Best);
	}
}

bool UInteractionComponent::TryInteract()
{
	AActor* Target = FocusedActor.Get();
	if (!Target) { return false; }
	if (!Target->Implements<UInteractable>()) { return false; }

	APawn* Pawn = Cast<APawn>(GetOwner());
	if (!IInteractable::Execute_CanInteract(Target, Pawn)) { return false; }

	IInteractable::Execute_OnInteract(Target, Pawn);
	UE_LOG(LogCatty8, Log, TEXT("Interact: %s"), *Target->GetName());
	return true;
}

FText UInteractionComponent::GetCurrentPrompt() const
{
	AActor* Target = FocusedActor.Get();
	if (!Target || !Target->Implements<UInteractable>()) { return FText::GetEmpty(); }
	return IInteractable::Execute_GetInteractPrompt(Target);
}

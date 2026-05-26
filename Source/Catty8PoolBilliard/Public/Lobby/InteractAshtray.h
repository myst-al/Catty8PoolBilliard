// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Lobby/Interactable.h"
#include "InteractAshtray.generated.h"

class UStaticMeshComponent;

/**
 * Smoking adds a small drunk-level bump (lightheaded effect) plus a "cool" stat increment.
 * Each puff is cheaper than a drink but stacks if you mash E.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API AInteractAshtray : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	AInteractAshtray();

	virtual FText GetInteractPrompt_Implementation() const override
	{
		return FText::FromString(TEXT("[E] Smoke a cigarette"));
	}
	virtual bool CanInteract_Implementation(const APawn* Interactor) const override { return true; }
	virtual void OnInteract_Implementation(APawn* Interactor) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Marker;
};

// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Lobby/Interactable.h"
#include "Core/GamePhaseTypes.h"
#include "InteractBarCounter.generated.h"

class UStaticMeshComponent;
class USphereComponent;
class UDrunkComponent;

/**
 * Place this near the bar counter. Pressing Interact cycles through drinks
 * (Beer → Whiskey → Coffee → Water) and applies the corresponding drunk delta.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API AInteractBarCounter : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	AInteractBarCounter();

	virtual FText GetInteractPrompt_Implementation() const override;
	virtual bool CanInteract_Implementation(const APawn* Interactor) const override { return true; }
	virtual void OnInteract_Implementation(APawn* Interactor) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Marker;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|Bar")
	EDrinkType NextDrink = EDrinkType::Beer;

	float DrunkDeltaFor(EDrinkType Drink) const;
	FString DrinkLabel(EDrinkType Drink) const;
};

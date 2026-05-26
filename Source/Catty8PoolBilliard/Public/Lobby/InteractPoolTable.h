// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Lobby/Interactable.h"
#include "InteractPoolTable.generated.h"

class UStaticMeshComponent;

/**
 * Interactable that, when triggered by the player, asks the GameMode to
 * switch from Lobby mode to Pool Match mode (possess PoolViewPawn).
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API AInteractPoolTable : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	AInteractPoolTable();

	virtual FText GetInteractPrompt_Implementation() const override
	{
		return FText::FromString(TEXT("[E] Play Pool"));
	}
	virtual bool CanInteract_Implementation(const APawn* Interactor) const override { return true; }
	virtual void OnInteract_Implementation(APawn* Interactor) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Marker;
};

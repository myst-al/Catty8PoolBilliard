// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"

UINTERFACE(BlueprintType)
class CATTY8POOLBILLIARD_API UInteractable : public UInterface
{
	GENERATED_BODY()
};

/**
 * Anything in the world that the lobby player can interact with (press E near it).
 * Bar counter, pool table approach, ashtray, jukebox, etc. all implement this.
 */
class CATTY8POOLBILLIARD_API IInteractable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, Category = "Catty8|Interaction")
	FText GetInteractPrompt() const;
	virtual FText GetInteractPrompt_Implementation() const { return FText::FromString(TEXT("Interact")); }

	UFUNCTION(BlueprintNativeEvent, Category = "Catty8|Interaction")
	bool CanInteract(const APawn* Interactor) const;
	virtual bool CanInteract_Implementation(const APawn* Interactor) const { return true; }

	UFUNCTION(BlueprintNativeEvent, Category = "Catty8|Interaction")
	void OnInteract(APawn* Interactor);
	virtual void OnInteract_Implementation(APawn* Interactor) {}
};

// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Pettable.generated.h"

UINTERFACE(BlueprintType)
class CATTY8POOLBILLIARD_API UPettable : public UInterface
{
	GENERATED_BODY()
};

/**
 * Anything that can be petted by the player implements this interface.
 * Default implementation lives on ACatPawn, but other actors (kittens-on-shelves,
 * extra fauna) can be made pettable cheaply.
 */
class CATTY8POOLBILLIARD_API IPettable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, Category = "Catty8|Pet")
	bool CanBePetBy(const APawn* Petter) const;
	virtual bool CanBePetBy_Implementation(const APawn* Petter) const { return true; }

	UFUNCTION(BlueprintNativeEvent, Category = "Catty8|Pet")
	void OnPetTick(float DeltaTime, APawn* Petter);
	virtual void OnPetTick_Implementation(float DeltaTime, APawn* Petter) {}

	UFUNCTION(BlueprintNativeEvent, Category = "Catty8|Pet")
	void OnPetEnd(APawn* Petter);
	virtual void OnPetEnd_Implementation(APawn* Petter) {}
};

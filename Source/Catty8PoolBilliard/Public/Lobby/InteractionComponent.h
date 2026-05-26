// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractionComponent.generated.h"

class AActor;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFocusedActorChanged, AActor*, NewFocused);

/**
 * Player-side interaction. Every tick, traces forward from the camera (or actor)
 * and finds the nearest IInteractable. The lobby pawn calls TryInteract() when
 * Interact input is pressed.
 */
UCLASS(ClassGroup = (Catty8), meta = (BlueprintSpawnableComponent))
class CATTY8POOLBILLIARD_API UInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractionComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Called when the player presses Interact. Fires OnInteract on the focused actor. */
	UFUNCTION(BlueprintCallable, Category = "Catty8|Interaction")
	bool TryInteract();

	UFUNCTION(BlueprintPure, Category = "Catty8|Interaction")
	AActor* GetFocusedActor() const { return FocusedActor.Get(); }

	UFUNCTION(BlueprintPure, Category = "Catty8|Interaction")
	FText GetCurrentPrompt() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|Interaction")
	float MaxInteractDistance = 220.f;

	UPROPERTY(BlueprintAssignable, Category = "Catty8|Interaction")
	FOnFocusedActorChanged OnFocusedActorChanged;

protected:
	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Interaction")
	TWeakObjectPtr<AActor> FocusedActor;

	void UpdateFocusedActor();
};

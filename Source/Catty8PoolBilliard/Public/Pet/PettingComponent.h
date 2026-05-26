// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PettingComponent.generated.h"

class UCatCalmComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPettingTargetChanged, AActor*, NewTarget);

/**
 * Lives on the player pawn. Holds petting input state and dispatches AddCalm to the
 * nearest IPettable. Server-authoritative (calm changes only apply on server).
 */
UCLASS(ClassGroup = (Catty8), meta = (BlueprintSpawnableComponent))
class CATTY8POOLBILLIARD_API UPettingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPettingComponent();

	/** Called by the player pawn when the Pet input goes Triggered/Started. */
	UFUNCTION(BlueprintCallable, Category = "Catty8|Pet")
	void StartPetting();

	/** Called when the Pet input is Completed. */
	UFUNCTION(BlueprintCallable, Category = "Catty8|Pet")
	void StopPetting();

	/** Max distance from the pawn to consider a cat pettable. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Catty8|Pet")
	float InteractionRadius = 200.f;

	UPROPERTY(BlueprintAssignable, Category = "Catty8|Pet")
	FOnPettingTargetChanged OnPettingTargetChanged;

protected:
	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Pet")
	TWeakObjectPtr<AActor> CurrentTarget;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Pet")
	bool bIsPetting = false;

	AActor* FindNearestPettable() const;

	// RPCs so client input drives server-side calm changes.
	UFUNCTION(Server, Reliable)
	void ServerStartPetting(AActor* Target);

	UFUNCTION(Server, Reliable)
	void ServerStopPetting();
};

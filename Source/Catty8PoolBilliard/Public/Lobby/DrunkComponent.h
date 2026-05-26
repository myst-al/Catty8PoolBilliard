// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DrunkComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDrunkLevelChanged, float, NewLevel);

/**
 * Tracks how drunk the player is [0..100]. Drinks raise it, time + coffee lower it.
 * Other systems sample this value to add wobble:
 *   - APoolViewPawn reads it to add randomised yaw offset to cue aim.
 *   - HUD/post-process can bind to OnDrunkLevelChanged for visual feedback.
 *
 * Lives on the lobby pawn. Persists across lobby↔pool transitions because the same
 * player controller owns both pawns (component sticks with the lobby pawn but is read
 * from the pool pawn via the controller).
 */
UCLASS(ClassGroup = (Catty8), meta = (BlueprintSpawnableComponent))
class CATTY8POOLBILLIARD_API UDrunkComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDrunkComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Catty8|Drunk")
	void AddDrunkDelta(float Delta);

	UFUNCTION(BlueprintPure, Category = "Catty8|Drunk")
	float GetDrunkLevel() const { return DrunkLevel; }

	UFUNCTION(BlueprintPure, Category = "Catty8|Drunk")
	float GetDrunkFraction01() const { return DrunkLevel * 0.01f; }

	/** True once over the "tipsy" threshold (~25). */
	UFUNCTION(BlueprintPure, Category = "Catty8|Drunk")
	bool IsTipsy() const { return DrunkLevel >= 25.f; }

	/** True once over the "wasted" threshold (~75). */
	UFUNCTION(BlueprintPure, Category = "Catty8|Drunk")
	bool IsWasted() const { return DrunkLevel >= 75.f; }

	UPROPERTY(BlueprintAssignable, Category = "Catty8|Drunk")
	FOnDrunkLevelChanged OnDrunkLevelChanged;

	/** Drunk units lost per second while not actively drinking. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|Drunk")
	float DrunkDecayPerSecond = 0.5f;

protected:
	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Drunk")
	float DrunkLevel = 0.f;
};

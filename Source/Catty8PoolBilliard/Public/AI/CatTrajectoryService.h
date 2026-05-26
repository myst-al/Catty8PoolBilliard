// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AI/CatTypes.h"
#include "CatTrajectoryService.generated.h"

class ACueStick;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTrajectoryChanged, const FCatPredictedPath&, Path);

/**
 * One per game-instance. Centralises trajectory prediction so all cat AIs read
 * the same prediction instead of each running its own service tick.
 *
 * Recomputes on event (cue aim/power change) rather than per-frame.
 */
UCLASS()
class CATTY8POOLBILLIARD_API UCatTrajectoryService : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Hook (or re-hook) the cue stick this service should listen to. */
	UFUNCTION(BlueprintCallable, Category = "Catty8|AI|Trajectory")
	void BindCueStick(ACueStick* InCueStick);

	UFUNCTION(BlueprintPure, Category = "Catty8|AI|Trajectory")
	const FCatPredictedPath& GetLastPath() const { return LastPath; }

	UPROPERTY(BlueprintAssignable, Category = "Catty8|AI|Trajectory")
	FOnTrajectoryChanged OnTrajectoryChanged;

protected:
	UPROPERTY()
	TWeakObjectPtr<ACueStick> BoundCueStick;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|AI|Trajectory")
	FCatPredictedPath LastPath;

	/** Minimum aim-direction change (radians) before we recompute. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Catty8|AI|Trajectory")
	float MinDirectionDeltaRad = 0.02f;

	/** Minimum power change before we recompute. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Catty8|AI|Trajectory")
	float MinPowerDelta = 0.02f;

private:
	UFUNCTION()
	void HandleCueAimChanged(FVector AimDirection, float Power);
};

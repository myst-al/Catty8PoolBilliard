// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Catty8GameState.generated.h"

class ABilliardBall;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnShotComplete);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnShotInProgressChanged, bool, bInProgress);

/**
 * Tracks how many balls are currently moving so the GameMode knows when a shot is over.
 * Server increments/decrements via ABilliardBall::OnMotionChanged.
 */
UCLASS()
class CATTY8POOLBILLIARD_API ACatty8GameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	ACatty8GameState();

	/** Server-only: register a ball so we can listen for its motion. */
	UFUNCTION(BlueprintCallable, Category = "Pool|GameState")
	void RegisterBall(ABilliardBall* Ball);

	UFUNCTION(BlueprintCallable, Category = "Pool|GameState")
	void UnregisterBall(ABilliardBall* Ball);

	UFUNCTION(BlueprintPure, Category = "Pool|GameState")
	bool IsShotInProgress() const { return bShotInProgress; }

	UFUNCTION(BlueprintPure, Category = "Pool|GameState")
	int32 GetBallsInMotion() const { return BallsInMotion; }

	UPROPERTY(BlueprintAssignable, Category = "Pool|GameState")
	FOnShotComplete OnShotComplete;

	UPROPERTY(BlueprintAssignable, Category = "Pool|GameState")
	FOnShotInProgressChanged OnShotInProgressChanged;

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	UPROPERTY(ReplicatedUsing = OnRep_BallsInMotion, BlueprintReadOnly, Category = "Pool|GameState")
	int32 BallsInMotion = 0;

	UPROPERTY(ReplicatedUsing = OnRep_ShotInProgress, BlueprintReadOnly, Category = "Pool|GameState")
	bool bShotInProgress = false;

	UFUNCTION()
	void OnRep_BallsInMotion();

	UFUNCTION()
	void OnRep_ShotInProgress();

private:
	UFUNCTION()
	void HandleBallMotionChanged(bool bNowMoving);

	void SetShotInProgress(bool bInProgress);
};

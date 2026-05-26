// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Billiard/PoolGameTypes.h"
#include "CueStick.generated.h"

class UStaticMeshComponent;
class USceneComponent;
class ABilliardBall;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCueAimChanged, FVector, AimDirection, float, Power);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCueFired);

/**
 * The cue stick. Held by the player pawn, points at the cue ball, applies impulse on fire.
 *
 * Aim changes broadcast OnCueAimChanged; the UCatTrajectoryService subscribes to recompute paths.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API ACueStick : public AActor
{
	GENERATED_BODY()

public:
	ACueStick();

	/** Sets the cue ball reference (so FireShot knows what to push). Server-authoritative usage. */
	UFUNCTION(BlueprintCallable, Category = "Pool|Cue")
	void SetTargetCueBall(ABilliardBall* InCueBall);

	/**
	 * Update aim. AimYaw/AimPitch are world-space radians; Power is [0..1].
	 * Broadcasts OnCueAimChanged if anything changed.
	 */
	UFUNCTION(BlueprintCallable, Category = "Pool|Cue")
	void SetAim(float NewYaw, float NewPitch, float NewPower);

	/** Fires the cue: computes impulse and asks the cue ball to apply it. Server authoritative. */
	UFUNCTION(BlueprintCallable, Category = "Pool|Cue")
	void FireShot();

	UPROPERTY(BlueprintAssignable, Category = "Pool|Cue")
	FOnCueAimChanged OnCueAimChanged;

	UPROPERTY(BlueprintAssignable, Category = "Pool|Cue")
	FOnCueFired OnCueFired;

	UFUNCTION(BlueprintPure, Category = "Pool|Cue")
	FVector GetAimDirection() const;

	UFUNCTION(BlueprintPure, Category = "Pool|Cue")
	float GetPower() const { return Power; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> CueRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> StickMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> TipSocket;

	/** Maximum impulse (cm * kg) at Power=1. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pool|Cue")
	float MaxShotImpulse = 60000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool|Cue")
	float AimYaw = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool|Cue")
	float AimPitch = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool|Cue", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float Power = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Pool|Cue")
	TWeakObjectPtr<ABilliardBall> TargetCueBall;
};

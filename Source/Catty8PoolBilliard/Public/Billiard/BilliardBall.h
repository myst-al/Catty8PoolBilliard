// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Billiard/PoolGameTypes.h"
#include "BilliardBall.generated.h"

class UStaticMeshComponent;
class UPrimitiveComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBallPocketed, ABilliardBall*, Ball);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBallMotionChanged, bool, bNowMoving);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCueFirstContact, ABilliardBall*, CueBall, ABilliardBall*, HitBall);

/**
 * A single billiard ball. Cue ball is index 0; this is what the cue stick imparts impulse to.
 *
 * Replication: server-authoritative physics with replicated movement to clients.
 * Subclassing in Blueprint is allowed; that's how designers swap the mesh/material per ball.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API ABilliardBall : public AActor
{
	GENERATED_BODY()

public:
	ABilliardBall();

	// ---- AActor ----
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

	// ---- Public API ----
	/** Applies an impulse at the ball center. Server only. */
	UFUNCTION(BlueprintCallable, Category = "Pool|Ball")
	void ApplyShotImpulse(const FVector& Impulse, const FVector& OffsetFromCenter = FVector::ZeroVector);

	/** Mark this ball as pocketed: stops simulation, hides actor, broadcasts. Server only. */
	UFUNCTION(BlueprintCallable, Category = "Pool|Ball")
	void Pocket();

	/** Teleport-and-rest helper used by break-setup and racking logic. */
	UFUNCTION(BlueprintCallable, Category = "Pool|Ball")
	void RespotAt(const FVector& Location);

	/** UStaticMeshComponent IS-A UPrimitiveComponent; this just narrows the return type. */
	UFUNCTION(BlueprintPure, Category = "Pool|Ball")
	UPrimitiveComponent* GetBallPrimitive() const;

	UFUNCTION(BlueprintPure, Category = "Pool|Ball")
	uint8 GetBallIndex() const { return BallIndex; }

	/** Used by the GameMode to set the ball's identity before BeginPlay reads it for tinting. */
	UFUNCTION(BlueprintCallable, Category = "Pool|Ball")
	void SetBallIndex(uint8 InIndex) { BallIndex = InIndex; }

	UFUNCTION(BlueprintPure, Category = "Pool|Ball")
	bool IsCueBall() const { return BallIndex == 0; }

	UFUNCTION(BlueprintPure, Category = "Pool|Ball")
	EBallGroup GetBallGroup() const;

	UFUNCTION(BlueprintPure, Category = "Pool|Ball")
	bool IsAtRest() const;

	/** Fires once when this ball is pocketed. Bound by the GameMode for rule evaluation. */
	UPROPERTY(BlueprintAssignable, Category = "Pool|Ball")
	FOnBallPocketed OnPocketed;

	/** Fires when this specific ball transitions awake<->sleep. Used by GameState ball-in-motion counter. */
	UPROPERTY(BlueprintAssignable, Category = "Pool|Ball")
	FOnBallMotionChanged OnMotionChanged;

	/** Fires (only on the cue ball) the first time it contacts another ball each shot.
	    GameMode subscribes to evaluate the wrong-group-first foul rule. */
	UPROPERTY(BlueprintAssignable, Category = "Pool|Ball")
	FOnCueFirstContact OnCueFirstContact;

	/** Reset by GameMode at the start of each shot so OnCueFirstContact can fire once. */
	UFUNCTION(BlueprintCallable, Category = "Pool|Ball")
	void ResetCueFirstContactFlag() { bFiredCueFirstContact = false; }

protected:
	/** Sphere mesh that actually simulates physics. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BallMesh;

	/** 0 = cue, 1..7 = solids, 8 = eight, 9..15 = stripes. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool|Ball", meta = (ClampMin = "0", ClampMax = "15"))
	uint8 BallIndex = 0;

	/** Maximum impulse magnitude the cue can transfer to this ball (used to clamp dev/exploit inputs). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool|Ball")
	float MaxIncomingImpulse = 80000.f;

	/** Set in defaults; used by the GameState's at-rest detection. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool|Ball")
	float SleepLinearThreshold = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool|Ball")
	float SleepAngularThreshold = 0.05f;

	UPROPERTY(BlueprintReadOnly, Category = "Pool|Ball")
	bool bIsPocketed = false;

	/** Latches true on the cue ball after first contact each shot, so OnCueFirstContact fires once. */
	bool bFiredCueFirstContact = false;

	/** Optional SFX cues — designer-assignable. PlaySoundAtLocation only fires if set. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pool|Ball|Sound")
	TObjectPtr<class USoundBase> CueHitSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pool|Ball|Sound")
	TObjectPtr<class USoundBase> BallCollideSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pool|Ball|Sound")
	TObjectPtr<class USoundBase> PocketSound;

private:
	UFUNCTION()
	void HandleComponentWake(UPrimitiveComponent* WakingComponent, FName BoneName);

	UFUNCTION()
	void HandleComponentSleep(UPrimitiveComponent* SleepingComponent, FName BoneName);

	UFUNCTION()
	void HandleComponentHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	void ConfigurePhysicsDefaults();
};

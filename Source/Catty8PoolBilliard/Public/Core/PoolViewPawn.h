// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "PoolViewPawn.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USceneComponent;
class ABilliardBall;
class ACueStick;
class UPettingComponent;
class UInputComponent;

/**
 * Top-down view pawn used to play the pool game.
 *
 * Controls:
 *  - Mouse moves: rotates the cue around the cue ball based on mouse hit on the table plane.
 *  - Left mouse button: charges power while held; releasing fires the shot.
 *  - SpaceBar: re-positions the cue ball at the head spot (cheat / scratch recovery).
 *  - F key: petting interaction (held while near a cat).
 *
 * Input is bound directly in C++ (legacy InputComponent), so no .uasset Input Action authoring is needed.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API APoolViewPawn : public APawn
{
	GENERATED_BODY()

public:
	APoolViewPawn();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* InComponent) override;

	UFUNCTION(BlueprintCallable, Category = "Catty8|Player")
	void SetCueBallAndStick(ABilliardBall* InCueBall, ACueStick* InStick);

	UFUNCTION(BlueprintPure, Category = "Catty8|Player")
	UPettingComponent* GetPettingComponent() const { return PettingComp; }

protected:
	/** Root scene component so the camera can be placed independently of the pawn origin. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> RootSceneComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UPettingComponent> PettingComp;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Player")
	TWeakObjectPtr<ABilliardBall> CueBall;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Player")
	TWeakObjectPtr<ACueStick> CueStick;

	/** How fast power charges per second while holding LMB. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|Player")
	float PowerChargeRate = 1.5f;

	/** Current charged power [0..1]. */
	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Player")
	float CurrentPower = 0.f;

	/** Z height for the table plane used by aim raycasts. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|Player")
	float TablePlaneZ = 0.f;

private:
	bool bChargingPower = false;
	bool bPettingHeld = false;

	void OnFirePressed();
	void OnFireReleased();
	void OnResetCuePressed();
	void OnPetPressed();
	void OnPetReleased();

	void UpdateAimFromMouse();
	bool TraceMouseToTablePlane(FVector& OutHitOnPlane) const;
};

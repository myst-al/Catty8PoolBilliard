// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Catty8PlayerPawn.generated.h"

class ACueStick;
class UPettingComponent;
class UInputAction;
struct FInputActionValue;

/**
 * Third-person player rig that owns a cue stick and a petting component.
 * Input bindings are wired in SetupPlayerInputComponent using the actions on ACatty8PlayerController.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API ACatty8PlayerPawn : public ACharacter
{
	GENERATED_BODY()

public:
	ACatty8PlayerPawn();

	virtual void PostInitializeComponents() override;
	virtual void SetupPlayerInputComponent(UInputComponent* InComponent) override;

	UFUNCTION(BlueprintPure, Category = "Catty8|Player")
	ACueStick* GetCueStick() const { return CueStick.Get(); }

	UFUNCTION(BlueprintCallable, Category = "Catty8|Player")
	void SetAimDisabled(bool bDisabled);

protected:
	/** Spawned in BeginPlay; configurable in Blueprint subclass. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Catty8|Player")
	TSoftClassPtr<ACueStick> CueStickClass;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Player")
	TWeakObjectPtr<ACueStick> CueStick;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UPettingComponent> PettingComp;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Player")
	bool bAimDisabled = false;

	virtual void BeginPlay() override;

	// Input handlers (signatures aligned with Enhanced Input ETriggerEvent::Triggered).
	void OnAimInput(const FInputActionValue& Value);
	void OnPowerInput(const FInputActionValue& Value);
	void OnFireInput(const FInputActionValue& Value);
	void OnPetPressed(const FInputActionValue& Value);
	void OnPetReleased(const FInputActionValue& Value);
};

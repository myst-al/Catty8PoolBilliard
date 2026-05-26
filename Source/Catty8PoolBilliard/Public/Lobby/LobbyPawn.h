// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "LobbyPawn.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UDrunkComponent;
class UInteractionComponent;

/**
 * Third-person walking character used in the bar lobby phase.
 * Loads SKM_Manny + ABP_Manny from the ThirdPerson template if present,
 * otherwise stays as an invisible capsule that still walks correctly.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API ALobbyPawn : public ACharacter
{
	GENERATED_BODY()

public:
	ALobbyPawn();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* InComponent) override;

	UFUNCTION(BlueprintPure, Category = "Catty8|Lobby")
	UDrunkComponent* GetDrunkComponent() const { return Drunk; }

	UFUNCTION(BlueprintPure, Category = "Catty8|Lobby")
	UInteractionComponent* GetInteractionComponent() const { return Interaction; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UDrunkComponent> Drunk;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UInteractionComponent> Interaction;

	void MoveForward(float Axis);
	void MoveRight(float Axis);
	void LookYaw(float Axis);
	void LookPitch(float Axis);
	void OnInteractPressed();
};

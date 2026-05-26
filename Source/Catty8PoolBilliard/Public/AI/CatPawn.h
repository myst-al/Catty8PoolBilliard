// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Pet/Pettable.h"
#include "AI/CatTypes.h"
#include "CatPawn.generated.h"

class UCapsuleComponent;
class USkeletalMeshComponent;
class UFloatingPawnMovement;
class UPhysicalAnimationComponent;
class UCatCalmComponent;
class UCatSizeProfile;
class UCatDifficultyProfile;

/**
 * The cat. Plain APawn (not ACharacter) so we can use a custom steering movement
 * component on the tabletop rather than the navmesh-shaped CharacterMovementComponent.
 *
 * Implements IPettable so the player petting component can find it.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API ACatPawn : public APawn, public IPettable
{
	GENERATED_BODY()

public:
	ACatPawn();

	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;

	// IPettable
	virtual bool CanBePetBy_Implementation(const APawn* Petter) const override;
	virtual void OnPetTick_Implementation(float DeltaTime, APawn* Petter) override;
	virtual void OnPetEnd_Implementation(APawn* Petter) override;

	/** Apply data-asset-driven size tuning at runtime (called by spawner). */
	UFUNCTION(BlueprintCallable, Category = "Catty8|Cat")
	void ApplySizeProfile(UCatSizeProfile* InProfile);

	UFUNCTION(BlueprintCallable, Category = "Catty8|Cat")
	void ApplyDifficultyProfile(UCatDifficultyProfile* InProfile);

	UFUNCTION(BlueprintPure, Category = "Catty8|Cat")
	UCatCalmComponent* GetCalm() const { return Calm; }

	UFUNCTION(BlueprintPure, Category = "Catty8|Cat")
	UCatSizeProfile* GetSizeProfile() const { return SizeProfile; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCapsuleComponent> CapsuleComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USkeletalMeshComponent> SkeletalMeshComp;

	/** Cube placeholder visible without a skeletal mesh asset. Auto-hidden once a real mesh is assigned. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<class UStaticMeshComponent> PlaceholderMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<class UStaticMeshComponent> Head;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<class UStaticMeshComponent> EarLeft;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<class UStaticMeshComponent> EarRight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<class UStaticMeshComponent> Tail;

public:
	/** Apply a coloured tint to all body parts via a runtime dynamic material instance. */
	UFUNCTION(BlueprintCallable, Category = "Catty8|Cat")
	void ApplyTint(FLinearColor Tint);

	/** Unique identifier used by the Cat Collection screen — defaults to the actor name. */
	UFUNCTION(BlueprintCallable, Category = "Catty8|Cat")
	void SetCatIdentity(FName InIdentifier, const FString& InDisplayName);

	UFUNCTION(BlueprintPure, Category = "Catty8|Cat")
	FName GetCatIdentifier() const { return CatIdentifier; }

	UFUNCTION(BlueprintPure, Category = "Catty8|Cat")
	const FString& GetCatDisplayName() const { return CatDisplayName; }

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Cat")
	FLinearColor CatTint = FLinearColor::White;

protected:
	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Cat")
	FName CatIdentifier;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Cat")
	FString CatDisplayName;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UFloatingPawnMovement> MovementComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UPhysicalAnimationComponent> PhysAnim;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCatCalmComponent> Calm;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Catty8|Cat")
	TObjectPtr<UCatSizeProfile> SizeProfile;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Catty8|Cat")
	TObjectPtr<UCatDifficultyProfile> DifficultyProfile;
};

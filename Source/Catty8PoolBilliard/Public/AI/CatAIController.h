// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "AI/CatTypes.h"
#include "CatAIController.generated.h"

class UStateTreeComponent;
class UAIPerceptionComponent;
class UCatDifficultyProfile;
struct FCatPredictedPath;

/**
 * Cat brain host. Owns the StateTree component and the perception component.
 * The actual brain logic lives in the State Tree asset referenced by UCatDifficultyProfile.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API ACatAIController : public AAIController
{
	GENERATED_BODY()

public:
	ACatAIController();

	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;

	UFUNCTION(BlueprintCallable, Category = "Catty8|AI")
	void SetDifficultyProfile(UCatDifficultyProfile* InProfile);

	UFUNCTION(BlueprintPure, Category = "Catty8|AI")
	UCatDifficultyProfile* GetDifficultyProfile() const { return DifficultyProfile; }

	UFUNCTION(BlueprintPure, Category = "Catty8|AI")
	const FCatPredictedPath& GetPredictedPath() const { return CachedPath; }

	virtual void Tick(float DeltaTime) override;

protected:
	/** Centre of the area this cat is allowed to wander in (defaults to its spawn point). */
	UPROPERTY(BlueprintReadOnly, Category = "Catty8|AI")
	FVector WanderCentre = FVector::ZeroVector;

	/** Radius around WanderCentre to pick random destinations. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|AI")
	float WanderRadius = 120.f;

	/** Seconds between picking new destinations. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|AI")
	float MinWanderInterval = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|AI")
	float MaxWanderInterval = 5.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStateTreeComponent> StateTreeComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UAIPerceptionComponent> Perception;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Catty8|AI")
	TObjectPtr<UCatDifficultyProfile> DifficultyProfile;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|AI")
	FCatPredictedPath CachedPath;

private:
	UFUNCTION()
	void HandleTrajectoryChanged(const FCatPredictedPath& Path);

	void BindTrajectoryService();
	void UnbindTrajectoryService();

	double NextWanderTime = 0.0;
	FVector CurrentWanderTarget = FVector::ZeroVector;
};

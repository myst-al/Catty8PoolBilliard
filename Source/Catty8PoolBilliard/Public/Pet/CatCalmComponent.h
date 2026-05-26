// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CatCalmComponent.generated.h"

class UCatDifficultyProfile;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCalmMeterChanged, float, NewValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCatAggressive);

/**
 * Tracks the cat's CalmMeter [0..100].
 * - Petting raises it by DifficultyProfile->PettingMultiplier per second.
 * - At 100, an OverPet timer starts; if petting continues for OverPetGraceSeconds, the cat goes Aggressive.
 * - When no longer petted, decays at DifficultyProfile->CalmDecayRate per second.
 *
 * Server-authoritative. Clients see CalmMeter via RepNotify and bind UI to OnCalmMeterChanged.
 */
UCLASS(ClassGroup = (Catty8), meta = (BlueprintSpawnableComponent))
class CATTY8POOLBILLIARD_API UCatCalmComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCatCalmComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "Catty8|Calm")
	void AddCalm(float DeltaAmount);

	UFUNCTION(BlueprintCallable, Category = "Catty8|Calm")
	void ApplyShotPenalty();

	UFUNCTION(BlueprintCallable, Category = "Catty8|Calm")
	void StartPettingTick();

	UFUNCTION(BlueprintCallable, Category = "Catty8|Calm")
	void StopPettingTick();

	UFUNCTION(BlueprintPure, Category = "Catty8|Calm")
	float GetCalmMeter() const { return CalmMeter; }

	UFUNCTION(BlueprintPure, Category = "Catty8|Calm")
	float GetCalmFraction01() const { return CalmMeter * 0.01f; }

	UFUNCTION(BlueprintCallable, Category = "Catty8|Calm")
	void SetDifficultyProfile(UCatDifficultyProfile* InProfile) { DifficultyProfile = InProfile; }

	UPROPERTY(BlueprintAssignable, Category = "Catty8|Calm")
	FOnCalmMeterChanged OnCalmMeterChanged;

	UPROPERTY(BlueprintAssignable, Category = "Catty8|Calm")
	FOnCatAggressive OnAggressive;

	/** Grace window once the meter hits 100 before the cat goes aggressive (seconds). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|Calm")
	float OverPetGraceSeconds = 3.f;

	/** Value the meter resets to after an aggressive swipe (per critique #6, not 0). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|Calm")
	float PostAggressiveResetValue = 30.f;

	/** Cooldown during which this cat refuses to be petted again, after aggressing. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|Calm")
	float AggressiveRefusalCooldown = 5.f;

	UFUNCTION(BlueprintPure, Category = "Catty8|Calm")
	bool IsRefusingPetting() const { return World_RefusalUntilSeconds > 0.0 && (GetOwnerServerTime() < World_RefusalUntilSeconds); }

protected:
	UPROPERTY(ReplicatedUsing = OnRep_CalmMeter, BlueprintReadOnly, Category = "Catty8|Calm")
	float CalmMeter = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Calm")
	bool bIsBeingPetted = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Catty8|Calm")
	TObjectPtr<UCatDifficultyProfile> DifficultyProfile;

	UFUNCTION()
	void OnRep_CalmMeter();

	void TickPettingDecay(float DeltaTime);

	void StartOverPetTimer();
	void ClearOverPetTimer();

	UFUNCTION()
	void HandleOverPetTimerExpired();

	FTimerHandle OverPetTimerHandle;
	FTimerHandle PettingTickHandle;
	FTimerHandle DecayTickHandle;

	double World_RefusalUntilSeconds = 0.0;

	double GetOwnerServerTime() const;
	void TriggerAggressive();
};

// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Challenges/DailyChallengeTypes.h"
#include "DailyChallengeSystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnChallengeCompleted, const FDailyChallenge&, Challenge);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnChallengesRefreshed);

/**
 * Generates 3 daily challenges seeded by today's date so the same set rolls for
 * everyone on the same day. Progress persists via SaveGame; resets when the date changes.
 * Gameplay code calls Progress*() methods which internally bump the matching challenge.
 */
UCLASS(BlueprintType)
class CATTY8POOLBILLIARD_API UDailyChallengeSystem : public UObject
{
	GENERATED_BODY()

public:
	/** Generate today's challenge set if not already cached for the current date. */
	UFUNCTION(BlueprintCallable, Category = "Catty8|Challenge")
	void EnsureTodaysChallenges();

	UFUNCTION(BlueprintPure, Category = "Catty8|Challenge")
	const TArray<FDailyChallenge>& GetChallenges() const { return TodaysChallenges; }

	UFUNCTION(BlueprintCallable, Category = "Catty8|Challenge")
	void ProgressType(EDailyChallengeType Type, int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category = "Catty8|Challenge")
	void SetFromProgress(const FDateTime& SavedDate, const TArray<int32>& SavedProgress);

	UFUNCTION(BlueprintCallable, Category = "Catty8|Challenge")
	TArray<int32> GetProgressArray() const;

	UFUNCTION(BlueprintCallable, Category = "Catty8|Challenge")
	FDateTime GetTodaysDate() const;

	UPROPERTY(BlueprintAssignable, Category = "Catty8|Challenge")
	FOnChallengeCompleted OnChallengeCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Catty8|Challenge")
	FOnChallengesRefreshed OnChallengesRefreshed;

private:
	UPROPERTY()
	TArray<FDailyChallenge> TodaysChallenges;

	UPROPERTY()
	FDateTime ChallengesGeneratedFor;

	void GenerateChallenges();
	int32 SeedFromDate(const FDateTime& Date) const;
	FDailyChallenge MakeChallenge(EDailyChallengeType Type, int32 Target) const;
};

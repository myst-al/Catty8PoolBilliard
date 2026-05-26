// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Achievements/AchievementTypes.h"
#include "AchievementSystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAchievementUnlocked, EAchievementId, Id);

/**
 * Lifetime achievement registry. Lives as a UObject member on UCatty8GameInstance,
 * persisted via the SaveGame. Gameplay code calls Try* methods that internally
 * call Unlock(Id) idempotently — already-unlocked achievements re-call Try without effect.
 */
UCLASS(BlueprintType)
class CATTY8POOLBILLIARD_API UAchievementSystem : public UObject
{
	GENERATED_BODY()

public:
	UAchievementSystem();

	/** Returns the static definition (title/description/emoji) for the given Id. */
	UFUNCTION(BlueprintPure, Category = "Catty8|Achievement")
	FAchievementDef GetDefinition(EAchievementId Id) const;

	/** Mark an achievement unlocked and broadcast — no-op if already unlocked. */
	UFUNCTION(BlueprintCallable, Category = "Catty8|Achievement")
	bool Unlock(EAchievementId Id);

	UFUNCTION(BlueprintPure, Category = "Catty8|Achievement")
	bool IsUnlocked(EAchievementId Id) const { return UnlockedIds.Contains(Id); }

	UFUNCTION(BlueprintPure, Category = "Catty8|Achievement")
	const TSet<EAchievementId>& GetUnlocked() const { return UnlockedIds; }

	// Convenience setters used by SaveGame I/O.
	UFUNCTION(BlueprintCallable, Category = "Catty8|Achievement")
	void SetUnlockedFromArray(const TArray<EAchievementId>& Ids);

	UFUNCTION(BlueprintPure, Category = "Catty8|Achievement")
	TArray<EAchievementId> GetUnlockedArray() const;

	UPROPERTY(BlueprintAssignable, Category = "Catty8|Achievement")
	FOnAchievementUnlocked OnAchievementUnlocked;

private:
	UPROPERTY()
	TSet<EAchievementId> UnlockedIds;

	TMap<EAchievementId, FAchievementDef> Definitions;
	void BuildDefinitions();
};

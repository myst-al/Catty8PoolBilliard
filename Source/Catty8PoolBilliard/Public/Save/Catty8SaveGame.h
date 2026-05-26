// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Core/Catty8GameInstance.h"
#include "AI/CatTypes.h"
#include "Achievements/AchievementTypes.h"
#include "Catty8SaveGame.generated.h"

/**
 * Persistent save state. Written to disk at well-defined moments (settings change,
 * match end, app quit) and read once at boot inside UCatty8GameInstance::Init.
 *
 * Stored under the default UE save slot "Catty8SaveSlot", user index 0.
 * Format is the engine's binary archive; no manual versioning needed for now.
 */
UCLASS()
class CATTY8POOLBILLIARD_API UCatty8SaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Category = "Save")
	FCatty8GameSettings Settings;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	TArray<FCatEncounterInfo> EncounteredCats;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	int32 TotalCatsPet = 0;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	int32 TotalBallsPocketed = 0;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	int32 TotalRunsCompleted = 0;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	ECatDifficulty LastDifficulty = ECatDifficulty::Normal;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	bool bTutorialSeen = false;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	FDateTime LastSaveTime;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	TArray<EAchievementId> UnlockedAchievements;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	int32 CurrentStreak = 0;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	int32 BestWinStreak = 0;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	int32 TotalWins = 0;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	int32 TotalLosses = 0;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	int32 BestMatchScore = 0;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	FDateTime LastDailyChallengeDate;

	UPROPERTY(VisibleAnywhere, Category = "Save")
	TArray<int32> DailyChallengeProgress;
};

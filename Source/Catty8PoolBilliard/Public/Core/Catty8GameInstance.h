// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "AI/CatTypes.h"
#include "Achievements/AchievementTypes.h"
#include "Challenges/DailyChallengeTypes.h"
#include "Core/PoolRulesTypes.h"
#include "Catty8GameInstance.generated.h"

class UAchievementSystem;
class UDailyChallengeSystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDifficultyChanged, ECatDifficulty, NewDifficulty);

USTRUCT(BlueprintType)
struct FCatty8GameSettings
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "Catty8|Settings")
	float MasterVolume = 1.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Catty8|Settings")
	float MouseSensitivity = 1.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Catty8|Settings")
	float Brightness = 1.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Catty8|Settings")
	bool bInvertY = false;

	UPROPERTY(BlueprintReadWrite, Category = "Catty8|Settings")
	bool bDynamicDifficulty = false;
};

USTRUCT(BlueprintType)
struct FCatEncounterInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Cats")
	FName Identifier;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Cats")
	FString DisplayName;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Cats")
	int32 TimesEncountered = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Cats")
	int32 TimesPet = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Cats")
	float SizeScale = 1.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Cats")
	FLinearColor Tint = FLinearColor::White;
};

/**
 * Persistent state across levels: chosen cat-chaos difficulty,
 * whether the main menu has already been shown this session, lifetime stats.
 *
 * Set as the project's default in DefaultEngine.ini:
 *   [/Script/EngineSettings.GameMapsSettings]
 *   GameInstanceClass=/Script/Catty8PoolBilliard.Catty8GameInstance
 */
UCLASS(BlueprintType)
class CATTY8POOLBILLIARD_API UCatty8GameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Catty8|GameInstance")
	ECatDifficulty GetSelectedDifficulty() const { return SelectedDifficulty; }

	UFUNCTION(BlueprintCallable, Category = "Catty8|GameInstance")
	void SetSelectedDifficulty(ECatDifficulty NewDifficulty);

	UFUNCTION(BlueprintPure, Category = "Catty8|GameInstance")
	int32 GetCatCountForCurrentDifficulty() const;

	UFUNCTION(BlueprintPure, Category = "Catty8|GameInstance")
	FText GetDifficultyDisplayName(ECatDifficulty Difficulty) const;

	UFUNCTION(BlueprintPure, Category = "Catty8|GameInstance")
	FText GetDifficultyTagline(ECatDifficulty Difficulty) const;

	UFUNCTION(BlueprintCallable, Category = "Catty8|GameInstance")
	void NotifyMainMenuDismissed() { bMainMenuShownThisSession = true; }

	UFUNCTION(BlueprintPure, Category = "Catty8|GameInstance")
	bool ShouldShowMainMenu() const { return !bMainMenuShownThisSession; }

	/** Cheap lifetime stats — incremented from gameplay code. */
	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Stats")
	int32 TotalCatsPet = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Stats")
	int32 TotalBallsPocketed = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Stats")
	int32 TotalRunsCompleted = 0;

	/** Positive = consecutive wins. Negative = consecutive losses. Zero = neutral. */
	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Stats")
	int32 CurrentStreak = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Stats")
	int32 BestWinStreak = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Stats")
	int32 TotalWins = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Stats")
	int32 TotalLosses = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Stats")
	int32 BestMatchScore = 0;

	UFUNCTION(BlueprintCallable, Category = "Catty8|Stats")
	void RecordMatchOutcome(bool bWon);

	UFUNCTION(BlueprintCallable, Category = "Catty8|Stats")
	void RecordMatchScore(int32 FinalScore);

	UFUNCTION(BlueprintPure, Category = "Catty8|Stats")
	int32 GetDynamicDifficultyDelta() const;

	UPROPERTY(BlueprintAssignable, Category = "Catty8|GameInstance")
	FOnDifficultyChanged OnDifficultyChanged;

	/** Apply current settings to the engine (volume to audio device, gamma, etc.). */
	UFUNCTION(BlueprintCallable, Category = "Catty8|Settings")
	void ApplySettings();

	UFUNCTION(BlueprintCallable, Category = "Catty8|Settings")
	void SetMasterVolume(float NewVolume);

	UFUNCTION(BlueprintCallable, Category = "Catty8|Settings")
	void SetMouseSensitivity(float NewSensitivity);

	/** Save current persistent state to disk under "Catty8SaveSlot" user 0. */
	UFUNCTION(BlueprintCallable, Category = "Catty8|Save")
	void SaveToDisk();

	/** Load persistent state from disk; safe to call if no save exists. */
	UFUNCTION(BlueprintCallable, Category = "Catty8|Save")
	bool LoadFromDisk();

	UFUNCTION(BlueprintCallable, Category = "Catty8|Save")
	void MarkTutorialSeen() { bTutorialSeen = true; SaveToDisk(); }

	UFUNCTION(BlueprintPure, Category = "Catty8|Save")
	bool HasSeenTutorial() const { return bTutorialSeen; }

	virtual void Init() override;
	virtual void Shutdown() override;

	UFUNCTION(BlueprintCallable, Category = "Catty8|Cats")
	void RegisterCatEncounter(FName Identifier, const FString& DisplayName, float SizeScale, FLinearColor Tint);

	UFUNCTION(BlueprintCallable, Category = "Catty8|Cats")
	void RegisterCatPet(FName Identifier);

	UFUNCTION(BlueprintPure, Category = "Catty8|Cats")
	const TArray<FCatEncounterInfo>& GetEncounteredCats() const { return EncounteredCats; }

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Settings")
	FCatty8GameSettings Settings;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|GameInstance")
	ECatDifficulty SelectedDifficulty = ECatDifficulty::Normal;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|GameInstance")
	bool bMainMenuShownThisSession = false;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Cats")
	TArray<FCatEncounterInfo> EncounteredCats;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Save")
	bool bTutorialSeen = false;

public:
	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Achievements")
	TObjectPtr<UAchievementSystem> Achievements;

	/** Convenience: unlocks Id and shows popup widget via game mode. */
	UFUNCTION(BlueprintCallable, Category = "Catty8|Achievements")
	void TryUnlockAchievement(EAchievementId Id);

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Challenges")
	TObjectPtr<UDailyChallengeSystem> Challenges;

	UFUNCTION(BlueprintCallable, Category = "Catty8|Challenges")
	void ProgressChallenge(EDailyChallengeType Type, int32 Amount = 1);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|Rules")
	EGameRulesMode SelectedGameMode = EGameRulesMode::EightBall;

	UFUNCTION(BlueprintCallable, Category = "Catty8|Rules")
	void SetGameMode(EGameRulesMode NewMode) { SelectedGameMode = NewMode; }
};

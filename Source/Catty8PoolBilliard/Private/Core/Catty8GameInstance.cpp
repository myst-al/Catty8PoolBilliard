// Copyright Catty8 Pool Billiard.

#include "Core/Catty8GameInstance.h"
#include "Save/Catty8SaveGame.h"
#include "Achievements/AchievementSystem.h"
#include "Challenges/DailyChallengeSystem.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Kismet/GameplayStatics.h"
#include "AudioDevice.h"
#include "Catty8PoolBilliard.h"

namespace
{
	static const FString Catty8SaveSlotName(TEXT("Catty8SaveSlot"));
	constexpr int32 Catty8SaveUserIndex = 0;
}

void UCatty8GameInstance::Init()
{
	Super::Init();
	Achievements = NewObject<UAchievementSystem>(this, TEXT("AchievementSystem"));
	Challenges = NewObject<UDailyChallengeSystem>(this, TEXT("DailyChallengeSystem"));
	LoadFromDisk();
	if (Challenges) { Challenges->EnsureTodaysChallenges(); }
}

void UCatty8GameInstance::ProgressChallenge(EDailyChallengeType Type, int32 Amount)
{
	if (Challenges) { Challenges->ProgressType(Type, Amount); }
}

void UCatty8GameInstance::TryUnlockAchievement(EAchievementId Id)
{
	if (!Achievements) { return; }
	if (Achievements->Unlock(Id))
	{
		// Save when a new achievement unlocks so it persists immediately.
		SaveToDisk();
	}
}

void UCatty8GameInstance::Shutdown()
{
	SaveToDisk();
	Super::Shutdown();
}

void UCatty8GameInstance::SaveToDisk()
{
	UCatty8SaveGame* SaveObj = Cast<UCatty8SaveGame>(
		UGameplayStatics::CreateSaveGameObject(UCatty8SaveGame::StaticClass()));
	if (!SaveObj) { return; }

	SaveObj->Settings = Settings;
	SaveObj->EncounteredCats = EncounteredCats;
	SaveObj->TotalCatsPet = TotalCatsPet;
	SaveObj->TotalBallsPocketed = TotalBallsPocketed;
	SaveObj->TotalRunsCompleted = TotalRunsCompleted;
	SaveObj->LastDifficulty = SelectedDifficulty;
	SaveObj->bTutorialSeen = bTutorialSeen;
	SaveObj->LastSaveTime = FDateTime::Now();
	if (Achievements)
	{
		SaveObj->UnlockedAchievements = Achievements->GetUnlockedArray();
	}
	SaveObj->CurrentStreak = CurrentStreak;
	SaveObj->BestWinStreak = BestWinStreak;
	SaveObj->TotalWins = TotalWins;
	SaveObj->TotalLosses = TotalLosses;
	SaveObj->BestMatchScore = BestMatchScore;
	if (Challenges)
	{
		SaveObj->LastDailyChallengeDate = Challenges->GetTodaysDate();
		SaveObj->DailyChallengeProgress = Challenges->GetProgressArray();
	}

	const bool bOK = UGameplayStatics::SaveGameToSlot(SaveObj, Catty8SaveSlotName, Catty8SaveUserIndex);
	UE_LOG(LogCatty8, Log, TEXT("SaveToDisk -> %s"), bOK ? TEXT("OK") : TEXT("FAILED"));
}

bool UCatty8GameInstance::LoadFromDisk()
{
	if (!UGameplayStatics::DoesSaveGameExist(Catty8SaveSlotName, Catty8SaveUserIndex))
	{
		UE_LOG(LogCatty8, Log, TEXT("No save file — starting fresh."));
		return false;
	}

	UCatty8SaveGame* SaveObj = Cast<UCatty8SaveGame>(
		UGameplayStatics::LoadGameFromSlot(Catty8SaveSlotName, Catty8SaveUserIndex));
	if (!SaveObj)
	{
		UE_LOG(LogCatty8, Warning, TEXT("Failed to load Catty8SaveSlot."));
		return false;
	}

	Settings = SaveObj->Settings;
	EncounteredCats = SaveObj->EncounteredCats;
	TotalCatsPet = SaveObj->TotalCatsPet;
	TotalBallsPocketed = SaveObj->TotalBallsPocketed;
	TotalRunsCompleted = SaveObj->TotalRunsCompleted;
	SelectedDifficulty = SaveObj->LastDifficulty;
	bTutorialSeen = SaveObj->bTutorialSeen;
	if (Achievements)
	{
		Achievements->SetUnlockedFromArray(SaveObj->UnlockedAchievements);
	}
	CurrentStreak = SaveObj->CurrentStreak;
	BestWinStreak = SaveObj->BestWinStreak;
	TotalWins = SaveObj->TotalWins;
	TotalLosses = SaveObj->TotalLosses;
	BestMatchScore = SaveObj->BestMatchScore;
	if (Challenges)
	{
		Challenges->SetFromProgress(SaveObj->LastDailyChallengeDate, SaveObj->DailyChallengeProgress);
	}

	UE_LOG(LogCatty8, Log, TEXT("Loaded save: %d cats, %d balls, %d runs."),
		EncounteredCats.Num(), TotalBallsPocketed, TotalRunsCompleted);
	return true;
}

void UCatty8GameInstance::SetSelectedDifficulty(ECatDifficulty NewDifficulty)
{
	if (SelectedDifficulty == NewDifficulty) { return; }
	SelectedDifficulty = NewDifficulty;
	OnDifficultyChanged.Broadcast(NewDifficulty);
	UE_LOG(LogCatty8, Log, TEXT("Difficulty changed to: %s"),
		*GetDifficultyDisplayName(NewDifficulty).ToString());
}

int32 UCatty8GameInstance::GetCatCountForCurrentDifficulty() const
{
	switch (SelectedDifficulty)
	{
		case ECatDifficulty::VeryEasy: return 1;  // Sleepy Cat
		case ECatDifficulty::Easy:     return 2;  // Curious Cat
		case ECatDifficulty::Normal:   return 3;  // Mischievous Cat
		case ECatDifficulty::Hard:     return 4;  // Tactical Cat
		case ECatDifficulty::VeryHard: return 5;  // CHAOS MODE
		default:                        return 3;
	}
}

FText UCatty8GameInstance::GetDifficultyDisplayName(ECatDifficulty Difficulty) const
{
	switch (Difficulty)
	{
		case ECatDifficulty::VeryEasy: return FText::FromString(TEXT("Sleepy Cat"));
		case ECatDifficulty::Easy:     return FText::FromString(TEXT("Curious Cat"));
		case ECatDifficulty::Normal:   return FText::FromString(TEXT("Mischievous Cat"));
		case ECatDifficulty::Hard:     return FText::FromString(TEXT("Tactical Cat"));
		case ECatDifficulty::VeryHard: return FText::FromString(TEXT("CHAOS MODE"));
		default:                        return FText::FromString(TEXT("Unknown"));
	}
}

void UCatty8GameInstance::ApplySettings()
{
	SetMasterVolume(Settings.MasterVolume);
	if (GEngine)
	{
		GEngine->DisplayGamma = FMath::Clamp(2.2f / FMath::Max(0.25f, Settings.Brightness), 1.0f, 5.0f);
	}
}

void UCatty8GameInstance::SetMasterVolume(float NewVolume)
{
	Settings.MasterVolume = FMath::Clamp(NewVolume, 0.f, 2.0f);
	if (GEngine)
	{
		FAudioDeviceHandle AudioDevice = GEngine->GetMainAudioDevice();
		if (AudioDevice.IsValid())
		{
			AudioDevice->SetTransientPrimaryVolume(Settings.MasterVolume);
		}
	}
}

void UCatty8GameInstance::SetMouseSensitivity(float NewSensitivity)
{
	Settings.MouseSensitivity = FMath::Clamp(NewSensitivity, 0.1f, 4.0f);
}

void UCatty8GameInstance::RegisterCatEncounter(FName Identifier, const FString& DisplayName, float SizeScale, FLinearColor Tint)
{
	for (FCatEncounterInfo& Existing : EncounteredCats)
	{
		if (Existing.Identifier == Identifier)
		{
			Existing.TimesEncountered++;
			return;
		}
	}
	FCatEncounterInfo NewInfo;
	NewInfo.Identifier = Identifier;
	NewInfo.DisplayName = DisplayName;
	NewInfo.TimesEncountered = 1;
	NewInfo.SizeScale = SizeScale;
	NewInfo.Tint = Tint;
	EncounteredCats.Add(NewInfo);
}

void UCatty8GameInstance::RecordMatchOutcome(bool bWon)
{
	if (bWon)
	{
		TotalWins++;
		CurrentStreak = (CurrentStreak >= 0) ? CurrentStreak + 1 : 1;
		BestWinStreak = FMath::Max(BestWinStreak, CurrentStreak);
	}
	else
	{
		TotalLosses++;
		CurrentStreak = (CurrentStreak <= 0) ? CurrentStreak - 1 : -1;
	}
}

void UCatty8GameInstance::RecordMatchScore(int32 FinalScore)
{
	BestMatchScore = FMath::Max(BestMatchScore, FinalScore);
}

int32 UCatty8GameInstance::GetDynamicDifficultyDelta() const
{
	if (!Settings.bDynamicDifficulty) { return 0; }
	if (CurrentStreak >= 3)  { return +1; } // doing well → harder
	if (CurrentStreak <= -3) { return -1; } // struggling → easier
	return 0;
}

void UCatty8GameInstance::RegisterCatPet(FName Identifier)
{
	for (FCatEncounterInfo& Existing : EncounteredCats)
	{
		if (Existing.Identifier == Identifier)
		{
			Existing.TimesPet++;
			return;
		}
	}
}

FText UCatty8GameInstance::GetDifficultyTagline(ECatDifficulty Difficulty) const
{
	switch (Difficulty)
	{
		case ECatDifficulty::VeryEasy: return FText::FromString(TEXT("Kucing tidur. Santai aja. 1 kucing yang males ganggu."));
		case ECatDifficulty::Easy:     return FText::FromString(TEXT("2 kucing penasaran, kadang naik meja, jarang menyerang."));
		case ECatDifficulty::Normal:   return FText::FromString(TEXT("3 kucing nakal yang suka tracking gerak bola."));
		case ECatDifficulty::Hard:     return FText::FromString(TEXT("4 kucing tactical. Mereka MEMPREDIKSI arah tembakanmu."));
		case ECatDifficulty::VeryHard: return FText::FromString(TEXT("5 kucing chaos. Fake-calm, lompat ke cue, tidur di pocket. Pasrah aja."));
		default:                        return FText::GetEmpty();
	}
}

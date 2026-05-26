// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "AI/CatTypes.h"

class UCatty8GameInstance;
class STextBlock;

DECLARE_DELEGATE(FOnMenuStartClicked)
DECLARE_DELEGATE(FOnMenuQuitClicked)

/**
 * Pure-C++ Slate main menu. Shows the title, a column of 5 difficulty buttons
 * (Sleepy → Chaos), a tagline describing the currently-hovered tier, plus
 * Start Game and Quit buttons. Selected difficulty is written back to the
 * supplied UCatty8GameInstance so the GameMode knows how many cats to spawn.
 */
DECLARE_DELEGATE(FOnMenuStatsClicked)
DECLARE_DELEGATE(FOnMenuAchievementsClicked)

class CATTY8POOLBILLIARD_API SCatty8MainMenu : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SCatty8MainMenu) {}
		SLATE_ARGUMENT(TWeakObjectPtr<UCatty8GameInstance>, GameInstance)
		SLATE_EVENT(FOnMenuStartClicked, OnStartClicked)
		SLATE_EVENT(FOnMenuStatsClicked, OnStatsClicked)
		SLATE_EVENT(FOnMenuAchievementsClicked, OnAchievementsClicked)
		SLATE_EVENT(FOnMenuQuitClicked, OnQuitClicked)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	/** Build one row in the difficulty list — selectable button + label. */
	TSharedRef<SWidget> BuildDifficultyButton(ECatDifficulty Difficulty);

	FReply HandleDifficultyClicked(ECatDifficulty Difficulty);
	FReply HandleStartClicked();
	FReply HandleQuitClicked();

	void RefreshTagline();

	FSlateColor GetDifficultyButtonColor(ECatDifficulty Difficulty) const;

	TWeakObjectPtr<UCatty8GameInstance> GameInstancePtr;
	FOnMenuStartClicked OnStart;
	FOnMenuQuitClicked OnQuit;
	FOnMenuStatsClicked OnStats;
	FOnMenuAchievementsClicked OnAchievements;

	FReply HandleStatsClicked()        { OnStats.ExecuteIfBound();        return FReply::Handled(); }
	FReply HandleAchievementsClicked() { OnAchievements.ExecuteIfBound(); return FReply::Handled(); }

	ECatDifficulty CurrentSelected = ECatDifficulty::Normal;

	TSharedPtr<STextBlock> TaglineText;
};

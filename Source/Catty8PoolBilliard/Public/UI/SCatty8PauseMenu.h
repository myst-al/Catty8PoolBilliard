// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"

DECLARE_DELEGATE(FOnPauseResume)
DECLARE_DELEGATE(FOnPauseSettings)
DECLARE_DELEGATE(FOnPauseMainMenu)
DECLARE_DELEGATE(FOnPauseQuit)
DECLARE_DELEGATE(FOnPauseStats)
DECLARE_DELEGATE(FOnPauseAchievements)

class CATTY8POOLBILLIARD_API SCatty8PauseMenu : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SCatty8PauseMenu) {}
		SLATE_EVENT(FOnPauseResume,       OnResumeClicked)
		SLATE_EVENT(FOnPauseStats,        OnStatsClicked)
		SLATE_EVENT(FOnPauseAchievements, OnAchievementsClicked)
		SLATE_EVENT(FOnPauseSettings,     OnSettingsClicked)
		SLATE_EVENT(FOnPauseMainMenu,     OnMainMenuClicked)
		SLATE_EVENT(FOnPauseQuit,         OnQuitClicked)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	FOnPauseResume OnResume;
	FOnPauseSettings OnSettings;
	FOnPauseMainMenu OnMainMenu;
	FOnPauseQuit OnQuit;
	FOnPauseStats OnStats;
	FOnPauseAchievements OnAchievements;

	FReply HandleResume()       { OnResume.ExecuteIfBound();       return FReply::Handled(); }
	FReply HandleStats()        { OnStats.ExecuteIfBound();        return FReply::Handled(); }
	FReply HandleAchievements() { OnAchievements.ExecuteIfBound(); return FReply::Handled(); }
	FReply HandleSettings()     { OnSettings.ExecuteIfBound();     return FReply::Handled(); }
	FReply HandleMainMenu()     { OnMainMenu.ExecuteIfBound();     return FReply::Handled(); }
	FReply HandleQuit()         { OnQuit.ExecuteIfBound();         return FReply::Handled(); }
};

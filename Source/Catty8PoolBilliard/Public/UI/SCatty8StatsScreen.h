// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"

class UCatty8GameInstance;

DECLARE_DELEGATE(FOnStatsBack)

/** Lifetime stats dashboard — wins, losses, streaks, balls, cats. */
class CATTY8POOLBILLIARD_API SCatty8StatsScreen : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SCatty8StatsScreen) {}
		SLATE_ARGUMENT(TWeakObjectPtr<UCatty8GameInstance>, GameInstance)
		SLATE_EVENT(FOnStatsBack, OnBackClicked)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	TWeakObjectPtr<UCatty8GameInstance> GameInstancePtr;
	FOnStatsBack OnBack;
	FReply HandleBack() { OnBack.ExecuteIfBound(); return FReply::Handled(); }
};

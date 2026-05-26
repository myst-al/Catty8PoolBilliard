// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Core/MatchResultTypes.h"

class ACatty8GameMode;

DECLARE_DELEGATE(FOnMatchEndContinue)
DECLARE_DELEGATE(FOnMatchEndRetry)
DECLARE_DELEGATE(FOnMatchEndMenu)

/**
 * Full-screen Slate overlay shown when a match ends.
 * Banner: WIN / LOSE / FORFEIT, flavor text, stats summary, three buttons.
 */
class CATTY8POOLBILLIARD_API SCatty8MatchEndScreen : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SCatty8MatchEndScreen) {}
		SLATE_ARGUMENT(FMatchSummary, Summary)
		SLATE_EVENT(FOnMatchEndContinue, OnContinueClicked)
		SLATE_EVENT(FOnMatchEndRetry, OnRetryClicked)
		SLATE_EVENT(FOnMatchEndMenu, OnMenuClicked)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	FMatchSummary Summary;
	FOnMatchEndContinue OnContinue;
	FOnMatchEndRetry OnRetry;
	FOnMatchEndMenu OnMenu;

	FReply HandleContinue();
	FReply HandleRetry();
	FReply HandleMenu();
};

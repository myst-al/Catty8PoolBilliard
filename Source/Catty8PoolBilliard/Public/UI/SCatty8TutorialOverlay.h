// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"

class STextBlock;

DECLARE_DELEGATE(FOnTutorialDismissed)

/**
 * First-run tutorial. Paginated 4-step overlay:
 *   1) Move (WASD + mouse look)
 *   2) Interact (E to drink/play/smoke)
 *   3) Pool (mouse aim, hold LMB charge, release fire)
 *   4) Pet (F to pet, raises CalmMeter, lowers cat aggression)
 * "Next" advances pages; final "Got It" fires OnDismissed.
 */
class CATTY8POOLBILLIARD_API SCatty8TutorialOverlay : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SCatty8TutorialOverlay) {}
		SLATE_EVENT(FOnTutorialDismissed, OnDismissed)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	FOnTutorialDismissed OnDismissed;
	int32 CurrentPage = 0;

	TSharedPtr<STextBlock> TitleText;
	TSharedPtr<STextBlock> BodyText;
	TSharedPtr<STextBlock> PageIndicator;
	TSharedPtr<STextBlock> NextBtnLabel;

	FReply HandleNext();
	FReply HandleSkip();
	void RefreshPage();
};

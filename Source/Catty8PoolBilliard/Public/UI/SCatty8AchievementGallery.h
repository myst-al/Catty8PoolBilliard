// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"

class UCatty8GameInstance;

DECLARE_DELEGATE(FOnGalleryBack)

/**
 * Browse all 9 achievements. Unlocked ones display in full color with their
 * description. Locked ones show greyed-out with a placeholder hint.
 */
class CATTY8POOLBILLIARD_API SCatty8AchievementGallery : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SCatty8AchievementGallery) {}
		SLATE_ARGUMENT(TWeakObjectPtr<UCatty8GameInstance>, GameInstance)
		SLATE_EVENT(FOnGalleryBack, OnBackClicked)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	TWeakObjectPtr<UCatty8GameInstance> GameInstancePtr;
	FOnGalleryBack OnBack;
	FReply HandleBack() { OnBack.ExecuteIfBound(); return FReply::Handled(); }
};

// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Achievements/AchievementTypes.h"

/**
 * Small toast-style popup in the bottom-right that shows when an achievement unlocks.
 * Auto-dismisses after 4 seconds via SetTimer in the owner. Multiple popups can stack
 * if the system spawns more — keep it simple, no animation yet.
 */
class CATTY8POOLBILLIARD_API SAchievementPopup : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SAchievementPopup) {}
		SLATE_ARGUMENT(FAchievementDef, Definition)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
};

// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Core/GamePhaseTypes.h"

class ACatty8GameMode;
class UDrunkComponent;
class UInteractionComponent;
class STextBlock;
class SProgressBar;

/**
 * In-game HUD. Subscribes to:
 *  - DrunkComponent  → drunk meter bar
 *  - InteractionComponent → interact prompt text
 *  - GameMode phase → which sub-widgets are visible
 *  - PoolViewPawn power → power charge bar (pool phase only)
 *
 * Built as pure Slate so no .uasset authoring is needed.
 */
class CATTY8POOLBILLIARD_API SCatty8HUD : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SCatty8HUD) {}
		SLATE_ARGUMENT(TWeakObjectPtr<ACatty8GameMode>, GameMode)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	/** Re-bind to delegates if the owning pawn changes (lobby ↔ pool switch). */
	void RefreshBindings();

private:
	TWeakObjectPtr<ACatty8GameMode> GameModePtr;
	TWeakObjectPtr<UDrunkComponent> DrunkPtr;
	TWeakObjectPtr<UInteractionComponent> InteractPtr;

	TSharedPtr<STextBlock> PhaseText;
	TSharedPtr<STextBlock> PromptText;
	TSharedPtr<STextBlock> DrunkLabel;
	TSharedPtr<SProgressBar> DrunkBar;
	TSharedPtr<STextBlock> StatsText;

	// Bound data getters
	TOptional<float> GetDrunkPercent() const;
	FText GetPromptText() const;
	FText GetPhaseText() const;
	FText GetStatsText() const;
	FSlateColor GetDrunkBarColor() const;
};

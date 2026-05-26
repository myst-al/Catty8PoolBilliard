// Copyright Catty8 Pool Billiard.

#include "UI/SCatty8HUD.h"
#include "Core/Catty8GameMode.h"
#include "Core/Catty8GameInstance.h"
#include "Core/PoolViewPawn.h"
#include "Lobby/LobbyPawn.h"
#include "Lobby/DrunkComponent.h"
#include "Lobby/InteractionComponent.h"
#include "Challenges/DailyChallengeSystem.h"
#include "Core/PoolRulesTypes.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Notifications/SProgressBar.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Brushes/SlateColorBrush.h"
#include "Styling/CoreStyle.h"
#include "EngineUtils.h"
#include "Catty8PoolBilliard.h"

void SCatty8HUD::Construct(const FArguments& InArgs)
{
	GameModePtr = InArgs._GameMode;

	static FSlateColorBrush PanelBrush(FLinearColor(0.f, 0.f, 0.f, 0.55f));

	ChildSlot
	[
		SNew(SOverlay)

		// ---- Top-center: interact prompt ----
		+ SOverlay::Slot()
		.HAlign(HAlign_Center).VAlign(VAlign_Top).Padding(0, 24, 0, 0)
		[
			SNew(SBorder).BorderImage(&PanelBrush).Padding(FMargin(16, 8))
			[
				SAssignNew(PromptText, STextBlock)
				.Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
				.ColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.9f, 0.5f, 1.f)))
				.Text(this, &SCatty8HUD::GetPromptText)
			]
		]

		// ---- Top-right: phase indicator + stats ----
		+ SOverlay::Slot()
		.HAlign(HAlign_Right).VAlign(VAlign_Top).Padding(0, 16, 16, 0)
		[
			SNew(SBorder).BorderImage(&PanelBrush).Padding(FMargin(12, 8))
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right)
				[
					SAssignNew(PhaseText, STextBlock)
					.Font(FCoreStyle::GetDefaultFontStyle("Bold", 14))
					.ColorAndOpacity(FSlateColor(FLinearColor(1.f, 0.5f, 0.8f, 1.f)))
					.Text(this, &SCatty8HUD::GetPhaseText)
				]
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right).Padding(0, 4, 0, 0)
				[
					SAssignNew(StatsText, STextBlock)
					.Font(FCoreStyle::GetDefaultFontStyle("Regular", 11))
					.ColorAndOpacity(FSlateColor(FLinearColor(0.8f, 0.8f, 0.85f, 1.f)))
					.Text(this, &SCatty8HUD::GetStatsText)
				]
			]
		]

		// ---- Bottom-center: rules info (group + style score + fouls) ----
		+ SOverlay::Slot()
		.HAlign(HAlign_Center).VAlign(VAlign_Bottom).Padding(0, 0, 0, 24)
		[
			SNew(SBorder).BorderImage(&PanelBrush).Padding(FMargin(20, 10))
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
				[
					SNew(STextBlock)
					.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
					.ColorAndOpacity(FSlateColor(FLinearColor(0.95f, 0.95f, 0.7f, 1.f)))
					.Text_Lambda([this]() -> FText
					{
						ACatty8GameMode* GM = GameModePtr.Get();
						if (!GM || GM->GetCurrentPhase() != EGamePhase::PoolMatch) { return FText::GetEmpty(); }
						return FText::FromString(FString::Printf(TEXT("YOUR GROUP: %s"),
							*Catty8Rules::GroupLabel(GM->GetPlayerGroup())));
					})
				]
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 4, 0, 0)
				[
					SNew(STextBlock)
					.Font(FCoreStyle::GetDefaultFontStyle("Bold", 22))
					.ColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.85f, 0.45f, 1.f)))
					.Text_Lambda([this]() -> FText
					{
						ACatty8GameMode* GM = GameModePtr.Get();
						if (!GM || GM->GetCurrentPhase() != EGamePhase::PoolMatch) { return FText::GetEmpty(); }
						return FText::FromString(FString::Printf(TEXT("Style: %d   Fouls: %d"),
							GM->GetCurrentMatchScore(), GM->GetFoulCount()));
					})
				]
			]
		]

		// ---- Bottom-left: drunk meter ----
		+ SOverlay::Slot()
		.HAlign(HAlign_Left).VAlign(VAlign_Bottom).Padding(16, 0, 0, 16)
		[
			SNew(SBorder).BorderImage(&PanelBrush).Padding(FMargin(12, 8))
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight()
				[
					SAssignNew(DrunkLabel, STextBlock)
					.Font(FCoreStyle::GetDefaultFontStyle("Bold", 12))
					.ColorAndOpacity(FSlateColor(FLinearColor(1.f, 0.7f, 0.3f, 1.f)))
					.Text(FText::FromString(TEXT("DRUNK")))
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(0, 4, 0, 0)
				[
					SNew(SBox).WidthOverride(220.f).HeightOverride(18.f)
					[
						SAssignNew(DrunkBar, SProgressBar)
						.Percent(this, &SCatty8HUD::GetDrunkPercent)
						.FillColorAndOpacity(this, &SCatty8HUD::GetDrunkBarColor)
					]
				]
			]
		]
	];
}

void SCatty8HUD::RefreshBindings()
{
	DrunkPtr = nullptr;
	InteractPtr = nullptr;

	if (!GameModePtr.IsValid()) { return; }

	UWorld* W = GameModePtr->GetWorld();
	if (!W) { return; }

	// DrunkComponent lives on the lobby pawn (persistent across phase swaps).
	for (TActorIterator<ALobbyPawn> It(W); It; ++It)
	{
		DrunkPtr = (*It)->GetDrunkComponent();
		InteractPtr = (*It)->GetInteractionComponent();
		break;
	}
}

TOptional<float> SCatty8HUD::GetDrunkPercent() const
{
	if (UDrunkComponent* DC = DrunkPtr.Get())
	{
		return DC->GetDrunkFraction01();
	}
	return 0.f;
}

FSlateColor SCatty8HUD::GetDrunkBarColor() const
{
	UDrunkComponent* DC = DrunkPtr.Get();
	if (!DC) { return FSlateColor(FLinearColor(0.4f, 0.6f, 0.3f, 1.f)); }
	const float F = DC->GetDrunkFraction01();
	// Green → yellow → orange → red as drunk rises.
	const FLinearColor Green(0.30f, 0.80f, 0.35f);
	const FLinearColor Red  (0.95f, 0.20f, 0.20f);
	return FSlateColor(FMath::Lerp(Green, Red, F));
}

FText SCatty8HUD::GetPromptText() const
{
	if (UInteractionComponent* IC = InteractPtr.Get())
	{
		const FText Prompt = IC->GetCurrentPrompt();
		if (!Prompt.IsEmpty()) { return Prompt; }
	}
	return FText::GetEmpty();
}

FText SCatty8HUD::GetPhaseText() const
{
	ACatty8GameMode* GM = GameModePtr.Get();
	if (!GM) { return FText::GetEmpty(); }
	switch (GM->GetCurrentPhase())
	{
		case EGamePhase::MainMenu:  return FText::FromString(TEXT("MAIN MENU"));
		case EGamePhase::Lobby:     return FText::FromString(TEXT("LOBBY"));
		case EGamePhase::PoolMatch: return FText::FromString(TEXT("POOL MATCH"));
		case EGamePhase::MatchEnd:  return FText::FromString(TEXT("MATCH END"));
		default:                     return FText::GetEmpty();
	}
}

FText SCatty8HUD::GetStatsText() const
{
	ACatty8GameMode* GM = GameModePtr.Get();
	if (!GM) { return FText::GetEmpty(); }
	if (UCatty8GameInstance* GI = GM->GetGameInstance<UCatty8GameInstance>())
	{
		const FText Diff = GI->GetDifficultyDisplayName(GI->GetSelectedDifficulty());
		return FText::FromString(FString::Printf(
			TEXT("%s\nCats pet: %d   Balls pocketed: %d"),
			*Diff.ToString(), GI->TotalCatsPet, GI->TotalBallsPocketed));
	}
	return FText::GetEmpty();
}

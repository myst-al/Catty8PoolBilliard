// Copyright Catty8 Pool Billiard.

#include "UI/SCatty8MatchEndScreen.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SSpacer.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Images/SImage.h"
#include "Brushes/SlateColorBrush.h"
#include "Styling/CoreStyle.h"
#include "Catty8PoolBilliard.h"

namespace Catty8EndStyle
{
	static const FLinearColor BgColor      (0.02f, 0.02f, 0.04f, 0.92f);
	static const FLinearColor PanelColor   (0.10f, 0.05f, 0.12f, 1.0f);
	static const FLinearColor WinColor     (0.30f, 0.85f, 0.40f, 1.0f);
	static const FLinearColor LoseColor    (0.90f, 0.20f, 0.30f, 1.0f);
	static const FLinearColor BtnPrimary   (0.30f, 0.55f, 0.85f, 1.0f);
	static const FLinearColor BtnDanger    (0.80f, 0.30f, 0.30f, 1.0f);
}

void SCatty8MatchEndScreen::Construct(const FArguments& InArgs)
{
	using namespace Catty8EndStyle;

	Summary = InArgs._Summary;
	OnContinue = InArgs._OnContinueClicked;
	OnRetry = InArgs._OnRetryClicked;
	OnMenu = InArgs._OnMenuClicked;

	const FLinearColor BannerColor =
		(Summary.Result == EMatchResult::Win) ? WinColor : LoseColor;

	const FString BannerLabel =
		(Summary.Result == EMatchResult::Win) ? TEXT("VICTORY")
		: (Summary.Result == EMatchResult::Lose) ? TEXT("DEFEAT")
		: TEXT("FORFEIT");

	const FString StatsString = FString::Printf(
		TEXT("Balls pocketed: %d\nFinal drunk level: %d\nMatch duration: %.0fs"),
		Summary.BallsPocketedThisMatch, Summary.DrunkLevelAtEnd, Summary.MatchDurationSeconds);

	static FSlateColorBrush BgBrush(BgColor);
	static FSlateColorBrush PanelBrush(PanelColor);

	ChildSlot
	[
		SNew(SOverlay)
		+ SOverlay::Slot()
		[
			SNew(SImage).Image(&BgBrush)
		]
		+ SOverlay::Slot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			SNew(SBox)
			.WidthOverride(640.f)
			.HeightOverride(500.f)
			[
				SNew(SBorder).BorderImage(&PanelBrush).Padding(36.f)
				[
					SNew(SVerticalBox)

					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 16)
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 56))
						.ColorAndOpacity(FSlateColor(BannerColor))
						.Text(FText::FromString(BannerLabel))
					]

					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 24)
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Italic", 16))
						.ColorAndOpacity(FSlateColor(FLinearColor(0.85f, 0.85f, 0.90f, 1.f)))
						.AutoWrapText(true)
						.Text(FText::FromString(Summary.FlavorText))
					]

					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 20)
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Regular", 16))
						.ColorAndOpacity(FSlateColor(FLinearColor(0.7f, 0.8f, 0.75f, 1.f)))
						.Text(FText::FromString(StatsString))
					]

					+ SVerticalBox::Slot().FillHeight(1.f)[ SNew(SSpacer) ]

					+ SVerticalBox::Slot().AutoHeight()
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().FillWidth(1.f).Padding(0, 0, 6, 0)
						[
							SNew(SButton)
							.ContentPadding(FMargin(14, 12))
							.HAlign(HAlign_Center)
							.ButtonColorAndOpacity(FSlateColor(BtnPrimary))
							.OnClicked(this, &SCatty8MatchEndScreen::HandleContinue)
							[
								SNew(STextBlock)
								.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
								.ColorAndOpacity(FSlateColor(FLinearColor::White))
								.Text(FText::FromString(TEXT("BACK TO BAR")))
							]
						]
						+ SHorizontalBox::Slot().FillWidth(1.f).Padding(6, 0, 6, 0)
						[
							SNew(SButton)
							.ContentPadding(FMargin(14, 12))
							.HAlign(HAlign_Center)
							.ButtonColorAndOpacity(FSlateColor(BtnPrimary))
							.OnClicked(this, &SCatty8MatchEndScreen::HandleRetry)
							[
								SNew(STextBlock)
								.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
								.ColorAndOpacity(FSlateColor(FLinearColor::White))
								.Text(FText::FromString(TEXT("REPLAY MATCH")))
							]
						]
						+ SHorizontalBox::Slot().FillWidth(1.f).Padding(6, 0, 0, 0)
						[
							SNew(SButton)
							.ContentPadding(FMargin(14, 12))
							.HAlign(HAlign_Center)
							.ButtonColorAndOpacity(FSlateColor(BtnDanger))
							.OnClicked(this, &SCatty8MatchEndScreen::HandleMenu)
							[
								SNew(STextBlock)
								.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
								.ColorAndOpacity(FSlateColor(FLinearColor::White))
								.Text(FText::FromString(TEXT("MAIN MENU")))
							]
						]
					]
				]
			]
		]
	];
}

FReply SCatty8MatchEndScreen::HandleContinue() { OnContinue.ExecuteIfBound(); return FReply::Handled(); }
FReply SCatty8MatchEndScreen::HandleRetry()    { OnRetry.ExecuteIfBound();    return FReply::Handled(); }
FReply SCatty8MatchEndScreen::HandleMenu()     { OnMenu.ExecuteIfBound();     return FReply::Handled(); }

// Copyright Catty8 Pool Billiard.

#include "UI/SCatty8PauseMenu.h"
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

void SCatty8PauseMenu::Construct(const FArguments& InArgs)
{
	OnResume = InArgs._OnResumeClicked;
	OnStats = InArgs._OnStatsClicked;
	OnAchievements = InArgs._OnAchievementsClicked;
	OnSettings = InArgs._OnSettingsClicked;
	OnMainMenu = InArgs._OnMainMenuClicked;
	OnQuit = InArgs._OnQuitClicked;

	static FSlateColorBrush BgBrush(FLinearColor(0.f, 0.f, 0.f, 0.7f));
	static FSlateColorBrush PanelBrush(FLinearColor(0.10f, 0.05f, 0.14f, 1.f));

	auto MakeButton = [](const FString& Label, const FLinearColor& Color, FPointerEventHandler /*unused*/)
	{
		return Label; // helper unused; written inline below for clarity
	};

	ChildSlot
	[
		SNew(SOverlay)
		+ SOverlay::Slot()[ SNew(SImage).Image(&BgBrush) ]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
		[
			SNew(SBox).WidthOverride(460.f).HeightOverride(560.f)
			[
				SNew(SBorder).BorderImage(&PanelBrush).Padding(28.f)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 24)
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 32))
						.ColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.5f, 0.8f, 1.f)))
						.Text(FText::FromString(TEXT("PAUSED")))
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 4)
					[
						SNew(SButton).ContentPadding(FMargin(20, 14)).HAlign(HAlign_Center)
						.ButtonColorAndOpacity(FSlateColor(FLinearColor(0.20f, 0.70f, 0.40f, 1.f)))
						.OnClicked(this, &SCatty8PauseMenu::HandleResume)
						[ SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
						  .ColorAndOpacity(FSlateColor(FLinearColor::White)).Text(FText::FromString(TEXT("RESUME"))) ]
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 4)
					[
						SNew(SButton).ContentPadding(FMargin(20, 14)).HAlign(HAlign_Center)
						.ButtonColorAndOpacity(FSlateColor(FLinearColor(0.85f, 0.65f, 0.30f, 1.f)))
						.OnClicked(this, &SCatty8PauseMenu::HandleStats)
						[ SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
						  .ColorAndOpacity(FSlateColor(FLinearColor::White)).Text(FText::FromString(TEXT("STATS  📊"))) ]
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 4)
					[
						SNew(SButton).ContentPadding(FMargin(20, 14)).HAlign(HAlign_Center)
						.ButtonColorAndOpacity(FSlateColor(FLinearColor(0.85f, 0.55f, 0.30f, 1.f)))
						.OnClicked(this, &SCatty8PauseMenu::HandleAchievements)
						[ SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
						  .ColorAndOpacity(FSlateColor(FLinearColor::White)).Text(FText::FromString(TEXT("ACHIEVEMENTS  🏆"))) ]
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 4)
					[
						SNew(SButton).ContentPadding(FMargin(20, 14)).HAlign(HAlign_Center)
						.ButtonColorAndOpacity(FSlateColor(FLinearColor(0.30f, 0.45f, 0.85f, 1.f)))
						.OnClicked(this, &SCatty8PauseMenu::HandleSettings)
						[ SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
						  .ColorAndOpacity(FSlateColor(FLinearColor::White)).Text(FText::FromString(TEXT("SETTINGS"))) ]
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 4)
					[
						SNew(SButton).ContentPadding(FMargin(20, 14)).HAlign(HAlign_Center)
						.ButtonColorAndOpacity(FSlateColor(FLinearColor(0.45f, 0.30f, 0.55f, 1.f)))
						.OnClicked(this, &SCatty8PauseMenu::HandleMainMenu)
						[ SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
						  .ColorAndOpacity(FSlateColor(FLinearColor::White)).Text(FText::FromString(TEXT("MAIN MENU"))) ]
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 4)
					[
						SNew(SButton).ContentPadding(FMargin(20, 14)).HAlign(HAlign_Center)
						.ButtonColorAndOpacity(FSlateColor(FLinearColor(0.85f, 0.25f, 0.25f, 1.f)))
						.OnClicked(this, &SCatty8PauseMenu::HandleQuit)
						[ SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
						  .ColorAndOpacity(FSlateColor(FLinearColor::White)).Text(FText::FromString(TEXT("QUIT"))) ]
					]
				]
			]
		]
	];
}

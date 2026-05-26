// Copyright Catty8 Pool Billiard.

#include "UI/SCatty8MainMenu.h"
#include "Core/Catty8GameInstance.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SSpacer.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Images/SImage.h"
#include "Styling/CoreStyle.h"
#include "Brushes/SlateColorBrush.h"
#include "Catty8PoolBilliard.h"

namespace Catty8MenuStyle
{
	static const FLinearColor BgColor       (0.05f, 0.02f, 0.08f, 1.0f);
	static const FLinearColor PanelColor    (0.10f, 0.05f, 0.12f, 0.95f);
	static const FLinearColor TitleColor    (1.00f, 0.45f, 0.75f, 1.0f);
	static const FLinearColor BtnIdle       (0.20f, 0.10f, 0.25f, 1.0f);
	static const FLinearColor BtnSelected   (1.00f, 0.45f, 0.30f, 1.0f);
	static const FLinearColor StartColor    (0.20f, 0.80f, 0.40f, 1.0f);
	static const FLinearColor QuitColor     (0.80f, 0.25f, 0.25f, 1.0f);

	static FSlateFontInfo TitleFont()  { return FCoreStyle::GetDefaultFontStyle("Bold", 42); }
	static FSlateFontInfo SubFont()    { return FCoreStyle::GetDefaultFontStyle("Regular", 16); }
	static FSlateFontInfo ButtonFont() { return FCoreStyle::GetDefaultFontStyle("Bold", 18); }
}

void SCatty8MainMenu::Construct(const FArguments& InArgs)
{
	using namespace Catty8MenuStyle;

	GameInstancePtr = InArgs._GameInstance;
	OnStart = InArgs._OnStartClicked;
	OnQuit = InArgs._OnQuitClicked;
	OnStats = InArgs._OnStatsClicked;
	OnAchievements = InArgs._OnAchievementsClicked;

	if (GameInstancePtr.IsValid())
	{
		CurrentSelected = GameInstancePtr->GetSelectedDifficulty();
	}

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
			.WidthOverride(720.f)
			.HeightOverride(620.f)
			[
				SNew(SBorder)
				.BorderImage(&PanelBrush)
				.Padding(36.f)
				[
					SNew(SVerticalBox)

					// ---- Title ----
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 8)
					[
						SNew(STextBlock)
						.Font(TitleFont())
						.ColorAndOpacity(FSlateColor(TitleColor))
						.Text(FText::FromString(TEXT("Catty8 Pool Billiard")))
					]

					// ---- Subtitle ----
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 24)
					[
						SNew(STextBlock)
						.Font(SubFont())
						.ColorAndOpacity(FSlateColor(FLinearColor(0.8f, 0.8f, 0.85f, 1.f)))
						.Text(FText::FromString(TEXT("A bar. Billiards. Cats. Pick your chaos level.")))
					]

					// ---- Difficulty header ----
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left).Padding(0, 0, 0, 6)
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 14))
						.ColorAndOpacity(FSlateColor(FLinearColor(0.6f, 0.6f, 0.7f, 1.f)))
						.Text(FText::FromString(TEXT("CAT CHAOS LEVEL")))
					]

					// ---- 5 difficulty buttons in a column ----
					+ SVerticalBox::Slot().AutoHeight()
					[
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)[ BuildDifficultyButton(ECatDifficulty::VeryEasy) ]
						+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)[ BuildDifficultyButton(ECatDifficulty::Easy)     ]
						+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)[ BuildDifficultyButton(ECatDifficulty::Normal)   ]
						+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)[ BuildDifficultyButton(ECatDifficulty::Hard)     ]
						+ SVerticalBox::Slot().AutoHeight().Padding(0, 2)[ BuildDifficultyButton(ECatDifficulty::VeryHard) ]
					]

					// ---- Tagline (updates as you pick a tier) ----
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left).Padding(2, 18, 0, 6)
					[
						SAssignNew(TaglineText, STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Italic", 14))
						.ColorAndOpacity(FSlateColor(FLinearColor(0.7f, 0.85f, 0.8f, 1.f)))
						.AutoWrapText(true)
						.Text(GameInstancePtr.IsValid()
							? GameInstancePtr->GetDifficultyTagline(CurrentSelected)
							: FText::GetEmpty())
					]

					// ---- Spacer ----
					+ SVerticalBox::Slot().FillHeight(1.f)[ SNew(SSpacer) ]

					// ---- Stats + Achievements secondary buttons ----
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 8, 0, 0)
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().FillWidth(1.f).Padding(0, 0, 6, 0)
						[
							SNew(SButton)
							.ContentPadding(FMargin(14, 10))
							.HAlign(HAlign_Center)
							.ButtonColorAndOpacity(FSlateColor(FLinearColor(0.85f, 0.65f, 0.30f, 1.f)))
							.OnClicked(this, &SCatty8MainMenu::HandleStatsClicked)
							[
								SNew(STextBlock)
								.Font(FCoreStyle::GetDefaultFontStyle("Bold", 14))
								.ColorAndOpacity(FSlateColor(FLinearColor::White))
								.Text(FText::FromString(TEXT("STATS 📊")))
							]
						]
						+ SHorizontalBox::Slot().FillWidth(1.f).Padding(6, 0, 0, 0)
						[
							SNew(SButton)
							.ContentPadding(FMargin(14, 10))
							.HAlign(HAlign_Center)
							.ButtonColorAndOpacity(FSlateColor(FLinearColor(0.85f, 0.55f, 0.30f, 1.f)))
							.OnClicked(this, &SCatty8MainMenu::HandleAchievementsClicked)
							[
								SNew(STextBlock)
								.Font(FCoreStyle::GetDefaultFontStyle("Bold", 14))
								.ColorAndOpacity(FSlateColor(FLinearColor::White))
								.Text(FText::FromString(TEXT("ACHIEVEMENTS 🏆")))
							]
						]
					]

					// ---- Start + Quit buttons row ----
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 12, 0, 0)
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().FillWidth(1.f).Padding(0, 0, 6, 0)
						[
							SNew(SButton)
							.ContentPadding(FMargin(20, 12))
							.HAlign(HAlign_Center)
							.ButtonColorAndOpacity(FSlateColor(StartColor))
							.OnClicked(this, &SCatty8MainMenu::HandleStartClicked)
							[
								SNew(STextBlock)
								.Font(ButtonFont())
								.ColorAndOpacity(FSlateColor(FLinearColor::White))
								.Text(FText::FromString(TEXT("START GAME")))
							]
						]
						+ SHorizontalBox::Slot().FillWidth(0.4f).Padding(6, 0, 0, 0)
						[
							SNew(SButton)
							.ContentPadding(FMargin(20, 12))
							.HAlign(HAlign_Center)
							.ButtonColorAndOpacity(FSlateColor(QuitColor))
							.OnClicked(this, &SCatty8MainMenu::HandleQuitClicked)
							[
								SNew(STextBlock)
								.Font(ButtonFont())
								.ColorAndOpacity(FSlateColor(FLinearColor::White))
								.Text(FText::FromString(TEXT("QUIT")))
							]
						]
					]
				]
			]
		]
	];
}

TSharedRef<SWidget> SCatty8MainMenu::BuildDifficultyButton(ECatDifficulty Difficulty)
{
	const FText DisplayName = GameInstancePtr.IsValid()
		? GameInstancePtr->GetDifficultyDisplayName(Difficulty)
		: FText::FromString(TEXT("Difficulty"));

	return SNew(SButton)
		.ContentPadding(FMargin(16, 10))
		.HAlign(HAlign_Fill)
		.ButtonColorAndOpacity(TAttribute<FSlateColor>::Create(
			TAttribute<FSlateColor>::FGetter::CreateSP(this, &SCatty8MainMenu::GetDifficultyButtonColor, Difficulty)))
		.OnClicked(this, &SCatty8MainMenu::HandleDifficultyClicked, Difficulty)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 12, 0)
			[
				SNew(STextBlock)
				.Font(Catty8MenuStyle::ButtonFont())
				.ColorAndOpacity(FSlateColor(FLinearColor::White))
				.Text(FText::FromString(FString::Printf(TEXT("%d."), (int32)Difficulty + 1)))
			]
			+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Font(Catty8MenuStyle::ButtonFont())
				.ColorAndOpacity(FSlateColor(FLinearColor::White))
				.Text(DisplayName)
			]
		];
}

FSlateColor SCatty8MainMenu::GetDifficultyButtonColor(ECatDifficulty Difficulty) const
{
	return FSlateColor(Difficulty == CurrentSelected
		? Catty8MenuStyle::BtnSelected
		: Catty8MenuStyle::BtnIdle);
}

FReply SCatty8MainMenu::HandleDifficultyClicked(ECatDifficulty Difficulty)
{
	CurrentSelected = Difficulty;
	if (UCatty8GameInstance* GI = GameInstancePtr.Get())
	{
		GI->SetSelectedDifficulty(Difficulty);
	}
	RefreshTagline();
	return FReply::Handled();
}

void SCatty8MainMenu::RefreshTagline()
{
	if (TaglineText.IsValid() && GameInstancePtr.IsValid())
	{
		TaglineText->SetText(GameInstancePtr->GetDifficultyTagline(CurrentSelected));
	}
}

FReply SCatty8MainMenu::HandleStartClicked()
{
	if (UCatty8GameInstance* GI = GameInstancePtr.Get())
	{
		GI->SetSelectedDifficulty(CurrentSelected);
		GI->NotifyMainMenuDismissed();
	}
	OnStart.ExecuteIfBound();
	return FReply::Handled();
}

FReply SCatty8MainMenu::HandleQuitClicked()
{
	OnQuit.ExecuteIfBound();
	return FReply::Handled();
}

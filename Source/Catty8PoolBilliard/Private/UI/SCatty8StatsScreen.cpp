// Copyright Catty8 Pool Billiard.

#include "UI/SCatty8StatsScreen.h"
#include "Core/Catty8GameInstance.h"
#include "Achievements/AchievementSystem.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SUniformGridPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Images/SImage.h"
#include "Brushes/SlateColorBrush.h"
#include "Styling/CoreStyle.h"

void SCatty8StatsScreen::Construct(const FArguments& InArgs)
{
	GameInstancePtr = InArgs._GameInstance;
	OnBack = InArgs._OnBackClicked;

	static FSlateColorBrush BgBrush(FLinearColor(0.f, 0.f, 0.f, 0.92f));
	static FSlateColorBrush PanelBrush(FLinearColor(0.08f, 0.04f, 0.12f, 1.f));
	static FSlateColorBrush CardBrush(FLinearColor(0.14f, 0.08f, 0.18f, 1.f));

	UCatty8GameInstance* GI = GameInstancePtr.Get();
	const int32 TotalAchievements = GI && GI->Achievements ? GI->Achievements->GetUnlocked().Num() : 0;
	const int32 TotalAchievementMax = (int32)EAchievementId::MAX;

	const int32 Wins   = GI ? GI->TotalWins        : 0;
	const int32 Losses = GI ? GI->TotalLosses      : 0;
	const int32 Curr   = GI ? GI->CurrentStreak    : 0;
	const int32 Best   = GI ? GI->BestWinStreak    : 0;
	const int32 Cats   = GI ? GI->TotalCatsPet     : 0;
	const int32 Balls  = GI ? GI->TotalBallsPocketed: 0;
	const int32 Runs   = GI ? GI->TotalRunsCompleted: 0;
	const float WinRate = (Wins + Losses) > 0 ? (100.f * Wins) / (Wins + Losses) : 0.f;

	auto MakeStatCard = [&](const FString& Label, const FString& Value, const FLinearColor& Accent) -> TSharedRef<SWidget>
	{
		return SNew(SBorder).BorderImage(&CardBrush).Padding(16.f)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()
			[
				SNew(STextBlock)
				.Font(FCoreStyle::GetDefaultFontStyle("Bold", 11))
				.ColorAndOpacity(FSlateColor(FLinearColor(0.65f, 0.65f, 0.70f, 1.f)))
				.Text(FText::FromString(Label))
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 8, 0, 0)
			[
				SNew(STextBlock)
				.Font(FCoreStyle::GetDefaultFontStyle("Bold", 28))
				.ColorAndOpacity(FSlateColor(Accent))
				.Text(FText::FromString(Value))
			]
		];
	};

	const FString StreakLabel = (Curr > 0) ? FString::Printf(TEXT("W%d"), Curr)
		: (Curr < 0) ? FString::Printf(TEXT("L%d"), -Curr)
		: TEXT("—");
	const FLinearColor StreakColor = (Curr > 0) ? FLinearColor(0.30f, 0.85f, 0.40f, 1.f)
		: (Curr < 0) ? FLinearColor(0.90f, 0.30f, 0.30f, 1.f)
		: FLinearColor(0.6f, 0.6f, 0.65f, 1.f);

	TSharedRef<SUniformGridPanel> Grid = SNew(SUniformGridPanel).SlotPadding(FMargin(10.f));
	Grid->AddSlot(0, 0)[ MakeStatCard(TEXT("WINS"),            FString::FromInt(Wins),   FLinearColor(0.30f, 0.85f, 0.40f, 1.f)) ];
	Grid->AddSlot(1, 0)[ MakeStatCard(TEXT("LOSSES"),          FString::FromInt(Losses), FLinearColor(0.90f, 0.30f, 0.30f, 1.f)) ];
	Grid->AddSlot(2, 0)[ MakeStatCard(TEXT("WIN RATE"),        FString::Printf(TEXT("%.0f%%"), WinRate), FLinearColor(1.0f, 0.85f, 0.45f, 1.f)) ];
	Grid->AddSlot(0, 1)[ MakeStatCard(TEXT("CURRENT STREAK"),  StreakLabel,              StreakColor) ];
	Grid->AddSlot(1, 1)[ MakeStatCard(TEXT("BEST WIN STREAK"), FString::FromInt(Best),   FLinearColor(0.85f, 0.65f, 1.0f, 1.f)) ];
	Grid->AddSlot(2, 1)[ MakeStatCard(TEXT("MATCHES PLAYED"),  FString::FromInt(Runs),   FLinearColor(0.75f, 0.85f, 0.95f, 1.f)) ];
	Grid->AddSlot(0, 2)[ MakeStatCard(TEXT("BALLS POCKETED"),  FString::FromInt(Balls),  FLinearColor(0.85f, 0.55f, 0.20f, 1.f)) ];
	Grid->AddSlot(1, 2)[ MakeStatCard(TEXT("CATS PET"),        FString::FromInt(Cats),   FLinearColor(1.0f, 0.7f, 0.85f, 1.f)) ];
	Grid->AddSlot(2, 2)[ MakeStatCard(TEXT("ACHIEVEMENTS"),    FString::Printf(TEXT("%d / %d"), TotalAchievements, TotalAchievementMax), FLinearColor(1.0f, 0.85f, 0.45f, 1.f)) ];

	ChildSlot
	[
		SNew(SOverlay)
		+ SOverlay::Slot()[ SNew(SImage).Image(&BgBrush) ]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
		[
			SNew(SBox).WidthOverride(820.f).HeightOverride(620.f)
			[
				SNew(SBorder).BorderImage(&PanelBrush).Padding(32.f)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 18)
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 28))
						.ColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.5f, 0.8f, 1.f)))
						.Text(FText::FromString(TEXT("LIFETIME STATS 📊")))
					]
					+ SVerticalBox::Slot().FillHeight(1.f)[ Grid ]
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 18, 0, 0)
					[
						SNew(SBox).WidthOverride(200.f)
						[
							SNew(SButton)
							.ContentPadding(FMargin(20, 12)).HAlign(HAlign_Center)
							.ButtonColorAndOpacity(FSlateColor(FLinearColor(0.3f, 0.6f, 0.9f, 1.f)))
							.OnClicked(this, &SCatty8StatsScreen::HandleBack)
							[
								SNew(STextBlock)
								.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
								.ColorAndOpacity(FSlateColor(FLinearColor::White))
								.Text(FText::FromString(TEXT("BACK")))
							]
						]
					]
				]
			]
		]
	];
}

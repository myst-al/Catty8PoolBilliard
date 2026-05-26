// Copyright Catty8 Pool Billiard.

#include "UI/SCatty8AchievementGallery.h"
#include "Core/Catty8GameInstance.h"
#include "Achievements/AchievementSystem.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Layout/SUniformGridPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Images/SImage.h"
#include "Brushes/SlateColorBrush.h"
#include "Styling/CoreStyle.h"

void SCatty8AchievementGallery::Construct(const FArguments& InArgs)
{
	GameInstancePtr = InArgs._GameInstance;
	OnBack = InArgs._OnBackClicked;

	static FSlateColorBrush BgBrush(FLinearColor(0.f, 0.f, 0.f, 0.92f));
	static FSlateColorBrush PanelBrush(FLinearColor(0.08f, 0.04f, 0.12f, 1.f));
	static FSlateColorBrush UnlockedBrush(FLinearColor(0.15f, 0.10f, 0.20f, 1.f));
	static FSlateColorBrush LockedBrush(FLinearColor(0.05f, 0.05f, 0.07f, 1.f));

	TSharedRef<SUniformGridPanel> Grid = SNew(SUniformGridPanel).SlotPadding(FMargin(8.f));

	UCatty8GameInstance* GI = GameInstancePtr.Get();
	if (GI && GI->Achievements)
	{
		int32 Unlocked = 0;
		const int32 Cols = 3;
		const int32 Total = (int32)EAchievementId::MAX;

		for (int32 IdxNum = 0; IdxNum < Total; ++IdxNum)
		{
			const EAchievementId Id = static_cast<EAchievementId>(IdxNum);
			const FAchievementDef Def = GI->Achievements->GetDefinition(Id);
			const bool bUnlocked = GI->Achievements->IsUnlocked(Id);
			if (bUnlocked) { Unlocked++; }

			const FLinearColor TitleColor = bUnlocked
				? FLinearColor(1.0f, 0.85f, 0.45f, 1.f)
				: FLinearColor(0.45f, 0.45f, 0.50f, 1.f);
			const FLinearColor DescColor = bUnlocked
				? FLinearColor(0.85f, 0.85f, 0.90f, 1.f)
				: FLinearColor(0.40f, 0.40f, 0.45f, 1.f);

			const int32 Row = IdxNum / Cols;
			const int32 Col = IdxNum % Cols;
			Grid->AddSlot(Col, Row)
			[
				SNew(SBorder).BorderImage(bUnlocked ? &UnlockedBrush : &LockedBrush).Padding(14.f)
				[
					SNew(SHorizontalBox)
					+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 12, 0)
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Regular", 32))
						.ColorAndOpacity(FSlateColor(bUnlocked ? FLinearColor::White : FLinearColor(0.4f, 0.4f, 0.4f, 1.f)))
						.Text(FText::FromString(bUnlocked ? Def.Emoji : TEXT("🔒")))
					]
					+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)
					[
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().AutoHeight()
						[
							SNew(STextBlock)
							.Font(FCoreStyle::GetDefaultFontStyle("Bold", 14))
							.ColorAndOpacity(FSlateColor(TitleColor))
							.Text(FText::FromString(bUnlocked ? Def.Title : TEXT("???")))
						]
						+ SVerticalBox::Slot().AutoHeight().Padding(0, 4, 0, 0)
						[
							SNew(STextBlock)
							.Font(FCoreStyle::GetDefaultFontStyle("Regular", 11))
							.ColorAndOpacity(FSlateColor(DescColor))
							.AutoWrapText(true)
							.Text(FText::FromString(Def.Description))
						]
					]
				]
			];
		}

		const FString Header = FString::Printf(TEXT("ACHIEVEMENTS 🏆   (%d / %d)"), Unlocked, Total);
		ChildSlot
		[
			SNew(SOverlay)
			+ SOverlay::Slot()[ SNew(SImage).Image(&BgBrush) ]
			+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
			[
				SNew(SBox).WidthOverride(900.f).HeightOverride(640.f)
				[
					SNew(SBorder).BorderImage(&PanelBrush).Padding(32.f)
					[
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 20)
						[
							SNew(STextBlock)
							.Font(FCoreStyle::GetDefaultFontStyle("Bold", 26))
							.ColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.5f, 0.8f, 1.f)))
							.Text(FText::FromString(Header))
						]
						+ SVerticalBox::Slot().FillHeight(1.f)
						[
							SNew(SScrollBox)
							+ SScrollBox::Slot()[ Grid ]
						]
						+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 16, 0, 0)
						[
							SNew(SBox).WidthOverride(200.f)
							[
								SNew(SButton)
								.ContentPadding(FMargin(20, 12)).HAlign(HAlign_Center)
								.ButtonColorAndOpacity(FSlateColor(FLinearColor(0.3f, 0.6f, 0.9f, 1.f)))
								.OnClicked(this, &SCatty8AchievementGallery::HandleBack)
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
}

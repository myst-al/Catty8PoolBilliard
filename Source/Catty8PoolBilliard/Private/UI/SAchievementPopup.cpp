// Copyright Catty8 Pool Billiard.

#include "UI/SAchievementPopup.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Images/SImage.h"
#include "Brushes/SlateColorBrush.h"
#include "Styling/CoreStyle.h"

void SAchievementPopup::Construct(const FArguments& InArgs)
{
	const FAchievementDef Def = InArgs._Definition;

	static FSlateColorBrush PanelBrush(FLinearColor(0.08f, 0.04f, 0.12f, 0.95f));
	static FSlateColorBrush AccentBrush(FLinearColor(1.0f, 0.7f, 0.3f, 1.0f));

	ChildSlot
	[
		SNew(SBox).WidthOverride(360.f).HeightOverride(90.f)
		[
			SNew(SOverlay)
			+ SOverlay::Slot()[ SNew(SImage).Image(&PanelBrush) ]
			+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Fill)
			[
				SNew(SBox).WidthOverride(6.f)[ SNew(SImage).Image(&AccentBrush) ]
			]
			+ SOverlay::Slot().Padding(FMargin(18, 10))
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 14, 0)
				[
					SNew(STextBlock)
					.Font(FCoreStyle::GetDefaultFontStyle("Regular", 36))
					.Text(FText::FromString(Def.Emoji))
				]
				+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight()
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 10))
						.ColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.7f, 0.3f, 1.f)))
						.Text(FText::FromString(TEXT("ACHIEVEMENT UNLOCKED")))
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2, 0, 0)
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
						.ColorAndOpacity(FSlateColor(FLinearColor::White))
						.Text(FText::FromString(Def.Title))
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 2, 0, 0)
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Regular", 11))
						.ColorAndOpacity(FSlateColor(FLinearColor(0.8f, 0.8f, 0.85f, 1.f)))
						.AutoWrapText(true)
						.Text(FText::FromString(Def.Description))
					]
				]
			]
		]
	];
}

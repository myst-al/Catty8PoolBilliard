// Copyright Catty8 Pool Billiard.

#include "UI/SCatty8CatCollection.h"
#include "Core/Catty8GameInstance.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Layout/SUniformGridPanel.h"
#include "Widgets/Layout/SSpacer.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Images/SImage.h"
#include "Brushes/SlateColorBrush.h"
#include "Styling/CoreStyle.h"
#include "Catty8PoolBilliard.h"

void SCatty8CatCollection::Construct(const FArguments& InArgs)
{
	GameInstancePtr = InArgs._GameInstance;
	OnBack = InArgs._OnBackClicked;

	static FSlateColorBrush BgBrush(FLinearColor(0.f, 0.f, 0.f, 0.92f));
	static FSlateColorBrush PanelBrush(FLinearColor(0.08f, 0.04f, 0.12f, 1.f));
	static FSlateColorBrush CardBrush(FLinearColor(0.15f, 0.08f, 0.20f, 1.f));

	// Pull cat list from game instance.
	TSharedRef<SUniformGridPanel> Grid = SNew(SUniformGridPanel)
		.SlotPadding(FMargin(8.f));

	UCatty8GameInstance* GI = GameInstancePtr.Get();
	if (GI)
	{
		const TArray<FCatEncounterInfo>& Cats = GI->GetEncounteredCats();
		const int32 Cols = 3;
		for (int32 Idx = 0; Idx < Cats.Num(); ++Idx)
		{
			const FCatEncounterInfo& Info = Cats[Idx];
			const int32 Row = Idx / Cols;
			const int32 Col = Idx % Cols;
			Grid->AddSlot(Col, Row)
			[
				SNew(SBorder).BorderImage(&CardBrush).Padding(12.f)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight()
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
						.ColorAndOpacity(FSlateColor(Info.Tint))
						.Text(FText::FromString(Info.DisplayName))
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 6, 0, 0)
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Regular", 12))
						.ColorAndOpacity(FSlateColor(FLinearColor(0.8f, 0.8f, 0.85f, 1.f)))
						.Text(FText::FromString(FString::Printf(
							TEXT("Size: %.1f×\nEncounters: %d\nTimes pet: %d"),
							Info.SizeScale, Info.TimesEncountered, Info.TimesPet)))
					]
				]
			];
		}
		if (Cats.Num() == 0)
		{
			Grid->AddSlot(0, 0)
			[
				SNew(STextBlock)
				.Font(FCoreStyle::GetDefaultFontStyle("Italic", 14))
				.ColorAndOpacity(FSlateColor(FLinearColor(0.7f, 0.7f, 0.75f, 1.f)))
				.Text(FText::FromString(TEXT("Belum ada kucing yang ketemu. Main dulu yuk.")))
			];
		}
	}

	ChildSlot
	[
		SNew(SOverlay)
		+ SOverlay::Slot()[ SNew(SImage).Image(&BgBrush) ]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
		[
			SNew(SBox).WidthOverride(820.f).HeightOverride(600.f)
			[
				SNew(SBorder).BorderImage(&PanelBrush).Padding(32.f)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 20)
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 28))
						.ColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.5f, 0.8f, 1.f)))
						.Text(FText::FromString(TEXT("CAT COLLECTION 🐈")))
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
							.OnClicked(this, &SCatty8CatCollection::HandleBack)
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

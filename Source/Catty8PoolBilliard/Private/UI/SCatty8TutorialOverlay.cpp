// Copyright Catty8 Pool Billiard.

#include "UI/SCatty8TutorialOverlay.h"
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

namespace
{
	struct FTutorialPage
	{
		FString Title;
		FString Body;
	};
	static const FTutorialPage TutorialPages[] = {
		{ TEXT("Welcome to Catty8! 🐈"),
		  TEXT("Bar yang penuh kucing dan billiard.\n\nPakai mouse untuk lihat sekitar, WASD untuk jalan.\nCari marker berwarna di lantai untuk berinteraksi.") },

		{ TEXT("Drink, Smoke, Music"),
		  TEXT("Dekati marker kuning (bar counter) → tekan E untuk pesan minuman.\nMarker abu-abu = ashtray, untuk rokok.\nMarker merah di pojok = jukebox, ganti mood musik.\n\nDrunk meter di kiri bawah akan naik. Hati-hati — terlalu mabuk bikin aim bola goyang!") },

		{ TEXT("Main Billiard"),
		  TEXT("Dekati bola hijau kecil dekat meja → tekan E untuk masuk mode billiard.\n\nMouse → arah aim (stick mengikuti cursor)\nHold left-click → charge power\nRelease → tembak\nSpace → reset cue ball kalau scratch") },

		{ TEXT("Pet The Cats 🐱"),
		  TEXT("Kucing di bar akan ganggu kamu sesuai difficulty.\nKalau dekat dengan kucing, tekan F untuk usap-usap.\n\nUsapan menaikkan CalmMeter mereka — kucing yang calm tidak menyerang.\nTapi awas: terlalu lama mengusap = kucing marah!\n\nTekan C kapanpun untuk lihat Cat Collection.\nEsc = Pause Menu.") },
	};
	static const int32 NumPages = UE_ARRAY_COUNT(TutorialPages);
}

void SCatty8TutorialOverlay::Construct(const FArguments& InArgs)
{
	OnDismissed = InArgs._OnDismissed;
	CurrentPage = 0;

	static FSlateColorBrush BgBrush(FLinearColor(0.f, 0.f, 0.f, 0.85f));
	static FSlateColorBrush PanelBrush(FLinearColor(0.12f, 0.06f, 0.18f, 1.f));

	ChildSlot
	[
		SNew(SOverlay)
		+ SOverlay::Slot()[ SNew(SImage).Image(&BgBrush) ]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
		[
			SNew(SBox).WidthOverride(720.f).HeightOverride(560.f)
			[
				SNew(SBorder).BorderImage(&PanelBrush).Padding(36.f)
				[
					SNew(SVerticalBox)

					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 18)
					[
						SAssignNew(TitleText, STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 32))
						.ColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.5f, 0.8f, 1.f)))
						.Text(FText::FromString(TutorialPages[0].Title))
					]

					+ SVerticalBox::Slot().FillHeight(1.f).HAlign(HAlign_Center)
					[
						SAssignNew(BodyText, STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Regular", 16))
						.ColorAndOpacity(FSlateColor(FLinearColor(0.9f, 0.9f, 0.95f, 1.f)))
						.AutoWrapText(true)
						.Justification(ETextJustify::Center)
						.Text(FText::FromString(TutorialPages[0].Body))
					]

					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 16, 0, 0)
					[
						SAssignNew(PageIndicator, STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 12))
						.ColorAndOpacity(FSlateColor(FLinearColor(0.5f, 0.5f, 0.55f, 1.f)))
						.Text(FText::FromString(FString::Printf(TEXT("1 / %d"), NumPages)))
					]

					+ SVerticalBox::Slot().AutoHeight().Padding(0, 18, 0, 0)
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().FillWidth(1.f).Padding(0, 0, 6, 0)
						[
							SNew(SButton).ContentPadding(FMargin(20, 12)).HAlign(HAlign_Center)
							.ButtonColorAndOpacity(FSlateColor(FLinearColor(0.5f, 0.3f, 0.6f, 1.f)))
							.OnClicked(this, &SCatty8TutorialOverlay::HandleSkip)
							[
								SNew(STextBlock)
								.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
								.ColorAndOpacity(FSlateColor(FLinearColor::White))
								.Text(FText::FromString(TEXT("SKIP")))
							]
						]
						+ SHorizontalBox::Slot().FillWidth(2.f).Padding(6, 0, 0, 0)
						[
							SNew(SButton).ContentPadding(FMargin(20, 12)).HAlign(HAlign_Center)
							.ButtonColorAndOpacity(FSlateColor(FLinearColor(0.20f, 0.70f, 0.40f, 1.f)))
							.OnClicked(this, &SCatty8TutorialOverlay::HandleNext)
							[
								SAssignNew(NextBtnLabel, STextBlock)
								.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
								.ColorAndOpacity(FSlateColor(FLinearColor::White))
								.Text(FText::FromString(TEXT("NEXT →")))
							]
						]
					]
				]
			]
		]
	];
}

void SCatty8TutorialOverlay::RefreshPage()
{
	if (CurrentPage < 0 || CurrentPage >= NumPages) { return; }
	if (TitleText) { TitleText->SetText(FText::FromString(TutorialPages[CurrentPage].Title)); }
	if (BodyText)  { BodyText->SetText(FText::FromString(TutorialPages[CurrentPage].Body)); }
	if (PageIndicator) { PageIndicator->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), CurrentPage + 1, NumPages))); }
	if (NextBtnLabel)
	{
		NextBtnLabel->SetText(FText::FromString(
			(CurrentPage == NumPages - 1) ? TEXT("GOT IT!") : TEXT("NEXT →")));
	}
}

FReply SCatty8TutorialOverlay::HandleNext()
{
	if (CurrentPage >= NumPages - 1)
	{
		OnDismissed.ExecuteIfBound();
		return FReply::Handled();
	}
	CurrentPage++;
	RefreshPage();
	return FReply::Handled();
}

FReply SCatty8TutorialOverlay::HandleSkip()
{
	OnDismissed.ExecuteIfBound();
	return FReply::Handled();
}

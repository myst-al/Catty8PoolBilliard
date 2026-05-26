// Copyright Catty8 Pool Billiard.

#include "UI/SCatty8SettingsMenu.h"
#include "Core/Catty8GameInstance.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SSpacer.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SSlider.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Images/SImage.h"
#include "Brushes/SlateColorBrush.h"
#include "Styling/CoreStyle.h"
#include "Catty8PoolBilliard.h"

namespace
{
	// Build a labelled slider row. Helper kept simple — no captured TFunctions, just
	// direct member-pointer style lambdas (avoids UE 5.7 lvalue/rvalue mismatch).
	template <typename FGet, typename FSet>
	TSharedRef<SWidget> BuildSliderRow(
		const FString& Label,
		TSharedPtr<STextBlock>& OutValueText,
		FGet Getter, FSet Setter,
		float MinV, float MaxV)
	{
		return SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 16, 0)
			[
				SNew(SBox).WidthOverride(180.f)
				[
					SNew(STextBlock)
					.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
					.ColorAndOpacity(FSlateColor(FLinearColor(0.9f, 0.9f, 0.95f, 1.f)))
					.Text(FText::FromString(Label))
				]
			]
			+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)
			[
				SNew(SBox).WidthOverride(260.f)
				[
					SNew(SSlider)
					.MinValue(MinV).MaxValue(MaxV)
					.Value_Lambda(MoveTemp(Getter))
					.OnValueChanged_Lambda(MoveTemp(Setter))
				]
			]
			+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(16, 0, 0, 0)
			[
				SAssignNew(OutValueText, STextBlock)
				.Font(FCoreStyle::GetDefaultFontStyle("Regular", 14))
				.ColorAndOpacity(FSlateColor(FLinearColor(0.7f, 1.0f, 0.7f, 1.f)))
				.Text(FText::FromString(TEXT("--")))
			];
	}
}

void SCatty8SettingsMenu::Construct(const FArguments& InArgs)
{
	GameInstancePtr = InArgs._GameInstance;
	OnBack = InArgs._OnBackClicked;

	static FSlateColorBrush BgBrush(FLinearColor(0.f, 0.f, 0.f, 0.85f));
	static FSlateColorBrush PanelBrush(FLinearColor(0.08f, 0.04f, 0.12f, 1.f));

	// Local typed lambdas — captured by value to avoid lvalue binding issues with TFunction.
	auto GetVol  = [this]() { return GetVolume();      };
	auto SetVol  = [this](float V) { OnVolumeChanged(V); };
	auto GetSen  = [this]() { return GetSensitivity(); };
	auto SetSen  = [this](float V) { OnSensitivityChanged(V); };
	auto GetBrt  = [this]() { return GetBrightness();  };
	auto SetBrt  = [this](float V) { OnBrightnessChanged(V); };

	ChildSlot
	[
		SNew(SOverlay)
		+ SOverlay::Slot()[ SNew(SImage).Image(&BgBrush) ]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
		[
			SNew(SBox).WidthOverride(640.f).HeightOverride(500.f)
			[
				SNew(SBorder).BorderImage(&PanelBrush).Padding(32.f)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 0, 0, 24)
					[
						SNew(STextBlock)
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 28))
						.ColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.5f, 0.8f, 1.f)))
						.Text(FText::FromString(TEXT("SETTINGS")))
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 8)
					[
						BuildSliderRow(TEXT("Master Volume"), VolumeText, GetVol, SetVol, 0.f, 2.0f)
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 8)
					[
						BuildSliderRow(TEXT("Mouse Sensitivity"), SensText, GetSen, SetSen, 0.1f, 4.0f)
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 8)
					[
						BuildSliderRow(TEXT("Brightness"), BrightnessText, GetBrt, SetBrt, 0.5f, 2.0f)
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 16)
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 16, 0)
						[
							SNew(SBox).WidthOverride(180.f)
							[
								SNew(STextBlock)
								.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
								.ColorAndOpacity(FSlateColor(FLinearColor(0.9f, 0.9f, 0.95f, 1.f)))
								.Text(FText::FromString(TEXT("Dynamic Difficulty")))
							]
						]
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
						[
							SNew(SCheckBox)
							.IsChecked_Lambda([this]()
							{
								UCatty8GameInstance* GI = GameInstancePtr.Get();
								return (GI && GI->Settings.bDynamicDifficulty) ? ECheckBoxState::Checked : ECheckBoxState::Unchecked;
							})
							.OnCheckStateChanged_Lambda([this](ECheckBoxState NewState)
							{
								if (UCatty8GameInstance* GI = GameInstancePtr.Get())
								{
									GI->Settings.bDynamicDifficulty = (NewState == ECheckBoxState::Checked);
								}
							})
						]
						+ SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center).Padding(12, 0, 0, 0)
						[
							SNew(STextBlock)
							.Font(FCoreStyle::GetDefaultFontStyle("Italic", 11))
							.ColorAndOpacity(FSlateColor(FLinearColor(0.7f, 0.75f, 0.8f, 1.f)))
							.AutoWrapText(true)
							.Text(FText::FromString(TEXT("Cat count auto-adjusts: 3+ wins = +1, 3+ losses = -1.")))
						]
					]
					+ SVerticalBox::Slot().FillHeight(1.f)[ SNew(SSpacer) ]
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0, 16, 0, 0)
					[
						SNew(SBox).WidthOverride(200.f)
						[
							SNew(SButton)
							.ContentPadding(FMargin(20, 12)).HAlign(HAlign_Center)
							.ButtonColorAndOpacity(FSlateColor(FLinearColor(0.3f, 0.6f, 0.9f, 1.f)))
							.OnClicked(this, &SCatty8SettingsMenu::HandleBack)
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

void SCatty8SettingsMenu::OnVolumeChanged(float Value)
{
	if (UCatty8GameInstance* GI = GameInstancePtr.Get()) { GI->SetMasterVolume(Value); }
}
void SCatty8SettingsMenu::OnSensitivityChanged(float Value)
{
	if (UCatty8GameInstance* GI = GameInstancePtr.Get()) { GI->SetMouseSensitivity(Value); }
}
void SCatty8SettingsMenu::OnBrightnessChanged(float Value)
{
	if (UCatty8GameInstance* GI = GameInstancePtr.Get())
	{
		GI->Settings.Brightness = Value;
		GI->ApplySettings();
	}
}
FReply SCatty8SettingsMenu::HandleBack() { OnBack.ExecuteIfBound(); return FReply::Handled(); }

float SCatty8SettingsMenu::GetVolume() const      { UCatty8GameInstance* GI = GameInstancePtr.Get(); return GI ? GI->Settings.MasterVolume : 1.f; }
float SCatty8SettingsMenu::GetSensitivity() const { UCatty8GameInstance* GI = GameInstancePtr.Get(); return GI ? GI->Settings.MouseSensitivity : 1.f; }
float SCatty8SettingsMenu::GetBrightness() const  { UCatty8GameInstance* GI = GameInstancePtr.Get(); return GI ? GI->Settings.Brightness : 1.f; }

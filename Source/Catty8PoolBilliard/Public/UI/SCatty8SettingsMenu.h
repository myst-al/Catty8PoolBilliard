// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"

class UCatty8GameInstance;
class STextBlock;

DECLARE_DELEGATE(FOnSettingsBack)

class CATTY8POOLBILLIARD_API SCatty8SettingsMenu : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SCatty8SettingsMenu) {}
		SLATE_ARGUMENT(TWeakObjectPtr<UCatty8GameInstance>, GameInstance)
		SLATE_EVENT(FOnSettingsBack, OnBackClicked)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	TWeakObjectPtr<UCatty8GameInstance> GameInstancePtr;
	FOnSettingsBack OnBack;

	TSharedPtr<STextBlock> VolumeText;
	TSharedPtr<STextBlock> SensText;
	TSharedPtr<STextBlock> BrightnessText;

	void OnVolumeChanged(float Value);
	void OnSensitivityChanged(float Value);
	void OnBrightnessChanged(float Value);
	FReply HandleBack();

	float GetVolume() const;
	float GetSensitivity() const;
	float GetBrightness() const;
};

// Copyright Catty8 Pool Billiard.

#include "Core/Catty8PlayerController.h"
#include "Core/Catty8GameInstance.h"
#include "Core/Catty8GameMode.h"
#include "UI/SCatty8PauseMenu.h"
#include "UI/SCatty8SettingsMenu.h"
#include "UI/SCatty8CatCollection.h"
#include "UI/SCatty8StatsScreen.h"
#include "UI/SCatty8AchievementGallery.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Engine/GameViewportClient.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UnrealClient.h"
#include "Catty8PoolBilliard.h"

void ACatty8PlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController()) { return; }

	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (Subsystem)
	{
		if (UInputMappingContext* Mapping = DefaultMappingContext.LoadSynchronous())
		{
			Subsystem->AddMappingContext(Mapping, 0);
		}
	}

	// Apply persisted settings on first possession.
	if (UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>())
	{
		GI->ApplySettings();
	}
}

void ACatty8PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	if (!InputComponent) { return; }
	// Legacy bind: Escape toggles pause. We also expose C for cat collection from anywhere.
	InputComponent->BindAction(TEXT("PauseGame"), IE_Pressed, this, &ACatty8PlayerController::TogglePauseMenu)
		.bExecuteWhenPaused = true;
	InputComponent->BindAction(TEXT("CatCollection"), IE_Pressed, this, &ACatty8PlayerController::OpenCatCollection);
	InputComponent->BindAction(TEXT("TakePhoto"), IE_Pressed, this, &ACatty8PlayerController::TakePhoto);
}

void ACatty8PlayerController::TakePhoto()
{
	// Use Unreal's screenshot pipeline. The image is written to:
	//   Saved/Screenshots/Windows/HighresScreenshot_<n>.png
	const FString Stamp = FDateTime::Now().ToString();
	const FString FileName = FString::Printf(TEXT("Catty8_%s.png"), *Stamp);
	FScreenshotRequest::RequestScreenshot(FileName, /*bInShowUI*/ true, /*bAddFilenameSuffix*/ false);
	UE_LOG(LogCatty8, Log, TEXT("Screenshot requested: %s"), *FileName);
}

void ACatty8PlayerController::TogglePauseMenu()
{
	UWorld* W = GetWorld();
	if (!W) { return; }
	UGameViewportClient* VP = W->GetGameViewport();
	if (!VP) { return; }

	if (bGamePaused)
	{
		// Resume
		if (PauseWidget.IsValid()) { VP->RemoveViewportWidgetContent(PauseWidget.ToSharedRef()); PauseWidget.Reset(); }
		UGameplayStatics::SetGamePaused(this, false);
		bShowMouseCursor = true;
		FInputModeGameAndUI Mode;
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		SetInputMode(Mode);
		bGamePaused = false;
		return;
	}

	// Show pause overlay.
	PauseWidget = SNew(SCatty8PauseMenu)
		.OnResumeClicked      (FOnPauseResume::CreateUObject(this, &ACatty8PlayerController::TogglePauseMenu))
		.OnStatsClicked       (FOnPauseStats::CreateUObject(this, &ACatty8PlayerController::OpenStatsScreen))
		.OnAchievementsClicked(FOnPauseAchievements::CreateUObject(this, &ACatty8PlayerController::OpenAchievementGallery))
		.OnSettingsClicked    (FOnPauseSettings::CreateUObject(this, &ACatty8PlayerController::OpenSettingsMenu))
		.OnMainMenuClicked    (FOnPauseMainMenu::CreateLambda([this]()
		{
			// For now "Main Menu" quits to OS; a true return-to-menu requires level reload.
			UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
		}))
		.OnQuitClicked(FOnPauseQuit::CreateLambda([this]()
		{
			UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
		}));

	VP->AddViewportWidgetContent(PauseWidget.ToSharedRef(), /*Z*/ 800);
	UGameplayStatics::SetGamePaused(this, true);
	bShowMouseCursor = true;
	FInputModeUIOnly UI;
	UI.SetWidgetToFocus(PauseWidget);
	UI.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(UI);
	bGamePaused = true;
}

void ACatty8PlayerController::OpenSettingsMenu()
{
	UWorld* W = GetWorld();
	if (!W) { return; }
	UGameViewportClient* VP = W->GetGameViewport();
	if (!VP) { return; }

	UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>();
	SettingsWidget = SNew(SCatty8SettingsMenu)
		.GameInstance(GI)
		.OnBackClicked(FOnSettingsBack::CreateUObject(this, &ACatty8PlayerController::CloseSettingsMenu));
	VP->AddViewportWidgetContent(SettingsWidget.ToSharedRef(), /*Z*/ 900);
}

void ACatty8PlayerController::CloseSettingsMenu()
{
	UWorld* W = GetWorld();
	if (!W) { return; }
	if (UGameViewportClient* VP = W->GetGameViewport())
	{
		if (SettingsWidget.IsValid()) { VP->RemoveViewportWidgetContent(SettingsWidget.ToSharedRef()); }
	}
	SettingsWidget.Reset();
}

void ACatty8PlayerController::OpenCatCollection()
{
	UWorld* W = GetWorld();
	if (!W) { return; }
	UGameViewportClient* VP = W->GetGameViewport();
	if (!VP) { return; }

	UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>();
	CollectionWidget = SNew(SCatty8CatCollection)
		.GameInstance(GI)
		.OnBackClicked(FOnCollectionBack::CreateUObject(this, &ACatty8PlayerController::CloseCatCollection));
	VP->AddViewportWidgetContent(CollectionWidget.ToSharedRef(), /*Z*/ 900);
}

void ACatty8PlayerController::CloseCatCollection()
{
	UWorld* W = GetWorld();
	if (!W) { return; }
	if (UGameViewportClient* VP = W->GetGameViewport())
	{
		if (CollectionWidget.IsValid()) { VP->RemoveViewportWidgetContent(CollectionWidget.ToSharedRef()); }
	}
	CollectionWidget.Reset();
}

void ACatty8PlayerController::OpenStatsScreen()
{
	UWorld* W = GetWorld();
	if (!W) { return; }
	UGameViewportClient* VP = W->GetGameViewport();
	if (!VP) { return; }
	UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>();
	StatsWidget = SNew(SCatty8StatsScreen)
		.GameInstance(GI)
		.OnBackClicked(FOnStatsBack::CreateUObject(this, &ACatty8PlayerController::CloseStatsScreen));
	VP->AddViewportWidgetContent(StatsWidget.ToSharedRef(), /*Z*/ 950);
}

void ACatty8PlayerController::CloseStatsScreen()
{
	UWorld* W = GetWorld();
	if (!W) { return; }
	if (UGameViewportClient* VP = W->GetGameViewport())
	{
		if (StatsWidget.IsValid()) { VP->RemoveViewportWidgetContent(StatsWidget.ToSharedRef()); }
	}
	StatsWidget.Reset();
}

void ACatty8PlayerController::OpenAchievementGallery()
{
	UWorld* W = GetWorld();
	if (!W) { return; }
	UGameViewportClient* VP = W->GetGameViewport();
	if (!VP) { return; }
	UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>();
	GalleryWidget = SNew(SCatty8AchievementGallery)
		.GameInstance(GI)
		.OnBackClicked(FOnGalleryBack::CreateUObject(this, &ACatty8PlayerController::CloseAchievementGallery));
	VP->AddViewportWidgetContent(GalleryWidget.ToSharedRef(), /*Z*/ 950);
}

void ACatty8PlayerController::CloseAchievementGallery()
{
	UWorld* W = GetWorld();
	if (!W) { return; }
	if (UGameViewportClient* VP = W->GetGameViewport())
	{
		if (GalleryWidget.IsValid()) { VP->RemoveViewportWidgetContent(GalleryWidget.ToSharedRef()); }
	}
	GalleryWidget.Reset();
}

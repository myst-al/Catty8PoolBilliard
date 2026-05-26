// Copyright Catty8 Pool Billiard.

#include "Core/Catty8GameMode.h"
#include "Core/Catty8GameState.h"
#include "Core/Catty8PlayerController.h"
#include "Core/Catty8GameInstance.h"
#include "Core/PoolViewPawn.h"
#include "Lobby/LobbyPawn.h"
#include "Lobby/InteractBarCounter.h"
#include "Lobby/InteractPoolTable.h"
#include "Lobby/InteractAshtray.h"
#include "Lobby/InteractJukebox.h"
#include "Env/TimeOfDayController.h"
#include "UI/SCatty8HUD.h"
#include "UI/SCatty8MatchEndScreen.h"
#include "UI/SCatty8TutorialOverlay.h"
#include "UI/SAchievementPopup.h"
#include "Achievements/AchievementSystem.h"
#include "Lobby/DrunkComponent.h"
#include "Lobby/LobbyPawn.h"
#include "Billiard/BilliardBall.h"
#include "Billiard/BilliardTable.h"
#include "Billiard/CueStick.h"
#include "AI/CatPawn.h"
#include "AI/CatAIController.h"
#include "Env/BarRoom.h"
#include "UI/SCatty8MainMenu.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/GameViewportClient.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GameFramework/PlayerController.h"
#include "EngineUtils.h"
#include "UObject/ConstructorHelpers.h"
#include "Catty8PoolBilliard.h"

ACatty8GameMode::ACatty8GameMode()
{
	GameStateClass = ACatty8GameState::StaticClass();
	PlayerControllerClass = ACatty8PlayerController::StaticClass();
	// Default pawn is the lobby pawn — match flow possesses PoolViewPawn separately.
	DefaultPawnClass = ALobbyPawn::StaticClass();

	// Provide concrete C++ classes so the GameMode is fully functional with zero BP authoring.
	BallClass = ABilliardBall::StaticClass();
	CueBallClass = ABilliardBall::StaticClass();
}

void ACatty8GameMode::BeginPlay()
{
	Super::BeginPlay();

	if (!HasAuthority()) { return; }

	// First check whether the main menu should show. If yes, defer all world spawning
	// to StartGameFromMenu() which fires on the menu's Start button.
	UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>();
	if (GI && GI->ShouldShowMainMenu())
	{
		ShowMainMenu();
		return;
	}

	StartGameFromMenu();
}

void ACatty8GameMode::ShowMainMenu()
{
	UWorld* W = GetWorld();
	if (!W) { return; }

	UGameViewportClient* Viewport = W->GetGameViewport();
	if (!Viewport) { return; }

	UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>();

	MainMenuWidget = SNew(SCatty8MainMenu)
		.GameInstance(GI)
		.OnStartClicked(FOnMenuStartClicked::CreateUObject(this, &ACatty8GameMode::StartGameFromMenu))
		.OnStatsClicked(FOnMenuStatsClicked::CreateLambda([this]()
		{
			if (ACatty8PlayerController* PC = Cast<ACatty8PlayerController>(GetWorld()->GetFirstPlayerController()))
			{
				PC->OpenStatsScreen();
			}
		}))
		.OnAchievementsClicked(FOnMenuAchievementsClicked::CreateLambda([this]()
		{
			if (ACatty8PlayerController* PC = Cast<ACatty8PlayerController>(GetWorld()->GetFirstPlayerController()))
			{
				PC->OpenAchievementGallery();
			}
		}))
		.OnQuitClicked(FOnMenuQuitClicked::CreateLambda([this]()
		{
			UKismetSystemLibrary::QuitGame(this, GetWorld()->GetFirstPlayerController(),
				EQuitPreference::Quit, /*bIgnorePlatformRestrictions*/ false);
		}));

	Viewport->AddViewportWidgetContent(MainMenuWidget.ToSharedRef(), /*Z order*/ 1000);

	// Mouse cursor for menu navigation.
	if (APlayerController* PC = W->GetFirstPlayerController())
	{
		PC->bShowMouseCursor = true;
		FInputModeUIOnly UI;
		UI.SetWidgetToFocus(MainMenuWidget);
		UI.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(UI);
	}

	UE_LOG(LogCatty8, Log, TEXT("Main menu shown."));
}

void ACatty8GameMode::StartGameFromMenu()
{
	UWorld* W = GetWorld();
	if (!W) { return; }

	// Remove the main menu from the viewport (if it was shown).
	if (MainMenuWidget.IsValid())
	{
		if (UGameViewportClient* VP = W->GetGameViewport())
		{
			VP->RemoveViewportWidgetContent(MainMenuWidget.ToSharedRef());
		}
		MainMenuWidget.Reset();
	}

	// Switch back to gameplay input.
	if (APlayerController* PC = W->GetFirstPlayerController())
	{
		FInputModeGameAndUI Mode;
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		Mode.SetHideCursorDuringCapture(false);
		PC->SetInputMode(Mode);
		PC->bShowMouseCursor = true;
	}

	// Find or spawn the table.
	for (TActorIterator<ABilliardTable> It(W); It; ++It)
	{
		ActiveTable = *It;
		break;
	}
	if (!ActiveTable)
	{
		FActorSpawnParameters TableSpawn;
		TableSpawn.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		ActiveTable = W->SpawnActor<ABilliardTable>(
			ABilliardTable::StaticClass(), FTransform::Identity, TableSpawn);
	}

	if (ACatty8GameState* GS = GetGameState<ACatty8GameState>())
	{
		GS->OnShotComplete.AddDynamic(this, &ACatty8GameMode::HandleShotComplete);
	}

	SpawnLighting();
	SpawnBarRoom();
	// Spawn the time-of-day controller — default to Night for "evening at the bar" mood.
	{
		FActorSpawnParameters TODSpawn;
		TODSpawn.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		W->SpawnActor<ATimeOfDayController>(ATimeOfDayController::StaticClass(), FTransform::Identity, TODSpawn);
	}
	RackBalls();
	SpawnCueStickForPlayer();
	SpawnDefaultCat();

	// Spawn interactables: bar counter (to order drinks) + pool table approach (to enter match).
	FActorSpawnParameters SP;
	SP.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	W->SpawnActor<AInteractBarCounter>(AInteractBarCounter::StaticClass(),
		FVector(-200.f, -250.f, 110.f), FRotator::ZeroRotator, SP);
	W->SpawnActor<AInteractPoolTable>(AInteractPoolTable::StaticClass(),
		FVector(-160.f, 0.f, 30.f), FRotator::ZeroRotator, SP);
	// Ashtray on the bar to the right of the counter
	W->SpawnActor<AInteractAshtray>(AInteractAshtray::StaticClass(),
		FVector(-50.f, -250.f, 110.f), FRotator::ZeroRotator, SP);
	// Jukebox in the corner
	W->SpawnActor<AInteractJukebox>(AInteractJukebox::StaticClass(),
		FVector(350.f, 250.f, 80.f), FRotator::ZeroRotator, SP);

	// Cache the lobby pawn so we can swap to pool pawn later.
	if (APlayerController* PC = W->GetFirstPlayerController())
	{
		ActiveLobbyPawn = Cast<ALobbyPawn>(PC->GetPawn());
	}
	CurrentPhase = EGamePhase::Lobby;

	// Build the HUD overlay (drunk meter, prompt, phase, stats).
	if (UGameViewportClient* VP = W->GetGameViewport())
	{
		HUDWidget = SNew(SCatty8HUD).GameMode(this);
		VP->AddViewportWidgetContent(HUDWidget.ToSharedRef(), /*Z*/ 100);
		HUDWidget->RefreshBindings();
	}

	// Subscribe to achievement unlocks so we can show a popup whenever one fires.
	if (UCatty8GameInstance* GIA = GetGameInstance<UCatty8GameInstance>())
	{
		if (GIA->Achievements)
		{
			GIA->Achievements->OnAchievementUnlocked.AddDynamic(this, &ACatty8GameMode::HandleAchievementUnlocked);
		}
	}

	// First-time players get a tutorial overlay.
	UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>();
	if (GI && !GI->HasSeenTutorial())
	{
		if (UGameViewportClient* VP = W->GetGameViewport())
		{
			TutorialWidget = SNew(SCatty8TutorialOverlay)
				.OnDismissed(FOnTutorialDismissed::CreateLambda([this, GI]()
				{
					if (UWorld* WW = GetWorld())
					{
						if (UGameViewportClient* V = WW->GetGameViewport())
						{
							if (TutorialWidget.IsValid())
							{
								V->RemoveViewportWidgetContent(TutorialWidget.ToSharedRef());
							}
						}
					}
					TutorialWidget.Reset();
					if (GI) { GI->MarkTutorialSeen(); }
				}));
			VP->AddViewportWidgetContent(TutorialWidget.ToSharedRef(), /*Z*/ 700);
		}
	}
}

void ACatty8GameMode::EnterPoolMatch()
{
	if (CurrentPhase == EGamePhase::PoolMatch) { return; }

	UWorld* W = GetWorld();
	if (!W) { return; }

	APlayerController* PC = W->GetFirstPlayerController();
	if (!PC) { return; }

	// Cache the lobby pawn (don't destroy — we'll come back to it).
	if (!ActiveLobbyPawn)
	{
		ActiveLobbyPawn = Cast<ALobbyPawn>(PC->GetPawn());
	}

	// Match bookkeeping
	BallsPocketedThisMatch = 0;
	BallsPocketedThisShot = 0;
	CurrentMatchScore = 0;
	MatchStartTime = W->GetTimeSeconds();
	PlayerGroup = EPlayerBallGroup::None;
	FoulCount = 0;
	LastFoul = EFoulType::None;
	ResetForNewShot();

	// Subscribe to the cue ball's first-contact event for foul detection.
	if (SpawnedBalls.Num() > 0 && SpawnedBalls[0])
	{
		SpawnedBalls[0]->OnCueFirstContact.AddDynamic(this, &ACatty8GameMode::HandleCueFirstContact);
	}

	// Spawn a PoolViewPawn for the match if one doesn't exist yet, then possess it.
	if (!ActivePoolPawn)
	{
		FActorSpawnParameters SP;
		SP.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		ActivePoolPawn = W->SpawnActor<APoolViewPawn>(APoolViewPawn::StaticClass(),
			FVector(0.f, 0.f, 100.f), FRotator::ZeroRotator, SP);

		// Hand the cue ball + stick to the pool pawn.
		if (ActivePoolPawn && SpawnedBalls.Num() > 0)
		{
			// Find the spawned ACueStick.
			for (TActorIterator<ACueStick> It(W); It; ++It)
			{
				ActivePoolPawn->SetCueBallAndStick(SpawnedBalls[0], *It);
				break;
			}
		}
	}

	PC->Possess(ActivePoolPawn);
	CurrentPhase = EGamePhase::PoolMatch;
	UE_LOG(LogCatty8, Log, TEXT("Entered Pool Match."));
}

void ACatty8GameMode::ReturnToLobby()
{
	if (CurrentPhase == EGamePhase::Lobby) { return; }

	UWorld* W = GetWorld();
	if (!W) { return; }
	APlayerController* PC = W->GetFirstPlayerController();
	if (!PC || !ActiveLobbyPawn) { return; }

	PC->Possess(ActiveLobbyPawn);
	CurrentPhase = EGamePhase::Lobby;
	UE_LOG(LogCatty8, Log, TEXT("Returned to Lobby."));
}

void ACatty8GameMode::EndMatch(EMatchResult Result)
{
	UWorld* W = GetWorld();
	if (!W) { return; }

	CurrentPhase = EGamePhase::MatchEnd;

	// Gather a summary for the screen.
	FMatchSummary Summary;
	Summary.Result = Result;
	Summary.BallsPocketedThisMatch = BallsPocketedThisMatch;
	Summary.MatchDurationSeconds = static_cast<float>(W->GetTimeSeconds() - MatchStartTime);

	// Read final drunk level from the lobby pawn's component.
	for (TActorIterator<ALobbyPawn> It(W); It; ++It)
	{
		if (UDrunkComponent* DC = (*It)->GetDrunkComponent())
		{
			Summary.DrunkLevelAtEnd = FMath::RoundToInt(DC->GetDrunkLevel());
		}
		break;
	}

	// Reason prioritizes the rules foul that ended the match; flavour scales with drunk on top.
	FString Reason;
	if (Result == EMatchResult::Lose)
	{
		switch (LastFoul)
		{
			case EFoulType::FoulOnEight:      Reason = TEXT("Scratch on the 8 — auto-loss."); break;
			case EFoulType::JumpedEightEarly: Reason = TEXT("Pocketed the 8 too early. Aturan 8-ball: bersihin group dulu."); break;
			default:                           Reason = TEXT("So close. So far. Coba lagi."); break;
		}
	}
	else if (Result == EMatchResult::Win)
	{
		Reason = TEXT("Legal 8-ball pocket. Clean win.");
	}

	if (Result == EMatchResult::Win)
	{
		if (Summary.DrunkLevelAtEnd > 60) {
			Summary.FlavorText = FString::Printf(TEXT("%s\nMenang sambil mabuk berat. Legend."), *Reason);
		} else if (Summary.DrunkLevelAtEnd > 25) {
			Summary.FlavorText = FString::Printf(TEXT("%s\nSedikit goyang. Lumayan."), *Reason);
		} else {
			Summary.FlavorText = FString::Printf(TEXT("%s\nBersih. Sober kemenangan."), *Reason);
		}
	}
	else
	{
		if (Summary.DrunkLevelAtEnd > 60) {
			Summary.FlavorText = FString::Printf(TEXT("%s\nSalahkan whiskey-nya. Atau kucingnya."), *Reason);
		} else if (BallsPocketedThisMatch == 0) {
			Summary.FlavorText = FString::Printf(TEXT("%s\nNol bola. Kucingnya lebih jago."), *Reason);
		} else {
			Summary.FlavorText = Reason;
		}
	}

	// Increment runs-completed counter + persist to disk.
	if (UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>())
	{
		GI->TotalRunsCompleted++;
		GI->RecordMatchOutcome(Result == EMatchResult::Win);
		GI->RecordMatchScore(CurrentMatchScore);

		// Achievement triggers tied to match results.
		if (Result == EMatchResult::Win)
		{
			if (Summary.DrunkLevelAtEnd >= 75)
			{
				GI->TryUnlockAchievement(EAchievementId::DrunkenMaster);
			}
			if (Summary.DrunkLevelAtEnd == 0)
			{
				GI->TryUnlockAchievement(EAchievementId::SoberEight);
			}
			if (GI->GetSelectedDifficulty() == ECatDifficulty::VeryHard)
			{
				GI->TryUnlockAchievement(EAchievementId::ChaosSurvivor);
			}

			// Daily challenges fired by a win.
			GI->ProgressChallenge(EDailyChallengeType::WinMatch, 1);
			if (Summary.DrunkLevelAtEnd > 50)
			{
				GI->ProgressChallenge(EDailyChallengeType::WinDrunk, 1);
			}
			if (Summary.DrunkLevelAtEnd == 0)
			{
				GI->ProgressChallenge(EDailyChallengeType::WinSober, 1);
			}
			if (GI->GetSelectedDifficulty() == ECatDifficulty::Hard
				|| GI->GetSelectedDifficulty() == ECatDifficulty::VeryHard)
			{
				GI->ProgressChallenge(EDailyChallengeType::WinHardOrAbove, 1);
			}
			if (CurrentMatchScore > 0)
			{
				// ScoreOverN: bump progress with the match score itself; target check uses progress >= target.
				GI->ProgressChallenge(EDailyChallengeType::ScoreOverN, CurrentMatchScore);
			}
		}
		// PoolShark: lifetime 50 balls (TotalBallsPocketed is already updated by HandleBallPocketed).
		if (GI->TotalBallsPocketed >= 50)
		{
			GI->TryUnlockAchievement(EAchievementId::PoolShark);
		}
		GI->SaveToDisk();
	}

	// Build the end screen.
	if (UGameViewportClient* VP = W->GetGameViewport())
	{
		MatchEndWidget = SNew(SCatty8MatchEndScreen)
			.Summary(Summary)
			.OnContinueClicked(FOnMatchEndContinue::CreateUObject(this, &ACatty8GameMode::ReturnToLobby))
			.OnRetryClicked(FOnMatchEndRetry::CreateUObject(this, &ACatty8GameMode::RestartMatch))
			.OnMenuClicked(FOnMatchEndMenu::CreateLambda([this]()
			{
				UKismetSystemLibrary::QuitGame(this, GetWorld()->GetFirstPlayerController(),
					EQuitPreference::Quit, false);
			}));
		VP->AddViewportWidgetContent(MatchEndWidget.ToSharedRef(), /*Z*/ 500);
	}

	if (APlayerController* PC = W->GetFirstPlayerController())
	{
		FInputModeUIOnly UI;
		UI.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(UI);
		PC->bShowMouseCursor = true;
	}

	UE_LOG(LogCatty8, Log, TEXT("Match ended: %s. Balls=%d Drunk=%d Time=%.1fs"),
		Result == EMatchResult::Win ? TEXT("WIN") : TEXT("LOSE"),
		Summary.BallsPocketedThisMatch, Summary.DrunkLevelAtEnd, Summary.MatchDurationSeconds);
}

void ACatty8GameMode::HandleAchievementUnlocked(EAchievementId Id)
{
	UWorld* W = GetWorld();
	if (!W) { return; }
	UGameViewportClient* VP = W->GetGameViewport();
	if (!VP) { return; }

	UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>();
	if (!GI || !GI->Achievements) { return; }
	const FAchievementDef Def = GI->Achievements->GetDefinition(Id);

	// If a popup is already up, dismiss the previous so the new one is visible.
	DismissAchievementPopup();

	AchievementPopupWidget = SNew(SAchievementPopup).Definition(Def);
	VP->AddViewportWidgetContent(AchievementPopupWidget.ToSharedRef(), /*Z*/ 400);

	W->GetTimerManager().SetTimer(AchievementPopupTimer,
		FTimerDelegate::CreateUObject(this, &ACatty8GameMode::DismissAchievementPopup),
		4.0f, false);
}

void ACatty8GameMode::DismissAchievementPopup()
{
	UWorld* W = GetWorld();
	if (!W) { return; }
	if (UGameViewportClient* VP = W->GetGameViewport())
	{
		if (AchievementPopupWidget.IsValid())
		{
			VP->RemoveViewportWidgetContent(AchievementPopupWidget.ToSharedRef());
		}
	}
	AchievementPopupWidget.Reset();
	W->GetTimerManager().ClearTimer(AchievementPopupTimer);
}

void ACatty8GameMode::RestartMatch()
{
	UWorld* W = GetWorld();
	if (!W) { return; }

	// Tear down match-end overlay.
	if (MatchEndWidget.IsValid())
	{
		if (UGameViewportClient* VP = W->GetGameViewport())
		{
			VP->RemoveViewportWidgetContent(MatchEndWidget.ToSharedRef());
		}
		MatchEndWidget.Reset();
	}

	// Respot all balls.
	if (ActiveTable && SpawnedBalls.Num() > 0)
	{
		TArray<FVector> RackLocations;
		ActiveTable->GetRackSpawnLocations(RackLocations);

		// Cue ball back to head spot.
		if (SpawnedBalls[0]) { SpawnedBalls[0]->RespotAt(ActiveTable->GetCueBallSpawn()); }
		// Object balls back to rack positions.
		for (int32 Index = 1; Index < SpawnedBalls.Num(); ++Index)
		{
			ABilliardBall* Ball = SpawnedBalls[Index];
			const int32 RackIndex = Index - 1;
			if (Ball && RackLocations.IsValidIndex(RackIndex))
			{
				Ball->RespotAt(RackLocations[RackIndex]);
			}
		}
	}
	BallsPocketedThisMatch = 0;
	MatchStartTime = W->GetTimeSeconds();

	// Possess the pool pawn again.
	if (APlayerController* PC = W->GetFirstPlayerController())
	{
		if (ActivePoolPawn) { PC->Possess(ActivePoolPawn); }
		FInputModeGameAndUI Mode;
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(Mode);
		PC->bShowMouseCursor = true;
	}
	CurrentPhase = EGamePhase::PoolMatch;
	UE_LOG(LogCatty8, Log, TEXT("Match restarted."));
}

void ACatty8GameMode::SpawnBarRoom()
{
	if (!HasAuthority()) { return; }

	FActorSpawnParameters SP;
	SP.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AActor* Bar = GetWorld()->SpawnActor<ABarRoom>(ABarRoom::StaticClass(), FTransform::Identity, SP);
	if (Bar)
	{
		UE_LOG(LogCatty8, Log, TEXT("Spawned BarRoom around table."));
	}
}

void ACatty8GameMode::SpawnLighting()
{
	if (!HasAuthority()) { return; }

	UWorld* W = GetWorld();
	if (!W) { return; }

	// Directional light (warm late-afternoon sun coming through the window).
	if (ADirectionalLight* Sun = W->SpawnActor<ADirectionalLight>(
		ADirectionalLight::StaticClass(),
		FVector(0.f, 0.f, 500.f),
		FRotator(-45.f, 30.f, 0.f)))
	{
		if (UDirectionalLightComponent* Comp = Cast<UDirectionalLightComponent>(Sun->GetLightComponent()))
		{
			Comp->SetIntensity(4.0f);  // soft, the bar is the main light source
			Comp->SetLightColor(FLinearColor(1.0f, 0.85f, 0.7f));
		}
		Sun->SetMobility(EComponentMobility::Stationary);
	}

	// Sky light to fill shadows.
	if (ASkyLight* Sky = W->SpawnActor<ASkyLight>(
		ASkyLight::StaticClass(),
		FVector(0.f, 0.f, 200.f),
		FRotator::ZeroRotator))
	{
		if (USkyLightComponent* SkyComp = Sky->GetLightComponent())
		{
			// Mobility is set on the component (ASkyLight extends AInfo, which doesn't expose SetMobility).
			SkyComp->SetMobility(EComponentMobility::Stationary);
			SkyComp->SetIntensity(0.5f);
			SkyComp->SetLightColor(FLinearColor(0.5f, 0.55f, 0.7f));
			SkyComp->SourceType = ESkyLightSourceType::SLS_SpecifiedCubemap;
			SkyComp->RecaptureSky();
		}
	}

	UE_LOG(LogCatty8, Log, TEXT("Spawned sun + sky light."));
}

void ACatty8GameMode::RackBalls()
{
	if (!ActiveTable || !HasAuthority()) { return; }

	TArray<FVector> RackLocations;
	ActiveTable->GetRackSpawnLocations(RackLocations);

	UClass* CueClassResolved = CueBallClass.LoadSynchronous();
	UClass* ObjectClassResolved = BallClass.LoadSynchronous();
	if (!CueClassResolved) { CueClassResolved = ABilliardBall::StaticClass(); }
	if (!ObjectClassResolved) { ObjectClassResolved = ABilliardBall::StaticClass(); }

	ACatty8GameState* GS = GetGameState<ACatty8GameState>();
	FActorSpawnParameters SP;
	SP.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// Cue ball (index 0).
	ABilliardBall* CueBallActor = GetWorld()->SpawnActor<ABilliardBall>(
		CueClassResolved, ActiveTable->GetCueBallSpawn(), FRotator::ZeroRotator, SP);
	if (CueBallActor)
	{
		CueBallActor->SetBallIndex(0);
		SpawnedBalls.Add(CueBallActor);
		CueBallActor->OnPocketed.AddDynamic(this, &ACatty8GameMode::HandleBallPocketed);
		if (GS) { GS->RegisterBall(CueBallActor); }
	}

	// 15 object balls. We assign indices 1..15 so each ball gets its proper colour.
	const int32 Count = FMath::Min(15, RackLocations.Num());
	for (int32 Index = 0; Index < Count; ++Index)
	{
		ABilliardBall* Ball = GetWorld()->SpawnActor<ABilliardBall>(
			ObjectClassResolved, RackLocations[Index], FRotator::ZeroRotator, SP);
		if (!Ball) { continue; }
		Ball->SetBallIndex(static_cast<uint8>(Index + 1));
		SpawnedBalls.Add(Ball);
		Ball->OnPocketed.AddDynamic(this, &ACatty8GameMode::HandleBallPocketed);
		if (GS) { GS->RegisterBall(Ball); }
	}

	UE_LOG(LogCatty8, Log, TEXT("Racked %d balls."), SpawnedBalls.Num());
}

void ACatty8GameMode::SpawnCueStickForPlayer()
{
	if (!HasAuthority()) { return; }
	if (SpawnedBalls.Num() == 0) { return; }

	ABilliardBall* CueBallActor = SpawnedBalls[0];

	FActorSpawnParameters SP;
	SP.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ACueStick* Stick = GetWorld()->SpawnActor<ACueStick>(
		ACueStick::StaticClass(), CueBallActor->GetActorLocation(), FRotator::ZeroRotator, SP);
	if (!Stick) { return; }

	Stick->SetTargetCueBall(CueBallActor);

	// Hand cue + ball to the player's view pawn.
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (APoolViewPawn* ViewPawn = Cast<APoolViewPawn>(PC->GetPawn()))
		{
			ViewPawn->SetCueBallAndStick(CueBallActor, Stick);
		}
	}
}

void ACatty8GameMode::SpawnDefaultCat()
{
	if (!HasAuthority()) { return; }

	UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>();
	int32 DesiredCount = GI ? GI->GetCatCountForCurrentDifficulty() : 3;

	// Dynamic difficulty: shift cat count based on win/loss streak when enabled.
	if (GI)
	{
		const int32 Delta = GI->GetDynamicDifficultyDelta();
		DesiredCount = FMath::Clamp(DesiredCount + Delta, 1, 5);
		if (Delta != 0)
		{
			UE_LOG(LogCatty8, Log, TEXT("Dynamic difficulty: streak=%d → cat count delta %+d → %d cats."),
				GI->CurrentStreak, Delta, DesiredCount);
		}
	}

	// Pool of (location, scale, tint, name) specs — we take the first DesiredCount.
	struct FCatSpec
	{
		FVector Location;
		float ScaleMul;
		FLinearColor Tint;
		const TCHAR* Name;
	};
	const FCatSpec Pool[] = {
		{ FVector( 200.f,  100.f, 30.f), 0.6f, FLinearColor(0.95f, 0.95f, 0.95f), TEXT("Snowball")     }, // kitten, white
		{ FVector(-200.f,  150.f, 30.f), 1.0f, FLinearColor(0.20f, 0.18f, 0.18f), TEXT("Midnight")     }, // adult, black
		{ FVector(   0.f, -180.f, 30.f), 1.6f, FLinearColor(0.85f, 0.55f, 0.20f), TEXT("Chonk Norris") }, // chonk, orange
		{ FVector( 250.f, -120.f, 30.f), 0.9f, FLinearColor(0.40f, 0.30f, 0.20f), TEXT("Mochi")        }, // tabby brown
		{ FVector(-250.f, -120.f, 30.f), 1.2f, FLinearColor(0.60f, 0.60f, 0.65f), TEXT("Shadow")       }, // grey
	};

	FActorSpawnParameters SP;
	SP.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	const int32 NumToSpawn = FMath::Clamp(DesiredCount, 1, (int32)UE_ARRAY_COUNT(Pool));
	for (int32 Index = 0; Index < NumToSpawn; ++Index)
	{
		const FCatSpec& Spec = Pool[Index];
		ACatPawn* Cat = GetWorld()->SpawnActor<ACatPawn>(ACatPawn::StaticClass(), Spec.Location, FRotator::ZeroRotator, SP);
		if (!Cat) { continue; }

		Cat->SetActorScale3D(FVector(Spec.ScaleMul));
		Cat->ApplyTint(Spec.Tint);
		Cat->SetCatIdentity(FName(Spec.Name), FString(Spec.Name));

		ACatAIController* CatAI = GetWorld()->SpawnActor<ACatAIController>(ACatAIController::StaticClass());
		if (CatAI) { CatAI->Possess(Cat); }
	}

	const ECatDifficulty Diff = GI ? GI->GetSelectedDifficulty() : ECatDifficulty::Normal;
	UE_LOG(LogCatty8, Log, TEXT("Spawned %d cat(s) for difficulty %d."), NumToSpawn, (int32)Diff);
}

void ACatty8GameMode::HandleShotComplete()
{
	// 1) Style score is a SIDE METRIC — not part of 8-ball rules, just a fun bonus stat.
	FShotScore Score;
	Score.BallsThisShot = BallsPocketedThisShot;
	Score.ComboMultiplier = Catty8Scoring::GetComboMultiplier(BallsPocketedThisShot);
	Score.BasePoints = BallsPocketedThisShot * Catty8Scoring::PointsPerBall;
	Score.TotalPoints = FMath::RoundToInt(Score.BasePoints * Score.ComboMultiplier);
	Score.FlavorText = Catty8Scoring::GetComboFlavor(BallsPocketedThisShot);
	CurrentMatchScore += Score.TotalPoints;

	if (Score.BallsThisShot >= 3)
	{
		if (UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>())
		{
			GI->ProgressChallenge(EDailyChallengeType::ComboShot, 1);
		}
	}

	OnShotScored.Broadcast(Score);

	// 2) THE actual 8-ball rule arbitration — group assignment, fouls, win/lose.
	EvaluateShot();

	// 3) Reset per-shot state for the next shot.
	BallsPocketedThisShot = 0;
	ResetForNewShot();

	UE_LOG(LogCatty8, Log, TEXT("HandleShotComplete: style+%d pts → total %d, group=%d, fouls=%d"),
		Score.TotalPoints, CurrentMatchScore, (int32)PlayerGroup, FoulCount);
}

void ACatty8GameMode::ResetForNewShot()
{
	ShotPocketedIndices.Reset();
	ShotFirstHitIndex = -1;
	if (SpawnedBalls.Num() > 0 && SpawnedBalls[0])
	{
		SpawnedBalls[0]->ResetCueFirstContactFlag();
	}
}

void ACatty8GameMode::HandleCueFirstContact(ABilliardBall* /*CueBall*/, ABilliardBall* HitBall)
{
	if (!HitBall) { return; }
	ShotFirstHitIndex = HitBall->GetBallIndex();
}

bool ACatty8GameMode::IsGroupCleared() const
{
	if (PlayerGroup == EPlayerBallGroup::None) { return false; }
	// Check that no remaining (un-pocketed) ball belongs to the player's group.
	for (ABilliardBall* Ball : SpawnedBalls)
	{
		if (!IsValid(Ball)) { continue; }
		if (Ball->IsCueBall()) { continue; }
		const int32 Idx = Ball->GetBallIndex();
		if (Idx == 8) { continue; }
		if (Catty8Rules::GroupForBallIndex(Idx) != PlayerGroup) { continue; }
		// If this ball is still on the table (not pocketed), group not cleared.
		if (!Ball->IsCueBall())
		{
			// Use hidden-in-game as a proxy for "pocketed" (ABilliardBall::Pocket() hides the actor).
			if (!Ball->IsHidden())
			{
				return false;
			}
		}
	}
	return true;
}

void ACatty8GameMode::EvaluateShot()
{
	// Was the 8-ball pocketed this shot?
	bool bPocketed8 = false;
	bool bScratched = false;
	int32 FirstNonEightLegal = -1; // first non-cue, non-8 ball pocketed this shot
	for (int32 Idx : ShotPocketedIndices)
	{
		if (Idx == 0) { bScratched = true; }
		else if (Idx == 8) { bPocketed8 = true; }
		else if (FirstNonEightLegal < 0) { FirstNonEightLegal = Idx; }
	}

	// --- Rule: pocketing the 8-ball is terminal ---
	if (bPocketed8)
	{
		if (bScratched)
		{
			LastFoul = EFoulType::FoulOnEight;
			EndMatch(EMatchResult::Lose);
			return;
		}
		if (!IsGroupCleared() || PlayerGroup == EPlayerBallGroup::None)
		{
			LastFoul = EFoulType::JumpedEightEarly;
			EndMatch(EMatchResult::Lose);
			return;
		}
		// Legal 8-ball pocket: WIN.
		LastFoul = EFoulType::None;
		EndMatch(EMatchResult::Win);
		return;
	}

	// --- Group assignment on first legal pocket (after break) ---
	if (PlayerGroup == EPlayerBallGroup::None && FirstNonEightLegal > 0)
	{
		PlayerGroup = Catty8Rules::GroupForBallIndex(FirstNonEightLegal);
		OnGroupAssigned.Broadcast(PlayerGroup);
		UE_LOG(LogCatty8, Log, TEXT("Group assigned: %s (via ball %d)"),
			*Catty8Rules::GroupLabel(PlayerGroup), FirstNonEightLegal);
	}

	// --- Foul detection (non-terminal) ---
	EFoulType Foul = EFoulType::None;
	if (bScratched)
	{
		Foul = EFoulType::CueScratch;
	}
	else if (PlayerGroup != EPlayerBallGroup::None && ShotFirstHitIndex > 0)
	{
		// Wrong-group-first: if you have a group, you must hit one of YOUR balls (or the 8
		// if your group is cleared) FIRST. The 8 is only a legal first-hit when group is cleared.
		const EPlayerBallGroup FirstHitGroup = Catty8Rules::GroupForBallIndex(ShotFirstHitIndex);
		const bool bHitOpponent = (FirstHitGroup != PlayerGroup) && (ShotFirstHitIndex != 8);
		const bool bHitEightIllegally = (ShotFirstHitIndex == 8) && !IsGroupCleared();
		if (bHitOpponent || bHitEightIllegally)
		{
			Foul = EFoulType::WrongGroupFirst;
		}
	}

	LastFoul = Foul;
	if (Foul != EFoulType::None)
	{
		FoulCount++;
		UE_LOG(LogCatty8, Log, TEXT("FOUL: %s (total fouls this match: %d)"),
			*Catty8Rules::FoulLabel(Foul), FoulCount);
	}
}

void ACatty8GameMode::HandleBallPocketed(ABilliardBall* Ball)
{
	if (!Ball) { return; }
	UE_LOG(LogCatty8, Log, TEXT("Pocketed ball %u; will resolve at shot complete."), Ball->GetBallIndex());

	// Stat tracking — count any object ball pocket (skip cue scratches).
	// Record into the per-shot list — actual rule arbitration happens in EvaluateShot
	// once all balls settle (HandleShotComplete).
	ShotPocketedIndices.Add(Ball->GetBallIndex());

	if (!Ball->IsCueBall())
	{
		BallsPocketedThisMatch++;
		BallsPocketedThisShot++;
		if (UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>())
		{
			GI->TotalBallsPocketed++;
			GI->ProgressChallenge(EDailyChallengeType::PocketNBalls, 1);
		}
	}

	// Cue ball pocket = scratch. Re-spot after a short delay (still happens regardless of rules).
	if (Ball->IsCueBall() && ActiveTable)
	{
		FTimerHandle TempHandle;
		const FVector HeadSpot = ActiveTable->GetCueBallSpawn();
		GetWorld()->GetTimerManager().SetTimer(TempHandle,
			FTimerDelegate::CreateWeakLambda(Ball, [Ball, HeadSpot]()
			{
				if (IsValid(Ball)) { Ball->RespotAt(HeadSpot); }
			}),
			1.0f, false);
	}
}

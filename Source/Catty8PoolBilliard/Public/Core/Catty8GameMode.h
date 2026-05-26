// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Core/GamePhaseTypes.h"
#include "Core/MatchResultTypes.h"
#include "Core/ScoringTypes.h"
#include "Core/PoolRulesTypes.h"
#include "Catty8GameMode.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnShotScored, const FShotScore&, Score);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGroupAssigned, EPlayerBallGroup, NewGroup);

class ABilliardBall;
class ABilliardTable;
class ALobbyPawn;
class APoolViewPawn;

/**
 * Sets default classes (pawn, controller, GameState) and is the rule arbiter for an 8-ball match.
 * The actual rules (legal pocket, scratches, turn switching) live here, server-only.
 */
UCLASS()
class CATTY8POOLBILLIARD_API ACatty8GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ACatty8GameMode();

protected:
	virtual void BeginPlay() override;

	/** Spawn cue ball + 15 object balls at the active table's rack anchors. */
	UFUNCTION(BlueprintCallable, Category = "Pool|GameMode")
	void RackBalls();

	/** Spawn the cue stick and hand it (with the cue ball) to the player's view pawn. */
	UFUNCTION(BlueprintCallable, Category = "Pool|GameMode")
	void SpawnCueStickForPlayer();

	/** Spawn one default cat that wanders the table; useful for the procedural Play test. */
	UFUNCTION(BlueprintCallable, Category = "Pool|GameMode")
	void SpawnDefaultCat();

	/** Spawn the procedural bar room around the table. */
	UFUNCTION(BlueprintCallable, Category = "Pool|GameMode")
	void SpawnBarRoom();

	/** Spawn sun, sky, and any global lighting needed so the scene isn't pitch black. */
	UFUNCTION(BlueprintCallable, Category = "Pool|GameMode")
	void SpawnLighting();

	/** Show the C++ Slate main menu. Called from BeginPlay before any world spawning. */
	UFUNCTION(BlueprintCallable, Category = "Pool|GameMode")
	void ShowMainMenu();

	/** Dismiss the menu, build the world, and start the match. Bound to the menu's Start button. */
	UFUNCTION(BlueprintCallable, Category = "Pool|GameMode")
	void StartGameFromMenu();

public:
	/** Switch from lobby walking to pool match (possess PoolViewPawn). */
	UFUNCTION(BlueprintCallable, Category = "Pool|GameMode")
	void EnterPoolMatch();

	/** Switch back from pool match to lobby walking (possess LobbyPawn). */
	UFUNCTION(BlueprintCallable, Category = "Pool|GameMode")
	void ReturnToLobby();

	UFUNCTION(BlueprintPure, Category = "Pool|GameMode")
	EGamePhase GetCurrentPhase() const { return CurrentPhase; }

	UFUNCTION(BlueprintCallable, Category = "Pool|GameMode")
	void EndMatch(EMatchResult Result);

	UFUNCTION(BlueprintCallable, Category = "Pool|GameMode")
	void RestartMatch();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Pool|GameMode")
	TSoftClassPtr<ABilliardBall> BallClass;

	UPROPERTY(EditDefaultsOnly, Category = "Pool|GameMode")
	TSoftClassPtr<ABilliardBall> CueBallClass;

	UPROPERTY(BlueprintReadOnly, Category = "Pool|GameMode")
	TObjectPtr<ABilliardTable> ActiveTable;

	UPROPERTY(BlueprintReadOnly, Category = "Pool|GameMode")
	TArray<TObjectPtr<ABilliardBall>> SpawnedBalls;

	/** Live Slate handle to the main menu so we can remove it from the viewport on Start. */
	TSharedPtr<class SCatty8MainMenu> MainMenuWidget;

	/** Live in-game HUD widget. Persists across phase switches. */
	TSharedPtr<class SCatty8HUD> HUDWidget;

	/** Live match-end overlay. Built when EndMatch is called. */
	TSharedPtr<class SCatty8MatchEndScreen> MatchEndWidget;

	/** First-run tutorial overlay. */
	TSharedPtr<class SCatty8TutorialOverlay> TutorialWidget;

	/** Achievement popup currently on screen (auto-dismisses after a few seconds). */
	TSharedPtr<class SAchievementPopup> AchievementPopupWidget;
	FTimerHandle AchievementPopupTimer;

	UFUNCTION()
	void HandleAchievementUnlocked(EAchievementId Id);

	void DismissAchievementPopup();

	/** Balls pocketed during the active match (for rule eval + summary). */
	UPROPERTY(BlueprintReadOnly, Category = "Pool|Match")
	int32 BallsPocketedThisMatch = 0;

	/** Wall-clock time when the player entered the current match. */
	UPROPERTY(BlueprintReadOnly, Category = "Pool|Match")
	double MatchStartTime = 0.0;

	/** Running score for the current match. */
	UPROPERTY(BlueprintReadOnly, Category = "Pool|Match")
	int32 CurrentMatchScore = 0;

	/** Balls pocketed during the in-progress shot — reset on each shot start. */
	UPROPERTY(BlueprintReadOnly, Category = "Pool|Match")
	int32 BallsPocketedThisShot = 0;

	UPROPERTY(BlueprintAssignable, Category = "Pool|Match")
	FOnShotScored OnShotScored;

	UPROPERTY(BlueprintAssignable, Category = "Pool|Rules")
	FOnGroupAssigned OnGroupAssigned;

	/** Open Table until a legal pocket of a non-8 ball assigns a group. */
	UPROPERTY(BlueprintReadOnly, Category = "Pool|Rules")
	EPlayerBallGroup PlayerGroup = EPlayerBallGroup::None;

	/** Foul count this match — informational/Style-score penalty. */
	UPROPERTY(BlueprintReadOnly, Category = "Pool|Rules")
	int32 FoulCount = 0;

	/** Last shot's foul (None if clean). Useful for HUD/Toast. */
	UPROPERTY(BlueprintReadOnly, Category = "Pool|Rules")
	EFoulType LastFoul = EFoulType::None;

	/** Cue's first contact ball this shot (-1 = none yet). */
	UPROPERTY(BlueprintReadOnly, Category = "Pool|Rules")
	int32 ShotFirstHitIndex = -1;

	/** Indices pocketed this shot, ordered. */
	UPROPERTY(BlueprintReadOnly, Category = "Pool|Rules")
	TArray<int32> ShotPocketedIndices;

public:
	UFUNCTION(BlueprintPure, Category = "Pool|Match")
	int32 GetCurrentMatchScore() const { return CurrentMatchScore; }

	UFUNCTION(BlueprintPure, Category = "Pool|Rules")
	EPlayerBallGroup GetPlayerGroup() const { return PlayerGroup; }

	UFUNCTION(BlueprintPure, Category = "Pool|Rules")
	int32 GetFoulCount() const { return FoulCount; }

	/** True once all 7 balls of the player's assigned group have been pocketed. */
	UFUNCTION(BlueprintPure, Category = "Pool|Rules")
	bool IsGroupCleared() const;

protected:
	UFUNCTION()
	void HandleCueFirstContact(ABilliardBall* CueBall, ABilliardBall* HitBall);

	/** Called once per shot when all balls settle. Evaluates rules in priority order. */
	void EvaluateShot();

	void ResetForNewShot();

	UPROPERTY(BlueprintReadOnly, Category = "Pool|GameMode")
	EGamePhase CurrentPhase = EGamePhase::MainMenu;

	UPROPERTY(BlueprintReadOnly, Category = "Pool|GameMode")
	TObjectPtr<ALobbyPawn> ActiveLobbyPawn;

	UPROPERTY(BlueprintReadOnly, Category = "Pool|GameMode")
	TObjectPtr<APoolViewPawn> ActivePoolPawn;

	UFUNCTION()
	void HandleShotComplete();

	UFUNCTION()
	void HandleBallPocketed(ABilliardBall* Ball);
};

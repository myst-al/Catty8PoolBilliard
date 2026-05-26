// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Catty8PlayerController.generated.h"

class UInputMappingContext;
class UInputAction;

/**
 * Stock player controller. Holds references to the Enhanced Input assets used for
 * cue aim/power/fire and for the "Pet" interaction so the player pawn can read them.
 */
UCLASS()
class CATTY8POOLBILLIARD_API ACatty8PlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Catty8|Input")
	TSoftObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Catty8|Input")
	TSoftObjectPtr<UInputAction> IA_Aim;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Catty8|Input")
	TSoftObjectPtr<UInputAction> IA_Power;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Catty8|Input")
	TSoftObjectPtr<UInputAction> IA_Fire;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Catty8|Input")
	TSoftObjectPtr<UInputAction> IA_Pet;

	virtual void SetupInputComponent() override;

	UFUNCTION(BlueprintCallable, Category = "Catty8|UI")
	void TogglePauseMenu();

	UFUNCTION(BlueprintCallable, Category = "Catty8|UI")
	void OpenSettingsMenu();

	UFUNCTION(BlueprintCallable, Category = "Catty8|UI")
	void CloseSettingsMenu();

	UFUNCTION(BlueprintCallable, Category = "Catty8|UI")
	void OpenCatCollection();

	UFUNCTION(BlueprintCallable, Category = "Catty8|UI")
	void CloseCatCollection();

	UFUNCTION(BlueprintCallable, Category = "Catty8|UI")
	void OpenStatsScreen();

	UFUNCTION(BlueprintCallable, Category = "Catty8|UI")
	void CloseStatsScreen();

	UFUNCTION(BlueprintCallable, Category = "Catty8|UI")
	void OpenAchievementGallery();

	UFUNCTION(BlueprintCallable, Category = "Catty8|UI")
	void CloseAchievementGallery();

	/** Take a screenshot. Hides HUD for a frame, saves to Saved/Screenshots/, restores HUD. */
	UFUNCTION(BlueprintCallable, Category = "Catty8|Photo")
	void TakePhoto();

protected:
	virtual void BeginPlay() override;

	TSharedPtr<class SCatty8PauseMenu> PauseWidget;
	TSharedPtr<class SCatty8SettingsMenu> SettingsWidget;
	TSharedPtr<class SCatty8CatCollection> CollectionWidget;
	TSharedPtr<class SCatty8StatsScreen> StatsWidget;
	TSharedPtr<class SCatty8AchievementGallery> GalleryWidget;

	bool bGamePaused = false;
};

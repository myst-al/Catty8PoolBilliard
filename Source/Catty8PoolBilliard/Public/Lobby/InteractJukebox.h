// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Lobby/Interactable.h"
#include "InteractJukebox.generated.h"

class UStaticMeshComponent;
class USoundBase;
class UAudioComponent;

UENUM(BlueprintType)
enum class EJukeboxMood : uint8
{
	Silent  UMETA(DisplayName = "Silent"),
	Jazz    UMETA(DisplayName = "Smooth Jazz"),
	Lofi    UMETA(DisplayName = "Lofi Chill"),
	Rock    UMETA(DisplayName = "Bar Rock"),
	Dangdut UMETA(DisplayName = "Dangdut Koplo"),
};

/**
 * Jukebox — cycles a "music mood" each press. Plays whatever USoundBase is assigned
 * per mood (designer fills via Blueprint subclass or set in editor). With no sounds
 * assigned the action just logs the mood switch.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API AInteractJukebox : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	AInteractJukebox();

	virtual FText GetInteractPrompt_Implementation() const override;
	virtual bool CanInteract_Implementation(const APawn* Interactor) const override { return true; }
	virtual void OnInteract_Implementation(APawn* Interactor) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Marker;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UAudioComponent> AudioComp;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Jukebox")
	EJukeboxMood CurrentMood = EJukeboxMood::Silent;

	/** Track which moods the player has cycled in this session; when 4+ → JukeboxHero. */
	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Jukebox")
	TSet<EJukeboxMood> SeenMoods;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|Jukebox|Sounds")
	TObjectPtr<USoundBase> JazzCue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|Jukebox|Sounds")
	TObjectPtr<USoundBase> LofiCue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|Jukebox|Sounds")
	TObjectPtr<USoundBase> RockCue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Catty8|Jukebox|Sounds")
	TObjectPtr<USoundBase> DangdutCue;

private:
	void PlayMood(EJukeboxMood NewMood);
	FString MoodLabel(EJukeboxMood Mood) const;
};

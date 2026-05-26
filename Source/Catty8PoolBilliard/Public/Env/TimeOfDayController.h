// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimeOfDayController.generated.h"

UENUM(BlueprintType)
enum class ETimeOfDay : uint8
{
	Day        UMETA(DisplayName = "Day"),
	Dusk       UMETA(DisplayName = "Dusk"),
	Night      UMETA(DisplayName = "Night"),
	LateNight  UMETA(DisplayName = "Late Night"),
};

class ADirectionalLight;

/**
 * Singleton actor (one per match) that applies a time-of-day mood by recoloring
 * any directional light in the level. Cycle modes via SetTimeOfDay() — could be
 * driven by a wall-clock interactable or a setting.
 */
UCLASS(Blueprintable)
class CATTY8POOLBILLIARD_API ATimeOfDayController : public AActor
{
	GENERATED_BODY()

public:
	ATimeOfDayController();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Catty8|Env")
	void SetTimeOfDay(ETimeOfDay NewTime);

	UFUNCTION(BlueprintCallable, Category = "Catty8|Env")
	void CycleNext();

	UFUNCTION(BlueprintPure, Category = "Catty8|Env")
	ETimeOfDay GetCurrentTime() const { return CurrentTime; }

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Catty8|Env")
	ETimeOfDay CurrentTime = ETimeOfDay::Night;

	void Apply();
};

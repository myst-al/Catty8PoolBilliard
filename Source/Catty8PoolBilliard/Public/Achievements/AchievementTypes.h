// Copyright Catty8 Pool Billiard.

#pragma once

#include "CoreMinimal.h"
#include "AchievementTypes.generated.h"

UENUM(BlueprintType)
enum class EAchievementId : uint8
{
	FirstSip          UMETA(DisplayName = "First Sip"),
	Lit               UMETA(DisplayName = "Lit"),
	CatWhisperer      UMETA(DisplayName = "Cat Whisperer"),
	CatCollector      UMETA(DisplayName = "Cat Collector"),
	PoolShark         UMETA(DisplayName = "Pool Shark"),
	DrunkenMaster     UMETA(DisplayName = "Drunken Master"),
	SoberEight        UMETA(DisplayName = "Sober Eight"),
	ChaosSurvivor     UMETA(DisplayName = "Chaos Survivor"),
	JukeboxHero       UMETA(DisplayName = "Jukebox Hero"),

	MAX               UMETA(Hidden),
};

USTRUCT(BlueprintType)
struct FAchievementDef
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Achievement")
	EAchievementId Id = EAchievementId::FirstSip;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Achievement")
	FString Title;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Achievement")
	FString Description;

	UPROPERTY(BlueprintReadOnly, Category = "Catty8|Achievement")
	FString Emoji;
};

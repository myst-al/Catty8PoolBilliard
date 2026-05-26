// Copyright Catty8 Pool Billiard.

#include "Lobby/InteractJukebox.h"
#include "Core/Catty8GameInstance.h"
#include "Components/StaticMeshComponent.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundBase.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "UObject/ConstructorHelpers.h"
#include "Catty8PoolBilliard.h"

AInteractJukebox::AInteractJukebox()
{
	PrimaryActorTick.bCanEverTick = false;

	Marker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Marker"));
	SetRootComponent(Marker);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeFinder.Succeeded())
	{
		Marker->SetStaticMesh(CubeFinder.Object);
	}
	Marker->SetRelativeScale3D(FVector(0.45f, 0.30f, 0.90f));
	Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Marker->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(0.8f, 0.1f, 0.3f));

	AudioComp = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComp"));
	AudioComp->SetupAttachment(Marker);
	AudioComp->bAutoActivate = false;
}

FText AInteractJukebox::GetInteractPrompt_Implementation() const
{
	return FText::FromString(FString::Printf(TEXT("[E] Jukebox: %s"), *MoodLabel(CurrentMood)));
}

void AInteractJukebox::OnInteract_Implementation(APawn* /*Interactor*/)
{
	// Cycle Silent → Jazz → Lofi → Rock → Dangdut → Silent.
	const EJukeboxMood Next = (CurrentMood == EJukeboxMood::Dangdut) ? EJukeboxMood::Silent
		: static_cast<EJukeboxMood>(static_cast<uint8>(CurrentMood) + 1);
	PlayMood(Next);
}

void AInteractJukebox::PlayMood(EJukeboxMood NewMood)
{
	CurrentMood = NewMood;

	// Track distinct music moods played for JukeboxHero achievement.
	if (NewMood != EJukeboxMood::Silent)
	{
		SeenMoods.Add(NewMood);
		if (SeenMoods.Num() >= 4)
		{
			if (UCatty8GameInstance* GI = Cast<UCatty8GameInstance>(GetWorld()->GetGameInstance()))
			{
				GI->TryUnlockAchievement(EAchievementId::JukeboxHero);
			}
		}
	}

	if (!AudioComp) { return; }

	USoundBase* Cue = nullptr;
	switch (NewMood)
	{
		case EJukeboxMood::Jazz:    Cue = JazzCue;    break;
		case EJukeboxMood::Lofi:    Cue = LofiCue;    break;
		case EJukeboxMood::Rock:    Cue = RockCue;    break;
		case EJukeboxMood::Dangdut: Cue = DangdutCue; break;
		default: break;
	}

	if (NewMood == EJukeboxMood::Silent || !Cue)
	{
		AudioComp->Stop();
		UE_LOG(LogCatty8, Log, TEXT("Jukebox: %s (no cue assigned, just label)"), *MoodLabel(NewMood));
		return;
	}

	AudioComp->SetSound(Cue);
	AudioComp->Play();
	UE_LOG(LogCatty8, Log, TEXT("Jukebox now playing: %s"), *MoodLabel(NewMood));
}

FString AInteractJukebox::MoodLabel(EJukeboxMood Mood) const
{
	switch (Mood)
	{
		case EJukeboxMood::Jazz:    return TEXT("Smooth Jazz");
		case EJukeboxMood::Lofi:    return TEXT("Lofi Chill");
		case EJukeboxMood::Rock:    return TEXT("Bar Rock");
		case EJukeboxMood::Dangdut: return TEXT("Dangdut Koplo");
		default:                     return TEXT("Off");
	}
}

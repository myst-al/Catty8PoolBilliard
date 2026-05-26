// Copyright Catty8 Pool Billiard.

#include "Lobby/InteractBarCounter.h"
#include "Lobby/DrunkComponent.h"
#include "Core/Catty8GameInstance.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "GameFramework/Pawn.h"
#include "Catty8PoolBilliard.h"

AInteractBarCounter::AInteractBarCounter()
{
	PrimaryActorTick.bCanEverTick = false;

	Marker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Marker"));
	SetRootComponent(Marker);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderFinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderFinder.Succeeded())
	{
		Marker->SetStaticMesh(CylinderFinder.Object);
	}
	Marker->SetRelativeScale3D(FVector(0.15f, 0.15f, 0.25f));
	Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Marker->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(1.0f, 0.7f, 0.1f));
}

FText AInteractBarCounter::GetInteractPrompt_Implementation() const
{
	return FText::FromString(FString::Printf(TEXT("[E] Order %s"), *DrinkLabel(NextDrink)));
}

void AInteractBarCounter::OnInteract_Implementation(APawn* Interactor)
{
	if (!Interactor) { return; }
	UDrunkComponent* Drunk = Interactor->FindComponentByClass<UDrunkComponent>();
	if (!Drunk) { return; }

	const float Delta = DrunkDeltaFor(NextDrink);
	Drunk->AddDrunkDelta(Delta);

	UE_LOG(LogCatty8, Log, TEXT("Ordered %s (Delta=%+.0f). DrunkLevel now %.0f"),
		*DrinkLabel(NextDrink), Delta, Drunk->GetDrunkLevel());

	// FirstSip achievement — fires on any alcoholic drink (Beer/Whiskey).
	if (NextDrink == EDrinkType::Beer || NextDrink == EDrinkType::Whiskey)
	{
		if (UCatty8GameInstance* GI = Cast<UCatty8GameInstance>(GetWorld()->GetGameInstance()))
		{
			GI->TryUnlockAchievement(EAchievementId::FirstSip);
		}
	}
	// Lit achievement — drunk hits the max.
	if (Drunk->GetDrunkLevel() >= 99.5f)
	{
		if (UCatty8GameInstance* GI = Cast<UCatty8GameInstance>(GetWorld()->GetGameInstance()))
		{
			GI->TryUnlockAchievement(EAchievementId::Lit);
		}
	}

	// Rotate next drink so repeated presses give variety.
	switch (NextDrink)
	{
		case EDrinkType::Beer:    NextDrink = EDrinkType::Whiskey; break;
		case EDrinkType::Whiskey: NextDrink = EDrinkType::Coffee;  break;
		case EDrinkType::Coffee:  NextDrink = EDrinkType::Water;   break;
		case EDrinkType::Water:   NextDrink = EDrinkType::Beer;    break;
		default:                  NextDrink = EDrinkType::Beer;    break;
	}
}

float AInteractBarCounter::DrunkDeltaFor(EDrinkType Drink) const
{
	switch (Drink)
	{
		case EDrinkType::Beer:    return +15.f;
		case EDrinkType::Whiskey: return +35.f;
		case EDrinkType::Coffee:  return -20.f;
		case EDrinkType::Water:   return -10.f;
		default:                   return 0.f;
	}
}

FString AInteractBarCounter::DrinkLabel(EDrinkType Drink) const
{
	switch (Drink)
	{
		case EDrinkType::Beer:    return TEXT("Beer");
		case EDrinkType::Whiskey: return TEXT("Whiskey");
		case EDrinkType::Coffee:  return TEXT("Coffee");
		case EDrinkType::Water:   return TEXT("Water");
		default:                   return TEXT("Drink");
	}
}

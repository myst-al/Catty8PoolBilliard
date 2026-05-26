// Copyright Catty8 Pool Billiard.

#include "Lobby/InteractAshtray.h"
#include "Lobby/DrunkComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/Pawn.h"
#include "Catty8PoolBilliard.h"

AInteractAshtray::AInteractAshtray()
{
	PrimaryActorTick.bCanEverTick = false;

	Marker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Marker"));
	SetRootComponent(Marker);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderFinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderFinder.Succeeded())
	{
		Marker->SetStaticMesh(CylinderFinder.Object);
	}
	Marker->SetRelativeScale3D(FVector(0.08f, 0.08f, 0.05f));
	Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Marker->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(0.4f, 0.4f, 0.4f));
}

void AInteractAshtray::OnInteract_Implementation(APawn* Interactor)
{
	if (!Interactor) { return; }
	if (UDrunkComponent* Drunk = Interactor->FindComponentByClass<UDrunkComponent>())
	{
		Drunk->AddDrunkDelta(+8.f);
		UE_LOG(LogCatty8, Log, TEXT("Smoked a cigarette. Drunk +8 (lightheaded). Now %.0f"),
			Drunk->GetDrunkLevel());
	}
}

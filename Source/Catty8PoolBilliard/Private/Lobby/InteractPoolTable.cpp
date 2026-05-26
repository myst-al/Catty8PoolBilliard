// Copyright Catty8 Pool Billiard.

#include "Lobby/InteractPoolTable.h"
#include "Core/Catty8GameMode.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Catty8PoolBilliard.h"

AInteractPoolTable::AInteractPoolTable()
{
	PrimaryActorTick.bCanEverTick = false;

	Marker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Marker"));
	SetRootComponent(Marker);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereFinder(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereFinder.Succeeded())
	{
		Marker->SetStaticMesh(SphereFinder.Object);
	}
	Marker->SetRelativeScale3D(FVector(0.10f));
	Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Marker->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(0.10f, 1.0f, 0.40f));
}

void AInteractPoolTable::OnInteract_Implementation(APawn* Interactor)
{
	if (ACatty8GameMode* GM = GetWorld()->GetAuthGameMode<ACatty8GameMode>())
	{
		GM->EnterPoolMatch();
	}
}

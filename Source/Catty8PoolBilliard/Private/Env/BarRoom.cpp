// Copyright Catty8 Pool Billiard.

#include "Env/BarRoom.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/Material.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"
#include "Core/Catty8AssetConfig.h"
#include "Catty8PoolBilliard.h"

namespace Catty8BarLayout
{
	constexpr float HalfX = 400.f;
	constexpr float HalfY = 300.f;
	constexpr float CeilingZ = 350.f;
	constexpr float WallThickness = 10.f;
}

ABarRoom::ABarRoom()
{
	using namespace Catty8BarLayout;

	PrimaryActorTick.bCanEverTick = false;
	bReplicates = false;

	RoomRoot = CreateDefaultSubobject<USceneComponent>(TEXT("RoomRoot"));
	SetRootComponent(RoomRoot);

	// Prefer the LevelPrototyping assets the project shipped with — they look much
	// nicer (chamfered edges, grid texture). Fall back to engine primitives if missing.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ChamferFinder(TEXT("/Game/LevelPrototyping/Meshes/SM_ChamferCube.SM_ChamferCube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ProtoCubeFinder(TEXT("/Game/LevelPrototyping/Meshes/SM_Cube.SM_Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ProtoCylinderFinder(TEXT("/Game/LevelPrototyping/Meshes/SM_Cylinder.SM_Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> EngineCubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> EngineCylinderFinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));

	// Note: ConstructorHelpers::FObjectFinder<T>::Object returns a TObjectPtr<T> in UE 5.x.
	// Call .Get() to get a raw UStaticMesh* so ternary expressions stay unambiguous.
	UStaticMesh* CubeMesh =
		  ProtoCubeFinder.Succeeded() ? ProtoCubeFinder.Object.Get()
		: EngineCubeFinder.Succeeded() ? EngineCubeFinder.Object.Get()
		: nullptr;
	UStaticMesh* ChamferMesh =
		  ChamferFinder.Succeeded() ? ChamferFinder.Object.Get()
		: CubeMesh;
	UStaticMesh* CylinderMesh =
		  ProtoCylinderFinder.Succeeded() ? ProtoCylinderFinder.Object.Get()
		: EngineCylinderFinder.Succeeded() ? EngineCylinderFinder.Object.Get()
		: nullptr;

	// ---- Floor: dark wood ----
	Floor = MakeMeshComp(TEXT("Floor"), CubeMesh,
		FVector(0.f, 0.f, -WallThickness),
		FVector(HalfX * 2.f / 100.f, HalfY * 2.f / 100.f, WallThickness * 2.f / 100.f),
		FLinearColor(0.18f, 0.10f, 0.06f));

	// ---- Ceiling: very dark ----
	Ceiling = MakeMeshComp(TEXT("Ceiling"), CubeMesh,
		FVector(0.f, 0.f, CeilingZ + WallThickness),
		FVector(HalfX * 2.f / 100.f, HalfY * 2.f / 100.f, WallThickness * 2.f / 100.f),
		FLinearColor(0.04f, 0.04f, 0.04f));

	// ---- 4 walls: rich red bar interior, chamfered cubes so corners look intentional ----
	const FLinearColor WallColor(0.28f, 0.08f, 0.08f);

	Walls.Add(MakeMeshComp(TEXT("Wall_North"), ChamferMesh,
		FVector(0.f, HalfY + WallThickness, CeilingZ * 0.5f),
		FVector((HalfX + WallThickness) * 2.f / 100.f, WallThickness * 2.f / 100.f, CeilingZ / 100.f),
		WallColor));

	Walls.Add(MakeMeshComp(TEXT("Wall_South"), ChamferMesh,
		FVector(0.f, -HalfY - WallThickness, CeilingZ * 0.5f),
		FVector((HalfX + WallThickness) * 2.f / 100.f, WallThickness * 2.f / 100.f, CeilingZ / 100.f),
		WallColor));

	Walls.Add(MakeMeshComp(TEXT("Wall_East"), ChamferMesh,
		FVector(HalfX + WallThickness, 0.f, CeilingZ * 0.5f),
		FVector(WallThickness * 2.f / 100.f, HalfY * 2.f / 100.f, CeilingZ / 100.f),
		WallColor));

	Walls.Add(MakeMeshComp(TEXT("Wall_West"), ChamferMesh,
		FVector(-HalfX - WallThickness, 0.f, CeilingZ * 0.5f),
		FVector(WallThickness * 2.f / 100.f, HalfY * 2.f / 100.f, CeilingZ / 100.f),
		WallColor));

	// ---- Bar counter: chamfered cube, dark wood ----
	const float CounterLen = 300.f;
	const float CounterDepth = 50.f;
	const float CounterHeight = 100.f;
	BarCounter = MakeMeshComp(TEXT("BarCounter"), ChamferMesh,
		FVector(-HalfX * 0.5f, -HalfY + CounterDepth + 5.f, CounterHeight * 0.5f),
		FVector(CounterLen / 100.f, CounterDepth / 100.f, CounterHeight / 100.f),
		FLinearColor(0.18f, 0.09f, 0.04f));

	// ---- 3 bar stools: cylinder legs + chamfer seats, reusing prototype cylinder ----
	for (int32 Index = 0; Index < 3; ++Index)
	{
		const float StoolX = -HalfX * 0.5f - CounterLen * 0.4f + Index * (CounterLen * 0.4f);
		const float StoolY = -HalfY + CounterDepth * 2.f + 30.f;
		UStaticMeshComponent* Stool = MakeMeshComp(
			*FString::Printf(TEXT("Stool_%d"), Index),
			CylinderMesh,
			FVector(StoolX, StoolY, 35.f),
			FVector(0.35f, 0.35f, 0.7f),
			FLinearColor(0.7f, 0.05f, 0.05f));
		BarStools.Add(Stool);
	}

	// ---- Decorative bottles: thin coloured cylinders on the counter ----
	const FLinearColor BottleColors[] = {
		FLinearColor(0.15f, 0.55f, 0.20f),  // green
		FLinearColor(0.65f, 0.40f, 0.10f),  // amber
		FLinearColor(0.70f, 0.85f, 0.95f),  // clear/blue
		FLinearColor(0.10f, 0.10f, 0.10f),  // black
		FLinearColor(0.45f, 0.05f, 0.05f),  // wine
	};
	for (int32 Index = 0; Index < 12; ++Index)
	{
		const float BX = -HalfX * 0.5f - CounterLen * 0.45f + Index * (CounterLen * 0.08f);
		const float BY = -HalfY + CounterDepth + 5.f;
		const FLinearColor Color = BottleColors[Index % UE_ARRAY_COUNT(BottleColors)];
		UStaticMeshComponent* Bottle = MakeMeshComp(
			*FString::Printf(TEXT("Bottle_%d"), Index),
			CylinderMesh,
			FVector(BX, BY, CounterHeight + 20.f),
			FVector(0.07f, 0.07f, 0.25f),
			Color);
		Bottle->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Bottles.Add(Bottle);
	}

	// ---- Neon "Catty8" sign on the north wall ----
	NeonSign = MakeMeshComp(TEXT("NeonSign"), ChamferMesh,
		FVector(0.f, HalfY - 5.f, CeilingZ - 80.f),
		FVector(2.0f, 0.05f, 0.4f),
		FLinearColor(1.0f, 0.10f, 0.65f));

	// ---- Lights ----
	TableLight = MakePointLight(TEXT("TableLight"),
		FVector(0.f, 0.f, 220.f), FLinearColor(1.0f, 0.95f, 0.85f), 30000.f, 600.f);

	NeonLight = MakePointLight(TEXT("NeonLight"),
		FVector(-HalfX * 0.5f, -HalfY + 40.f, 250.f),
		FLinearColor(1.0f, 0.4f, 0.7f), 12000.f, 500.f);

	AmbientLights.Add(MakePointLight(TEXT("Amb_NE"),
		FVector( HalfX * 0.6f,  HalfY * 0.6f, CeilingZ - 30.f),
		FLinearColor(0.8f, 0.6f, 0.4f), 8000.f, 600.f));
	AmbientLights.Add(MakePointLight(TEXT("Amb_NW"),
		FVector(-HalfX * 0.6f,  HalfY * 0.6f, CeilingZ - 30.f),
		FLinearColor(0.8f, 0.6f, 0.4f), 8000.f, 600.f));
	AmbientLights.Add(MakePointLight(TEXT("Amb_SE"),
		FVector( HalfX * 0.6f, -HalfY * 0.6f, CeilingZ - 30.f),
		FLinearColor(0.8f, 0.6f, 0.4f), 6000.f, 600.f));
}

void ABarRoom::BeginPlay()
{
	Super::BeginPlay();

	// Apply runtime tints — SetVectorParameterValueOnMaterials creates a DMI under the hood,
	// so colours actually show up at runtime even when the master material uses a "Color" parameter.
	auto Retint = [](UStaticMeshComponent* Comp, FLinearColor Color)
	{
		if (!Comp) { return; }
		Comp->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(Color.R, Color.G, Color.B));
		Comp->SetVectorParameterValueOnMaterials(TEXT("Tint"), FVector(Color.R, Color.G, Color.B));
		Comp->SetVectorParameterValueOnMaterials(TEXT("BaseColor"), FVector(Color.R, Color.G, Color.B));
	};
	Retint(Floor, FLinearColor(0.18f, 0.10f, 0.06f));
	Retint(Ceiling, FLinearColor(0.04f, 0.04f, 0.04f));
	for (UStaticMeshComponent* W : Walls) { Retint(W, FLinearColor(0.28f, 0.08f, 0.08f)); }
	Retint(BarCounter, FLinearColor(0.18f, 0.09f, 0.04f));
	Retint(NeonSign, FLinearColor(2.5f, 0.10f, 1.40f)); // > 1 for emissive feel

	UE_LOG(LogCatty8, Log, TEXT("BarRoom assembled: %d walls, %d stools, %d bottles."),
		Walls.Num(), BarStools.Num(), Bottles.Num());

	// ---- Runtime asset upgrade pass ----
	// If the Fab.com furniture/props/neon packs are present, swap the
	// procedural cylinder/cube placeholders for the real meshes.
	// Walls/floor/ceiling stay procedural (collision-correct); only
	// decoration meshes get the upgrade.
	auto TryLoadGeom = [](const TCHAR* Folder, int32 Index) -> UStaticMesh*
	{
		const FString Path = Catty8AssetPaths::BuildGeometryPath(Folder, Index);
		return LoadObject<UStaticMesh>(nullptr, *Path);
	};

	// Stools — pick a different mesh per stool for variety.
	for (int32 i = 0; i < BarStools.Num(); ++i)
	{
		UStaticMeshComponent* Stool = BarStools[i];
		if (!Stool) { continue; }
		const int32 Pick = FMath::RandRange(0, Catty8AssetPaths::BarFurnitureCount - 1);
		if (UStaticMesh* StoolMesh = TryLoadGeom(Catty8AssetPaths::BarFurnitureFolder, Pick))
		{
			Stool->SetStaticMesh(StoolMesh);
			Stool->SetRelativeScale3D(FVector(1.f)); // furniture pack ships at world scale
		}
	}

	// Bottles & glasses on the counter.
	for (int32 i = 0; i < Bottles.Num(); ++i)
	{
		UStaticMeshComponent* Bottle = Bottles[i];
		if (!Bottle) { continue; }
		const int32 Pick = FMath::RandRange(0, Catty8AssetPaths::BarPropsCount - 1);
		if (UStaticMesh* BottleMesh = TryLoadGeom(Catty8AssetPaths::BarPropsFolder, Pick))
		{
			Bottle->SetStaticMesh(BottleMesh);
			Bottle->SetRelativeScale3D(FVector(1.f));
		}
	}

	// Neon sign — pick a random one from the 18-piece pack.
	if (NeonSign)
	{
		const int32 Pick = FMath::RandRange(0, Catty8AssetPaths::NeonSignCount - 1);
		if (UStaticMesh* NeonMesh = TryLoadGeom(Catty8AssetPaths::NeonSignFolder, Pick))
		{
			NeonSign->SetStaticMesh(NeonMesh);
			NeonSign->SetRelativeScale3D(FVector(1.f));
		}
	}

	UE_LOG(LogCatty8, Log, TEXT("BarRoom: imported-asset upgrade pass complete."));
}

UStaticMeshComponent* ABarRoom::MakeMeshComp(FName Name, UStaticMesh* Mesh, FVector Location, FVector Scale, FLinearColor Tint)
{
	UStaticMeshComponent* Comp = CreateDefaultSubobject<UStaticMeshComponent>(Name);
	Comp->SetupAttachment(RoomRoot);
	Comp->SetMobility(EComponentMobility::Static);
	if (Mesh) { Comp->SetStaticMesh(Mesh); }
	Comp->SetRelativeLocation(Location);
	Comp->SetRelativeScale3D(Scale);
	Comp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Comp->SetCollisionObjectType(ECC_WorldStatic);
	Comp->SetCollisionResponseToAllChannels(ECR_Block);
	Comp->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(Tint.R, Tint.G, Tint.B));
	return Comp;
}

UPointLightComponent* ABarRoom::MakePointLight(FName Name, FVector Location, FLinearColor Color, float Intensity, float AttenuationRadius)
{
	UPointLightComponent* Light = CreateDefaultSubobject<UPointLightComponent>(Name);
	Light->SetupAttachment(RoomRoot);
	Light->SetRelativeLocation(Location);
	Light->SetLightColor(Color);
	Light->SetIntensity(Intensity);
	Light->SetAttenuationRadius(AttenuationRadius);
	Light->SetCastShadows(false);
	Light->SetMobility(EComponentMobility::Stationary);
	return Light;
}

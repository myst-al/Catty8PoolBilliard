// Copyright Catty8 Pool Billiard.

#include "Billiard/BilliardTable.h"
#include "Billiard/BilliardPocket.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Components/ChildActorComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Core/Catty8AssetConfig.h"
#include "Catty8PoolBilliard.h"

namespace Catty8TableLayout
{
	// Playfield dimensions (centimetres). Slightly larger than a 9-foot table so
	// engine primitives don't look too cramped for an initial play test.
	constexpr float PlayfieldHalfX = 140.f;
	constexpr float PlayfieldHalfY = 70.f;
	constexpr float PlayfieldThickness = 2.5f;     // half-thickness of the felt plank
	constexpr float CushionHeight = 6.f;           // half-height of cushion box
	constexpr float CushionThickness = 4.f;        // half-thickness of cushion box

	// Ball radius and rack constants (real pool ~5.7 cm; we use 4 cm for visibility).
	constexpr float BallRadius = 4.f;
	constexpr float RackRowSpacing = 7.f;          // sqrt(3) * ball_diameter approximation

	// Cue ball spawn — head spot is 1/4 of the way along the table.
	constexpr float CueBallX = -PlayfieldHalfX * 0.5f;
	constexpr float CueBallY = 0.f;

	// Apex of the rack triangle (foot spot).
	constexpr float ApexX = PlayfieldHalfX * 0.5f;
	constexpr float ApexY = 0.f;
}

ABilliardTable::ABilliardTable()
{
	using namespace Catty8TableLayout;

	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	SetReplicateMovement(false);

	TableRoot = CreateDefaultSubobject<USceneComponent>(TEXT("TableRoot"));
	SetRootComponent(TableRoot);

	// Prefer the project's LevelPrototyping meshes (nicely chamfered, grid-textured)
	// and fall back to engine primitives if not present.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ProtoCubeFinder(TEXT("/Game/LevelPrototyping/Meshes/SM_Cube.SM_Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ChamferFinder(TEXT("/Game/LevelPrototyping/Meshes/SM_ChamferCube.SM_ChamferCube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> EngineCubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));

	// .Get() unwraps TObjectPtr to raw UStaticMesh* so ternaries don't go ambiguous.
	UStaticMesh* CubeMesh =
		  ProtoCubeFinder.Succeeded() ? ProtoCubeFinder.Object.Get()
		: EngineCubeFinder.Succeeded() ? EngineCubeFinder.Object.Get()
		: nullptr;
	UStaticMesh* ChamferMesh =
		  ChamferFinder.Succeeded() ? ChamferFinder.Object.Get()
		: CubeMesh;

	// ---- Playfield (felt plank) ----
	PlayfieldMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlayfieldMesh"));
	PlayfieldMesh->SetupAttachment(TableRoot);
	PlayfieldMesh->SetMobility(EComponentMobility::Static);
	if (CubeMesh) { PlayfieldMesh->SetStaticMesh(CubeMesh); }
	PlayfieldMesh->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(0.05f, 0.45f, 0.10f));
	PlayfieldMesh->SetRelativeScale3D(FVector(PlayfieldHalfX * 2.f / 100.f, PlayfieldHalfY * 2.f / 100.f, PlayfieldThickness * 2.f / 100.f));
	PlayfieldMesh->SetRelativeLocation(FVector(0.f, 0.f, -PlayfieldThickness));
	PlayfieldMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	PlayfieldMesh->SetCollisionObjectType(ECC_WorldStatic);
	PlayfieldMesh->SetCollisionResponseToAllChannels(ECR_Block);

	// ---- Cushions (4 box walls around the felt) ----
	auto MakeCushion = [&](const TCHAR* CompName, FVector Loc, FVector Scale)
	{
		UStaticMeshComponent* Cushion = CreateDefaultSubobject<UStaticMeshComponent>(CompName);
		Cushion->SetupAttachment(TableRoot);
		Cushion->SetMobility(EComponentMobility::Static);
		if (ChamferMesh) { Cushion->SetStaticMesh(ChamferMesh); }
		Cushion->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(0.10f, 0.40f, 0.15f));
		Cushion->SetRelativeLocation(Loc);
		Cushion->SetRelativeScale3D(Scale);
		Cushion->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		Cushion->SetCollisionObjectType(ECC_WorldStatic);
		Cushion->SetCollisionResponseToAllChannels(ECR_Block);
		return Cushion;
	};

	// +Y wall (top)
	MakeCushion(TEXT("Cushion_Top"),
		FVector(0.f, PlayfieldHalfY + CushionThickness, CushionHeight),
		FVector((PlayfieldHalfX * 2.f) / 100.f, (CushionThickness * 2.f) / 100.f, (CushionHeight * 2.f) / 100.f));

	// -Y wall (bottom)
	MakeCushion(TEXT("Cushion_Bottom"),
		FVector(0.f, -PlayfieldHalfY - CushionThickness, CushionHeight),
		FVector((PlayfieldHalfX * 2.f) / 100.f, (CushionThickness * 2.f) / 100.f, (CushionHeight * 2.f) / 100.f));

	// +X wall (right)
	MakeCushion(TEXT("Cushion_Right"),
		FVector(PlayfieldHalfX + CushionThickness, 0.f, CushionHeight),
		FVector((CushionThickness * 2.f) / 100.f, ((PlayfieldHalfY + CushionThickness) * 2.f) / 100.f, (CushionHeight * 2.f) / 100.f));

	// -X wall (left)
	MakeCushion(TEXT("Cushion_Left"),
		FVector(-PlayfieldHalfX - CushionThickness, 0.f, CushionHeight),
		FVector((CushionThickness * 2.f) / 100.f, ((PlayfieldHalfY + CushionThickness) * 2.f) / 100.f, (CushionHeight * 2.f) / 100.f));

	// ---- Decorative imported table mesh (optional) ----
	// billard_table.glb landed as 5 separate sub-meshes (one per material
	// slot in the source file). Spawn all 5 as no-collision visual overlay
	// components, then hide the procedural cubes so they don't double-up.
	// Procedural collision geometry stays active — only visibility flips.
	const TCHAR* TablePieces[] = {
		Catty8AssetPaths::TablePiece_141,
		Catty8AssetPaths::TablePiece_142,
		Catty8AssetPaths::TablePiece_39,
		Catty8AssetPaths::TablePiece_40,
	};
	int32 LoadedPieces = 0;
	for (int32 i = 0; i < UE_ARRAY_COUNT(TablePieces); ++i)
	{
		// FObjectFinder requires a different template instantiation per call.
		// Wrap in a lambda-style local struct so each gets its own static cache.
		struct FPieceLoader { ConstructorHelpers::FObjectFinder<UStaticMesh> F; FPieceLoader(const TCHAR* P) : F(P) {} };
		static FPieceLoader P0(Catty8AssetPaths::TablePiece_141);
		static FPieceLoader P1(Catty8AssetPaths::TablePiece_142);
		static FPieceLoader P2(Catty8AssetPaths::TablePiece_39);
		static FPieceLoader P3(Catty8AssetPaths::TablePiece_40);
		const FPieceLoader* Loaders[] = { &P0, &P1, &P2, &P3 };
		if (!Loaders[i]->F.Succeeded()) { continue; }

		const FString CompName = FString::Printf(TEXT("DecorTablePiece_%d"), i);
		UStaticMeshComponent* DecorPiece = CreateDefaultSubobject<UStaticMeshComponent>(*CompName);
		DecorPiece->SetupAttachment(TableRoot);
		DecorPiece->SetMobility(EComponentMobility::Static);
		DecorPiece->SetStaticMesh(Loaders[i]->F.Object);
		DecorPiece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		DecorPiece->SetRelativeLocation(FVector(0.f, 0.f, -PlayfieldThickness * 2.f));
		DecorPiece->SetRelativeScale3D(FVector(1.0f));
		++LoadedPieces;
	}

	if (LoadedPieces > 0)
	{
		// Hide the procedural cube visuals — keep collision intact.
		PlayfieldMesh->SetVisibility(false);
		TArray<UStaticMeshComponent*> AllSMC;
		GetComponents<UStaticMeshComponent>(AllSMC);
		for (UStaticMeshComponent* SMC : AllSMC)
		{
			if (SMC && SMC->GetName().StartsWith(TEXT("Cushion_")))
			{
				SMC->SetVisibility(false);
			}
		}
		UE_LOG(LogCatty8, Log, TEXT("BilliardTable: loaded %d imported piece(s); procedural visuals hidden."), LoadedPieces);
	}

	// ---- Pockets (6 ChildActorComponents hosting ABilliardPocket) ----
	const FVector PocketOffsets[6] = {
		FVector(-PlayfieldHalfX, -PlayfieldHalfY, 0.f),     // BL corner
		FVector( PlayfieldHalfX, -PlayfieldHalfY, 0.f),     // BR corner
		FVector(-PlayfieldHalfX,  PlayfieldHalfY, 0.f),     // TL corner
		FVector( PlayfieldHalfX,  PlayfieldHalfY, 0.f),     // TR corner
		FVector(0.f, -PlayfieldHalfY, 0.f),                 // bottom middle
		FVector(0.f,  PlayfieldHalfY, 0.f),                 // top middle
	};
	for (int32 PocketIndex = 0; PocketIndex < 6; ++PocketIndex)
	{
		const FString CompName = FString::Printf(TEXT("Pocket_%d"), PocketIndex);
		UChildActorComponent* CAC = CreateDefaultSubobject<UChildActorComponent>(*CompName);
		CAC->SetupAttachment(TableRoot);
		CAC->SetRelativeLocation(PocketOffsets[PocketIndex]);
		CAC->SetChildActorClass(ABilliardPocket::StaticClass());
	}

	// ---- Anchor for the cue ball spawn ----
	CueBallSpawn = CreateDefaultSubobject<USceneComponent>(TEXT("CueBallSpawn"));
	CueBallSpawn->SetupAttachment(TableRoot);
	CueBallSpawn->SetRelativeLocation(FVector(CueBallX, CueBallY, BallRadius + 0.5f));

	// ---- 15 rack anchors in standard 8-ball triangle ----
	// Row layout (from apex toward cue side): 1, 2, 3, 4, 5 balls = 15 total.
	int32 RackIdx = 0;
	for (int32 Row = 0; Row < 5; ++Row)
	{
		const int32 BallsInRow = Row + 1;
		const float RowX = ApexX + (Row * RackRowSpacing);
		for (int32 Col = 0; Col < BallsInRow; ++Col)
		{
			const float ColY = ApexY + ((Col - Row * 0.5f) * (BallRadius * 2.f + 0.1f));
			const FString AnchorName = FString::Printf(TEXT("Rack_%d"), RackIdx++);
			USceneComponent* Anchor = CreateDefaultSubobject<USceneComponent>(*AnchorName);
			Anchor->SetupAttachment(TableRoot);
			Anchor->SetRelativeLocation(FVector(RowX, ColY, BallRadius + 0.5f));
			RackAnchors.Add(Anchor);
		}
	}
}

void ABilliardTable::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	TArray<UChildActorComponent*> ChildActors;
	GetComponents<UChildActorComponent>(ChildActors);
	for (UChildActorComponent* CAC : ChildActors)
	{
		if (ABilliardPocket* Pocket = Cast<ABilliardPocket>(CAC->GetChildActor()))
		{
			CachedPockets.Add(Pocket);
		}
	}
	UE_LOG(LogCatty8, Log, TEXT("Table cached %d pocket(s), %d rack anchor(s)."),
		CachedPockets.Num(), RackAnchors.Num());
}

FVector ABilliardTable::GetCueBallSpawn() const
{
	return CueBallSpawn ? CueBallSpawn->GetComponentLocation() : GetActorLocation();
}

void ABilliardTable::GetRackSpawnLocations(TArray<FVector>& OutLocations) const
{
	OutLocations.Reset(RackAnchors.Num());
	for (const TObjectPtr<USceneComponent>& Anchor : RackAnchors)
	{
		if (Anchor)
		{
			OutLocations.Add(Anchor->GetComponentLocation());
		}
	}
}

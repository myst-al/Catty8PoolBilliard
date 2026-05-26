// Copyright Catty8 Pool Billiard.

#include "AI/CatPawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "PhysicsEngine/PhysicalAnimationComponent.h"
#include "Pet/CatCalmComponent.h"
#include "Data/CatSizeProfile.h"
#include "Data/CatDifficultyProfile.h"
#include "Core/Catty8GameInstance.h"
#include "UObject/ConstructorHelpers.h"
#include "Core/Catty8AssetConfig.h"
#include "Catty8PoolBilliard.h"

ACatPawn::ACatPawn()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	SetReplicateMovement(true);

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
	SetRootComponent(CapsuleComp);
	CapsuleComp->InitCapsuleSize(12.f, 18.f);
	CapsuleComp->SetCollisionProfileName(TEXT("Pawn"));

	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComp"));
	SkeletalMeshComp->SetupAttachment(CapsuleComp);
	SkeletalMeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	SkeletalMeshComp->SetCollisionProfileName(TEXT("CharacterMesh"));

	// Procedural cat body using LevelPrototyping chamfered cubes for cuter rounded shapes.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ChamferFinder(TEXT("/Game/LevelPrototyping/Meshes/SM_ChamferCube.SM_ChamferCube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ProtoCylinderFinder(TEXT("/Game/LevelPrototyping/Meshes/SM_Cylinder.SM_Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> EngineCubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> EngineCylinderFinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	UStaticMesh* CubeMesh = ChamferFinder.Succeeded() ? ChamferFinder.Object
		: (EngineCubeFinder.Succeeded() ? EngineCubeFinder.Object : nullptr);
	UStaticMesh* CylinderMesh = ProtoCylinderFinder.Succeeded() ? ProtoCylinderFinder.Object
		: (EngineCylinderFinder.Succeeded() ? EngineCylinderFinder.Object : nullptr);

	PlaceholderMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	PlaceholderMesh->SetupAttachment(CapsuleComp);
	if (CubeMesh) { PlaceholderMesh->SetStaticMesh(CubeMesh); }
	PlaceholderMesh->SetRelativeScale3D(FVector(0.20f, 0.10f, 0.08f));
	PlaceholderMesh->SetRelativeLocation(FVector(0.f, 0.f, -6.f));
	PlaceholderMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Head = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head"));
	Head->SetupAttachment(CapsuleComp);
	if (CubeMesh) { Head->SetStaticMesh(CubeMesh); }
	Head->SetRelativeScale3D(FVector(0.09f, 0.09f, 0.08f));
	Head->SetRelativeLocation(FVector(11.f, 0.f, 4.f));
	Head->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	EarLeft = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EarLeft"));
	EarLeft->SetupAttachment(Head);
	if (CubeMesh) { EarLeft->SetStaticMesh(CubeMesh); }
	EarLeft->SetRelativeScale3D(FVector(0.3f, 0.3f, 0.6f));
	EarLeft->SetRelativeLocation(FVector(0.f, -3.f, 5.f));
	EarLeft->SetRelativeRotation(FRotator(0.f, 0.f, -15.f));
	EarLeft->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	EarRight = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EarRight"));
	EarRight->SetupAttachment(Head);
	if (CubeMesh) { EarRight->SetStaticMesh(CubeMesh); }
	EarRight->SetRelativeScale3D(FVector(0.3f, 0.3f, 0.6f));
	EarRight->SetRelativeLocation(FVector(0.f, 3.f, 5.f));
	EarRight->SetRelativeRotation(FRotator(0.f, 0.f, 15.f));
	EarRight->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Tail = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tail"));
	Tail->SetupAttachment(CapsuleComp);
	if (CylinderMesh) { Tail->SetStaticMesh(CylinderMesh); }
	Tail->SetRelativeScale3D(FVector(0.025f, 0.025f, 0.15f));
	Tail->SetRelativeLocation(FVector(-11.f, 0.f, 0.f));
	Tail->SetRelativeRotation(FRotator(45.f, 0.f, 0.f));
	Tail->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// ---- Imported cat mesh overlay (optional) ----
	// If cat.glb / low_poly_cat.glb has been imported, replace the procedural
	// cube body with a real cat mesh. Falls back silently to the procedural
	// blocks above when the import hasn't happened yet, so the game stays
	// runnable at every step of the asset pipeline.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ImportedCatFinder(Catty8AssetPaths::CatDefault);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ImportedCatLowFinder(Catty8AssetPaths::CatLowPoly);
	UStaticMesh* RealCatMesh =
		  ImportedCatFinder.Succeeded() ? ImportedCatFinder.Object.Get()
		: ImportedCatLowFinder.Succeeded() ? ImportedCatLowFinder.Object.Get()
		: nullptr;
	if (RealCatMesh)
	{
		PlaceholderMesh->SetStaticMesh(RealCatMesh);
		PlaceholderMesh->SetRelativeScale3D(FVector(0.20f));
		PlaceholderMesh->SetRelativeLocation(FVector(0.f, 0.f, -18.f));
		// Hide procedural head/ears/tail — the real mesh has them already.
		Head->SetVisibility(false);
		EarLeft->SetVisibility(false);
		EarRight->SetVisibility(false);
		Tail->SetVisibility(false);
	}

	PhysAnim = CreateDefaultSubobject<UPhysicalAnimationComponent>(TEXT("PhysAnim"));
	// PhysAnim is configured at runtime once the SkeletalMeshComp has its mesh assigned.

	MovementComp = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("MovementComp"));
	MovementComp->MaxSpeed = 350.f;

	Calm = CreateDefaultSubobject<UCatCalmComponent>(TEXT("Calm"));
}

void ACatPawn::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (PhysAnim && SkeletalMeshComp)
	{
		PhysAnim->SetSkeletalMeshComponent(SkeletalMeshComp);
	}

	if (SizeProfile)
	{
		ApplySizeProfile(SizeProfile);
	}
	if (DifficultyProfile && Calm)
	{
		Calm->SetDifficultyProfile(DifficultyProfile);
	}
}

void ACatPawn::BeginPlay()
{
	Super::BeginPlay();

	// Variety pass: each cat spawn rolls a random mesh from
	// cat_character_pack so the lobby isn't full of identical cats.
	// ConstructorHelpers can't do runtime indexing, so we use LoadObject
	// here. If the load fails we keep whatever the constructor set.
	if (PlaceholderMesh)
	{
		const int32 PickIdx = FMath::RandRange(0, Catty8AssetPaths::CatPackCount - 1);
		const FString PackPath = Catty8AssetPaths::BuildGeometryPath(Catty8AssetPaths::CatPackFolder, PickIdx);
		UStaticMesh* PackMesh = LoadObject<UStaticMesh>(nullptr, *PackPath);
		if (PackMesh)
		{
			PlaceholderMesh->SetStaticMesh(PackMesh);
			Head->SetVisibility(false);
			EarLeft->SetVisibility(false);
			EarRight->SetVisibility(false);
			Tail->SetVisibility(false);
			UE_LOG(LogCatty8, Verbose, TEXT("CatPawn: rolled cat_character_pack/geometry_%d"), PickIdx);
		}
	}


	// Register this cat in the player's lifetime collection.
	if (CatIdentifier.IsNone())
	{
		CatIdentifier = GetFName();
	}
	if (CatDisplayName.IsEmpty())
	{
		CatDisplayName = GetName();
	}
	if (UCatty8GameInstance* GI = Cast<UCatty8GameInstance>(GetGameInstance()))
	{
		GI->RegisterCatEncounter(CatIdentifier, CatDisplayName, GetActorScale3D().X, CatTint);
	}
}

void ACatPawn::SetCatIdentity(FName InIdentifier, const FString& InDisplayName)
{
	CatIdentifier = InIdentifier;
	CatDisplayName = InDisplayName;
}

void ACatPawn::ApplySizeProfile(UCatSizeProfile* InProfile)
{
	if (!InProfile) { return; }
	SizeProfile = InProfile;

	if (USkeletalMesh* Mesh = InProfile->SkeletalMesh.LoadSynchronous())
	{
		SkeletalMeshComp->SetSkeletalMesh(Mesh);
	}
	if (UClass* AnimClass = InProfile->AnimInstanceClass.LoadSynchronous())
	{
		SkeletalMeshComp->SetAnimInstanceClass(AnimClass);
	}
	if (SkeletalMeshComp)
	{
		SkeletalMeshComp->SetMassScale(NAME_None, InProfile->MassScale);
		SkeletalMeshComp->SetLinearDamping(InProfile->LinearDamping);
		SkeletalMeshComp->SetAngularDamping(InProfile->AngularDamping);
	}
}

void ACatPawn::ApplyDifficultyProfile(UCatDifficultyProfile* InProfile)
{
	DifficultyProfile = InProfile;
	if (Calm)
	{
		Calm->SetDifficultyProfile(InProfile);
	}
}

void ACatPawn::ApplyTint(FLinearColor Tint)
{
	CatTint = Tint;
	auto TintComp = [&](UStaticMeshComponent* Comp)
	{
		if (!Comp) { return; }
		Comp->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(Tint.R, Tint.G, Tint.B));
	};
	TintComp(PlaceholderMesh);
	TintComp(Head);
	TintComp(EarLeft);
	TintComp(EarRight);
	TintComp(Tail);
}

bool ACatPawn::CanBePetBy_Implementation(const APawn* Petter) const
{
	if (!Calm) { return false; }
	return !Calm->IsRefusingPetting();
}

void ACatPawn::OnPetTick_Implementation(float DeltaTime, APawn* Petter)
{
	// Calm component drives its own timer; this hook is reserved for animation triggers.
}

void ACatPawn::OnPetEnd_Implementation(APawn* Petter)
{
	if (Calm)
	{
		Calm->StopPettingTick();
	}
}

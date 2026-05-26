// Copyright Catty8 Pool Billiard.

#include "AI/CatAIController.h"
#include "AI/CatTrajectoryService.h"
#include "Data/CatDifficultyProfile.h"
#include "Core/Catty8GameInstance.h"
#include "Billiard/BilliardBall.h"
#include "Billiard/CueStick.h"
#include "Components/StateTreeComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Engine/GameInstance.h"
#include "EngineUtils.h"
#include "Catty8PoolBilliard.h"

ACatAIController::ACatAIController()
{
	PrimaryActorTick.bCanEverTick = true;
	StateTreeComp = CreateDefaultSubobject<UStateTreeComponent>(TEXT("StateTreeComp"));
	Perception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("Perception"));
}

void ACatAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	APawn* OwnedPawn = GetPawn();
	if (!OwnedPawn) { return; }

	UWorld* W = GetWorld();
	if (!W) { return; }
	const double Now = W->GetTimeSeconds();

	if (WanderCentre.IsZero()) { WanderCentre = OwnedPawn->GetActorLocation(); }

	// Read current difficulty from game instance so behaviour scales without restart.
	ECatDifficulty Difficulty = ECatDifficulty::Normal;
	if (UCatty8GameInstance* GI = GetGameInstance<UCatty8GameInstance>())
	{
		Difficulty = GI->GetSelectedDifficulty();
	}

	// ---- Tier-specific target acquisition ----
	FVector ChaseTarget = FVector::ZeroVector;
	bool bHasChaseTarget = false;

	switch (Difficulty)
	{
		case ECatDifficulty::VeryEasy:
		case ECatDifficulty::Easy:
			// Sleepy / Curious — pure wander, ignore the table.
			break;

		case ECatDifficulty::Normal:
		{
			// Mischievous — chase the nearest moving ball.
			float ClosestDistSq = 400.f * 400.f;
			for (TActorIterator<ABilliardBall> It(W); It; ++It)
			{
				ABilliardBall* Ball = *It;
				if (!Ball) { continue; }
				UPrimitiveComponent* Prim = Ball->GetBallPrimitive();
				if (!Prim || !Prim->IsAnyRigidBodyAwake()) { continue; }

				const float D = FVector::DistSquared(Ball->GetActorLocation(), OwnedPawn->GetActorLocation());
				if (D < ClosestDistSq)
				{
					ClosestDistSq = D;
					ChaseTarget = Ball->GetActorLocation();
					bHasChaseTarget = true;
				}
			}
			break;
		}

		case ECatDifficulty::Hard:
		{
			// Tactical — position at the predicted trajectory intercept while player aims.
			for (TActorIterator<ACueStick> It(W); It; ++It)
			{
				ACueStick* Stick = *It;
				if (!Stick) { continue; }
				if (Stick->GetPower() > 0.05f)
				{
					ChaseTarget = Stick->GetActorLocation() + Stick->GetAimDirection() * 80.f;
					bHasChaseTarget = true;
				}
				break;
			}
			break;
		}

		case ECatDifficulty::VeryHard:
		{
			// CHAOS — pretend to wander, but as soon as the cue's power crosses 0.5, lunge at the cue ball.
			ACueStick* Stick = nullptr;
			for (TActorIterator<ACueStick> It(W); It; ++It) { Stick = *It; break; }
			if (Stick && Stick->GetPower() > 0.5f)
			{
				// Find the cue ball.
				for (TActorIterator<ABilliardBall> It(W); It; ++It)
				{
					ABilliardBall* Ball = *It;
					if (Ball && Ball->IsCueBall())
					{
						ChaseTarget = Ball->GetActorLocation();
						bHasChaseTarget = true;
					}
					break;
				}
			}
			break;
		}
		default: break;
	}

	// ---- Steering ----
	if (bHasChaseTarget)
	{
		// Override the wander pick — go to the chase target now.
		CurrentWanderTarget = ChaseTarget;
		NextWanderTime = Now + 0.5f;
	}
	else if (Now >= NextWanderTime || CurrentWanderTarget.IsZero())
	{
		const FVector2D Offset = FMath::RandPointInCircle(WanderRadius);
		CurrentWanderTarget = WanderCentre + FVector(Offset.X, Offset.Y, 0.f);
		NextWanderTime = Now + FMath::FRandRange(MinWanderInterval, MaxWanderInterval);
	}

	const FVector ToTarget = (CurrentWanderTarget - OwnedPawn->GetActorLocation());
	const float Dist2D = ToTarget.Size2D();
	if (Dist2D > 5.f)
	{
		const FVector Dir = ToTarget.GetSafeNormal2D();
		// Tier 4-5 cats move faster than sleepy ones.
		const float SpeedScale = (Difficulty == ECatDifficulty::VeryHard) ? 1.4f
			: (Difficulty == ECatDifficulty::Hard) ? 1.15f
			: (Difficulty == ECatDifficulty::Normal) ? 0.95f
			: 0.7f;
		OwnedPawn->AddMovementInput(Dir, SpeedScale);
		const FRotator NewRot = Dir.Rotation();
		OwnedPawn->SetActorRotation(FRotator(0.f, NewRot.Yaw, 0.f));
	}
}

void ACatAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	BindTrajectoryService();

	if (StateTreeComp)
	{
		StateTreeComp->StartLogic();
	}
}

void ACatAIController::OnUnPossess()
{
	if (StateTreeComp)
	{
		StateTreeComp->StopLogic(TEXT("Cat unpossessed"));
	}
	UnbindTrajectoryService();
	Super::OnUnPossess();
}

void ACatAIController::SetDifficultyProfile(UCatDifficultyProfile* InProfile)
{
	DifficultyProfile = InProfile;
	// TODO: hot-swap the StateTreeComp's asset from DifficultyProfile->StateTreeAsset
	// once the loaded UStateTree pointer is resolved.
}

void ACatAIController::HandleTrajectoryChanged(const FCatPredictedPath& Path)
{
	CachedPath = Path;
	// State Tree evaluators / tasks should read CachedPath via a property accessor when needed.
}

void ACatAIController::BindTrajectoryService()
{
	UGameInstance* GI = GetGameInstance();
	if (!GI) { return; }
	UCatTrajectoryService* Service = GI->GetSubsystem<UCatTrajectoryService>();
	if (!Service) { return; }
	Service->OnTrajectoryChanged.AddDynamic(this, &ACatAIController::HandleTrajectoryChanged);
}

void ACatAIController::UnbindTrajectoryService()
{
	UGameInstance* GI = GetGameInstance();
	if (!GI) { return; }
	UCatTrajectoryService* Service = GI->GetSubsystem<UCatTrajectoryService>();
	if (!Service) { return; }
	Service->OnTrajectoryChanged.RemoveDynamic(this, &ACatAIController::HandleTrajectoryChanged);
}

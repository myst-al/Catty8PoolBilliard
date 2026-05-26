# Catty8 Pool Billiard — Architecture

**Engine:** Unreal Engine 5.7
**Module:** `Catty8PoolBilliard` (primary game module, type `Runtime`)
**Date:** 2026-05-16

## 0. Conventions

- **C++ for systems**, Blueprints for tuning, animations, VFX, level scripts, and one-off level state.
- All gameplay state lives in C++. Designer-facing knobs are `UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="...")` or live on Primary Data Assets.
- Enhanced Input only — no legacy `BindAction(FName)`.
- GameplayStateTree for cat AI brains. Behavior Tree is not used.
- Async physics tick with sub-stepping enabled.
- Log categories: `LogCatty8` (game-wide), `LogCatty8Physics`, `LogCatty8AI`, `LogCatty8Pet`.

## 1. Module layout

```
Source/
  Catty8PoolBilliard/
    Catty8PoolBilliard.Build.cs
    Catty8PoolBilliard.h           (module header, log category decl)
    Catty8PoolBilliard.cpp         (module impl, IMPLEMENT_PRIMARY_GAME_MODULE)
    Public/
      Core/
        Catty8GameMode.h
        Catty8GameState.h
        Catty8PlayerController.h
        Catty8PlayerPawn.h           (third-person character with cue)
        Catty8WorldSettings.h        (optional, for per-level tuning)
      Billiard/
        BilliardBall.h
        BilliardTable.h
        BilliardPocket.h
        CueStick.h
        BilliardPhysicsLibrary.h     (UBlueprintFunctionLibrary)
        PoolGameTypes.h              (USTRUCTs/UENUMs)
      AI/
        CatPawn.h
        CatAIController.h
        CatStateTreeSchema.h         (optional GST schema)
        CatTrajectoryService.h       (UGameInstanceSubsystem)
        CatTypes.h                   (ECatState, ECatDifficulty, ECatSize, profiles)
        Tasks/
          CatStateTreeTask_Wander.h
          CatStateTreeTask_MoveToIntercept.h
          CatStateTreeTask_PawSwat.h
          CatStateTreeTask_FakeCalm.h
      Pet/
        PettingComponent.h           (lives on player)
        CatCalmComponent.h           (lives on cat)
        Pettable.h                   (IPettable interface)
      Data/
        CatSizeProfile.h             (UPrimaryDataAsset)
        CatDifficultyProfile.h       (UPrimaryDataAsset)
        TablePhysicsProfile.h        (UPrimaryDataAsset)
    Private/
      ... (mirror of Public/, .cpp files)
  Catty8PoolBilliard.Target.cs
  Catty8PoolBilliardEditor.Target.cs
```

## 2. Class graph (Phase 1: Billiard core)

```
AGameModeBase
   └── ACatty8GameMode (sets default pawn = APoolPlayerPawn, controller = ACatty8PlayerController)

AGameStateBase
   └── ACatty8GameState
         - BallsInMotion: int32        (replicated, incremented on wake, decremented on sleep)
         - bShotInProgress: bool       (replicated, server-authoritative)
         - CurrentPlayerIndex: int32
         - OnShotComplete: dynamic multicast delegate (broadcast when BallsInMotion hits 0)

APlayerController
   └── ACatty8PlayerController
         - Owns input mappings, dispatches aim/power input to PossessedPawn

ACharacter (or APawn)
   └── ACatty8PlayerPawn  [third-person rig, hosts cue]
         - CueStick: ACueStick* (spawned attached)
         - PettingComponent: UPettingComponent*

AActor
   └── ACueStick
         - SkeletalMeshComp / StaticMeshComp
         - AimYaw, AimPitch, Power [0..1]
         - FireShot() -> applies impulse to cue ball

AActor
   └── ABilliardBall (one per ball, with TableIndex 0..15 — 0 = cue)
         - BallMesh: UStaticMeshComponent* (sphere, simulating physics)
         - BallIndex: uint8
         - bIsCue: bool
         - OnPocketed: delegate
         - WakeSleep handlers update GameState BallsInMotion

AActor
   └── ABilliardTable
         - PlayfieldMesh: UStaticMeshComponent* (the felt)
         - Cushions: TArray<UStaticMeshComponent*>
         - Pockets: TArray<UChildActorComponent*>  (each is ABilliardPocket)
         - SpawnAnchors: TArray<USceneComponent*> for ball break setup

AActor
   └── ABilliardPocket
         - DetectionVolume: USphereComponent (overlap)
         - On overlap: validates "ball is moving into pocket", calls ball->Pocket()
```

## 3. Class graph (Phase 2: Cat AI scaffolding)

```
APawn (NOT ACharacter — cats use UFloatingPawnMovement for tabletop steering)
   └── ACatPawn
         - CapsuleComp: UCapsuleComponent (root, for navigation/collision-with-balls)
         - SkeletalMeshComp: USkeletalMeshComponent
         - PhysAnim: UPhysicalAnimationComponent (LOD-gated, see brief #8)
         - Movement: UFloatingPawnMovement
         - Calm: UCatCalmComponent
         - SizeProfile: UCatSizeProfile* (set on spawn; drives mass, damping, anim set)
         - Implements: IPettable

AAIController
   └── ACatAIController
         - StateTreeComp: UStateTreeComponent
         - Perception: UAIPerceptionComponent (sight + custom "ball motion" sense)
         - Difficulty: UCatDifficultyProfile* (drives perception radius, anticipation, deception)
         - Bound to cat trajectory subsystem for predictive aim reads

UGameInstanceSubsystem
   └── UCatTrajectoryService
         - LastPredictedPath: TArray<FVector>
         - OnTrajectoryChanged: multicast delegate
         - Recomputes only on player aim/power deltas (not every tick)

UActorComponent
   └── UCatCalmComponent  (on every ACatPawn)
         - CalmMeter: float [0..100] (replicated, RepNotify)
         - OverPetTimer: FTimerHandle
         - DecayRate, ShotPenalty pulled from owner's CatDifficultyProfile
         - Public API: AddCalm(float), ApplyShotPenalty(), TickDecay()

UActorComponent
   └── UPettingComponent  (on APlayerPawn)
         - CurrentTarget: TWeakObjectPtr<ACatPawn>
         - bIsPetting: bool
         - On Input "Pet" pressed: trace forward, find nearest IPettable in range
         - Tick: while held, calls Calm->AddCalm(DeltaTime * Multiplier)

UInterface
   └── IPettable
         - virtual bool CanBePetBy(APawn*) const = 0;
         - virtual void OnPetTick(float DeltaTime, APawn* Petter) = 0;
         - virtual void OnPetEnd(APawn* Petter) = 0;

UPrimaryDataAsset
   ├── UCatSizeProfile
   │     - SizeEnum: ECatSize
   │     - MassScale: float
   │     - LinearDamping: float
   │     - AngularDamping: float
   │     - PhysicalMaterial: TSoftObjectPtr<UPhysicalMaterial>
   │     - SkeletalMesh: TSoftObjectPtr<USkeletalMesh>
   │     - AnimBP: TSoftClassPtr<UAnimInstance>
   │     - bRejectsBallImpulse: bool                  (true for Chonks)
   │     - BallRejectionImpulseMagnitude: float
   │
   ├── UCatDifficultyProfile
   │     - DifficultyEnum: ECatDifficulty
   │     - SightRadius: float
   │     - BallMotionThreshold: float                 (cm/s, when cat first reacts)
   │     - bTracksAimVector: bool                     (Hard+)
   │     - bUsesDeception: bool                       (VeryHard only)
   │     - PettingMultiplier: float                   (CalmMeter +per sec at peak)
   │     - CalmDecayRate: float                       (per sec when not petting)
   │     - ShotCalmPenalty: float                     (% lost on shoot below 75%)
   │     - StateTree: TSoftObjectPtr<UStateTree>      (tier-specific brain swap)
   │
   └── UTablePhysicsProfile
         - BallRestitution, BallFriction
         - CushionRestitution, CushionFriction
         - FeltLinearDamping, FeltAngularDamping
         - SleepLinearThreshold, SleepAngularThreshold
```

## 4. State Tree (cat brain)

The brief's BT collapses into a single GST asset, parameterised per tier:

```
[Root] Selector
  ├── State: Sleep
  │     Enter condition: CalmMeter > 80 && bShotInProgress == false
  │     Task: Anim_Sleep (loops)
  │     Transition: CalmMeter drops below 50 OR shot starts → Wander
  │
  ├── State: FakeCalm     [GUARDED by Difficulty.bUsesDeception]
  │     Enter condition: CalmMeter > 75 && bPlayerIsAiming == false
  │     Task: Anim_Groom (looping)
  │     Transition: bPlayerIsAiming becomes true → SetCalm(0) → Interfere
  │
  ├── State: Anticipate   [GUARDED by Difficulty.bTracksAimVector]
  │     Enter condition: bPlayerIsAiming == true && CalmMeter < 60
  │     Task: MoveToTrajectoryIntercept (reads UCatTrajectoryService)
  │     Transition: aim cleared → Wander
  │
  ├── State: Interfere
  │     Enter condition: bShotInProgress == true
  │     Task: MoveToTargetBall → PawSwat
  │     Transition: ball stops or sleeps → Wander
  │
  └── State: Wander  (fallback)
        Task: PickRandomTablePoint → MoveTo → Idle(Random 1-3s)
```

Difficulty tier maps to which states are *reachable*:

| Tier | Sleep | Wander | Interfere | Anticipate | FakeCalm |
|------|-------|--------|-----------|------------|----------|
| VeryEasy | ✓ | ✓ | reactive only | ✗ | ✗ |
| Easy | ✓ | ✓ | reactive only | ✗ | ✗ |
| Normal | ✓ | ✓ | ✓ (on aim) | ✗ | ✗ |
| Hard | ✓ | ✓ | ✓ | ✓ | ✗ |
| VeryHard | ✓ | ✓ | ✓ | ✓ | ✓ |

State Tree assets ship one-per-tier and are referenced via `UCatDifficultyProfile::StateTree` — same controller code, different brain.

## 5. Data flow: an aimed shot

```
Player presses Aim
   ↓
ACatty8PlayerController (Enhanced Input)
   ↓
APoolPlayerPawn → ACueStick::SetAim(Yaw, Pitch, Power)
   ↓
ACueStick broadcasts OnAimChanged
   ↓
UCatTrajectoryService::Recompute(StartLocation, Direction, Power)
       (uses PredictProjectilePath, reflects off cushions, returns FCatPredictedPath)
   ↓
UCatTrajectoryService::OnTrajectoryChanged.Broadcast(Path)
   ↓
   ┌───────────────────────────────┐
   │ Every ACatAIController         │ ← Subscribed to delegate
   │   - Updates GST parameter      │
   │     "PredictedInterceptPoint"  │
   │   - Re-evaluates state         │
   └───────────────────────────────┘
   ↓
Player releases shoot → ACueStick::FireShot
   ↓
ABilliardBall (cue) receives AddImpulse
   ↓
ACatty8GameState::bShotInProgress = true   (replicated)
   ↓
All balls' physics now active. WakeSleep tracking begins.
   ↓
When all balls Sleep AND no overlap events pending:
   ACatty8GameState::bShotInProgress = false
   OnShotComplete broadcast → next turn
```

## 6. Data flow: petting a cat

```
Player presses Pet (Enhanced Input "IA_Pet")
   ↓
APoolPlayerPawn → UPettingComponent::OnPetPressed()
   ↓
Trace forward, find nearest IPettable within 200cm
   ↓
If found: bIsPetting = true; CurrentTarget = cat; PoolPlayerPawn::SetAimDisabled(true)
   ↓
[Tick while held, on server]
   UPettingComponent::TickComponent
   → CurrentTarget->Calm->AddCalm(DeltaTime * DifficultyProfile->PettingMultiplier)
   → Replicate CalmMeter to all clients via RepNotify
   → UI bound to OnRep_CalmMeter
   ↓
If Calm reaches 100:
   UCatCalmComponent::StartOverPetTimer (3 seconds)
   ↓
If still petting at timer expiry:
   UCatCalmComponent::TriggerAggressive
   → Calm = 30 (NOT 0; see critique #6)
   → OnAggressive multicast → CatPawn plays swipe anim → PettingComponent::ForceRelease
   → Per-cat refusal cooldown 5s

Player releases Pet:
   bIsPetting = false; PoolPlayerPawn::SetAimDisabled(false)
   UCatCalmComponent starts decay timer (DecayRate per second)
```

## 7. Replication and authority

| Class | Authority | Replicates | Notes |
|-------|-----------|------------|-------|
| ACatty8GameMode | Server only | n/a | Not replicated. |
| ACatty8GameState | Server | All players | `BallsInMotion`, `bShotInProgress`. |
| ABilliardBall | Server (physics) | Transform via replicated movement | Use `bReplicateMovement = true` and physics replication. |
| ACueStick | Server | All players | Aim/power replicated for spectator. |
| ACatPawn | Server (AI tick) | All players | `bReplicateMovement = true`, anim states via Anim BP. |
| ACatAIController | Server only | n/a | No client copy. |
| UCatCalmComponent | Server | All players (RepNotify) | UI bound to `OnRep_CalmMeter`. |
| UPettingComponent | Owning client + server | Owner only | Input on client, gameplay effect on server. |

## 8. Performance budgets (target)

These are guardrails for the implementation — exceed them and revisit.

| System | Budget @60Hz | Notes |
|--------|--------------|-------|
| Physics (16 balls + cushions) | 1.5 ms | Async tick, 4 substeps max. |
| Cat AI total (4 cats) | 1.0 ms | GST tick + perception. |
| Trajectory prediction | 0.3 ms | Event-driven, not per-frame. |
| Cat PhysAnim | 0.6 ms | LOD: 1 active at a time. |
| Pet system | 0.05 ms | Trivial; mostly state. |
| **Game thread total (gameplay)** | **~3.5 ms** | Leaves headroom for rendering. |

## 9. Verification plan

- **Phase 1 done when:** a cue ball can be struck, balls collide realistically, pockets register, and `OnShotComplete` fires reliably across 20 consecutive shots with no stuck-rolling false-positives.
- **Phase 2 done when:** one wandering cat spawns on the table, paths around it, and the cat's GST debugger shows clean state transitions through Wander/Sleep/Interfere as a ball moves nearby. No PhysAnim ragdoll yet — those land in Phase 3.
- **Phase 3 done when:** trajectory subsystem ticks ≤1× per aim change, four cats subscribe without measurable additional cost, and a Hard-tier cat reliably positions itself in the predicted ball path.
- **Phase 4 done when:** the petting loop is a complete risk/reward circle — pet → calm → shoot penalty avoided → over-pet → swipe — all with UI feedback and no NaN/edge cases at meter boundaries.
- **Phase 5 done when:** profile data assets are authored for all 4 sizes × 5 difficulties (20 cat configurations) and balance-test reports show monotonically harder difficulty curves.

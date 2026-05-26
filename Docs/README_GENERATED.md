# Catty8 Pool Billiard — Generated Scaffolding

This sitting produced four things at `D:\Project\Game\Catty8PoolBilliard\`:

1. **Docs** — design critique, architecture document, this README.
2. **`.uproject` update** — `Modules` array added, `EnhancedInput` and `AIModule` plugins explicitly enabled.
3. **Source module** — primary `Catty8PoolBilliard` game module with Phase 1 (billiard core) C++ in place and Phase 2 (cat AI) scaffolded.
4. **No content** — `.uasset` files (StateTree assets, Data Assets, Blueprint subclasses) are *not* generated; those need to be authored in the editor against the C++ classes below.

## Directory tree (new files)

```
Catty8PoolBilliard/
├── Catty8PoolBilliard.uproject      (updated: Modules + plugin entries)
├── Docs/
│   ├── DESIGN_CRITIQUE.md
│   ├── ARCHITECTURE.md
│   └── README_GENERATED.md          (this file)
└── Source/
    ├── Catty8PoolBilliard.Target.cs
    ├── Catty8PoolBilliardEditor.Target.cs
    └── Catty8PoolBilliard/
        ├── Catty8PoolBilliard.Build.cs
        ├── Catty8PoolBilliard.h
        ├── Catty8PoolBilliard.cpp
        ├── Public/
        │   ├── AI/
        │   │   ├── CatAIController.h
        │   │   ├── CatPawn.h
        │   │   ├── CatTrajectoryService.h
        │   │   ├── CatTypes.h
        │   │   └── Tasks/CatStateTreeTask_Wander.h
        │   ├── Billiard/
        │   │   ├── BilliardBall.h
        │   │   ├── BilliardPhysicsLibrary.h
        │   │   ├── BilliardPocket.h
        │   │   ├── BilliardTable.h
        │   │   ├── CueStick.h
        │   │   └── PoolGameTypes.h
        │   ├── Core/
        │   │   ├── Catty8GameMode.h
        │   │   ├── Catty8GameState.h
        │   │   ├── Catty8PlayerController.h
        │   │   └── Catty8PlayerPawn.h
        │   ├── Data/
        │   │   ├── CatDifficultyProfile.h
        │   │   └── CatSizeProfile.h
        │   └── Pet/
        │       ├── CatCalmComponent.h
        │       ├── Pettable.h
        │       └── PettingComponent.h
        └── Private/
            ├── AI/
            │   ├── CatAIController.cpp
            │   ├── CatPawn.cpp
            │   ├── CatTrajectoryService.cpp
            │   └── Tasks/CatStateTreeTask_Wander.cpp
            ├── Billiard/
            │   ├── BilliardBall.cpp
            │   ├── BilliardPhysicsLibrary.cpp
            │   ├── BilliardPocket.cpp
            │   ├── BilliardTable.cpp
            │   └── CueStick.cpp
            ├── Core/
            │   ├── Catty8GameMode.cpp
            │   ├── Catty8GameState.cpp
            │   ├── Catty8PlayerController.cpp
            │   └── Catty8PlayerPawn.cpp
            └── Pet/
                ├── CatCalmComponent.cpp
                └── PettingComponent.cpp
```

## Maturity of each class

| Class | Status | Notes |
|-------|--------|-------|
| Module + Log categories | ✅ Complete | Builds and registers. |
| `ABilliardBall` | ✅ Complete | Physics defaults, CCD, sleep/wake hooks, replicated movement. |
| `ABilliardPocket` | ✅ Complete | Ingress-velocity check rejects rim grazes. |
| `ABilliardTable` | 🟡 Functional skeleton | Anchors and pocket-caching done; mesh/visuals are BP work. |
| `ACueStick` | ✅ Complete | Aim broadcast + clamped impulse. |
| `UBilliardPhysicsLibrary` | ✅ Complete | Cue path prediction with N cushion reflections. |
| `ACatty8GameMode` | 🟡 Functional skeleton | Racks balls and listens for shot completion. Rule arbitration is TODO. |
| `ACatty8GameState` | ✅ Complete | Replicated balls-in-motion counter and shot lifecycle. |
| `ACatty8PlayerController` | 🟡 Functional skeleton | Loads mapping context; IAs are soft refs to assign in BP. |
| `ACatty8PlayerPawn` | 🟡 Functional skeleton | Enhanced Input wiring done; aim accumulation is TODO. |
| `ACatPawn` | 🟡 Functional skeleton | Components present; size profile application is wired up. |
| `ACatAIController` | 🟡 Stub | StateTreeComp present; hot-swap of asset by difficulty is TODO. |
| `UCatTrajectoryService` | ✅ Complete | Event-driven recompute with delta thresholds. |
| `UCatCalmComponent` | ✅ Complete | Add/decay/over-pet/aggressive lifecycle, replicated. |
| `UPettingComponent` | ✅ Complete | Find nearest pettable + server RPC dispatch. |
| `IPettable` | ✅ Complete | Standard interface with `_Implementation`. |
| `UCatSizeProfile` / `UCatDifficultyProfile` | ✅ Complete | Primary Data Asset; ready to author. |
| `FCatStateTreeTask_Wander` | 🟡 Example task | Demonstrates the GST task pattern; the other tasks (MoveToIntercept, PawSwat, FakeCalm) follow the same shape. |

## Next steps (sequential)

### 1. Regenerate Visual Studio project files

Right-click `Catty8PoolBilliard.uproject` in Explorer → **Generate Visual Studio project files**. The project will switch from Blueprint-only to a C++ project; this is expected.

If `Generate Visual Studio project files` is missing from the context menu, run from a developer command prompt:
```
"C:\Program Files\Epic Games\UE_5.7\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.exe" -projectfiles -project="D:\Project\Game\Catty8PoolBilliard\Catty8PoolBilliard.uproject" -game -engine
```

### 2. Compile

Open `Catty8PoolBilliard.sln` in Visual Studio 2022, set configuration to `Development Editor`, build. Expect a handful of `iwyu` warnings — these are non-blocking.

Common first-build snags:
- `StateTreeModule not found` — verify the `GameplayStateTree` plugin is enabled in the `.uproject`. The scaffolding adds the dependency in `Build.cs`, but the plugin must be enabled (it is, per the .uproject this session updated).
- `EnhancedInput not found` — the `.uproject` now lists it explicitly; if Live Coding misses it, restart the editor.

### 3. Author content assets

Create these in the editor against the C++ classes above:

1. **Input mapping context + actions** (`IA_Aim`, `IA_Power`, `IA_Fire`, `IA_Pet`, `IMC_Default`) and assign them on a BP subclass of `ACatty8PlayerController`.
2. **`BP_BilliardBall`** — subclass of `ABilliardBall`, set the static mesh, set BallIndex 0 for cue.
3. **`BP_BilliardTable`** — subclass of `ABilliardTable`, place the table mesh + cushion meshes, six ChildActorComponents hosting `BP_BilliardPocket`, the cue-ball spawn scene component, and 15 rack-anchor scene components.
4. **`BP_BilliardPocket`** — subclass of `ABilliardPocket`, tune the detection sphere radius to your table scale.
5. **`BP_PoolGameMode`** — subclass of `ACatty8GameMode`, assign the BallClass and CueBallClass soft references.
6. **Cat size profiles** (`PDA_Kitten`, `PDA_YoungCat`, `PDA_AdultCat`, `PDA_Chonk`) as Primary Data Assets of class `UCatSizeProfile`.
7. **Cat difficulty profiles** (`PDA_VeryEasy` ... `PDA_VeryHard`) as Primary Data Assets of class `UCatDifficultyProfile`.
8. **Cat State Trees** (`ST_Cat_VeryEasy` ... `ST_Cat_VeryHard`) using the GST editor. The Wander task is already C++-registered; author the rest as the design solidifies.
9. **`BP_CatPawn`** — subclass of `ACatPawn`, assign default Size + Difficulty profiles for editor preview.

### 4. World / level setup

Add to your map:
- One `ABilliardTable` placed at world origin (or wherever).
- A `RecastNavMesh` actor sized for the room floor only — *not* the tabletop. Set agent radius/height for a cat (~10 cm / ~25 cm) on a custom agent class, leave the default agent for any future humanoid actor.
- `WorldSettings → GameMode Override` to your `BP_PoolGameMode`.

### 5. Project settings

In `Edit → Project Settings`:
- **Physics → Substepping** ON, MaxSubstepDeltaTime 0.0083, MaxSubsteps 6 (or use the new async tick path: see UE 5.7 release notes).
- **Engine - Input** → Default Player Input Class: `EnhancedPlayerInput`. Default Input Component Class: `EnhancedInputComponent`.

## Known TODOs and intentional stubs

These are flagged with `// TODO:` in the source. They are intentional cut-lines for the scaffolding pass; track them as Phase 3+ work.

- `ACatty8PlayerPawn::OnAimInput` — currently treats the input axis as direct Yaw/Pitch. Needs accumulation + clamping against the legal aim cone.
- `ACatty8PlayerPawn::OnPowerInput` — drops Yaw/Pitch to zero when updating power; need to preserve current cue orientation.
- `ACatty8GameMode::HandleShotComplete` — rule arbitration is the stub. Wire foul detection, eight-ball-early-win, scratch handling here.
- `ACatAIController::SetDifficultyProfile` — hot-swap of the State Tree asset from the new profile is left commented. Resolve the soft pointer and call `StateTreeComp->SetStateTreeReference(...)` once your authoring is stable.
- `UBilliardPhysicsLibrary::PredictCueBallPath` — does not model ball-on-ball collisions. Good enough for cat targeting, not for a player-facing aiming aid.
- `ACatPawn::OnPetTick_Implementation` — empty hook for animation triggers when the calm meter ticks up; wire to AnimBP variables when authored.
- Additional StateTree tasks (`MoveToIntercept`, `PawSwat`, `FakeCalm`) are not yet authored. Use `FCatStateTreeTask_Wander` as the template; it shows the InstanceData pattern, the `EnterState`/`Tick` lifecycle, and the AAIController access.

## Open questions from the critique

These are repeated here for visibility — they don't block compilation but shape the next architecture pass:

1. Single-player only, or 1v1 multiplayer on the roadmap?
2. How many cats per match? Fixed by difficulty, or selectable?
3. Camera model: fixed overhead, free orbit, or both with player choice?
4. Is the player a third-person character (per the ThirdPerson template) or a disembodied camera + cue?
5. Should cat "anger" persist across matches (rivalry mechanic) or reset per match?

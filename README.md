# Catty8 Pool Billiard

An Unreal Engine 5.7 game combining authentic 8-ball billiard physics with AI-driven cat chaos. Aim, charge, and shoot — while a tier of cats (Sleepy → Curious → Mischievous → Tactical → CHAOS) does its best to ruin your run.

> Engine: **UE 5.7** · Language: **C++** (systems) + **Blueprint** (tuning) · Target: **Windows 10/11** (DX11/SM5, tuned for low-end AMD/Intel iGPU)

---

## Features

- **Authentic 8-Ball rules** — group assignment (Solids/Stripes), foul detection (scratch, wrong-group-first, jumped-eight-early), real Win/Lose conditions.
- **Cat AI** — 5 difficulty tiers with distinct behaviours: wander, chase moving balls, intercept trajectory, lunge at cue at high power.
- **Drunk mechanic** — bar interactions raise a drunk meter that distorts aim with sine+noise wobble, plus post-process chromatic aberration & vignette.
- **Lobby exploration** — third-person walking in a bar environment with interactable counter, ashtray, jukebox, and pool table approach.
- **Meta progression** — save/load, achievements (9), daily challenges seeded by date, lifetime stats (W/L/streak/best score), cat collection.
- **Time-of-day mood lighting** — Day / Dusk / Night / LateNight directional-light profiles.
- **Photo mode**, **pause menu**, **settings menu** (volume / sensitivity / brightness / dynamic difficulty), **tutorial overlay** on first run.

---

## Project layout

```
Catty8PoolBilliard/
├── Source/Catty8PoolBilliard/   C++ module — gameplay systems
│   ├── Public/Core/             GameMode, GameInstance, AssetConfig
│   ├── Public/Billiard/         Ball, Table, CueStick, Pocket, Physics
│   ├── Public/AI/               CatPawn, AIController, behavior
│   ├── Public/Lobby/            LobbyPawn, Interactables, DrunkComponent
│   ├── Public/UI/               Slate widgets (HUD, menus, popups)
│   ├── Public/Env/              BarRoom, TimeOfDayController
│   └── Public/Pet/              PettingComponent, CatCalmComponent
├── Content/                     UE asset packages (.uasset, .umap)
│   ├── ImportedAssets/          Fab.com asset packs (LFS-tracked)
│   ├── LevelPrototyping/        Engine prototype meshes
│   └── ThirdPerson/             Starter content + main map
├── Config/                      DefaultEngine.ini & friends (tuned for iGPU)
└── Catty8PoolBilliard.uproject
```

---

## Requirements

- **Unreal Engine 5.7** installed
- **Visual Studio 2022** with the "Game development with C++" workload
- **Git** with **Git LFS** extension (see [SETUP_GIT.md](SETUP_GIT.md))
- 30 GB+ free disk (engine + intermediate build output)

---

## Quick start

```bash
git clone https://github.com/<your-username>/Catty8PoolBilliard.git
cd Catty8PoolBilliard
git lfs install
git lfs pull
```

Then right-click `Catty8PoolBilliard.uproject` → **Generate Visual Studio project files**, open the `.sln`, build the `Development Editor` configuration, and launch from VS or by double-clicking the `.uproject`.

For shipping a `.exe`:

```cmd
"<UE5.7>\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun ^
    -project="%CD%\Catty8PoolBilliard.uproject" ^
    -noP4 -platform=Win64 -clientconfig=Development ^
    -cook -allmaps -build -stage -pak -archive ^
    -archivedirectory="%CD%\Shipping"
```

---

## Performance notes

`Config/DefaultEngine.ini` is intentionally tuned for low-end integrated GPUs:

- DX11 / SM5 (not DX12 / SM6)
- Lumen GI off → SSGI
- Reflection method = SSR
- Virtual Shadow Maps off
- Substrate shading off
- Ray Tracing off
- Static lighting allowed

If you have a discrete GPU, flip those flags for better visuals.

---

## Asset attribution

Imported assets under `Content/ImportedAssets/` come from third-party packs (CC0 / Fab.com). See each subfolder for individual attribution where required. **Do not** redistribute the imported assets outside this project without checking source licences.

---

## Contributing

This is a personal project. Branch off `main`, push, open a PR. Style notes:

- Match the surrounding code's conventions (UE coding standard).
- Asset paths go through `Catty8AssetPaths::*` in `Catty8AssetConfig.h`, not hardcoded.
- Game rules logic lives in `Catty8GameMode::EvaluateShot` — don't put rule arbitration anywhere else.

---

## Licence

Code: see `LICENSE` (TBD).
Assets: per-pack licence in `Content/ImportedAssets/<pack>/LICENCE` where applicable.

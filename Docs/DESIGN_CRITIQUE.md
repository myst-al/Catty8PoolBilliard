# Catty8 Pool Billiard — Design Brief Critique

**Author:** Engineering review pass
**Date:** 2026-05-16
**Status:** Pre-implementation review of the v1 technical design brief
**Engine target:** Unreal Engine 5.7

## Summary

The brief lands the high-level pillars — *deterministic physics + readable AI = comedy with mastery* — and the layered Observer / Opportunist / Tactician difficulty curve is genuinely strong. The Calm Meter as a two-sided resource (raise to neutralise, over-raise to backfire) is the kind of one-line risk/reward loop that competitive players will mine for emergent strategy.

That said, several pieces of the technical plan will fight the engine if implemented literally. The biggest landmines are NavMesh on a tabletop, BT services that re-tick trajectory math, and `OnComponentHit` reliability at billiard-ball velocities. None of these are dealbreakers; they just need a different shape than the brief suggests. The notes below are ordered roughly by structural impact (architecture issues first, polish concerns last).

## 1. AI framework: prefer GameplayStateTree over Behavior Tree

The brief is written around `BehaviorTree + Blackboard`, but the `GameplayStateTree` plugin is already enabled in `.uproject`. GST is the better fit for this design for three concrete reasons:

1. **The `FakeCalm` → `Interfere` transition is a stateful deception, not a reactive selection.** A BT re-evaluates the root every tick; preserving "I am pretending to be calm specifically for *this* aim" requires storing it on the blackboard and decorating multiple branches. In GST, this is one parent state with two children and an event-driven transition.
2. **Difficulty tier unlocks** map cleanly to GST's "linked asset" or "conditional sub-tree" model. The brief's "Decorator checks `DifficultyContext`" pattern works in BT but ends up with one giant tree branching by difficulty — GST lets you swap entire sub-state-trees per tier asset, which is what designers actually want at tuning time.
3. **Visual debugging** for "why is this cat doing that?" is markedly better in GST 5.5+; the brief explicitly calls out "readable AI" as a pillar, so the dev tooling matters.

**Recommendation:** Adopt GST as the primary AI brain. Keep the *vocabulary* from the brief (Blackboard parameters become GST parameters; "Service" becomes a GST *task* with a tick or an *evaluator*). Behavior Tree remains a fine fallback if a team member is uncomfortable with GST — but commit to one.

## 2. NavMesh on the tabletop will not work as drawn

> *Generate NavMesh on the table surface and the immediate surrounding room.*

A standard pool table is ~2.84 m × 1.42 m. A `RecastNavMesh` configured for a small cat agent (radius ~10 cm, agent height ~25 cm, cell size ~3 cm) will technically generate, but:

- Cushions are walls from the navmesh's perspective. The cat can only traverse the felt; the lip will be an unwalkable border the agent considers solid.
- Cats jumping *onto* the table from the floor cannot be expressed in pure NavMesh. The brief glosses this as "MoveTo (Center of Table)" — but `UNavigationSystemV1` won't path floor→table without a `UNavLinkProxy`.
- Two disconnected nav surfaces (floor + table top) require either explicit nav links, multiple agent classes, or a custom navigation query filter.
- Recast doesn't handle dynamic obstacles like balls well at this scale. Each ball as a dynamic obstacle = a full re-tile.

**Recommendation:**
- Place `NavLinkProxy` jumps at the four corners of the table for floor↔table transitions, and use a custom `UNavMovementComponent` for the actual lerp/animation through the link.
- For on-table cat motion, prefer a *steering* approach over Recast pathing: the table is convex, there are no obstacles except balls, and the cat almost always wants a straight-line lunge anyway. A `UFloatingPawnMovement` + custom steering component is simpler and cheaper than maintaining a tabletop navmesh.
- For room-floor motion (cats wandering between matches), keep RecastNavMesh as drawn, but generate it on a *separate* agent class so its parameters don't have to compromise for table-scale agents.

## 3. Physics determinism, sub-stepping, and `OnComponentHit`

The brief leans on Chaos for "deterministic physics" but doesn't mention sub-stepping. At default 60 Hz physics tick, a billiard ball moving at 4 m/s travels ~6.6 cm per frame — comparable to the ball's diameter, which is where tunneling, missed hit events, and pocket-edge weirdness emerge.

Three concrete actions:

1. **Enable async physics with sub-stepping** (`bSubstepping=true`, `MaxSubstepDeltaTime=0.0083`, `MaxSubsteps=6`). For competitive consistency, prefer the new async physics tick over the deprecated synchronous PhysX-style substepping.
2. **Enable CCD on all ball primitives.** `bUseCCD=true` on the sphere component, plus a `UPrimitiveComponent::SetGenerateOverlapEvents` audit for pockets.
3. **`OnComponentHit` is not the right event** for "ball hits chonky cat at speed." Hit events are fired *after* the contact is resolved and can miss high-velocity grazes. Bind the cat's chonk-rejection impulse to the *physics contact callback* (`UPrimitiveComponent::OnComponentHit` is fine for VFX/SFX, but read collision impulse from `FHitResult::Component` and read the actual `FHitResult::ImpactNormal`/`Velocity`; for guaranteed coverage, override `NotifyHit` and additionally use `GetWorld()->GetPhysicsScene()->SetContactModification` for the Chonk class).

The brief's "apply impulse on `OnComponentHit`" works fine for the other three cat sizes; it's specifically the Chonk's "ball dead-stops or rebounds aggressively" that needs the contact callback to feel non-buggy.

## 4. Sleep state, settle detection, and "turn ended"

Not in the brief, but critical for billiards: knowing when *all balls are at rest* so the next turn can begin. Naive approach ("wait until velocity < epsilon for X seconds") is fine but needs care:

- Chaos sleep thresholds are configurable per body. Set `SleepLinearThreshold` and `SleepAngularThreshold` per ball's `UBodyInstance` rather than relying on global defaults.
- Track a *global* "balls in motion" counter on the GameState. Increment on `OnComponentWake`, decrement on `OnComponentSleep`. Don't poll velocity.
- Cats moving balls during the rest phase needs explicit handling: should the cat be locked out post-shot, or is "ball still rolling because of a cat" valid? The brief is silent on this. **Recommendation:** lock cats from interacting with stationary balls; they can only interfere during the active shot window. This protects skill expression.

## 5. Networking and authority

The brief mentions "Tick Logic (Server/Authority)" for the petting system but doesn't otherwise address multiplayer. If this is single-player, ignore this section. If 1v1 online is on the roadmap, three issues need decisions *now* because they shape the C++ class layout:

1. **Authoritative physics for balls.** Chaos in MP requires the server to be the simulator and clients to receive replicated transforms (or run client-side prediction). The simpler model: server-only ball simulation, clients see replicated state, no rollback. For an 8-ball-style alternating-turn game this is acceptable; for a faster game you'd need rollback netcode and Chaos isn't there yet.
2. **CalmMeter must be a replicated property** with `Rep_Notify` for UI. The brief implies this ("Server/Authority") but the meter is referenced from the *cat's* AI evaluator, which on a dedicated server runs on the server anyway. Make sure the player's HUD subscribes to the replicated value, not a local one.
3. **Cat AI runs server-side only.** The `ACatAIController` should `bReplicates=false` for its controller logic; only the cat *pawn* replicates location/animation.

**Recommendation:** Even if shipping single-player, design the classes as if networked. Cost is negligible at scaffold time and avoids a painful rewrite if you want spectator mode or async multiplayer.

## 6. Petting system: tighten the failure modes

The mechanic is great. A few sharp edges:

- **"Custom Time Dilation" for the decay** is an unusual choice. `CustomTimeDilation` slows the actor, not a variable. Use a normal `FTimerHandle` or tick on the component.
- **Over-petting penalty resets meter to 0.** Combined with the −25% shoot penalty rule, this risks a state where after every aggressive cat swipe the player has *no* tool to recover. Suggestion: over-pet penalty drops the meter to 30% (not 0) and applies a cooldown where this specific cat refuses petting for ~5 seconds. The meter still decays, but the player has agency.
- **"Disabling player aim" during pet** is a bigger UX commitment than the brief suggests. If a cat is positioned at the trajectory intercept, the player has to commit to (a) pet (b) abandon aim (c) lose tempo. Make sure the design allows for *quick taps* of the pet button (e.g., −2s of pet still gives +CalmMeter) so it's not all-or-nothing.
- **Petting needs a per-cat cooldown / "annoyed" memory.** Otherwise the optimal strategy on hard difficulty is: pet, pet, pet, shoot, repeat. Save the over-pet timestamp on the cat and ramp the multiplier down on subsequent pets within a window.

## 7. Data Tables vs. Primary Data Assets for size/difficulty profiles

The brief uses Data Tables. Data Tables are fine but **Primary Data Assets** are the modern Epic recommendation for this kind of static gameplay tuning data:

- Asset-by-asset references via `TSoftObjectPtr<UCatSizeProfile>`, so per-tier loading is async-friendly.
- Inheritance: `UPDA_KittenProfile : UPDA_BaseCatProfile` lets you tweak one row without copying twenty.
- Diff-friendly in source control vs the binary `.uasset` table.

**Recommendation:** Use `UPrimaryDataAsset` subclasses for cat profiles and difficulty profiles; keep one *master* `UDataTable` only for tiny look-up cases (e.g., per-frame petting multiplier indexed by `ECatDifficulty`).

## 8. Physical Animation cost and Cat LOD

The brief specifies a `UPhysicalAnimationComponent` per cat for ragdoll-on-hit. This is great visually, expensive computationally:

- A single PhysAnim cat with ~12 sim bodies is ~0.4–0.8 ms on a desktop CPU at 60 Hz.
- If the design ends up with 4+ cats around the table at higher difficulty (the brief is silent on cat count per round), you'll pay 2–3 ms just on PhysAnim.

**Recommendation:**
- LOD the simulation: only enable PhysAnim for the *one* cat closest to the active ball. Other cats use plain skeletal animation. Re-enable on demand if a ball heads toward them.
- Pool the cats (`UObjectPool` pattern) — don't spawn/destroy.

## 9. Trajectory prediction: where it lives and how it ticks

The brief says `Service_CalculateTrajectory` runs as a BT service. Two problems:

1. BT services tick on a configurable interval but still fire whether or not the player is aiming. Trajectory math (especially if it includes cushion reflections, ball-on-ball collisions, and post-collision spread) is expensive enough that you don't want it tick-driven.
2. Multiple cats would re-do the same math.

**Recommendation:** Move trajectory prediction onto a `UGameInstanceSubsystem` (one prediction per frame, shared across all cats). Compute on a *change* event: when the player's aim vector changes by more than a threshold, or when shot power changes. Cats subscribe to a delegate that fires when a new prediction lands.

For the prediction itself, the cheap-and-readable approach is `UGameplayStatics::PredictProjectilePath` with the ball as the projectile. For full pool accuracy (including ball-on-ball), you'd need a custom simulation step; the cheap version is good enough for cat AI targeting.

## 10. Cue and aim: Enhanced Input is mandatory for 5.7

The brief mentions a "power meter" but not Enhanced Input. UE 5.7 has soft-deprecated the legacy axis/action binding. The cue system should be built on `UInputAction`/`UInputMappingContext` from day one — no future migration tax. Already implied by your ThirdPerson template (it's Enhanced Input by default) but worth stating explicitly so the C++ controller doesn't accidentally reach for `InputComponent->BindAction(FName, ...)`.

## 11. Smaller notes worth a paragraph each

- **Pocket detection:** prefer `USphereComponent` overlap volumes inset slightly below the table felt, with the ball's collision profile generating overlap events. Use `OnComponentBeginOverlap` and an additional velocity check (ball must be moving *into* the pocket, not just clipping the rim).
- **Camera:** not in the brief at all. Decide early between (a) fixed overhead with optional cinematic zoom on shot, (b) free-orbit during aim. The cat-blocking-shot mechanic is *much* clearer with overhead; orbit hides occlusion as gameplay.
- **Replay/playback:** big viral-clip win and trivially cheap if you record `FTransform` history of all balls + the cue stick into a ring buffer. Add to the roadmap before launch.
- **Save/profile:** which size cats unlock at which level, leaderboard times, etc. — not in scope of brief but the data model is touched by the difficulty profile, so define the seam now.
- **Indonesian localisation:** "Ngelus Kucing" suggests the team values the cultural framing. Plan the localisation key/text namespace early (`NSLOCTEXT("Catty8", "Action_Pet", "Pet the cat")`).

## 12. What the brief gets right (keep these)

- The two-axis difficulty model (perception × deception) gives much more space than a simple "stronger/faster cat" knob. Keep it.
- Calm Meter as a single shared resource between petting and shooting is elegant — it forces a tradeoff per shot.
- The 4-tier mass model with explicit "Chonk = wall" is exactly the kind of readable physical comedy this design needs.
- 8-week MVP roadmap with the billiard core in weeks 1–2 (i.e., shipping a working pool game *before* a single cat) is the right de-risking order.

## 13. Recommended changes to the roadmap

| Phase | Brief's version | Suggested adjustment |
|-------|-----------------|----------------------|
| 1 | Billiard core, weeks 1–2 | Add: sub-stepping config, sleep-detection GameState, replay ring buffer hook. |
| 2 | Cats + NavMesh, weeks 3–4 | Replace tabletop NavMesh with steering; keep floor NavMesh. Add cat pooling. |
| 3 | Interference engine, weeks 5–6 | Centralise trajectory prediction in a GameInstanceSubsystem. |
| 4 | Petting system, week 7 | Add per-cat anger memory + over-pet cooldown. Define disable-aim UX rules. |
| 5 | Difficulty + polish, week 8 | Move profiles to Primary Data Assets. Add Visual Logger snapshots. |

## 14. Open questions for the user

These are not blockers for scaffolding but will shape the v0.2 of the architecture:

1. Single-player only, or 1v1 multiplayer on the roadmap?
2. How many cats per match? Fixed by difficulty, or selectable?
3. Camera model: fixed overhead, free orbit, or both with player choice?
4. Is the player a third-person character (per the template) or a disembodied camera + cue? The brief's "petting IK animation" implies the former.
5. Should the cat's "anger" be persistent across matches (rivalry mechanic) or reset per match?

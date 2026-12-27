

https://github.com/user-attachments/assets/f6d1cf7b-764c-4a87-a084-7c10c2845c55

# PracticeDummy (UE5 C++ Mini-Project)

A small Unreal Engine 5 C++ project I built to practice making a data-driven training dummy with a floating health bar.

The main goal was to keep the logic in C++ and keep the Blueprint EventGraphs empty. Instead of hardcoding HP numbers in code, the dummy reads its stats from a Data Asset so I can change MaxHealth or RegenRate in the editor without recompiling.

![Demo](docs/demo_dummy.gif)

## How the project is set up

The project is split into 4 C++ classes, with thin Blueprints on top just for picking the mesh, laying out the widget, and setting values.

### C++ (`Source/PracticeDummy/`)

- `DataOfDummy` (`UDataAsset`)
  Holds the static stats for a dummy (`MaxHealth` and `RegenRate`). Assets like `DA_Dummy_Tier1` are created from this in the Content Browser. It does not hold any live gameplay state.

- `HealthComponent` (`UActorComponent`)
  Handles the live health math (`CurrentHealth`, `MaxHealth`, `RegenRate`). It has `SetupHealth` to receive numbers from the Data Asset, `ApplyDamage` to subtract and clamp HP, `IsDead`, getters for HP and percent, and timer-based regeneration (`GrantHpRegen`, `ClearHealthRegen`, `RegenHealth` in `TickComponent`). Also has a basic `EHealthStatusEffects` enum as a placeholder for future debuffs.

- `DummyItself` (`AActor`)
  The physical dummy placed in the level. In the constructor it creates `DummyMesh` (`UStaticMeshComponent` as root), `HealthComp` (`UHealthComponent`), and `HealthWidgetComp` (`UWidgetComponent` set to Screen space above the head). On `BeginPlay`, it passes `StatsData` into `HealthComp` and sets up the starting UI. It overrides Unreal's `TakeDamage` to apply damage and refresh the widget.

- `DummyHealthBarWidget` (`UUserWidget`)
  C++ parent class for the floating bar. Uses `BindWidget` for `HealthBar` (`UProgressBar`) and `BindWidgetOptional` for `HealthText` (`350 / 400`) and `DamageText` (`-50`). When damage is dealt, `DamageText` shows up with `HitTestInvisible` (so it does not block clicks) and hides itself after 0.8 seconds using an `FTimerHandle`.

### Blueprints and Editor

- `DA_Dummy_Tier1`: Data Asset holding the dummy's starting MaxHealth (400) and RegenRate.
- `BP_TrainingDummy`: Child Blueprint of `DummyItself` with an empty EventGraph. Used to assign the combined Static Mesh (imported from Tripo), `WBP_DummyHealthBar`, and `DA_Dummy_Tier1`.
- `WBP_DummyHealthBar`: Widget Blueprint inheriting from `DummyHealthBarWidget` with an empty EventGraph. Holds the progress bar and the two text blocks (`DamageText` set to Hidden by default).
- Level Blueprint test: Temporary `F` key wired to Unreal's `Apply Damage` (50 damage) on `BP_TrainingDummy` just to test hits and regen.

## Problems I ran into and fixed

- Header and include mistakes: Put `#include` lines below `DummyItself.generated.h` (Unreal requires `.generated.h` to be the last include), and wrote the wrong path for `WidgetComponent.h` (`Content/` instead of `Components/`).
- Access specifier error: Left `UpdateHealthPercent` outside `public:` in `DummyHealthBarWidget.h`, so `ADummyItself` was not allowed to call it.
- Missing null checks and UI updates: Forgot to check `if (HealthWidget)` after `Cast<UDummyHealthBarWidget>`, and at first forgot to update the widget inside `TakeDamage()` so the bar stayed stuck at 100%.
- Wrong `Apply Damage` node in Blueprint: Accidentally called my own `HealthComp->ApplyDamage` instead of Unreal's global `Apply Damage` node, which skipped `ADummyItself::TakeDamage()` completely and never updated the bar.
- Regen not ticking in the editor: After renaming the component subobject (`HealthComp` to `HP`) and enabling tick later, the existing `BP_TrainingDummy` kept `Start with Tick Enabled` turned off in the Details panel. Checking it back on fixed regen immediately.
- Split 3D mesh import: Importing the Tripo dummy model split it into 7 separate meshes until I deleted them and re-imported with Combine Meshes turned on.

## What I would improve next

- Replace manual UI updates in `DummyItself` (and ticking to refresh the bar during regen) with an `OnHealthChanged` delegate on `HealthComponent`, so the widget listens and updates itself automatically.
- Add a short delay after taking damage before regen starts, instead of starting regen right away on hit.
- Add a real player attack or projectile instead of using a temporary `F` key in the Level Blueprint.

## Notes on my learning

This was one of my first Unreal C++ mini-projects. I used Unreal docs, YouTube, and AI to help understand Unreal-specific syntax (like `TObjectPtr`, `CreateDefaultSubobject`, `BindWidget`, and `TakeDamage` overrides), while I put the files together, wired the Blueprints, and debugged the compile and runtime issues myself.

Parts I still find hard and am actively working on:
- Remembering Unreal syntax I do not use every day (like include paths, header rules, and widget casting).
- Tracing how data moves across multiple files without sketching it out first.
- Writing C++ headers and functions from a blank file without second-guessing access modifiers or parameters.

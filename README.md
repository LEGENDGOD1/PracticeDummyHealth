# PracticeDummyHealth

Working with Blueprint-style pins to connect your code to the Unreal Editor is good and all, but the real thrill comes from having your code run purely on code. As my 2nd Unreal Engine C++ prototype, PracticeDummyHealth allowed me to explore doing exactly that—building a standalone health, damage, and regeneration system driven directly through C++.

## Edge Cases & C++ Lessons Learned

While building the pure C++ health and training dummy foundation, I ran into and resolved several architecture, timing, and syntax edge cases:

- **Pure C++ Damage Pipeline:** Overrode `AActor::TakeDamage` inside `ATrainingDummy` to route incoming hits directly into `UHealthComponent::ApplyDamage`, replacing Blueprint EventGraph wiring with native C++ execution.
- **Atomic Health Clamping & State Queries:** Guarded health updates with `FMath::Clamp` inside `ApplyDamage` so values never drop below zero or exceed max health, paired with `GetHealthPercent` and `IsDead` for clean state checks and UI reads.
- **Regeneration Timer Lifecycle:** Managed timed health recovery using `FTimerHandle` callbacks—activating regeneration via `GrantHpRegen` and clearing it cleanly through `ClearHealthRegen` after the duration ends so active timers never bleed past their window.
- **Const-Correctness & Assignment Fixes:** Caught and resolved C++ syntax and logic bugs—including improper `const` declarations and incorrect variable assignments—ensuring safe state mutation and clean builds.
- **Header Architecture & UHT Hygiene:** Decoupled `UHealthComponent` from `ATrainingDummy` with proper header structure to prevent build errors, using `UPROPERTY` and `UFUNCTION` specifiers strictly to expose required data to the editor.

## Engine & Blueprint Integration

Attached `UHealthComponent` to `ATrainingDummy` alongside a custom 3D dummy mesh, running damage and regeneration execution purely in C++ without Blueprint EventGraph nodes while exposing `GetHealthPercent` and `UPROPERTY` fields cleanly for UI and Data Asset-based tier configuration.

CHECK THE OUTPUT RECORDING:

https://github.com/LEGENDGOD1/PracticeDummy/raw/main/PracticeDummyDemo.mp4

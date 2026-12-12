# Scene 2 close interactions and replacement audio

Implemented December 12, 2026.

## Scene 2 spectator camera

`src/Member4_InteractionsScene2/InteractionSystem.cpp` chooses an angled side view
from the player's current position for Scene 2's four interactions. Camera distance
also accounts for the player's distance from the model. It tries either side and
a higher alternative against Scene 2 collision boxes to avoid furniture blocking
the line of sight. The player is not teleported or turned. The existing camera
transition and previous-view restoration still apply.

Scene 1's camera rules, `Scene1Builder`, `Camera`, `Player`, `Model` and `Mesh` were
not edited for this change.

`tests/member2/checks.cpp` now covers 32 close approaches: eight directions around
each Scene 2 interaction at the nearest collision-free position. At three phases
of each animation it checks that the spectator fits in frame and uses real OpenGL
occlusion queries to verify that the player hides less than 10% of the model's
rendered samples. It also checks that the player's position/yaw are preserved and
that cancellation restores navigation. The existing Scene 1 checks still pass.
This coverage uses a 1280 × 720 viewport.

## Audio

The old eight WAV files were removed and replaced with 19 downloaded/edited CC0
cues: three backgrounds, five navigation/UI/horror cues and eleven object-specific
interaction effects. Sources, licenses, exact edits and preparation instructions
are in `assets/audio/README.md`. Preparation tooling is not needed at runtime.

`src/Audio/AudioManager.cpp` selects a sound by interaction object ID and crossfades
between hall, arcade and horror backgrounds. Music becomes quieter during an
interaction. `src/main.cpp` supplies the active object ID and stops its sound on
animation completion or a Tab scene switch. M continues to mute all channels.

## Verification

- Debug and Release game builds passed.
- Navigation/rendering checks passed: 1,043 checks, including 32 close approaches.
- Player collision CTest passed.
- Audio CTest passed: 102 checks covering all 19 real WAVs, duration matching,
  event selection, cancellation, scene/horror crossfades, mute and mixed output.
- Actual-main startup/rendering/shutdown passed: all 19 clips loaded, 237 draw
  calls, zero OpenGL errors, matching resource creation/deletion counts and no
  GPU deletion after context destruction.
- Audio format, signal levels and loop joins were checked numerically. Final
  speaker/headphone balance remains a listening preference.

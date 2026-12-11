# Sky-drop interaction

Implemented and verified on December 11, 2026. This is one of the seven Scene 1 interactions; the complete set is documented in `docs/scene1-interactions.md`.

## Playing it

Walk toward the sky drop at the back of the room, stand near the front of its platform, face the seat and press **E**. A convenient approach position is approximately `(-0.84, 0, -5.7)`, facing toward negative Z. You do not need to stand inside the platform.

The existing interaction system requires an eye-to-seat distance of at most **3.2 units** and a horizontal viewing angle within **40 degrees**. Its existing vertical-angle sanity check also applies. Being close alone does not activate the ride, and pressing E outside the valid range/angle does not start anything.

## Implementation

- `Scene1Builder.cpp` loads `tower.obj` for the fixed ride and `seat.obj` for the moving seat instead of drawing the combined model. Together they are still one unique imported ride.
- The tower retains the existing position `(-0.65, 0, -8.0)` and uniform scale `0.16`.
- The seat is assembled using the offset recorded in the prepared `parts.json`, multiplied by the ride's scale. Its initial world position is approximately `(-0.84409, 0.46673, -8.28120)`.
- An `Interactable` references the seat object. It selects translation, a three-unit upward movement and a six-second duration, and sets the prompt label to `Ride the Sky Drop`.
- The existing camera switches to `(2.3, 2.5, -1.3)` and looks at `(-0.65, 2.1, -8.0)`. This spectator view includes the player watching in the foreground and the whole ride while the seat travels.
- Only the translation case for the exact object ID `s1_sky_drop_seat` gets the sky-drop timing below. All other objects retain their previous animation timing.

| Time | Seat motion |
| --- | --- |
| 0–3.6 seconds | Smoothly rise from the initial position to three units above it |
| 3.6–4.8 seconds | Wait at the top |
| 4.8–6.0 seconds | Drop smoothly back to the initial position, three times faster than the rise |

Timing is calculated from elapsed seconds divided by the configured duration. Simple `if`/`else` branches select the phase; the existing smoothstep helper eases each motion's start and finish.

The movement is applied to `interactionOffset.position`, so the original `baseTransform` remains unchanged. This offset is already in world units; it is not multiplied by the model scale again.

The existing application pauses player movement while interaction focus is active and prevents view buttons from replacing the focus camera. Repeated E presses cannot restart the active ride. The player remains visible during interaction focus, including interactions activated from first-person navigation. The side-offset camera frames the player at the front approach without covering the moving seat. The player stays at the position and facing direction used to trigger the interaction.

At completion, the existing reset clears the interaction offset and returns the camera to its previous mode. Cancelling, including the existing Tab scene-switch path, uses the same reset. The tower and seat both have horror motion disabled, so unrelated horror transforms do not pull them apart; the scene's other horror behavior remains available.

## Ownership and integration

InteractionSystem remains Member 4's module; Camera, Player and UI remain Member 2's modules. The feature reuses their current interfaces and the existing `Interactable` contract, including `targetOffset` and `promptLabel`. No shared struct or camera implementation was changed. The only interaction-engine change is the seat-specific translation phase selection.

## Verification

- Debug game build passed.
- Actual distance/angle gates rejected far-away, facing-away and 41-degree attempts; 39-degree aim and just-inside-distance attempts were accepted.
- Proximity without activation left the seat stationary; repeated activation during a ride did not restart it.
- Rise, hold, faster drop, exact reset and camera restoration passed, including normal first-person completion and cancellation from all five normal view modes.
- Frame-stepped runs at 30, 60 and 144 FPS completed with the same travel and duration, without overshoot.
- The fixed tower stayed still; horror mode did not offset the tower or seat independently.
- The prepared parts rendered all **18,522 original triangles**. Their rest image matched the original combined model with 0% of pixels exceeding a summed RGB difference of 30.
- Focus-camera framing and actual start/top/descent views were inspected. All ride and front-approach player bounding corners fit the same camera, and the player remains visible in these focus views. The current player is the existing red placeholder model.
- Other translation interactions retained their existing timing in a regression check.
- Full-application rendering and cleanup passed with no OpenGL errors: 908 buffers, 454 VAOs, 212 textures and one shader program were released before context destruction.

Verification helpers and logs are in the ignored local `build/core-verification` folder. Current pictures are `sky-drop-start.png`, `sky-drop-top.png` and `sky-drop-descending.png`.

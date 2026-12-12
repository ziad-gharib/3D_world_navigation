# Member 2: player, camera and on-screen UI

## Files and ownership

Implementation is in `src/Member2_NavigationUI/`: `Player`, `Camera`,
`InputManager` and `UIManager` (headers and sources). `src/main.cpp` contains
only the required integration: character loading, camera updates and scene
reset, UI updates, and camera-controlled visibility in both rendering passes.
The original navigation/UI implementation left other modules unchanged. The December 12 collision extension adds footprint functions to Scene1Builder and Scene2Builder; shared contracts and lighting shaders remain unchanged. See `docs/player-collisions.md`.
The new player assets are in `assets/models/player/simple_visitor/`; the original
hoodie-boy asset remains untouched.

## Controls

| Input | Action |
| --- | --- |
| W / S | Move forward / backward on the floor |
| A / D | Strafe left / right |
| Arrow keys | Turn left/right and look up/down |
| 1 or Top button | Whole-room top view |
| 2 or Front button | Whole-room front view |
| 3 or Side button | Whole-room side view |
| 4 or Perspective button | Return to the last perspective view; subsequent presses toggle first/third person |
| E | Existing Member 4 interaction, when close enough and facing the object |
| Tab | Existing scene switch; cancels interaction and resets camera at the new spawn |

All four buttons support left-click, show the active view, and are unavailable
during interaction focus. They wrap to two rows on narrow windows. Mouse
coordinates are converted from window to framebuffer coordinates for DPI scaling.
An interaction hint appears when Member 4 reports a valid target.

## Lab techniques used

- **Lab 4 code, `Lab4Camera.cpp`:** yaw/pitch to forward vector, normalized cross
  product for strafing, time-based keyboard movement and arrow turning,
  `glm::lookAt`, perspective/orthographic matrices, and position/color VAO/VBO
  setup. Existing movement using these techniques was retained.
- **Lab 4 template and manual:** load an external model through the existing
  Assimp wrapper, then apply translation, rotation and scale before drawing.
  The simple visitor's OBJ parts and opaque texture replace the placeholder cube.
- **Lab 5 template, `camera.h`:** encapsulated camera state, normalized direction
  vectors and pitch limits. The correct animated camera position still reaches
  Member 3's `uViewPos` lighting uniform each frame.
- **UI extension:** a separate unlit OpenGL 3.3 shader and orthographic pixel-space
  quads, including a small project-authored bitmap alphabet. No UI dependency.
- **Camera extension beyond the labs:** smoothstep position interpolation and
  quaternion orientation interpolation over 0.45 seconds, to avoid flipping
  when blending to/from a top view with a different up direction.

## Behavior and integration

The character is an original, simple visitor approximately 1.82 units tall, with
a teal top, dark trousers, sneakers and a face. Seven closed, rounded OBJ parts
use an opaque texture atlas. A 0.45-unit boundary radius includes its shoulders
and moving limbs. First-person hides the character; third-person, overview, and
interaction views render it.

Walking uses shoulder/elbow and hip/knee transforms, alternating foot lifts,
counter-swinging arms and a small body bob. Phase follows actual distance moved
after clamping, so holding a key against a boundary does not walk in place.
Exponential blending eases into movement and settles to rest when stopping or
entering an interaction. Forward, backward, diagonal and sideways movement are
supported. A two-segment geometric leg solver keeps the joints connected and
feet above the floor. Scene changes reset the gait. This uses rigid model parts,
not a skeletal-animation library. The first-person camera does not inherit body
bob, so navigation remains steady.

`tools/build_simple_player.py` reproduces the character assets using Python and
Pillow; neither is needed to run the game.

Overview distances fit the corners of the room envelope, including its height,
using both horizontal and vertical field of view. The current scenes fit the
7-unit height envelope. If a future scene adds taller props, update that envelope.
The indoor room uses a view-only cutaway for overview cameras: walls, windows,
daylight backdrops, ceiling and ceiling lights are skipped while its contents
remain visible. Navigation restores the full room. Scene objects are never mutated.

The third-person camera follows the player and stays within scene bounds and
above the floor. Collision avoidance against individual props is not implemented.
Player movement remains available in all five normal views. Player movement now collides with the solid models in both scenes, using simple boxes and X/Z sliding. The third-person camera itself still has no individual-prop avoidance.

Member 4's `enterFocusMode` / `exitFocusMode` signatures remain unchanged. Each
focus request saves the previous mode and smoothly transitions to the supplied
pose. Completion or cancellation restores that mode. View buttons cannot replace
an active focus camera. Member 3's shake offset is added after interpolation, so
it does not accumulate. Tab discards the previous scene's pending transition.

## Build and test on this PC

Run from the project root in PowerShell:

```powershell
cmake -S . -B build/cmake -G "Visual Studio 17 2022" -A x64 -DWORLDNAV_USE_ASSIMP=ON
cmake --build build/cmake --config Debug
.\build\cmake\Debug\WorldNav3D.exe
```

The existing VS Code task file points to a different machine's Visual Studio
installation; the commands above use this PC's Visual Studio 2022 toolchain.

Native regression checks use the actual OpenGL renderer, player model, two
scene builders, lighting shader and interaction system in a hidden window:

```powershell
cmake -S tests/member2 -B build/member2-tests -G "Visual Studio 17 2022" -A x64
cmake --build build/member2-tests --config Debug --target Member2Checks
ctest --test-dir build/member2-tests -C Debug --output-on-failure
```

The suite checks movement and turning at 30/60/144 FPS, diagonal speed,
all four boundaries, movement lock, camera transitions and restoration,
overview framing at wide/square/portrait aspect ratios, mouse/keyboard UI,
focus protection, scene reset, shake integration, OpenGL state restoration,
and real interaction completion/cancellation in both scenes.
Render captures are written to the ignored `build/member2-review/` directory.

For a manual check, visit both rooms; test all four buttons by keyboard and
mouse; walk and turn in each view; approach a ride and press E; let it finish;
then repeat and press Tab midway. Resize the window to check UI alignment.
Toggle H to confirm horror shake still works.

## December 12 acceptance fixes

Overview cutaways now use the current family-hall IDs, hiding the walls, wall panels, columns/beams, ceiling lights, arcade surround and door in Top/Front/Side views. Normal navigation restores the full hall. The sky-drop test positions match the current layout. The actual suite now checks current architecture visibility and all 11 interaction assemblies at three animation phases, including the claw machine at full lift, plus the watching visitor at the seven documented hall approaches and the popcorn alternate camera. All 628 checks pass.

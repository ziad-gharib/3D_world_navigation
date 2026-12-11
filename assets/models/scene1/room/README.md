Current Scene 1 is the [family entertainment hall](../family_hall/README.md), using the approved December 11 concept. The older room notes below describe the previous layout. Current placements are in `layout.json`.

# Imported room assets

Scene 1 uses the user-provided door and window assets in `src/Member1_Core/Scene1Builder.cpp`, together with the eight amusement models and the requested modern fence. The earlier cube-built windows/door, generated Scene 2 sign and textured-cube helper remain removed. The wood floor, blue walls and ivory ceiling remain.

## Models and placement

| Scene object ID | Model file | Position | Y rotation | Uniform scale |
| --- | --- | --- | ---: | ---: |
| `s1_window_left` | `assets/models/scene1/window/prepared/window_1.obj` | `(-8.73, 1.8, -2)` | 90 degrees | 2.0 |
| `s1_window_right` | `assets/models/scene1/window/prepared/window_2.obj` | `(8.73, 1.8, -2)` | -90 degrees | 2.0 |
| `s1_scene2_door` | `assets/models/scene1/door/door.obj` | `(1.5, 0, -8.96)` | 0 degrees | 1.6 |

The door is 10,364 triangles across two meshes, with separate body and leaf source objects and two supplied diffuse JPGs. Its placed dimensions are approximately 1.610 wide, 3.317 high and 0.319 deep. The back wall is split around an opening from `X = 0.7` to `2.3`, below `Y = 3.3`, fitted under the imported frame.

The window FBX contains two variants, each 1,815 triangles across six material meshes. Both are used: the second has a raised sash in its supplied static pose. Each is approximately 3.254 wide and 2.880 high after placement. They sit against the side walls; no outdoor scene or window-wall openings are added.

## Amusement layout

The reference arrangement is adapted to the agreed models: sky drop, flying swings and bumper cars replace the earlier reference's balloon stand, carousel and teacups. This step changes placement and scale; original material colors remain for later palette matching.

| Model | Position | Uniform scale | Placed height |
| --- | --- | ---: | ---: |
| Ferris wheel — back-left | `(-5.25, 0, -5.8)` | 0.12 | 5.37 |
| Sky drop — back, left of the door | `(-0.65, 0, -6.3)` | 0.16 | 4.88 |
| Flying swings — back-right | `(5.25, 0, -5.75)` | 0.28 | 4.64 |
| Bumper cars — middle-right | `(5.1, 0, 0)` | 0.17 | 2.69 |
| Popcorn cart — middle-left | `(-5.8, 0, 0.8)` | 1.2 | 2.54 |
| Cotton candy — front-left | `(-2.8, 0, 2.1)` | 0.38 | 2.21 |
| Entrance arch — front-center | `(0, 0, 6.4)` | 0.5 | 3.48 |
| Ticket booth — front-right | `(4.8, 0.19, 4.8)` | 0.01 | 3.16 |

Cotton candy is rotated -90 degrees about Y to face into the entrance view. Other amusement models use zero rotation. The ticket booth's Y offset compensates for its original source origin; its base is about 0.008 units above the floor. All model IDs, source paths, transforms and measured world bounds are in `layout.json`.

The requested [modern fence](../modern_fence/README.md) surrounds the sides/front with slim navy rails, timber slats and brass accents. It is a project-authored OBJ, separate from the eight amusement models. The central entrance and the back route to Scene 2 stay open.

The existing player bounds remain `[-8, 8]` along X and Z, and the starting position remains `(0, 0, 5)` facing toward the back. These were verified against the placed models. A one-metre-wide sampled route runs from the front gateway through `(0, 5)`, `(0, 0)`, `(1.6, -3)` and `(1.6, -7.75)` to the Scene 2 approach at `(1.5, -8)` in X/Z coordinates.

## Window preparation

The original `window/source/window_Wooden.fbx` contains no diffuse texture references. Prepared OBJ/MTL exports bind the supplied `window/textures/BaseColor.png` to the wood and preserve the source glass diffuse color in `prepared/glass_color.png`. No replacement window geometry was generated.

Source node transforms are baked, coordinates are converted from centimeters to meters, and each variant is centered at its base. All source triangles and UVs are retained, with normals transformed and normalized. The original FBX and its images are unchanged. Details and hashes are in `window/prepared/preparation.json`.

The FBX contains an animation, which remains in the original source. The current Model importer renders static poses; window animation and actual glass transparency are not implemented.

## Team handoff

- Member 4 can identify the Scene 2 door by `s1_scene2_door`, with a suggested approach position `(1.5, 0, -7.5)`. The scene currently draws the complete door as a static model. Its `door_body` and `door_leaf` source objects are available for a future hinge/transition implementation.
- No door interaction or automatic scene transition is added. The existing Tab scene switch remains available.
- Both windows and the door have `allowHorrorMotion = false`.
- Lighting and glass behavior remain with Member 3; external camera visibility remains with Member 2. Shared contracts are unchanged.
- The modern fence is present as `s1_modern_fence`, with horror motion disabled. Collision remains Member 2's integration work.
- Starter cubes and their two example interactions were removed. Seven amusement objects now have interactions: Ferris wheel, sky drop, popcorn kettle lid, cotton candy, flying swings, bumper cars and the ticket shutter. The bumper arena now has a -45-degree yaw so its logo faces diagonally inward. Their runtime moving parts, pivots, spectator cameras and reset behavior are documented in `docs/scene1-interactions.md`. Ownership remains unchanged.

## Verification — December 9, 2026

Debug game build passed. The existing OpenGL verification renderer loaded six meshes for each window and two meshes for the door, rendered the actual Scene 1 builder with its current shaders, and exited without OpenGL errors. Room overview, door and window views were visually inspected. Source window hashes, finite geometry, unit normals and readable diffuse images were checked during preparation.

The populated scene also passed per-model checks for expected triangle counts, image textures, floor contact and ceiling/room fit. No amusement-model world bounds overlap. The central fence/arch opening was checked using its actual triangles up to 1.8 units of player height, and a one-metre-wide static route to the Scene 2 approach was checked. These are geometric layout checks, not collision-response or horror-animation tests.

The full application rendered with no OpenGL errors and released all 184 buffers, 92 VAOs, 59 textures and one shader program before context destruction.

Current previews are `build/core-verification/scene1-layout-first-person.png`, `scene1-layout-entrance.png`, `scene1-layout-left.png`, `scene1-layout-right.png` and `scene1-layout-cutaway.png`. **The cutaway is a diagnostic overview with the front wall and ceiling hidden only in the verification renderer. Both remain present in the game.**

## Sources

- Door: user-provided `assets/models/scene1/door/door.obj`, with the CC0 license included in its folder. Original files and all PBR images are retained.
- Windows: user-provided `assets/models/scene1/window/source/window_Wooden.fbx` and its supplied textures.
- Floor: [Poly Haven Wood Floor](https://polyhaven.com/a/wood_floor), CC0, downloaded by the user.

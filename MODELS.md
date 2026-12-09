# Model Registry (Zero-Duplicate Tracker)

All imported 3D models must be **unique** (no repeated models within a scene or across scenes) and **textured** (flat colors alone do not meet the requirement).

**Theme:** Children's amusement park; Scene 1 is an indoor amusement room.

**Scale Convention:** `1.0 OpenGL unit = 1 meter`

**Approved Scene 1 visual reference:** [Indoor amusement room](docs/references/scene1-approved.png). It remains the reference for the room and palette. The ride selection now uses all four attractions from assetfactory's pack: Ferris wheel, sky drop, flying swings, and bumper cars. This replaces the earlier carousel and teacup ride selections. The balloon stand is omitted; the downloaded cotton-candy stall takes its place in the eight-model plan. Room surfaces, fence, and the Scene 2 transition door are additional environment elements.

## Player Model (1 Required)
| Owner | Model Name | File Path | Diffuse Texture(s) | Status |
| :--- | :--- | :--- | :--- | :--- |
| Member 1 / Member 2 | Player Character | `assets/models/player/...` | `assets/textures/...` | Pending |

## Scene 1 Models (Minimum 8 Unique Models)
| # | Owner | Model Name | File Path | Diffuse Texture(s) | Interactive? (Anim Type) | Status |
| :-: | :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | Member 1 | Ferris wheel | `assets/models/scene1/game_pack/prepared/ferris_wheel/model.obj` | Pack textures: palette, generic diffuse, Ferris-wheel decals | Proposed rotation; frame, wheel, and 16 cabins exported separately | Placed, scaled and render-verified; approved colors and interaction pending |
| 2 | Member 1 | Sky drop | `assets/models/scene1/game_pack/prepared/sky_drop/model.obj` | Pack textures: palette, generic diffuse, sky-drop decals | Proposed translation; tower and seat exported separately | Placed, scaled and render-verified; approved colors and interaction pending |
| 3 | Member 1 | Flying swings | `assets/models/scene1/game_pack/prepared/flying_swings/model.obj` | Pack textures: palette, generic diffuse, logo/decals | Proposed rotation; fixed base and rotor exported separately | Placed, scaled and render-verified; approved colors and interaction pending |
| 4 | Member 1 | Ticket booth | `assets/models/scene1/ticket_booth/source/ticket_booth_2_4.fbx` | `ticket_booth/textures/materials_generic_diffuse.png`, `palletes.png` | TBD | Placed front-right and render-verified; final lighting and colors pending |
| 5 | Member 1 | Popcorn cart | `assets/models/scene1/popcorn_cart/prepared/model.obj` | Original body/lid JPGs in `popcorn_cart/`; `prepared/textures/material_palette.png` | Separate kettle lid with assembly offset and suggested hinge; interaction pending | Exported and render-verified: 28,972 opaque triangles; all 368 glass triangles retained separately. Original texture UVs and material colors preserved. Open panes used until actual transparency is supported; placed middle-left; glow and approved colors pending |
| 6 | Member 1 | Bumper-car attraction | `assets/models/scene1/game_pack/prepared/bumper_cars/model.obj` | Pack textures: palette, generic diffuse, logo, bumper-car diffuse | Proposed translation/rotation; arena and one car exported separately | Placed, scaled and render-verified; approved colors and interaction pending |
| 7 | Member 1 | Cotton-candy stall | `assets/models/scene1/cottoncandy_cart/prepared/cotton_candy_stall.obj` | `prepared/textures/material_palette.png`, `cotton_candy_sign.jpg` | Static assembled prop; interactions TBD | Exported and render-verified: 107,551 triangles (63.43% fewer), two material meshes, original base colors preserved and sign UVs corrected. Original GLB retained. Placed front-left; approved-palette matching and glow pending |
| 8 | Member 1 | Entrance arch | `assets/models/scene1/park_entrance/prepared/model.obj` | Original body JPG in `park_entrance/`; `prepared/textures/material_palette.png` | Body and bulbs exported separately; interactions TBD | Exported and render-verified: 26,476 triangles after removing the central turnstiles and queue rails (6,820 triangles). Original body UVs and bulb color preserved; separate parts reassemble correctly. Placed front-center; glow and approved colors pending |

### Prepared pack files and sources

- Ride files, assembly offsets, pivots, material notes, and validation: [Prepared attractions guide](assets/models/scene1/game_pack/prepared/README.md).
- Shared ride images remain under `assets/models/scene1/game_pack/textures/`. Exact image paths are recorded in each exported MTL; full ride and part paths are recorded in `manifest.json` and each ride's `parts.json`.
- Pack source: [Amusement park game attractions pack](https://sketchfab.com/3d-models/amusement-park-game-attractions-pack-1fc28a3b9b674450b8dc9bc9c34217f2), assetfactory, Sketchfab Free Standard license.
- Booth source: [Amusement Park ticket booth](https://sketchfab.com/3d-models/amusement-park-ticket-booth-63b99ec95d204ee9b13cfc0d4355de1f), assetfactory, Sketchfab Free Standard license.
- Popcorn source: [Grab3D Popcorn Machine](https://grab3d.com/models/props/popcorn-machine/), CC0. Prepared OBJ/MTL files, separate lid/glass, assembly offsets, previews and verification: [Popcorn preparation guide](assets/models/scene1/popcorn_cart/prepared/README.md). Original source files and images are retained unchanged.
- Entrance source: [Grab3D Theme Park Entrance](https://grab3d.com/models/buildings/theme-park-entrance/), CC0. Prepared full/body/bulb files, preview and verification: [Entrance preparation guide](assets/models/scene1/park_entrance/prepared/README.md). Original source files and images are retained unchanged.
- Cotton-candy source: [Cotton Candy Stall](https://sketchfab.com/3d-models/cotton-candy-stall-b2b8525e3fec4dbe91d7f74e259e85c6), hdyeah, Sketchfab Free Standard listing. Original GLB retained; reduced OBJ/MTL, external images, matching optimized GLB, preview and validation are documented in the [prepared cotton-candy guide](assets/models/scene1/cottoncandy_cart/prepared/README.md).
- The prepared bumper-car attraction contains one car; the duplicate copy remains only in the original source FBX.
- Part files are components of their respective ride and do not count as additional unique scene models. Scene 2 must use different models.

### Room environment

- Blue walls, ivory ceiling and wood floor remain in `src/Member1_Core/Scene1Builder.cpp`. The earlier procedural windows, door and sign remain removed. The requested modern fence is now placed around the sides/front with a central gateway. Environment pieces are additional to the eight amusement models.
- Door: `assets/models/scene1/door/door.obj`, 10,364 triangles, using the supplied `door_body_basecolor.jpg` and `door_leaf_basecolor.jpg` images. Original OBJ/MTL and CC0 license retained.
- Windows: `assets/models/scene1/window/prepared/window_1.obj` and `window_2.obj`, each 1,815 triangles. Derived from the user's FBX with explicit `BaseColor.png` bindings and a glass-color image; original source and images retained. Static poses only; actual glass transparency is pending.
- Modern fence: `assets/models/scene1/modern_fence/model.obj`, a project-authored environment asset with timber slats, navy rails and brass caps; 2,208 triangles across three material meshes. Geometry does not add collision response.
- Placement details, validation, and Member 2/4 handoff: [Imported room assets guide](assets/models/scene1/room/README.md). The door's scene-transition behavior remains pending.

## Scene 2 Models (Minimum 8 Unique Models)
| # | Owner | Model Name | File Path | Diffuse Texture(s) | Interactive? (Anim Type) | Status |
| :-: | :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | Member 4 | | `assets/models/scene2/...` | | | Pending |
| 2 | Member 4 | | `assets/models/scene2/...` | | | Pending |
| 3 | Member 4 | | `assets/models/scene2/...` | | | Pending |
| 4 | Member 4 | | `assets/models/scene2/...` | | | Pending |
| 5 | Member 4 | | `assets/models/scene2/...` | | | Pending |
| 6 | Member 4 | | `assets/models/scene2/...` | | | Pending |
| 7 | Member 4 | | `assets/models/scene2/...` | | | Pending |
| 8 | Member 4 | | `assets/models/scene2/...` | | | Pending |

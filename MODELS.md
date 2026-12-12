# Model & Asset Registry (Zero-Duplicate Tracker)

All imported 3D models must be **unique** (zero repeated models within a scene or across scenes) and **textured** (flat untextured materials do not satisfy the rubric).

---

## World & Asset Conventions
- **Theme:** **Family Entertainment Center** (children's rides hall and adjoining arcade)
- **Scene 1 Name (Member 1):** *Family Entertainment Hall* — [Approved Scene 1 visual reference](docs/references/family-center-approved.png)
- **Scene 2 Name (Member 4):** *Carnival Arcade & Lounge Pavilion* (arcade cabinets, claw machines, lounge, trophy display)
- **Scale Convention:** `1.0 OpenGL unit = 1 meter` (Player eye height = `1.6m`, Scene 2 walkable bounds = `[-7.5, +7.5]`)
- **Texture / UV Convention:** `stbi_set_flip_vertically_on_load(1)` (set in `src/Member1_Core/Model.cpp`; GLB-converted Scene 2 models have V flipped to OpenGL bottom-left origin)
- **Model Importer:** Bundled **Assimp** (`WORLDNAV_USE_ASSIMP=ON`, supports `.obj` + `.mtl` and `.fbx`)
- **`.mtl` Hygiene Rule:** Every material uses **relative** `map_Kd` paths and references a verified diffuse texture image (`.png` / `.jpg`).
- **Horror Motion Rule:** Set `allowHorrorMotion = false` on ground planes, walls, ceilings, and heavy anchor furniture/booths; `true` on props.
- **Asset Validator:** Run `.\tools\validate_scene2_assets.ps1` (or VS Code task **Validate Scene 2 Assets**).

---

## Player Model (1 Required — Unique & Verified)
| Owner | `SceneObject::id` | Model Name | File Path | Diffuse Texture(s) | Scale / FloorY Hint | Verified? | Status |
| :--- | :--- | :--- | :--- | :--- | :--- | :-: | :--- |
| Member 4 / Member 2 | `player_character` | Hoodie Boy (Park Visitor) | `assets/models/player/hoodie_boy/hoodie_boy.obj` | `tex_0.png` | `scale=1.50f`, `y=0.87f` (1.75m) | [x] | **Ready** |

---

## Scene 1 Models — Family Entertainment Hall (Owner: Member 1 — 8 Unique Verified)

**Approved Scene 1 visual reference:** [Family entertainment hall](docs/references/family-center-approved.png). The ride selection uses all four attractions from assetfactory's pack (Ferris wheel, sky drop, flying swings, and bumper cars) plus ticket booth, popcorn cart, cotton-candy stall, and entrance arch. Room surfaces, fence, windows, and the Scene 2 transition door are additional environment elements.

| # | Owner | Model Name | File Path | Diffuse Texture(s) | Interactive? (Anim Type) | Status |
| :-: | :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | Member 1 | Ferris wheel | `assets/models/scene1/game_pack/prepared/ferris_wheel/`: `frame.obj`, `wheel.obj`, `cabin_01.obj` to `cabin_16.obj` | Reference-derived pack palettes and Ferris decals | Implemented: 360-degree wheel rotation over 10 seconds; all 16 cabins orbit upright; E/focus/reset | Runtime assembly retains all 20,084 triangles; frame fixed; verified at 30/60/144 FPS. One unique ride |
| 2 | Member 1 | Sky drop | `assets/models/scene1/game_pack/prepared/sky_drop/tower.obj` + `seat.obj` | Reference-derived pack palette, generic diffuse and sky-drop decals | Implemented seat translation: E within 3.2 units and 40 degrees; slow rise, hold and quick drop with camera focus/reset | Tower and seat assembled, placed and render-verified; six-second interaction tested at 30/60/144 FPS. This remains one unique ride. See `docs/sky-drop-interaction.md` |
| 3 | Member 1 | Flying swings | `assets/models/scene1/game_pack/prepared/flying_swings/base.obj` + `rotor.obj` | Reference-derived pack textures and decals | Implemented: canopy/chains/seats rotate twice over 8 seconds; base fixed; E/focus/reset | All 15,642 triangles retained; runtime assembly and 30/60/144 FPS interaction verified |
| 4 | Member 1 | Ticket booth | `assets/models/scene1/ticket_booth/prepared/model.obj` + `shutter.obj` + `shutter_frame.obj` | Reference-derived booth images and new `shutter_palette.png` | Implemented: slatted shutter retracts, holds open, closes over 4.5 seconds; E/focus/reset | Original booth unchanged; 276 project-authored shutter triangles added (3,399 total); verified at 30/60/144 FPS |
| 5 | Member 1 | Popcorn cart | `assets/models/scene1/popcorn_cart/prepared/body.obj` + `lid.obj` | Reference-derived body/lid images and material palette (relative paths in MTLs) | Implemented: kettle lid opens 65 degrees, holds, and closes over 4.5 seconds; E/focus/reset | All 28,972 opaque triangles retained; body fixed; verified at 30/60/144 FPS. Original glass retained separately |
| 6 | Member 1 | Bumper-car attraction | `assets/models/scene1/game_pack/prepared/bumper_cars/arena.obj` + `car.obj` | Reference-derived pack textures, logo and car diffuse | Implemented: car turns, drives a circuit and returns over 8 seconds; arena fixed; E/focus/reset | Arena rotated -45 degrees with logo facing inward; all 19,350 triangles retained; verified at 30/60/144 FPS |
| 7 | Member 1 | Cotton-candy stall | `assets/models/scene1/cottoncandy_cart/prepared/`: `body.obj`, `head.obj`, `candy.obj` | Reference-derived palette/sign images, current UVs preserved | Implemented: candy puff shrinks and grows back while the machine head spins; 6 seconds; E/focus/reset | Runtime parts retain all 107,551 triangles and approved colors; body fixed; verified at 30/60/144 FPS. One unique stall |
| 8 | Member 1 | Entrance arch | `assets/models/scene1/park_entrance/prepared/model.obj` | Original body JPG in `park_entrance/`; `prepared/textures/material_palette.png` | Body and bulbs exported separately; interactions TBD | Exported and render-verified: 26,476 triangles after removing central turnstiles and queue rails. Placed front-center; glow and approved colors pending |

Seven Scene 1 interactions are now implemented: Ferris wheel, sky drop, flying swings, bumper cars, popcorn lid, cotton candy, and ticket shutter. Timings, moving-part IDs, camera positions, and Member 4 handoff: [Scene 1 interactions](docs/scene1-interactions.md).

### Scene 1 Prepared Pack Files, Sources & Room Environment
- Ride files, assembly offsets, pivots, material notes, and validation: [Prepared attractions guide](assets/models/scene1/game_pack/prepared/README.md).
- Shared ride images remain under `assets/models/scene1/game_pack/textures/`. Exact image paths are recorded in each exported MTL; full ride and part paths are recorded in `manifest.json` and each ride's `parts.json`.
- Pack source: [Amusement park game attractions pack](https://sketchfab.com/3d-models/amusement-park-game-attractions-pack-1fc28a3b9b674450b8dc9bc9c34217f2), assetfactory, Sketchfab Free Standard license.
- Booth source: [Amusement Park ticket booth](https://sketchfab.com/3d-models/amusement-park-ticket-booth-63b99ec95d204ee9b13cfc0d4355de1f), assetfactory, Sketchfab Free Standard license.
- Popcorn source: [Grab3D Popcorn Machine](https://grab3d.com/models/props/popcorn-machine/), CC0 ([Popcorn preparation guide](assets/models/scene1/popcorn_cart/prepared/README.md)).
- Entrance source: [Grab3D Theme Park Entrance](https://grab3d.com/models/buildings/theme-park-entrance/), CC0 ([Entrance preparation guide](assets/models/scene1/park_entrance/prepared/README.md)).
- Cotton-candy source: [Cotton Candy Stall](https://sketchfab.com/3d-models/cotton-candy-stall-b2b8525e3fec4dbe91d7f74e259e85c6), hdyeah ([prepared cotton-candy guide](assets/models/scene1/cottoncandy_cart/prepared/README.md)).
- Room environment: 24-by-24 family hall with an 8-unit ceiling, cream tiles/plaster, green wall panels, columns, beams, nine lights. The imported windows and existing fence design are retained. The door and ARCADE banner were removed December 12; Tab switches scenes from anywhere. Current environment: [Family hall guide](assets/models/scene1/family_hall/README.md). Placement: [layout.json](assets/models/scene1/room/layout.json).
- Part files are components of their respective ride and do not count as additional unique scene models. **Zero overlap verified with Scene 2 below.**

---

## Scene 2 Models — Carnival Arcade & Lounge Pavilion (Owner: Member 4 — 10 Unique Verified)
> **Audit Result:** **10 unique textured `.obj` models** (`>= 8` required, plus the enclosed `arcade_hall/` environment pieces & neon carpet), **0 duplicates** across Scene 1, Scene 2, and Player, **0 errors**, all materials verified with relative `map_Kd` textures. High-poly scans (`gaming_chair`, `king_julien`, `vintage_claw_machine`, `pinball_machine`, `hoodie_boy`) were UV-preserving decimated to real-time triangle budgets and textures capped to `<= 1024px`.

| # | `SceneObject::id` | Model Name | Verified `.obj` Path | Scale / FloorY Hint | Horror Motion? | Interactive? (Anim Type) | Max Dist / Angle | Verified? |
| :-: | :--- | :--- | :--- | :--- | :-: | :--- | :--- | :-: |
| 1 | `s2_arcade_cabinet` | Smash TV Arcade Cabinet | `assets/models/scene2/arcade_cabinet/arcade_cabinet.obj` | `1.04f` / `y=0.01f` (1.95m) | Yes | **Interactive (`ColorTint`)** — neon crimson/violet glow | `3.8m / 42°` | [x] |
| 2 | `s2_air_hockey` | Retro Air Hockey Table | `assets/models/scene2/air_hockey/air_hockey.obj` | `0.205f` / `y=0.00f` (1.62m, re-centered) | Yes | **Interactive (`Translate`)** — paranormal hover/lift | `4.0m / 42°` | [x] |
| 3 | `s2_pacman_trophy` | Golden Pac-Man Trophy | `assets/models/scene2/pacman_trophy/pacman_trophy.obj` | `0.114f` / `y=0.76f` (on table) | Yes | **Interactive (`Rotate`)** — 360° golden spin | `3.5m / 45°` | [x] |
| 4 | `s2_king_julien` | King Julien Mascot Statue | `assets/models/scene2/king_julien/king_julien.obj` | `0.76f` / `y=0.72f` (1.45m) | Yes | **Interactive (`Scale`)** — inflate & shimmer | `3.8m / 42°` | [x] |
| 5 | `s2_vintage_claw_machine` | Vintage Claw Machine | `assets/models/scene2/vintage_claw_machine/vintage_claw_machine.obj` | `0.88f` / `y=0.00f` (2.25m) | **No** (anchor) | No | — | [x] |
| 6 | `s2_pinball_machine` | Classic Pinball Machine | `assets/models/scene2/pinball_machine/pinball_machine.obj` | `0.96f` / `y=0.00f` (1.92m, re-centered) | **No** (anchor) | No | — | [x] |
| 7 | `s2_game_room_neon` | 3D Game Room Neon Sign | `assets/models/scene2/game_room_neon/game_room_neon.obj` | `0.00215f` / `(0, 2.75, -8.15)` (center back wall) | **No** (wall sign) | No | — | [x] |
| 8 | `s2_gaming_chair` | Arcade Gaming Chair | `assets/models/scene2/gaming_chair/gaming_chair.obj` | `0.040f` / `y=0.70f` (1.25m) | Yes | No | — | [x] |
| 9 | `s2_leather_sofa` | Antique Leather Sofa Set | `assets/models/scene2/leather_sofa/leather_sofa.obj` | `1.00f` / `y=0.00f` (0.95m) | **No** (anchor) | No | — | [x] |
| 10 | `s2_children_table` | Kids Arcade Prize Table | `assets/models/scene2/children_table/children_table.obj` | `0.0145f` / `y=0.42f` (0.75m) | **No** (holds trophy) | No | — | [x] |

### Scene 2 Floorplan (`16m × 16m`, walkable bounds `[-7.5, +7.5]`)
```text
                         -Z (Back Wall: ARCADE ZONE Marquee + 3D Game Room Neon Sign)
          ┌──────────────────────────────────────────────────────────┐
          │ [s2_vintage_claw]  * [s2_arcade_cabinet]  [s2_pinball]   │  z = -5.2
          │    (-4.8,-5.2)          (0.0,-5.2)         (+4.6,-5.2)   │
          │                          (ColorTint)                     │
          │                                                          │
    -X    │ * [s2_air_hockey]     * [s2_pacman_trophy]               │  +X
   (Left) │    (-4.3, -0.6)       on [s2_children_table]             │ (Right)
          │     (Translate)            (0.0, -0.8)                   │
          │                             (Rotate)                     │
          │                                          * [s2_king_julien]
          │                                            (+4.4, -0.4)  │
          │                                               (Scale)    │
          │ [s2_gaming_chair]      [PLAYER SPAWN]   [s2_leather_sofa]│  z = +4.2
          │    (-4.2, +4.2)         (0.0, +6.0)       (+4.5, +4.2)   │
          └──────────────────────────────────────────────────────────┘
                         +Z (Entrance, facing -Z)
                     * = Interactive Object (press E)
```

---

## Bonus Audio Assets — Amusement Park SFX (Owner: Member 4 — 8 Verified)
| # | Event | File Path | Mode | Cooldown / Trigger | Status |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 1 | Normal carnival ambience | `assets/audio/ambient_normal.wav` | Loop | Cheerful distant fairground/arcade ambience; crossfades out in Horror Mode | **Ready** |
| 2 | Horror carnival drone | `assets/audio/ambient_horror.wav` | Loop | Distorted music-box / eerie drone; crossfades in while Horror Mode is ON | **Ready** |
| 3 | Player footsteps | `assets/audio/footstep.wav` | One-shot | `0.45s` cooldown only when position changes | **Ready** |
| 4 | Object interaction chime | `assets/audio/interact.wav` | One-shot | On `InteractionSystem::tryInteract() == true` | **Ready** |
| 5 | Scene boundary bump | `assets/audio/boundary_bump.wav` | One-shot | On clamped edge transition (`0.60s` cooldown) | **Ready** |
| 6 | Camera view switch click | `assets/audio/camera_switch.wav` | One-shot | On `1 / 2 / 3 / 4` view change | **Ready** |
| 7 | Scene switch transition | `assets/audio/scene_switch.wav` | One-shot | On `Tab` scene switch | **Ready** |
| 8 | Horror toggle stinger | `assets/audio/horror_stinger.wav` | One-shot | On `H` toggling Horror Mode ON | **Ready** |

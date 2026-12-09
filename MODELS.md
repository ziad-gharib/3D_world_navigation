# Model & Asset Registry (Zero-Duplicate Tracker)

All imported 3D models must be **unique** (zero repeated models within a scene or across scenes) and **textured** (flat untextured materials do not satisfy the rubric).

---

## World & Asset Conventions (Locked Stage 2)
- **Theme:** **Amusement Park**
- **Scene 1 Name (Member 1):** *Midway & Rides Plaza* (outdoor rides & entrance promenade)
- **Scene 2 Name (Member 4):** *Carnival Arcade & Lounge Pavilion* (arcade cabinets, claw machines, lounge, trophy display)
- **Scale Convention:** `1.0 OpenGL unit = 1 meter` (Player eye height = `1.6m`, Scene 2 walkable bounds = `[-7.5, +7.5]`)
- **Texture / UV Convention:** `stbi_set_flip_vertically_on_load(1)` (already set in `src/Member1_Core/Model.cpp`; GLB-converted models have V flipped to OpenGL bottom-left origin)
- **Mesh Format:** Wavefront `.obj` + `.mtl` (compatible with both custom OBJ loader and Assimp)
- **`.mtl` Hygiene Rule:** Every material uses **relative** `map_Kd` paths and references a verified diffuse texture image (`.png` / `.jpg`).
- **Horror Motion Rule:** Set `allowHorrorMotion = false` on ground planes, walls, and heavy anchor furniture/booths; `true` on props.
- **Asset Validator:** Run `.\tools\validate_scene2_assets.ps1` (or VS Code task **Validate Scene 2 Assets**).

---

## Player Model (1 Required — Unique & Verified)
| Owner | `SceneObject::id` | Model Name | File Path | Diffuse Texture(s) | Scale / FloorY Hint | Verified? | Status |
| :--- | :--- | :--- | :--- | :--- | :--- | :-: | :--- |
| Member 4 / Member 2 | `player_character` | Hoodie Boy (Park Visitor) | `assets/models/player/hoodie_boy/hoodie_boy.obj` | `tex_0.png` | `scale=1.50f`, `y=0.87f` (1.75m) | [x] | **Ready** |

---

## Scene 1 Models (Minimum 8 Unique Models — Owner: Member 1)
> **Zero-Overlap Boundary:** Scene 1 owns **outdoor rides & plaza props** (e.g., Ferris wheel, carousel, ticket booth, roller-coaster gate, food cart, park bench, trash bin, lamppost). Do not reuse any of Scene 2's arcade/lounge models or `hoodie_boy` below.

| # | `SceneObject::id` | Suggested / Claimed Model | File Path | Diffuse Texture(s) | Horror Motion? | Interactive? (Anim Type) | Max Dist / Angle | Verified? |
| :-: | :--- | :--- | :--- | :--- | :-: | :--- | :--- | :-: |
| 1 | `s1_...` | *(Member 1 to confirm)* | `assets/models/scene1/...` | | Yes | Interactive (Rotate) | 3.5m / 40° | [ ] |
| 2 | `s1_...` | *(Member 1 to confirm)* | `assets/models/scene1/...` | | Yes | Interactive (Translate) | 3.5m / 40° | [ ] |
| 3 | `s1_...` | *(Member 1 to confirm)* | `assets/models/scene1/...` | | Yes | | | [ ] |
| 4 | `s1_...` | *(Member 1 to confirm)* | `assets/models/scene1/...` | | Yes | | | [ ] |
| 5 | `s1_...` | *(Member 1 to confirm)* | `assets/models/scene1/...` | | Yes | | | [ ] |
| 6 | `s1_...` | *(Member 1 to confirm)* | `assets/models/scene1/...` | | Yes | | | [ ] |
| 7 | `s1_...` | *(Member 1 to confirm)* | `assets/models/scene1/...` | | Yes | | | [ ] |
| 8 | `s1_...` | *(Member 1 to confirm)* | `assets/models/scene1/...` | | Yes | | | [ ] |

---

## Scene 2 Models — Carnival Arcade & Lounge Pavilion (Owner: Member 4 — 9 Unique Verified)
> **Audit Result:** **9 unique textured `.obj` models** (`>= 8` required), **0 duplicates** (duplicate `smash_tv_arcadegamechallenge` copies excluded by SHA-256), **0 errors**, all materials verified with relative `map_Kd` textures. High-poly scans (`gaming_chair`, `king_julien`, `vintage_claw_machine`, `hoodie_boy`) were UV-preserving decimated to real-time triangle budgets (`~33k–48k` tris) and textures capped to `<= 1024px`.

| # | `SceneObject::id` | Model Name | Verified `.obj` Path | Scale / FloorY Hint | Horror Motion? | Interactive? (Anim Type) | Max Dist / Angle | Verified? |
| :-: | :--- | :--- | :--- | :--- | :-: | :--- | :--- | :-: |
| 1 | `s2_arcade_cabinet` | Smash TV Arcade Cabinet | `assets/models/scene2/arcade_cabinet/arcade_cabinet.obj` | `1.04f` / `y=0.01f` (1.95m) | Yes | **Interactive (`ColorTint`)** — neon crimson/violet glow | `3.8m / 42°` | [x] |
| 2 | `s2_claw_machine` | Modern Claw Machine | `assets/models/scene2/claw_machine/claw_machine.obj` | `0.98f` / `y=0.00f` (2.15m) | Yes | **Interactive (`Translate`)** — paranormal hover/lift | `3.8m / 42°` | [x] |
| 3 | `s2_pacman_trophy` | Golden Pac-Man Trophy | `assets/models/scene2/pacman_trophy/pacman_trophy.obj` | `0.114f` / `y=0.76f` (on table) | Yes | **Interactive (`Rotate`)** — 360° golden spin | `3.5m / 45°` | [x] |
| 4 | `s2_king_julien` | King Julien Mascot Statue | `assets/models/scene2/king_julien/king_julien.obj` | `0.76f` / `y=0.72f` (1.45m) | Yes | **Interactive (`Scale`)** — inflate & shimmer | `3.8m / 42°` | [x] |
| 5 | `s2_vintage_claw_machine` | Vintage Claw Machine | `assets/models/scene2/vintage_claw_machine/vintage_claw_machine.obj` | `0.88f` / `y=0.00f` (2.25m) | **No** (anchor) | No | — | [x] |
| 6 | `s2_vending_machine` | Retro PSX Vending Machine | `assets/models/scene2/vending_machine/vending_machine.obj` | `14.85f` / `y=0.18f` (2.05m) | **No** (anchor) | No | — | [x] |
| 7 | `s2_gaming_chair` | Arcade Gaming Chair | `assets/models/scene2/gaming_chair/gaming_chair.obj` | `0.040f` / `y=0.70f` (1.25m) | Yes | No | — | [x] |
| 8 | `s2_leather_sofa` | Antique Leather Sofa Set | `assets/models/scene2/leather_sofa/leather_sofa.obj` | `1.00f` / `y=0.00f` (0.95m) | **No** (anchor) | No | — | [x] |
| 9 | `s2_children_table` | Kids Arcade Prize Table | `assets/models/scene2/children_table/children_table.obj` | `0.0145f` / `y=0.42f` (0.75m) | Yes | No *(holds Pac-Man trophy)* | — | [x] |

### Scene 2 Floorplan Blueprint (`16m × 16m`, walkable bounds `[-7.5, +7.5]`)
```text
                         -Z (Back Wall / Arcade Row)
          ┌──────────────────────────────────────────────────────┐
          │ [s2_vintage_claw]  * [s2_arcade_cabinet] [s2_vending]│  z = -5.2
          │    (-4.8,-5.2)          (0.0,-5.2)        (+4.8,-5.2)│
          │                          (ColorTint)                 │
          │                                                      │
    -X    │ * [s2_claw_machine]    * [s2_pacman_trophy]          │  +X
   (Left) │    (-4.5, -0.8)        on [s2_children_table]        │ (Right)
          │     (Translate)             (0.0, -0.8)              │
          │                              (Rotate)                │
          │                                                      │
          │ [s2_gaming_chair]          * [s2_king_julien]        │
          │    (-4.5, +2.8)              (+4.2, +0.8)            │
          │                                (Scale)               │
          │                                                      │
          │                     [PLAYER SPAWN]   [s2_leather_sofa]
          │                       (0.0, +6.0)      (+4.5, +4.2)  │
          └──────────────────────────────────────────────────────┘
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

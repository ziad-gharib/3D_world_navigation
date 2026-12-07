# Model & Asset Registry (Zero-Duplicate Tracker)

All imported 3D models must be **unique** (zero repeated models within a scene or across scenes) and **textured** (flat untextured materials do not satisfy the rubric).

---

## World & Asset Conventions (Locked Stage 0)
- **Theme:** _TBD (fill in at team kickoff)_
- **Scene 1 Name:** _TBD_
- **Scene 2 Name:** _TBD_
- **Scale Convention:** `1.0 OpenGL unit = 1 meter` (Player eye height = `1.6m`, standard room walkable bounds ≈ `[-7.5, +7.5]`)
- **Texture / UV Convention:** _Confirm with Member 1 (`stbi_set_flip_vertically_on_load`: `true` / `false`)_
- **Mesh Format:** _Confirm with Member 1 (`.obj` + `.mtl` / `.fbx`)_
- **`.mtl` Hygiene Rule:** Every material must use **relative** `map_Kd` paths (no `C:\Users\...` paths) and include a valid diffuse texture.
- **Horror Motion Rule:** Set `allowHorrorMotion = false` on ground planes, walls, ceilings, and structural shells; `true` on props.

---

## Player Model (1 Required — Unique)
| Owner | `SceneObject::id` / Name | File Path | Diffuse Texture(s) | Texture Verified? | Status |
| :--- | :--- | :--- | :--- | :-: | :--- |
| Member 1 / Member 2 | `player_character` | `assets/models/player/...` | `assets/textures/...` | [ ] | Pending |

---

## Scene 1 Models (Minimum 8 Unique Imported Models — Owner: Member 1)
| # | `SceneObject::id` | Model Name | File Path | Diffuse Texture(s) | Horror Motion? | Interactive? (Anim Type) | Max Dist / Angle | Verified? |
| :-: | :--- | :--- | :--- | :--- | :-: | :--- | :--- | :-: |
| 1 | `s1_...` | | `assets/models/scene1/...` | | Yes | No / Rotate | — | [ ] |
| 2 | `s1_...` | | `assets/models/scene1/...` | | Yes | No / Translate | — | [ ] |
| 3 | `s1_...` | | `assets/models/scene1/...` | | Yes | | | [ ] |
| 4 | `s1_...` | | `assets/models/scene1/...` | | Yes | | | [ ] |
| 5 | `s1_...` | | `assets/models/scene1/...` | | Yes | | | [ ] |
| 6 | `s1_...` | | `assets/models/scene1/...` | | Yes | | | [ ] |
| 7 | `s1_...` | | `assets/models/scene1/...` | | Yes | | | [ ] |
| 8 | `s1_...` | | `assets/models/scene1/...` | | Yes | | | [ ] |

---

## Scene 2 Models (Minimum 8 Unique Imported Models — Owner: Member 4)
| # | `SceneObject::id` | Model Name | File Path | Diffuse Texture(s) | Horror Motion? | Interactive? (Anim Type) | Max Dist / Angle | Verified? |
| :-: | :--- | :--- | :--- | :--- | :-: | :--- | :--- | :-: |
| 1 | `s2_...` | | `assets/models/scene2/...` | | Yes | Interactive (Scale) | 3.5m / 40° | [ ] |
| 2 | `s2_...` | | `assets/models/scene2/...` | | Yes | Interactive (ColorTint) | 3.5m / 40° | [ ] |
| 3 | `s2_...` | | `assets/models/scene2/...` | | Yes | Optional (Rotate) | 3.5m / 40° | [ ] |
| 4 | `s2_...` | | `assets/models/scene2/...` | | Yes | Optional (Translate) | 3.5m / 40° | [ ] |
| 5 | `s2_...` | | `assets/models/scene2/...` | | Yes | No | — | [ ] |
| 6 | `s2_...` | | `assets/models/scene2/...` | | Yes | No | — | [ ] |
| 7 | `s2_...` | | `assets/models/scene2/...` | | Yes | No | — | [ ] |
| 8 | `s2_...` | | `assets/models/scene2/...` | | Yes | No | — | [ ] |

---

## Bonus Audio Assets (Minimum 5 Distinct SFX — Owner: Member 4)
| # | Event | File Path | Mode | Cooldown / Trigger | Status |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 1 | Normal room ambience | `assets/audio/ambient_normal.wav` | Loop | Starts on launch; muted in Horror Mode | Pending |
| 2 | Horror ambience drone | `assets/audio/ambient_horror.wav` | Loop | Active while Horror Mode is ON | Pending |
| 3 | Player footsteps | `assets/audio/footstep.wav` | One-shot | `0.45s` cooldown while actually moving | Pending |
| 4 | Object interaction | `assets/audio/interact.wav` | One-shot | On `InteractionSystem::tryInteract() == true` | Pending |
| 5 | Scene boundary bump | `assets/audio/boundary_bump.wav` | One-shot | Clamped edge transition (`0.60s` cooldown) | Pending |
| 6 | Camera view switch | `assets/audio/camera_switch.wav` | One-shot | On `1 / 2 / 3 / 4` view change | Pending |
| 7 | Scene switch / Horror stinger | `assets/audio/scene_switch.wav` & `horror_stinger.wav` | One-shot | On `Tab` / `H` (Horror ON) | Pending |

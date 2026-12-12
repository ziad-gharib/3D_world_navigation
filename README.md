# WorldNav3D — DMET 502 Project 2

OpenGL 3.3 Core Profile 3D world navigation project built with **VS Code + CMake + MSVC x64**.

---

## Approved Scene 1 Reference

The approved Scene 1 design is an indoor amusement room ([visual reference](docs/references/scene1-approved.png)):
- Simple rectangular room with plain walls, flat ivory ceiling, rich blue walls, warm wood floor, modern fence, windows, and a reachable door marked **Scene 2** on the back wall.
- Eight unique amusement models: Ferris wheel, sky drop, flying swings, bumper-car attraction, ticket booth, popcorn cart, cotton-candy stall, and entrance arch (see [MODELS.md](MODELS.md) for prepared paths and status).
- Member 1's prioritized implementation steps and completion checks are in the [Member 1 roadmap](docs/member1-roadmap.md).

---

## 1. Teammate Onboarding & Toolchain Setup (VS Code + CMake + MSVC)

1. Install **Visual Studio 2022 / 2026 Build Tools (or Community)** with the **Desktop development with C++** workload (MSVC x64).
2. Install **CMake** (`C:/Program Files/CMake/bin/cmake.exe`).
3. Install VS Code extensions:
   - `ms-vscode.cpptools` (C/C++)
   - `ms-vscode.cmake-tools` (CMake Tools)
   - Shader languages support for VS Code (GLSL highlighting)
4. Clone the repo and checkout `dev` (or your feature branch):
   ```powershell
   git clone https://github.com/ziad-gharib/3D_world_navigation.git
   cd 3D_world_navigation
   git checkout dev
   ```
5. Build & run via VS Code tasks (`Ctrl+Shift+P` → `Tasks: Run Task`):
   - **Configure WorldNav3D**
   - **Build WorldNav3D (Debug x64)** (also `Ctrl+Shift+B`)
   - **Run WorldNav3D** (or press `F5` to debug)

Or from a terminal:
```powershell
cmake -S . -B build/cmake -G "Visual Studio 18 2026" -A x64 -DWORLDNAV_USE_ASSIMP=ON
cmake --build build/cmake --config Debug
.\build\cmake\Debug\WorldNav3D.exe
```

### Assimp Dependency
Assimp is enabled by default with `WORLDNAV_USE_ASSIMP=ON` (Windows x64 files bundled from the course's model-loading lab):
- Headers: `External/include/assimp/` (included via `External/include`).
- Import library: `External/lib/assimp-vc143-mt.lib`.
- Runtime library: `External/bin/assimp-vc143-mt.dll` (CMake copies it beside `WorldNav3D.exe` post-build).
- License & source note: `External/ASSIMP-LICENSE.txt` and `External/ASSIMP-README.md`.

> **Note:** Existing CMake caches created before Assimp was enabled must reconfigure once with `-DWORLDNAV_USE_ASSIMP=ON`.

---

## 2. Controls (Locked Default Keymap)

| Key | Action |
| :--- | :--- |
| `W / S` | Move forward / backward (`deltaTime`) |
| `A / D` | Strafe left / right (`deltaTime`) |
| `Arrow Keys` | Turn view (yaw / pitch) |
| `E` | Interact with nearest valid object (distance + viewing-angle check) |
| `C` | Cancel the active interaction and restore the previous camera view |
| `1 / 2 / 3 / 4` | Switch camera: Top / Front / Side / Toggle Perspective (1st / 3rd Person) |
| `Tab` | Switch between Scene 1 and Scene 2 (anytime, cancels active interaction) |
| `H` | Toggle Horror Mode (anytime, in either scene) |
| `L` | Cycle / adjust dynamic light intensity |
| `M` | Toggle bonus audio mute |
| `- / +` (or numpad `- / +`) | Decrease / increase master volume in 10% steps |
| `P` | Dev helper: print current camera position & look-at target |
| `Esc` | Exit |

The sound panel also provides clickable **-**, **+**, and **Mute/Unmute** buttons
with the current volume percentage. Sound controls work during interactions;
mute preserves the chosen volume. The bumper-car attraction is static.

The game starts at 20% master volume to leave room for voice-over narration.

---

## 3. Git Branching & Module Ownership

| Branch | Purpose | Rule |
| :--- | :--- | :--- |
| `main` | Stable checkpoints & release | Always compiles with 0 errors; merged at checkpoints. |
| `dev` | Integration branch | Feature branches merge into `dev` / `main`. |
| `Core` / `feat/loader-scene1` | **Member 1** | `src/Member1_Core/` (Window, Shader, Mesh/Model Assimp loader, `Scene1Builder`). |
| `feat/camera-ui` | **Member 2** | `src/Member2_NavigationUI/` (InputManager, Player, Camera, UIManager). |
| `feat/lighting-horror` | **Member 3** | `shaders/`, `src/Member3_LightingHorror/` (`LightManager`, `HorrorController`). |
| `scene2` | **Member 4** | `src/Member4_InteractionsScene2/` (`InteractionSystem`, `Scene2Builder`), `src/Audio/` (`AudioManager`). |

> **Shared files (`src/Shared/Types.h`, `src/Shared/Scene.h`, `src/main.cpp`)**: Do not change signatures without team sign-off.

---

## 4. Locked Data-Contract & Field Ownership Matrix

To prevent state corruption and merge conflicts between subsystems, each field on `SceneObject` (`src/Shared/Types.h`) has a **single writer**:

| Field / Interface | Single Owner (Writer) | Readers / Consumers | Contract Rule |
| :--- | :--- | :--- | :--- |
| `SceneObject::baseTransform` | **M1** (`Scene1Builder`) / **M4** (`Scene2Builder`) | Renderer, `InteractionSystem` | Set once during scene construction; never mutated at runtime. |
| `SceneObject::interactionOffset` | **M4** (`InteractionSystem`) | `getFinalModelMatrix()` | Zeroed (`Transform{}`) when interaction ends or cancels. |
| `SceneObject::horrorOffset` | **M3** (`HorrorController`) | `getFinalModelMatrix()` | Zeroed (`Transform{}`) when Horror toggles OFF or scene switches. |
| `SceneObject::colorTint` | **M4** (`InteractionSystem`) | `lit.frag` (`uColorTint`) | Owned exclusively by `InteractionSystem`. `HorrorController` modulates lights (`lightDimFactor` / light colors), **never** `colorTint`. |
| `SceneObject::allowHorrorMotion` | **M1** / **M4** (Scene builders) | `HorrorController` | Set `false` on ground planes, walls, ceilings, and static structural shells; `true` on movable props. |
| `Interactable::targetOffset` | **M1** / **M4** (Scene builders) | `InteractionSystem` | Offset from `baseTransform.position` to the model's visual center when a mesh pivot sits at the floor. |
| `Camera::enterFocusMode` / `exitFocusMode` | **M2** (`Camera`) | **M4** (`InteractionSystem`) | Saves prior `CameraMode`, focuses on `(focusCamPos, focusCamTarget)`, and restores prior mode on exit. |
| `AudioManager::play*` | **M4** (`AudioManager`) | `src/main.cpp` | Passive event hooks; missing audio files must degrade gracefully without crashing. |

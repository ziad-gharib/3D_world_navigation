# WorldNav3D — DMET 502 Project 2

OpenGL 3.3 Core Profile 3D world navigation project built with **VS Code + CMake + MSVC x64**.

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
cmake -S . -B build/cmake -G "Visual Studio 18 2026" -A x64
cmake --build build/cmake --config Debug
.\build\cmake\Debug\WorldNav3D.exe
```

---

## 2. Controls (Locked Default Keymap)

| Key | Action |
| :--- | :--- |
| `W / S` | Move forward / backward (`deltaTime`) |
| `A / D` | Strafe left / right (`deltaTime`) |
| `Arrow Keys` | Turn view (yaw / pitch) |
| `E` | Interact with nearest valid object (distance + viewing-angle check) |
| `1 / 2 / 3 / 4` | Switch camera: Top / Front / Side / Toggle Perspective (1st / 3rd Person) |
| `Tab` | Switch between Scene 1 and Scene 2 (anytime, cancels active interaction) |
| `H` | Toggle Horror Mode (anytime, in either scene) |
| `L` | Cycle / adjust dynamic light intensity |
| `M` | Toggle bonus audio mute |
| `P` | Dev helper: print current camera position & look-at target |
| `Esc` | Exit |

---

## 3. Git Branching & Module Ownership

| Branch | Purpose | Rule |
| :--- | :--- | :--- |
| `main` | Stable checkpoints & release | Always compiles with 0 errors; merged from `dev` only at checkpoints. |
| `dev` | Integration branch | All feature branches branch from and PR/merge into `dev`. |
| `feat/loader-scene1` | **Member 1** | `src/Member1_Core/` (Window, Shader, Mesh/Model loader, `Scene1Builder`). |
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

---

## 5. Stage 0 Team Kickoff Checklist (Confirm Before Feature Freeze)

- [ ] **Theme & 2 Room Names**: Lock unified theme + Scene 1 & Scene 2 names in [MODELS.md](MODELS.md).
- [ ] **Model Registry**: Reserve 8+ unique models for Scene 1, 8+ unique models for Scene 2, and 1 player model in [MODELS.md](MODELS.md) (**0 duplicates, 0 untextured models**).
- [ ] **TA Clarification**: Confirm whether *"Four objects must be interactive"* means **4 total (2 per scene)** or **4 per scene (8 total)** (`InteractionSystem` is data-driven and supports either).
- [ ] **Asset Loader Convention (M1 ↔ M4)**: Confirm supported mesh format (`.obj` + `.mtl` vs. `.fbx` via Assimp) and `stbi_set_flip_vertically_on_load(true/false)` setting.
- [ ] **Clean Build Verification**: All 4 teammates clone, configure, build (`0 errors`), and launch `WorldNav3D.exe`.

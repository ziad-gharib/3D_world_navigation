# WorldNav3D — DMET 502 Project 2

OpenGL 3.3 Core Profile 3D world navigation skeleton built with **VS Code + CMake + MSVC x64**.

## Approved Scene 1 Reference

The approved design is an indoor amusement room. Use [this image](docs/references/scene1-approved.png) as the visual reference for Scene 1; earlier concept variants are not the selected design.

- Simple rectangular room with plain walls, a flat ivory ceiling, rich blue walls, and a warm wood floor.
- Coordinated burgundy, forest green, blue, ivory, walnut, and restrained gold details across the attractions and fence; avoid the previous monochrome and neon/pastel schemes.
- Current eight-model plan: Ferris wheel, sky drop, flying swings, bumper-car attraction, ticket booth, popcorn cart, cotton-candy stall, and entrance arch. The balloon stand is omitted. The four rides come from assetfactory's attractions pack; see [MODELS.md](MODELS.md) for prepared asset paths and current status.
- Use the reference for the room and palette, adapting the arrangement for the selected rides. Keep open walking space and a reachable door marked **Scene 2** on the back wall. The door transition supplements the existing anytime scene-switch key.
- Player appearance reference: olive jacket, tan backpack, and indigo trousers.

This is the approved visual target. Model sourcing, textures, and implementation are still pending; track assets in [MODELS.md](MODELS.md). Scene 2's visual design has not been selected.

Member 1's prioritized implementation steps and completion checks are in the [Member 1 roadmap](docs/member1-roadmap.md).

## Toolchain Setup (VS Code + CMake + MSVC)
1. Install **Visual Studio 2022 / 2026 Build Tools (or Community)** with the **Desktop development with C++** workload (MSVC x64).
2. Install **CMake** (`C:/Program Files/CMake/bin/cmake.exe`).
3. Install VS Code extensions:
   - `ms-vscode.cpptools` (C/C++)
   - `ms-vscode.cmake-tools` (CMake Tools)
4. Run VS Code tasks (`Ctrl+Shift+P` → `Tasks: Run Task`):
   - **Configure WorldNav3D**
   - **Build WorldNav3D (Debug x64)** (also `Ctrl+Shift+B`)
   - **Run WorldNav3D** (or press `F5` to debug)

Or from a terminal:
```powershell
cmake -S . -B build/cmake -G "Visual Studio 18 2026" -A x64
cmake --build build/cmake --config Debug
.\build\cmake\Debug\WorldNav3D.exe
```

## Assimp Dependency

Assimp is enabled by default with `WORLDNAV_USE_ASSIMP=ON`. The Windows x64 files come from the course's model-loading lab:

- Headers: `External/include/assimp/` (available through the existing `External/include` include path).
- Import library: `External/lib/assimp-vc143-mt.lib`.
- Runtime library: `External/bin/assimp-vc143-mt.dll`; CMake copies it beside the executable after building, including Debug and Release builds.
- License and source note: `External/ASSIMP-LICENSE.txt` and `External/ASSIMP-README.md`.

Run **Configure WorldNav3D** after changing dependencies, then **Build WorldNav3D (Debug x64)**. Existing CMake caches that have Assimp disabled must set `WORLDNAV_USE_ASSIMP` to `ON` once. Non-MSVC builds require an installed Assimp CMake package providing `assimp::assimp`.

This connects the dependency only. `Model::loadFromFile` still uses the placeholder until the model-importing step is implemented.

## Controls (Default Keymap)
| Key | Action |
| :--- | :--- |
| `W / S` | Move forward / backward |
| `A / D` | Strafe left / right |
| `Arrow Keys` | Turn view (yaw / pitch) |
| `E` | Interact with nearest valid object |
| `1 / 2 / 3 / 4` | Switch camera: Top / Front / Side / Toggle Perspective (1st / 3rd Person) |
| `Tab` | Switch between Scene 1 and Scene 2 |
| `H` | Toggle Horror Mode |
| `L` | Cycle / adjust dynamic light intensity |
| `P` | Dev helper: print current camera position & look-at target |
| `Esc` | Exit |

## Module Ownership & Git Branching
- `src/Shared/` — Locked data contracts (`Types.h`, `Scene.h`). Edit only with team agreement.
- `src/Member1_Core/` — Window, Shader, Mesh/Model loader (OBJ/FBX + textures), `Scene1Builder`. Branch: `feat/loader-scene1`
- `src/Member2_NavigationUI/` — InputManager, Player, Camera (5 views + focus), 4 on-screen UI buttons. Branch: `feat/camera-ui`
- `src/Member3_LightingHorror/` — `shaders/`, `LightManager` (Directional/Point/Spot), `HorrorController`. Branch: `feat/lighting-horror`
- `src/Member4_InteractionsScene2/` — `InteractionSystem`, `Scene2Builder`, plus `src/Audio/` (`AudioManager`). Branch: `feat/interactions-scene2`

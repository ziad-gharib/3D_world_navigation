# WorldNav3D — DMET 502 Project 2

OpenGL 3.3 Core Profile 3D world navigation skeleton built with **VS Code + CMake + MSVC x64**.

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

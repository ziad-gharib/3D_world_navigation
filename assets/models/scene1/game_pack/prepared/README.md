# Prepared amusement-park rides

These OBJ exports were separated from the original `source/combined_test_export.fbx`. The original FBX and images are retained. Source: [Amusement park game attractions pack](https://sketchfab.com/3d-models/amusement-park-game-attractions-pack-1fc28a3b9b674450b8dc9bc9c34217f2), by assetfactory, under the source listing's **Sketchfab Free Standard** license. The preparation does not change that license.

## Files

| Ride | Complete model | Parts | Triangles |
| :--- | :--- | :--- | ---: |
| Ferris wheel | `ferris_wheel/model.obj` | `frame.obj`, `wheel.obj`, `cabin_01.obj` through `cabin_16.obj` | 20,084 |
| Sky drop | `sky_drop/model.obj` | `tower.obj`, `seat.obj` | 18,522 |
| Flying swings | `flying_swings/model.obj` | `base.obj`, `rotor.obj` | 15,642 |
| Bumper cars | `bumper_cars/model.obj` | `arena.obj`, `car.obj` | 19,350 |

Each OBJ has a matching MTL. The MTL files refer to the original images in `../../textures/`; keep the prepared ride folders in this location relative to `game_pack/textures`. Each MTL includes only the materials required by its OBJ.

The bumper-car assembly contains one car. The second copy in the original combined FBX is excluded. It remains available in the original file.

## Coordinates and placement

- Exports use metres with Y pointing upward. The FBX node transformations and normal transformations are already applied.
- A complete `model.obj` is centred horizontally and has its lowest vertex at Y = 0. It can be loaded with the existing `Model::loadFromFile` function.
- Each ride has `parts.json`, which records its dimensions, part files, assembly positions, and rotation or translation axes. `manifest.json` lists all four rides and the original FBX hash.
- The rides are full-size outdoor attractions. Scale them down independently when arranging the indoor room. To obtain a chosen height, divide that height by the exported model's height from `parts.json`.
- Part files are centred around their own pivots. Their `position` values are relative to the complete ride's origin, before room placement and scaling.
- When using separate parts, a part's scene position is the ride's scene position plus the ride's scale multiplied by the part's recorded position. Apply the same uniform scale to every part.
- Use either the complete model or its parts for one attraction. Drawing both would duplicate its geometry.
- The JSON files document the assembly; the C++ project does not automatically read them yet.

## Interaction preparation

- **Ferris wheel:** keep `frame.obj` fixed. Rotate `wheel.obj` around its local Z axis. Move each cabin around the wheel centre using its recorded `wheel_relative_position`, while keeping the cabin upright. Rotating cabins only around their own pivots will not move them around the wheel.
- **Sky drop:** keep `tower.obj` fixed and translate `seat.obj` vertically. Select the travel range after choosing the room scale.
- **Flying swings:** keep `base.obj` fixed and rotate `rotor.obj` around Y. The rotor contains the upper canopy, hanging chains, seats, and upper decorations. Separation uses complete connected components, retaining all original triangles.
- **Bumper cars:** keep `arena.obj` fixed and move `car.obj` within the arena. Position and travel limits still need to be selected when placing the attraction.

The built-in rigs were not exported; these are rigid parts for the project's own interactions. This preparation adds no interaction code and places no new rides in Scene 1.

## Materials

Positions, normals, UV coordinates, and diffuse texture assignments are preserved. The project currently uses diffuse images; the original normal, roughness, and metalness images remain in `textures` for future shader work.

Several original diffuse images contain transparent decals. The current lighting fragment shader ignores alpha, so transparent areas can render as opaque rectangles. Alpha handling needs coordination with Member 3 before final appearance is approved.

The original purple, pink, and yellow colors are preserved in these exports. Recoloring to the project's approved palette is still pending.

## Verification

Verified on December 9, 2026 using the project's existing Assimp importer and OpenGL renderer:

- All four complete rides and all 24 separate part models loaded successfully with their image textures, without using the white fallback.
- GPU triangle counts matched every exported ride, and the separate parts retained every triangle of their complete model.
- Reassembled part renders matched complete-model renders: zero significant pixel differences for the sky drop and bumper cars, and less than 0.001% for the Ferris wheel and flying swings.
- No OpenGL errors were reported. Original FBX and texture image bytes were retained.

These checks cover prepared assets and their rest-pose assembly. In-game placement, interaction code, recoloring, and final material appearance remain pending.

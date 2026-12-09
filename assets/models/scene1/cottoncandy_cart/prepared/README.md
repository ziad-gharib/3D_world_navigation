# Prepared cotton-candy stall

Use `cotton_candy_stall.obj` with the existing `Model::loadFromFile` importer. Keep its MTL and the `textures` folder beside it. The original `../cotton_candy_stall.glb` is unchanged.

![Rendered through the current game loader and lighting shader](preview.png)

## Files

| File | Purpose |
| --- | --- |
| `cotton_candy_stall.obj` | Reduced model for the current external diffuse-texture loader |
| `cotton_candy_stall.mtl` | Two materials with relative image paths |
| `textures/material_palette.png` | The 14 original base colors converted from linear glTF values to sRGB image pixels |
| `textures/cotton_candy_sign.jpg` | Original embedded sign image extracted without re-encoding |
| `cotton_candy_optimized.glb` | Matching reduced geometry with the original material base colors, metallic/roughness and emission metadata |
| `preparation.json` | Counts, bounds, origin, colors, source/image hashes, optimizer settings and validation |

## Geometry and placement

- Original: **294,080 triangles**. Prepared: **107,551 triangles**, a **63.43% reduction**.
- Reduction is selective: 14 dense components are simplified; the other 56 source components retain their geometry. This preserves the panels, canopy, sign, wheels, trim and small details.
- The OBJ combines the components into two material meshes for drawing. It is a static assembled prop, without separate interaction parts.
- Node transforms are baked. Y is up. The origin is centered under the original bounds at ground height; the front sign faces approximately +X.
- Source bounds measure approximately **2.462 wide × 5.803 high × 6.023 deep** in exported units. These are source dimensions, not a room-sized placement. Uniform scale about **0.431** gives a 2.5-unit height; choose final placement when building the room.
- Geometry reduction changes surface detail. An earlier, more aggressive reduction was rejected after visual inspection because it damaged trim and panel shading.

## Colors and sign

All 14 original base colors are recorded and sampled from the palette image. This avoids the existing loader's lack of support for constant material colors. Source colors are preserved; matching the approved room palette remains a separate step.

The embedded sign artwork is upside down in its image file. The exported sign uses corrected planar UVs so the words read upright, replacing the source texture transform. Image bytes remain unchanged. OBJ and GLB UV conventions are handled separately; see the [glTF texture-transform specification](https://github.com/KhronosGroup/glTF/tree/main/extensions/2.0/Khronos/KHR_texture_transform) for its coordinate convention.

The current game shader displays diffuse textures with its existing lighting. It does not reproduce the original PBR metal, roughness or emissive glow appearance. Those material values remain in the GLBs for future lighting work.

## Verification — December 9, 2026

- Imported and rendered the OBJ through the actual project Model, Mesh and Shader classes using OpenGL 3.3 Core.
- Two external textures and two material draws were used, with exactly 107,551 GPU triangles and no OpenGL errors.
- Compared four views against the original geometry using identical corrected sign mapping, palette, camera, scale and lighting. Fewer than 0.20% of full-image pixels exceeded a summed RGB difference of 30 in each view. This comparison covers these views only.
- Checked finite positions, unit normals, UVs, valid indices, all 70 component records, all 14 colors, readable texture files and relative texture paths.
- Verified the original GLB hash and extracted JPEG hash are unchanged. The reduced GLB has matching geometry counts and preserved material values.
- Verification helpers and comparison images are under the local ignored `build/core-verification` folder. No production C++, shaders, CMake configuration or Scene 1 placement was changed for this preparation.

## Source and preparation

[Cotton Candy Stall](https://sketchfab.com/3d-models/cotton-candy-stall-b2b8525e3fec4dbe91d7f74e259e85c6) by **hdyeah**, listed under **Sketchfab Free Standard**. The original source license continues to apply to these prepared files.

Geometry candidates were generated with [gltfpack 1.3](https://github.com/zeux/meshoptimizer/releases/tag/v1.3), using a 0.20 triangle-ratio target, 0.001 error limit, attribute-aware and permissive simplification, retained names/materials, and no quantization. Only the selected dense components were taken from that candidate. Python, NumPy and Pillow handled extraction, palette conversion, selective assembly and OBJ/GLB export; Blender was not required.

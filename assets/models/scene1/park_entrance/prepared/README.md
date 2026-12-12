# Prepared entrance arch

Use `model.obj` with the existing model loader. Keep this folder inside `park_entrance`: its MTL references the original body JPG one folder above, plus `textures/material_palette.png` for the bulbs.

![Prepared entrance rendered through the project loader](preview.png)

## Files

| File | Purpose | Triangles |
| --- | --- | ---: |
| `model.obj` | Entrance with clear passage, two material meshes | 26,476 |
| `body.obj` | Entrance structure and decorations; central barriers removed | 21,184 |
| `bulbs.obj` | Bulbs separated for lighting work | 5,292 |
| Matching `.mtl` files | Relative diffuse texture paths and original emission metadata | |
| `textures/material_palette.png` | Original bulb base color converted into an image | |
| `parts.json` | Assembly positions | |
| `preparation.json` | Counts, dimensions, original colors, source hashes and verification | |

Use either the full model or its body and bulbs; do not draw both versions together. Both parts use assembly position **`(0, 0, 0)`** and the same parent transform.

The prepared entrance contains **26,476 triangles**. At the user's request, the central turnstiles, their rotating arms, posts and queue rails were removed: **49 disconnected components, totaling 6,820 triangles**. The platform, two towers, overhead arch and bulbs remain. Both `model.obj` and `body.obj` use this clear-passage version; the original downloaded OBJ remains unchanged.

Retained geometry was not decimated. The source body image and its UVs are unchanged, and the bulb base color is supplied through an external image so it works with the current loader. These are the source colors; matching the approved room palette remains a separate task.

The entrance is Y-up, centered at ground height, approximately **9.426 wide × 6.953 high × 2.900 deep** in source units. For example, uniform scale 0.5 gives about 4.713 units of width and 3.477 units of height. Choose the final scale and position while building the room.

## Verification — December 9, 2026

- Imported and rendered the assembled model and both parts through the actual project Model, Mesh and Shader classes using OpenGL 3.3 Core.
- Rendered exactly 26,476 triangles after barrier removal, with external diffuse textures, no fallback textures and no OpenGL errors.
- Reassembled body and bulbs with **0%** of image pixels exceeding a summed RGB difference of 30 in each of four tested views against the assembled export.
- Verified every retained triangle position against the original, the exact barrier-removal count, source texture UVs, unit normals, finite values, palette colors, relative diffuse image paths and unchanged source file hashes.
- Checks cover asset preparation; final room placement, approved colors and lighting remain pending.

## Lighting handoff

The current shader displays bulb color with ordinary diffuse lighting. Original emission remains in the prepared MTL and metadata, but **actual glow is not implemented**. Member 3 can use `bulbs.obj` separately when adding emission or glow. Source roughness, metallic and normal maps remain in the parent folder for future lighting support. No production shader or renderer changes were made.

## Source

[Grab3D Theme Park Entrance](https://grab3d.com/models/buildings/theme-park-entrance/), **CC0 1.0 Universal**, with the original license copied to `LICENSE.txt`. Original OBJ, MTL and images remain unchanged.

## December 12 surface finish

The runtime parts now use detailed surface images and projected UVs for formerly flat palette material sections. Existing artwork and colors are retained; positions, normals, topology, pivots and source files are unchanged. Earlier assembly-render comparisons describe the original preparation before this finish pass. Preparation and verification are in `docs/surface-materials.md`.

# Prepared popcorn cart

Use `model.obj` with the existing model loader. Keep this folder inside `popcorn_cart`: its MTL references the original body and lid JPGs one folder above, plus the new `textures/material_palette.png`.

![Prepared cart rendered through the project loader](preview.png)

## Files

| File | Purpose | Triangles |
| --- | --- | ---: |
| `model.obj` | Ready assembled cart, including the lid; open panes for the current opaque renderer | 28,972 |
| `body.obj` | Fixed cart without the movable lid or glass; includes wheels and bulbs | 28,012 |
| `lid.obj` | Separate kettle lid with a suggested hinge origin | 960 |
| `glass.obj` | Original glass, preserved separately for future transparency rendering | 368 |
| Matching `.mtl` files | External texture paths, opacity and emission metadata | |
| `textures/material_palette.png` | Original untextured material colors baked into an image | |
| `parts.json` | Part positions relative to the assembled cart | |
| `preparation.json` | Source hashes, dimensions, colors, export counts and verification | |

## Glass and colors

The original cart has 29,340 triangles. No geometry was decimated: all opaque triangles are in `model.obj`, and all 368 glass triangles remain in `glass.obj`.

The current game shader ignores material opacity and would draw solid panes over the popcorn. The ready assembled cart therefore has open panes. **Actual transparent glass is not implemented by this export.** `glass.mtl` retains the original opacity of **0.16**, and `preparation.json` records its original tint. Keep the glass out of the opaque draw until transparency is supported.

Body and lid images are unchanged, and their UVs are preserved. Wheel, tire, hub and bulb colors are converted from the source material RGB values to a small sRGB palette image. Original emission is retained in the MTL and metadata; the current shader still uses diffuse lighting. Matching the approved room colors remains a separate task.

## Lid assembly

Use either the assembled `model.obj`, or `body.obj` plus `lid.obj`. Loading both the assembled cart and a separate lid would duplicate the lid.

- `body.obj` position: `(0, 0, 0)`.
- `lid.obj` position: **`(0, 1.290222, -0.103134)`** relative to the assembled cart origin.
- Apply the same parent position, rotation and uniform scale to both parts. Translate the lid by its assembly position before rotating it around its local X axis.
- The origin is a suggested rear hinge chosen from the source lid bounds. A **-65 degree X rotation** was previewed successfully. Member 4 can tune the hinge and movement when implementing the interaction.
- The default export preserves the source lid pose, which is already tilted; it is not a newly modeled sealed lid.

![Separate lid rotated around the suggested hinge](lid-open-preview.png)

The cart is Y-up, centered at ground height, approximately **1.053 wide × 2.114 high × 0.895 deep** in source units. Final room placement remains separate.

## Verification — December 9, 2026

- Loaded and rendered the assembled cart, body, lid and optional glass through the actual project Model, Mesh and Shader classes using OpenGL 3.3 Core.
- Rendered exactly 28,972 triangles for the ready cart and 368 for the separate glass, with no fallback textures or OpenGL errors.
- Body and lid reassembled with **0%** of image pixels exceeding a summed RGB difference of 30 in each of four tested views against the assembled export.
- Verified every exported triangle position against the source, source texture UVs, unit normals, finite values, relative diffuse image paths, color swatches and unchanged source file hashes.
- These checks validate asset preparation, not the final room, lighting or interaction implementation.

## Lighting handoff

Member 3 retains ownership of lighting shaders. The future glass implementation should read its material opacity and tint, and draw glass with suitable alpha handling after opaque geometry. The current `Model` importer and shader do not consume opacity, emission, metallic/roughness or normal-map material values. Bulb glow and glass transparency remain pending; no shader or renderer changes were made for this preparation.

## Source

[Grab3D Popcorn Machine](https://grab3d.com/models/props/popcorn-machine/), **CC0 1.0 Universal**, with the original license copied to `LICENSE.txt`. Original OBJ, MTL, FBX and images remain unchanged. The original material and PBR maps remain available in the parent folder.

## December 12 surface finish

The runtime parts now use detailed surface images and projected UVs for formerly flat palette material sections. Existing artwork and colors are retained; positions, normals, topology, pivots and source files are unchanged. Earlier assembly-render comparisons describe the original preparation before this finish pass. Preparation and verification are in `docs/surface-materials.md`.

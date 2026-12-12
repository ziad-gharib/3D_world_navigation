# Ticket booth and shutter

`model.obj` and `model.mtl` are the prepared imported ticket booth, with the approved reference-derived texture paths. The original FBX, prepared booth geometry, and source textures are unchanged by the shutter addition.

## Project-authored shutter

| File | Purpose | Triangles |
| --- | --- | --- |
| `shutter.obj` / `shutter.mtl` | Fourteen cream slats, lower rail and brass handle | 216 |
| `shutter_frame.obj` / `shutter_frame.mtl` | Fixed navy guides and roller housing with brass trim | 60 |
| `shutter_palette.png` | Diffuse image palette for cream, navy and brass | - |
| `shutter_parts.json` | Part offsets, source units and animation note | - |

These files use centimetres to match the prepared booth. Apply the same 0.01 parent scale. The fixed frame uses the original booth origin; the panel's top pivot is at offset (-4, 223, 96.5). The runtime booth has -90-degree yaw, facing the central aisle. Rotate this offset with the booth: the panel position is (5.735, 2.42, 6.06), and both panel and frame inherit the same yaw. Scaling only Y from 1 to 0.025 retracts the panel beneath the housing; reversing it closes the window. This simple transform avoids sending a full-height panel through the roof.

The whole assembly has 3,399 triangles: the original booth's 3,123 plus 276 added triangles. It remains one unique ticket-booth object. The new shutter is project-authored geometry, not another downloaded model. See [Scene 1 interactions](../../../../../docs/scene1-interactions.md) for controls, timings, cameras and verification.

The original booth is assetfactory's [Amusement Park ticket booth](https://sketchfab.com/3d-models/amusement-park-ticket-booth-63b99ec95d204ee9b13cfc0d4355de1f); its source license continues to apply to the imported model.

## December 12 surface finish

The runtime parts now use detailed surface images and projected UVs for formerly flat palette material sections. Existing artwork and colors are retained; positions, normals, topology, pivots and source files are unchanged. Earlier assembly-render comparisons describe the original preparation before this finish pass. Preparation and verification are in `docs/surface-materials.md`.

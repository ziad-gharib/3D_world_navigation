# Prepared user-supplied windows

`window_1.obj` and `window_2.obj` preserve the two static variants in `../source/window_Wooden.fbx`, with 1,815 triangles and six material meshes each. The second variant's sash is raised in its source pose.

The FBX does not reference its supplied images, so both MTL files explicitly bind the original `../textures/BaseColor.png` to the wood. `glass_color.png` preserves the original glass material's diffuse color as an image for the current diffuse-only loader. Glass is currently opaque. Metallic and roughness maps remain in `../textures` for later shader support.

Coordinates are converted from centimeters to meters; node transforms are baked; each window is centered at its base. UVs and all source triangles are retained, with normals transformed and normalized. The FBX and its textures are unchanged, with hashes and dimensions recorded in `preparation.json`. Its source animation is not played by the current importer.

Scene placement and team handoff are documented in `../../room/README.md`.

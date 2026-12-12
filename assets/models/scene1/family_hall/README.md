# Family entertainment hall

Scene 1 now uses the [approved family-center concept](../../../../docs/references/family-center-approved.png). Tab switches between the hall and Scene 2's arcade from anywhere. The door, surround and ARCADE banner were removed at the user's request on December 12.

The hall measures **24 × 24 units**, with the ceiling underside at **8 units**. Player bounds are -11.1 to +11.1 in X/Z. Spawn is (0, 0, 8.1), looking toward -Z. The existing eight amusement models and seven interactions are retained; their spacing and spectator cameras have moved with their assemblies.

## Architecture

All new architecture is project-authored, textured box geometry. It does not add extra unique amusement models to the required model count.

| File | Purpose |
| --- | --- |
| `walls.obj` | Plaster walls with side-window openings and a continuous back wall |
| `ceiling.obj` | Flat plaster ceiling |
| `wall_panels.obj` | Forest-green lower panels, ivory caps, navy skirting and brass trim |
| `columns_beams.obj` | Square perimeter columns and a simple ceiling beam grid |
| `ceiling_lights.obj` | Nine brass-framed warm light panels |
| `floor_borders.obj` | Perimeter brass strips; the burgundy floor lines were removed |
| `daylight.obj` | Pale backdrop visible through the imported transparent windows |
| `fence.obj` | Enlarged version of the existing low-fence design, with the same clear gateway |
| `geometry.json` | Box and triangle counts; 4,214 triangles across these environment exports |

The floor uses the existing textured ground-plane renderer. Windows remain the user's two imported window models at scale 3. The former doorway is filled with matching plaster and lower panels; original door and sign assets remain available but are not loaded. Window-wall openings fit the glass region; trim overlaps the openings. Original room and source model files remain available.

Regenerate these architecture assets with `python tools/build_family_hall.py`. The helper uses Pillow and requires the two downloaded diffuse images listed below. It is an offline preparation tool, not a runtime or CMake dependency.

December 12 surface update: hall trim, fence, columns and light fixtures now use generated painted-wood/metal detail images and projected UV coordinates, replacing the former constant palette sampling. See `docs/surface-materials.md` for the preparation steps and unchanged geometry checks.

## Textures and credits

Images are under `assets/textures/scene1/family_hall`. MTL paths are relative and use the existing diffuse/emission renderer.

- [Interior Tiles](https://polyhaven.com/a/interior_tiles), **Charlotte Baglioni / Poly Haven**, CC0. The unmodified 2K JPEG diffuse is `interior_tiles_diff_2k.jpg`.
- [White Plaster 02](https://polyhaven.com/a/white_plaster_02), **Rob Tuytel / Poly Haven**, CC0. The unmodified 2K JPEG diffuse is `white_plaster_02_diff_2k.jpg`. `ivory_plaster.png` is a warm, low-contrast painted derivative retaining its surface grain.
- `hall_palette.png`, `green_panel.png`, `arcade_sign.png`, and `window_daylight.png` are project-authored images.
- `ivory_surface.png`, `forest_surface.png`, `navy_surface.png`, `brass_surface.png`, `burgundy_surface.png` and `light_surface.png` are project-authored detailed surface images. The old palette remains as a preparation reference.
- Poly Haven asset license: [CC0](https://polyhaven.com/license).

## Integration

Scene 1 setup and these assets remain Member 1's work. The scene name is `Scene 1 (Family Entertainment Hall)`. Member 3's LightManager recognizes this name with a warmer, broader ambient fill; normal horror dimming still applies. Scene 2's lighting selection is unchanged.

Member 2's navigation APIs and Member 4's interaction contracts are unchanged. Scene switching uses Tab from anywhere. There is no physical doorway or banner in the current scene.

Current model placement and route data are in [layout.json](../room/layout.json). Controls and updated cameras are in [Scene 1 interactions](../../../../docs/scene1-interactions.md). Player collisions are now implemented using scene-specific box bounds; see `docs/player-collisions.md`. External-camera obstacle avoidance remains with Member 2.

## Verification — December 11, 2026

- Debug build passed, with native rendering through the actual importer, meshes and lighting shaders.
- All eight imported amusement assemblies retain their expected triangle totals, rest on the floor, fit inside the expanded ride area and remain below the hall beams. Their XZ bounds do not overlap.
- A one-unit-wide route from the entry toward the arcade door clears the seven solid amusement-object bounds; the existing entrance arch retains its previously cleared central gateway. These geometric checks do not add collision response.
- All diffuse image paths resolve within the repository and decode correctly. Both downloaded JPEGs are 2048 by 2048; original hashes are recorded with their credits.
- All seven interactions, including sky drop, pass timing/reset checks at 30/60/144 FPS, camera restoration and player framing at their updated approaches.
- Hall ambient light dims in Horror Mode; the hall fill does not change the arcade's lighting selection.
- Full-application rendering and resource cleanup passed: zero OpenGL errors; 908 buffers, 454 VAOs, 212 textures and one shader program released before context destruction.

The [actual game overview](../../../../docs/references/family-hall-in-game.png) is rendered from the real scene, rather than generated concept art. Additional close views, animation captures and verification helpers remain in the ignored `build/core-verification` directory.

## December 12 door removal

Removed the door and its complete labelled surround from Scene1Builder. Regenerated the back wall and its lower green panels/skirting as continuous surfaces. The hall generator no longer creates the entrance sign or surround. The eight amusement models, seven interactions, room bounds and Tab-switch behavior remain in place.

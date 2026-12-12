# Detailed surface materials — December 12, 2026

The project description requires textures on every model and explicitly excludes flat colors alone. The updated materials use images with surface variation and UV coordinates spread across their surfaces. They no longer use a single palette pixel for an entire fence, shutter, or other affected material.

## Hall and fence

`tools/build_family_hall.py` now generates six deterministic surface images using `tools/surface_materials.py`. Ivory and forest finishes have painted wood grain. Navy, brass, burgundy and light finishes have fine linear surface detail. The existing color scheme is retained.

Hall OBJ faces use projected UV coordinates instead of identical palette coordinates. The fence, columns, trim, light fixtures and sign surround are therefore textured across their surfaces. Plaster, floor tile, panel, sign and daylight images remain in use.

## Imported props and ticket shutter

`tools/prepare_surface_textures.py` prepares the flat material sections in runtime parts for the ticket shutter/frame, cotton-candy cart, popcorn cart, entrance, arcade cabinet, gaming chair, trophy and vending machine. New images are under `assets/textures/surfaces`; each MTL references its own required image through a relative path.

The tool retains the original palette's color regions, adds fine surface detail within those regions, and gives formerly constant-UV faces projected UVs within their own color region. Existing nonconstant UV faces keep their original coordinates. Materials sampling just one point of a larger image receive a detailed surface image in the same sampled color. Candy uses a fine fiber pattern. Transparency materials are excluded.

Existing artwork, such as cart signs and machine screens, is retained. Source FBX/GLB files and original downloaded images are not modified. OBJ geometry, normal values, vertex/normal face indices, object placement, collision bounds and animation pivots are unchanged. The matching asset preparation READMEs record this later finish pass; earlier render comparisons describe the original preparation.

## Regeneration and running

Run `tools/build_family_hall.py` to regenerate the hall, followed by `tools/prepare_surface_textures.py` to prepare the imported parts. Python and Pillow are offline preparation dependencies. The second tool is safe to run again on already-prepared parts and leaves them unchanged.

The game and CMake use the exported OBJ/MTL/PNG files directly. These Python tools are not required to compile or run the exported project.

## Verification

- Checked 32 OBJ exports before and after preparation: vertex positions, normal values and face topology match exactly.
- Re-running the imported-surface preparation produces no further modifications.
- Actual native loading and rendering found no fallback-white material meshes.
- The runtime inventory now has no object composed entirely of constant-UV meshes.
- Surface detail is intentional and restrained to retain the reference colors. The images contain visible spatial variation rather than single-color swatches; source images remain available for comparison.

Current camera and animation verification is recorded in `docs/project-review-2026-12-12.md`.

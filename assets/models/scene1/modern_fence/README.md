# Modern room fence

This is a project-authored environment asset, created for the user's request for a modern fence. It is not a downloaded amusement model and does not count toward the eight required props.

The design uses narrow vertical timber slats, slim navy posts/rails, a continuous wood handrail and small brass caps. All pieces are simple boxes, combined into an OBJ with **2,208 triangles and three material meshes** for efficient drawing.

- Side fences: `X = ±8.25`, from `Z = -7.6` to `6.4`.
- Front fence: `Z = 6.4`, with entry posts at `X = ±2.6`.
- Clear distance between entry post bodies: about 5.06 units, fitting the 4.713-unit-wide entrance arch.
- Maximum height: 1.15 units. The back stays open for the Scene 2 route.
- Wood uses the existing Poly Haven floor image; `palette.png` supplies navy and brass colors. Keep the MTL and image paths intact.
- Load `model.obj` at identity position/rotation/scale. The fence is already authored in room coordinates.
- `s1_modern_fence` has horror motion disabled. Player collision remains Member 2's integration work.

Geometry was generated with ordinary box/loop construction using the local helper `build/core-verification/create_modern_fence.py`. Bounds and source design values are recorded in `geometry.json`. The assembled fence was loaded and rendered in the actual scene with no OpenGL errors, and its central opening was checked for clearance.

# Simple visitor

Original project-authored low-poly character, replacing the previous hoodie-boy
model at runtime. The original asset remains untouched.

- Seven joint-local OBJ parts, loaded with the existing Assimp model loader.
- Every rounded-box component is closed, with explicit normals and UVs.
- `visitor_atlas.png` is an opaque RGB texture with clothing detail and a face.
- Y-up, +Z-forward, feet at floor level, approximately 1.82 units tall.
- Arms and legs share mesh assets on the left/right; they form one character.

`tools/build_simple_player.py` reproduces the OBJ, MTL and texture files using
Python and Pillow. Python is not required to run the game.

`Player.cpp` animates the shoulder/elbow and hip/knee transforms. Phase is based
on actual distance traveled after boundary clamping. Idle and interaction lock
blend back to rest. Foot targets stay above the floor; simple two-segment leg
geometry keeps the knees connected during forward, backward and sideways steps.

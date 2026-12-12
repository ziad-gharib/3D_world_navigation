# Player collisions

Implemented at the user's request on December 12, 2026. Movement and collision response remain Member 2's responsibility. Member 1's Scene1Builder and Member 4's Scene2Builder supply their own obstacle bounds. Existing shared Scene/SceneObject/Transform contracts are unchanged.

## How movement works

The visitor uses a simple upright rectangular body: 0.45 units from its centre to either side, with a height of 1.85 units. The old fallback cube uses a 0.35-unit radius. Collision tests include this width, so the player's centre stops before the visible object rather than entering it.

`Player::update()` computes the requested movement using the existing normalized direction and time-based speed. `moveWithCollisions()` divides this movement into steps no larger than 0.10 units. Each step checks X and Z separately. If X is blocked but Z is clear, Z movement continues; this gives ordinary wall sliding. Small steps prevent passing through a thin fence during a long frame.

The original room-boundary clamp remains. The existing bump sound is triggered on first contact with either a boundary or an obstacle. The walking animation still uses actual displacement, so holding a movement key against an obstacle settles the character instead of walking in place. Interaction focus still locks movement.

## Where the boxes come from

- `Member2_NavigationUI/Collision.h` defines the small `CollisionBox` structure and ordinary helper functions.
- `Collision.cpp` checks overlaps and converts each object's original box into its current position. It applies only the change from the original model matrix, because the supplied bounds already include the model's original scale and rotation.
- `Scene1Builder::buildCollisionBoxes()` supplies the ride/stall bodies, two entrance posts, four fence sections and ten perimeter-column bases.
- `Scene2Builder::buildCollisionBoxes()` supplies all nine arcade/furniture objects, including the prize table and trophy.
- `main.cpp` stores a separate list for each scene, updates horror transforms before collision checks, and passes the active scene's current boxes to the player.

The boxes follow interaction and horror transforms without changing the original placement. If an animated prop reaches a stationary player, the player is pushed to the nearest available edge instead of becoming trapped inside it. Interaction movement lock takes precedence, including over this push-out step.

The entrance's centre and low floor plate are deliberately left open. Floor, ceiling, overhead signs and window backdrops are not solid player obstacles. Room boundaries stop movement outside the hall or arcade.

## Editing placement

Box offsets in the builders are measured in room units relative to each object's original position. Moving an object in its builder moves its box automatically when the scene is rebuilt. If its original scale, yaw or geometry changes, adjust its footprint measurements as well. Narrow structures, such as the entrance and fence, use separate boxes rather than one box across their openings.

These are conservative rectangular approximations. Curved rides and furniture can stop the player a little before the mesh. The feature does not add jumping, climbing onto ride platforms, or collision avoidance for the third-person camera.

## Verification

`tests/player_collision_checks.cpp` exercises the actual Player::update function with test-only keyboard input; it never sends desktop keyboard events. It also builds both actual scenes and checks collision boxes, clear spawns, the entrance/fence and reachability of every interaction using the full visitor footprint.

The standalone test CMake project is under `tests`. Configure it into `build/collision-tests`, build Debug, then run CTest from that build directory with the Debug configuration. The ordinary game build does not compile this harness.

Verified with the Debug x64 build: the collision suite passed with zero failures, using 23 hall boxes and nine arcade boxes. Checks covered movement at 30/60/144 FPS, a two-second movement step, four-sided blocking, diagonal sliding, stationary overlap recovery, overhead clearance, transformed boxes, both spawns, the entrance/fence, and all seven hall plus four arcade interactions.

The actual game rendering/lifetime check also passed: 248 draw calls, zero OpenGL errors, matching graphics-resource creation/deletion counts, and no deletion after context destruction.

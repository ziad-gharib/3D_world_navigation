# Scene 1 interactions

Implemented December 11, 2026, at the user's request. Scene 1 now has seven interactive amusement objects. Interaction logic remains Member 4's module; the prepared models and Scene 1 setup remain Member 1's. Camera, player, shared types, and Scene 2 contracts are unchanged by these additions.

The December 11 family-center rebuild moves whole ride assemblies and their spectator cameras together. Timings and interaction behavior below are unchanged.

## Starting and finishing

Walk near an object, face it, and press **E**. The existing distance and viewing-angle checks select one object. Approaching alone does not start an animation. E cannot restart an active interaction. Movement pauses, and each object uses its own spectator camera with the player visible. Completion restores the original pose and previous camera mode. Tab cancels and resets linked moving parts before changing scenes.

Suggested approaches (yaw is the player's horizontal facing angle):

| Object | Player position | Suggested yaw | Max eye-to-target distance | Viewing angle | Duration |
| --- | --- | --- | --- | --- | --- |
| Ferris wheel | (-7.0, 0, -4.9) | -90 degrees | 3.2 | 40 degrees | 10 seconds |
| Popcorn cart | (-7.6, 0, 3.1) | -90 degrees | 2.8 | 40 degrees | 4.5 seconds |
| Cotton candy | (-7.6, 0, 7.2) | -90 degrees | 2.6 | 40 degrees | 6 seconds |
| Flying swings | (5.85, 0, -4.55) | -72 degrees | 3.2 | 40 degrees | 8 seconds |
| Bumper cars | (2.13, 0, 2.26) | -20 degrees | 3.0 | 40 degrees | 8 seconds |
| Ticket shutter | (4.1, 0, 6.0) | 0 degrees | 2.6 | 40 degrees | 4.5 seconds |

The existing [sky-drop interaction](sky-drop-interaction.md) is the seventh object in this list, using translation. Scene 1 uses translation, rotation, and scaling.

## Ferris wheel

`Scene1Builder.cpp` loads the existing `frame.obj`, `wheel.obj`, and sixteen `cabin_01.obj` through `cabin_16.obj` files. Offsets come from the prepared `parts.json`; scale remains 0.12. Together they remain one unique ride with 20,084 triangles.

The wheel rotates 360 degrees around its local Z axle over ten seconds, easing into and out of the movement. Its support frame stays still. In `InteractionSystem.cpp`, a simple indexed loop moves each cabin suspension point around the same axle using sine and cosine. Cabin orientation stays unchanged, so the cabins hang upright. Completion and cancellation reset all cabin offsets as well as the wheel angle.

Camera: position (-2.9, 3.4, -1.6), target (-7.0, 2.3, -7.2). Prompt: **Start the Ferris Wheel**. Runtime wheel ID: `s1_ferris_wheel`; frame ID: `s1_ferris_frame`; cabin prefix: `s1_ferris_cabin_`.

## Popcorn cart

The existing `body.obj` and `lid.obj` replace the assembled `model.obj` at runtime. The lid's hinge offset is (0, 1.290222, -0.103134) before the existing 1.2 scale. All 28,972 opaque triangles and their current textures remain. The original separate glass export is unchanged.

The lid rotates -65 degrees around local X, opening for 1.8 seconds, staying open for 1.44 seconds, and closing for 1.26 seconds. This reuses the existing partial-rotation animation curve. The body and hinge position stay fixed.

Camera: position (-5.2, 2.35, 3.3), target (-7.6, 1.35, 1.2). Prompt: **Open the Popcorn Kettle**. IDs: `s1_popcorn_cart` and `s1_popcorn_lid`.

## Cotton-candy cart

New `body.obj`, `head.obj`, and `candy.obj` exports partition the current prepared OBJ without further simplification. UVs, normals, approved material colors, and all 107,551 triangles are retained. The original GLB and assembled OBJ remain unchanged. `parts.json` records pivots, source node names, bounds, and the input OBJ hash.

The gold display puff shrinks to 15% over 0.9 seconds, then grows smoothly back to its original size over 3.9 seconds and remains full-size for the final 1.2 seconds. Its pivot is at the stick tip, so the cart and stick stay still. The machine head spins four full turns about local Y over the same six-second cycle. The bowl, canopy, cart body, and other candy displays stay still. This is a transform animation of the prepared parts; no particles are added.

Camera: position (-10.0, 2.2, 7.2), target (-7.6, 0.9, 5.5), looking down into the machine bowl from inside the fence. Prompt: **Make Cotton Candy**. IDs: `s1_cotton_candy`, `s1_cotton_candy_head`, and `s1_cotton_candy_floss`.

## Flying swings

`base.obj` stays fixed; `rotor.obj` contains the canopy, chains, and seats. The existing parts metadata supplies the rotor offset. Rotation about local Y makes two full turns over eight seconds, easing into and out of the motion. All 15,642 original triangles and their existing textures remain. The chains and seats rotate as a rigid group; this does not simulate outward seat swing or chain physics.

Camera: position (1.7, 3.0, -3.9), target (7.0, 1.9, -7.5). Prompt: **Start the Flying Swings**. IDs: `s1_flying_swings` (fixed base) and `s1_flying_swings_rotor` (moving).

## Bumper cars

The entire attraction is rotated -45 degrees about Y, so the logo side faces diagonally inward toward the central walkway. The original logo normal was already angled in the source mesh; the final logo faces approximately (-0.941, 0, 0.337) in room coordinates. Both the arena and car use the same parent rotation, and the car's assembly offset is rotated before placement.

`arena.obj` stays fixed; `car.obj` turns 90 degrees over 0.96 seconds, drives a small circuit over 6.08 seconds, and turns back to its original orientation over 0.96 seconds. The circuit has 0.55-unit radii in the arena's local XZ plane and returns to the starting point. World-space movement offsets rotate with the arena. The car's heading follows the circuit; its height stays unchanged. Source geometry retains all 19,350 triangles, with no duplicate car added.

Camera: position (2.0, 3.1, 4.6), target (6.5, 1.0, 0.5). Prompt: **Drive the Bumper Car**. IDs: `s1_bumper_cars` (fixed arena) and `s1_bumper_car` (moving). The interaction target is the centre of the visible BUMPER CARS logo, at approximately (4.7655, 1.7105, 1.3174), with the source logo offset rotated and scaled with the arena. Approach the logo side and face it before pressing E. The existing 3-unit distance limit and 40-degree facing requirement remain in place for this interaction; other interactions keep their existing rules.

## Ticket-booth shutter

The original imported booth OBJ is unchanged. Project-authored `shutter.obj` adds fourteen warm cream slats, a lower rail, and a brass handle (216 triangles). `shutter_frame.obj` adds fixed guides and a dark roller housing with brass trim (60 triangles). Their diffuse colors come from `shutter_palette.png`, with ordinary OBJ/MTL texture loading. Together with the booth, this remains one amusement object with 3,399 triangles.

The shutter uses a pivot at the top of the front service opening: source offset (-4, 223, 96.5), scaled by the booth's existing 0.01 scale. Y scaling retracts it to 2.5% height beneath the fixed housing, leaving the top edge and panel width fixed. It opens for 1.8 seconds, holds for 1.44 seconds, then closes for 1.26 seconds. This is a simple roller-style transform animation, rather than a simulated roll of individual slats. The generic scale shimmer is disabled for this part so it remains stationary when open and never flips to a negative scale.

The booth, frame and shutter are rotated -90 degrees about Y so the shutter faces the central aisle (-X), as requested. The shutter assembly offset is rotated with the booth.

Camera: position (2.6, 2.8, 3.1), target (6.6, 1.55, 6.1). Prompt: **Open the Ticket Shutter**. IDs: `s1_ticket_booth`, `s1_ticket_shutter_frame`, and `s1_ticket_shutter`.

All components of these interactive assemblies have horror motion disabled to keep their pivots and fixed bodies aligned. The entrance arch retains its existing horror setting.

## Verification

Local native checks use the actual Scene 1 builder, importer, mesh renderer, lighting shaders, player, camera, and interaction engine. Helpers and render captures are in the ignored `build/core-verification` directory.

- Verified triggering, proximity-only inactivity, facing/distance rejection, repeated E protection, animation phases, fixed bodies, upright cabin orbit, and completion/reset at 30, 60, and 144 FPS.
- Verified cancellation resets linked parts and restores all five previous camera modes.
- Rendered the new focus views with the watching player; checked the player's bounds fit at the suggested approaches. These are fixed showcase cameras, not collision-aware cameras for arbitrary approach positions.
- Compared resting part assemblies against original assembled models. Popcorn and cotton candy had no pixels exceeding summed RGB difference 30; Ferris differed at two of 921,600 pixels (0.000217%). GPU triangle totals match exactly.
- Checked that horror motion leaves these multipart assemblies aligned and that the existing sky-drop behavior still passes its checks.
- Added native checks for the ticket shutter, rotated bumper arena/car, and swing rotor: all animation phases, distance/angle rejection, repeated E, 30/60/144 FPS completion, cancellation from five camera modes, and watching-player framing passed. Rendered closed/open/closing shutter, moving car, and turning swings were inspected.
- Reassembled bumper-car renders match the rotated original exactly; swing-part assembly has maximum summed RGB difference 3 per pixel. GPU triangle totals match the original rides and the booth plus its added shutter parts.
- Checked the full car mesh against the actual four arena-floor edges over 241 circuit samples, plus stationary turn samples; the minimum circuit clearance exceeds 0.26 units. The rotated arena stays inside the room and separate from the swings and booth.
- Final Debug build and native room-fit checks passed. The earlier Ferris-wheel, popcorn and cotton-candy interaction checks also passed. Full-app cleanup reported zero OpenGL errors and released all 640 buffers, 320 VAOs, 191 textures and one shader program before context destruction.

The family-hall rebuild was checked again at the new placements: all seven interactions passed, including distance/angle gates, timing at 30/60/144 FPS, resets and spectator-camera framing. Native room-fit and whole-application cleanup passed with zero OpenGL errors; current architecture, texture credits and the actual game preview are in `assets/models/scene1/family_hall/README.md`.

Player collisions were added December 12. All interaction targets remain reachable around the solid footprints; the bumper-car approach above now stands clearly outside the arena and faces its logo.

December 12 acceptance fixes: focus cameras were tightened and checked against animated geometry at three phases. The watching visitor remains in frame at the documented approaches. Popcorn has a second showcase side at (-10.0, 2.35, 3.3), selected when the visitor would otherwise stand in front of the kettle. Animation timings, input gates and resets are unchanged. Flat prepared materials now use detailed images and nonconstant UVs; see `docs/surface-materials.md`.

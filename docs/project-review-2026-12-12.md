# Project description review — December 12, 2026

Reviewed repository commit `6037763` against all five pages of `C:/Users/MR/Downloads/Graphics description.pdf`. The original historical attachment name `graphics description 2.pdf` is not currently present at its supplied location; the available project description is titled **Project 2 — 3D World Navigation**, DMET 502, Winter 2026, with a December 12 deadline.

**Initial review result: the main game features exist and the application builds and renders, but the project cannot yet be marked fully compliant.** Confirmed overview-camera and interaction-framing problems remain. Texture appearance, repeated scenery, and submission deliverables also need attention. No production code or assets were changed during the initial review; the later authorized fixes are recorded below.

## December 12 implementation update

The user subsequently authorized fixing the four implementation gaps. These changes are applied and verified:

| Gap | Resolution |
| --- | --- |
| Hall overview obstruction | Camera cutaway rules use the current hall object IDs; Top/Front/Side views show the attractions, with the complete shell restored during navigation. |
| Interaction framing | Scene 1 cameras were reframed around the full assemblies; the claw-machine target includes its imported mesh offset and full lift. Trophy/statue views were also corrected. Popcorn switches to the opposite showcase side when the visitor would obscure the kettle. |
| Flat palette-only appearance | Hall finishes now use painted wood/metal images and projected UVs. Prepared flat material sections across both scenes use detailed surfaces while retaining colors and artwork. Geometry/normal/topology checks passed for 32 OBJ exports; no runtime object is composed entirely of constant-UV meshes. |
| Outdated navigation tests | The two sky-drop test positions are corrected in the actual repository test. Regression coverage now checks the current hall IDs and animated interaction framing. |

Verification after the fixes: Debug and Release builds passed, the unmodified Member 2 CTest suite passed **628 checks**, the collision CTest suite passed, and the additional project audit passed **647 checks**. Animated geometry was checked at multiple phases, including full claw lift; the visitor remains in frame at the documented seven Scene 1 approaches. Surface preparation is repeatable and does not modify the positions, normals, topology or pivots of the models. The actual-main rendering/lifetime check also passed after the fixes: 248 draw calls, zero OpenGL errors, matching creation/deletion counts for 919 buffers, 460 VAOs, 224 textures and two programs, and no deletion after context destruction. All eight audio clips loaded.

[Verified overview views](references/scene-overviews-verified.png) and [verified interaction views](references/interaction-framing-verified.png). Surface details and regeneration steps are in [surface-materials.md](surface-materials.md).

The findings below are the original review record. Its submission/video and strict no-repeated-scenery questions are separate review items.

## Findings, in priority order

### 1. Scene 1 front and side views hide the contents behind the hall walls

Page 3 requires overview buttons to frame the whole scene. Actual front and side captures show the outside wall covering most of the attractions.

`Camera::shouldRenderObject()` in `src/Member2_NavigationUI/Camera.cpp` still excludes old IDs such as `s1_front_wall` and `s1_side_wall_...`. The current builder creates `s1_hall_walls`, which is therefore still rendered. The ceiling-light filter similarly uses `s1_ceiling_lights`, while the actual ID is `s1_hall_ceiling_lights`.

**Owner:** Member 2, coordinating the current architecture IDs with Member 1. Update the overview visibility rules for the hall architecture; retain the complete hall during normal navigation.

Evidence: [current camera views](../build/project-review/scene-views.png), [front view](../build/project-review/scene1-mode3.png), [side view](../build/project-review/scene1-mode4.png).

### 2. Interaction cameras do not consistently make the object the main subject

Page 2 requires the interactive object to occupy most of the camera view. All 11 interaction animations work, but rendering confirms presentation problems:

- **Scene 2 claw machine:** the upper machine is cut off during its upward animation. Its fixed camera target uses the object's base Z, although the imported geometry is offset in Z; translation raises the top farther outside the view. See `Scene2Builder.cpp`, the `s2_claw_machine` interaction camera and target.
- **Scene 1 popcorn:** the cart appears small, and a valid player approach can put the visitor in front of the kettle. The current fixed spectator camera does not guarantee an unobstructed view from all allowed player positions.
- Other Scene 1 cameras show considerable surrounding room. They should receive a closer framing pass, particularly the sky drop and flying swings, before claiming the “most of the camera's view” requirement is satisfied.

**Owners:** Members 1 and 4 for scene-authored focus positions; Member 2 for any necessary camera behavior. Keeping the player visible is compatible with the requirement, provided the animated object remains the main subject.

Evidence: [all interaction views](../build/project-review/focus-contact-sheet.png), [claw machine](../build/project-review/focus-s2_claw_machine.png), [popcorn](../build/project-review/focus-s1_popcorn_lid.png).

### 3. Texture binding passes, but some surfaces are still effectively flat colors

Page 1 explicitly says flat colors alone do not meet the texture requirement. The asset scan found **184 diffuse references to 81 unique images in 64 material files**, with no missing or undecodable image. The runtime inventory found **zero fallback-white material meshes**.

However, all vertices of several meshes sample the same UV coordinate in a palette. These parts have a texture bound but receive only a single color from it. The clearest examples are the complete modern fence, ticket shutter/frame, floor borders, and ceiling-light geometry. There are also constant-color material sections on imported props. `tools/build_family_hall.py` deliberately generates identical palette UV coordinates for these materials.

**Assessment:** assets load correctly, but merely storing flat colors in a PNG does not establish compliance with the visual-texture requirement. Add actual surface detail where appropriate, such as wood grain on the fence and painted/metal detail on the shutter. A uniform light-emitting panel or glass pane is naturally different from an entire prop made from flat palette colors; review the finished model, not just whether a sampler exists.

**Owners:** Members 1 and 4 for their assets; Member 3 if shader/material changes are necessary.

Evidence: [runtime model inventory](../build/project-review/runtime-models.csv).

### 4. The checked-in navigation regression suite has an outdated interaction position

The unmodified `tests/member2/checks.cpp` fails at “real scene interaction triggers.” Its Scene 1 position `(-0.84, 0, -4)` is now **4.43 units** from the sky-drop target, exceeding the **3.2-unit** limit. Refusing the interaction is the correct game behavior.

For this review only, a copy under ignored `build/project-review` changed those two test positions to `(-0.84, 0, -5.8)`. That copy passed **512 checks** against freshly compiled game object files. The checked-in test itself remains unchanged and still needs updating.

**Owner:** Member 2. This is stale test data, separate from the overview-rendering problem, which the existing suite fails to detect because it checks obsolete wall IDs rather than visibility of the current hall.

### 5. The strict no-repeated-model clause needs a scenery check

The inventory contains eight distinct main imported amusement assemblies in Scene 1 and nine distinct imported props in Scene 2. SHA-256 comparison found no identical files among those 17 primary models. Moving ride components and the visitor's body parts are assemblies, not additional unique props.

Scene 1 does render `daylight.obj` twice using the same `Model` instance, as `s1_daylight_0` and `s1_daylight_1`. The windows are two variants of one source asset. These are supporting scenery and do not inflate the eight-prop count, but the PDF's unqualified no-repetition wording means blanket compliance should not be claimed without resolving how scenery is treated. Distinct files alone also cannot prove two assets are visually distinct models.

### 6. Video, submission, and the document's AI restriction are not covered by a successful build

- No submission video was found in the repository. A video may exist elsewhere; this review cannot confirm it. Pages 4–5 require **2–5 minutes**, with voiceover describing the game, its aim, and how to play. The sequence must include university name/logo, course/semester, project name, student names, game content, then a thank-you ending.
- No final source ZIP was found at the repository root. Confirm the requested `[Team name]-[Name of one team member].zip` naming, source contents, Drive access, and the submission form. The PDF says assets do not need to be submitted. No upload, sharing, or submission was performed in this review.
- The stated deadline is **December 12, 2026, 11:59 PM**.
- Page 5 explicitly states **“AI is strictly not allowed.”** The earlier assistance in this conversation includes AI-written code and generated assets. This is a separate course-rule issue that cannot be certified compliant by technical testing; clarification from the course staff is needed.

## Original requirement-by-requirement status

| Description requirement | Review result |
| --- | --- |
| Two different scenes under one theme | Implemented: amusement hall and arcade/lounge within family entertainment. Realism remains a visual assessment; Scene 2 currently has props and a floor without surrounding hall architecture. Walls are not separately mandated. |
| Minimum eight imported models per scene | Present: eight primary amusement assemblies and nine arcade/furniture props. Ground, architecture, player parts, and animation components were not used to inflate those counts. |
| No repeated models | Primary file comparison passed; supporting scenery caveat above. |
| Textures on every model; no flat-colors-only substitutes | Images resolve and render; palette-only surface caveat above. |
| Own model matrix for each object | Implemented by `SceneObject::getFinalModelMatrix()`; translation, rotation, and scale are uploaded before drawing. |
| Ground surface | Present in both scenes: imported-image floor in Scene 1; generated checker texture on Scene 2 floor. |
| Four room boundaries | Implemented and tested, including player width. Model collisions and sliding are also present, although the description specifically requires room boundaries. |
| Keyboard-only forward/backward/left/right navigation | Implemented and tested. |
| Arrow-key viewing in four directions | Implemented, with pitch limits; turning checks passed. |
| Time-based movement | Verified at 30, 60, and 144 FPS, including normalized diagonal speed. Frame delta is capped at 0.1 seconds for stalled frames. |
| Four interactive imported objects per scene | Exceeded in Scene 1 with seven; Scene 2 has four. |
| Visible response and multiple animation types | All 11 cycle/reset checks passed. Scene 1 uses translation, rotation, scaling; Scene 2 also uses color tint. |
| Designated interaction key, distance and viewing-angle gates | E key wired in main; valid targets trigger, invalid distance/facing does not select the tested object. |
| Object-specific interaction ranges and cameras | Present in both builders. Reusing a numerical angle limit is not prohibited. |
| Automatic focus camera | Implemented with smooth transition; framing issues above. |
| Object reset and normal camera return | All 11 interactions tested at 30/60/144 FPS from all five navigation camera modes. Cancellation resets linked parts. |
| Player model | Present: imported textured visitor parts, animated walking; no fallback model was needed. |
| Free scene switching by key at any time | Tab integration cancels active interaction, resets outgoing horror offsets when active, switches scene and resets player/camera. No requirement to open or physically pass through a door; that remains an optional visual feature. |
| First-person and third-person cameras | Implemented and tested. First-person hides the visitor; other views render it. |
| Four visible view buttons | Top, Front, Side, Perspective implemented, with keyboard and mouse handling and responsive layout. |
| Whole-scene overview framing | Projection/frustum calculations exist; Scene 1 front/side visibility fails because walls remain visible. |
| Move player normally in every navigation view | Verified in all five modes. Interaction focus intentionally locks movement until completion. |
| Three different light types | Directional, point, and spot lights implemented in GLSL in each scene. Isolated renders confirmed pixel contributions from all three. |
| Visible changes in light color/intensity | Automatic point/directional/spot changes and L-key presets implemented; preset checks passed. Visibility is strongest on surfaces near each light; no audit of sound or display calibration was performed. |
| Horror toggle at any time in either scene | H integration is independent of interaction/view state. Both scene controllers tested. |
| Horror camera movement, light effects, autonomous object animation | All three present in both scenes, with reset on toggle off. Scene 1 uses the entrance arch for autonomous horror movement while multipart rides remain aligned. |
| Five bonus sound effects | Eight WAV clips loaded and Windows audio initialized. Six event cues plus two ambient tracks are available. Audible quality and recording balance were not evaluated. |
| OpenGL 3.3+ Core and custom shaders | Requested 3.3 Core; native context creation and GLSL shader compilation/linking passed. |
| Error-free compilation | Debug x64 and Release x64 builds passed. |
| Video/submission/AI constraint | See item 6; not established by code tests. |

## Initial review checks and limits

- Normal Debug and Release builds: passed.
- Existing collision CTest suite: passed.
- Unmodified Member 2 CTest suite: failed at its obsolete sky-drop position.
- Temporary review copy with corrected test position: **512 checks passed**, including camera transitions, keyboard/mouse UI, aspect ratios, movement, walking, and interaction cancellation/restoration.
- Additional native project audit: **647 checks passed**, including actual model loads, rendering, all 11 interactions at three frame rates from five camera modes, range/facing rejection, reset/cancellation, movement in every view, lighting preset changes, and both scenes' three horror effects.
- Rendering was inspected separately from pass/fail assertions. The overview and focus-camera findings demonstrate why a successful suite is not a complete visual acceptance check.
- Actual-main rendering/lifetime check: **248 draw calls**, **zero OpenGL errors**, matching creation/deletion counts for **919 buffers, 460 VAOs, 224 textures and two programs**, and no graphics deletion after context destruction. All eight audio clips initialized.
- Offline diffuse image audit: no missing or undecodable references in the scanned prepared/model folders. Some scanned files are retained preparation exports rather than runtime-loaded meshes; the separate runtime inventory confirms actual material fallback use was zero.

Temporary harnesses, complete logs, inventories, and rendered PNGs are under ignored `build/project-review/`. The corrected navigation harness is only a review copy; it does not change the repository's test result. No exhaustive playthrough of every possible player position, camera obstruction, hardware configuration, sound output, or external submission link is claimed.

Recommended order: correct Scene 1 overview visibility; tighten interaction framing, including the animated claw machine; replace palette-only prop surfaces where needed; update the stale test positions; resolve the document's non-code constraints and verify the final video/submission.

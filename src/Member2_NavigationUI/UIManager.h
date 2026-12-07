#pragma once

#include "Shared/Types.h"

class Camera;
class InputManager;

class UIManager {
public:
    void initialize();
    void shutdown();

    // Returns true if the camera view changed via keyboard or mouse button click.
    bool update(const InputManager& input, Camera& camera);

    // TODO (Member 2): Render 4 visible on-screen buttons (Top, Front, Side, Perspective)
    // using an orthographic 2D quad/font pass or Dear ImGui overlay.
    void render(int framebufferWidth, int framebufferHeight, CameraMode activeMode, bool canInteract, bool horrorActive);
};

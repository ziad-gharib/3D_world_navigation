#include "Member2_NavigationUI/UIManager.h"
#include "Member2_NavigationUI/Camera.h"
#include "Member2_NavigationUI/InputManager.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

void UIManager::initialize()
{
    // TODO (Member 2): Initialize 2D button shader/VAO or ImGui context.
}

void UIManager::shutdown()
{
    // TODO (Member 2): Release UI GPU resources.
}

bool UIManager::update(const InputManager& input, Camera& camera)
{
    if (camera.isInFocusMode()) {
        return false;
    }

    if (input.isKeyJustPressed(GLFW_KEY_1)) {
        camera.setViewMode(CameraMode::Top);
        return true;
    }
    if (input.isKeyJustPressed(GLFW_KEY_2)) {
        camera.setViewMode(CameraMode::Front);
        return true;
    }
    if (input.isKeyJustPressed(GLFW_KEY_3)) {
        camera.setViewMode(CameraMode::Side);
        return true;
    }
    if (input.isKeyJustPressed(GLFW_KEY_4)) {
        camera.togglePerspectiveMode();
        return true;
    }

    return false;
}

void UIManager::render(int /*framebufferWidth*/, int /*framebufferHeight*/,
                       CameraMode /*activeMode*/, bool /*canInteract*/, bool /*horrorActive*/)
{
    // TODO (Member 2): Draw the 4 on-screen buttons:
    //   [1] Top   [2] Front   [3] Side   [4] Perspective
    // Highlight the currently active view mode and optionally show "[E] Interact".
}

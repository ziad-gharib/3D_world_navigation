#include "Member2_NavigationUI/InputManager.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

void InputManager::update(GLFWwindow* window)
{
    // Remember the last frame so a held key is not treated as a new press.
    m_previousKeys = m_currentKeys;
    m_previousMouseDown = m_mouseDown;
    m_mouseDown = false;
    if (!window) {
        m_currentKeys.fill(false);
        return;
    }

    // GLFW cursor coordinates are window pixels; rendering uses framebuffer pixels.
    // Convert explicitly so clicks stay aligned on high-DPI displays.
    int windowWidth = 0;
    int windowHeight = 0;
    glfwGetWindowSize(window, &windowWidth, &windowHeight);
    glfwGetFramebufferSize(window, &m_width, &m_height);
    glfwGetCursorPos(window, &m_mouseX, &m_mouseY);
    if (windowWidth > 0 && windowHeight > 0) {
        m_mouseX *= static_cast<double>(m_width) / windowWidth;
        m_mouseY *= static_cast<double>(m_height) / windowHeight;
    }
    if (!glfwGetWindowAttrib(window, GLFW_FOCUSED)) {
        m_currentKeys.fill(false);
        return;
    }
    m_mouseDown = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

    for (int key = 0; key < MAX_KEYS; ++key) {
        m_currentKeys[key] = (glfwGetKey(window, key) == GLFW_PRESS);
    }
}

bool InputManager::isKeyDown(int key) const
{
    if (key < 0 || key >= MAX_KEYS) {
        return false;
    }
    return m_currentKeys[key];
}

bool InputManager::isKeyJustPressed(int key) const
{
    if (key < 0 || key >= MAX_KEYS) {
        return false;
    }
    return m_currentKeys[key] && !m_previousKeys[key];
}

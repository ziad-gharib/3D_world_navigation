#include "Member2_NavigationUI/InputManager.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

void InputManager::update(GLFWwindow* window)
{
    m_previousKeys = m_currentKeys;
    if (!window) {
        m_currentKeys.fill(false);
        return;
    }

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

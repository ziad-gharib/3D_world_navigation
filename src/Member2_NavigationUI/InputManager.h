#pragma once

#include <array>

struct GLFWwindow;

class InputManager {
public:
    static constexpr int MAX_KEYS = 512;

    void update(GLFWwindow* window);

    bool isKeyDown(int key) const;
    bool isKeyJustPressed(int key) const;
    bool isMouseJustPressed() const { return m_mouseDown && !m_previousMouseDown; }
    double getMouseX() const { return m_mouseX; }
    double getMouseY() const { return m_mouseY; }
    int getFramebufferWidth() const { return m_width; }
    int getFramebufferHeight() const { return m_height; }

private:
    std::array<bool, MAX_KEYS> m_currentKeys{};
    std::array<bool, MAX_KEYS> m_previousKeys{};
    bool m_mouseDown = false;
    bool m_previousMouseDown = false;
    double m_mouseX = -1.0, m_mouseY = -1.0;
    int m_width = 1280, m_height = 720;
};

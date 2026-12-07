#pragma once

#include <array>

struct GLFWwindow;

class InputManager {
public:
    static constexpr int MAX_KEYS = 512;

    void update(GLFWwindow* window);

    bool isKeyDown(int key) const;
    bool isKeyJustPressed(int key) const;

private:
    std::array<bool, MAX_KEYS> m_currentKeys{};
    std::array<bool, MAX_KEYS> m_previousKeys{};
};

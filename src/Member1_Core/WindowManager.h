#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>

class WindowManager {
public:
    WindowManager() = default;
    ~WindowManager();
    WindowManager(const WindowManager&) = delete;
    WindowManager& operator=(const WindowManager&) = delete;

    bool initialize(int width, int height, const std::string& title);
    void pollEvents();
    void swapBuffers();
    bool shouldClose() const;
    void setShouldClose(bool close);

    void updateTiming();
    void shutdown();

    GLFWwindow* getWindow() const { return m_window; }
    int getFramebufferWidth() const { return m_framebufferWidth; }
    int getFramebufferHeight() const { return m_framebufferHeight; }
    float getDeltaTime() const { return m_deltaTime; }
    float getAspectRatio() const;

private:
    static void framebufferSizeCallback(GLFWwindow* window, int width, int height);

    GLFWwindow* m_window = nullptr;
    int m_framebufferWidth = 1280;
    int m_framebufferHeight = 720;
    double m_lastFrameTime = 0.0;
    float m_deltaTime = 0.0f;
    bool m_glfwInitialized = false;
};

#include "Member1_Core/WindowManager.h"

#include <algorithm>
#include <iostream>

WindowManager::~WindowManager()
{
    shutdown();
}

bool WindowManager::initialize(int width, int height, const std::string& title)
{
    if (!glfwInit()) {
        std::cerr << "[WindowManager] Failed to initialize GLFW.\n";
        return false;
    }
    m_glfwInitialized = true;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    m_window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (!m_window) {
        std::cerr << "[WindowManager] Failed to create GLFW window.\n";
        shutdown();
        return false;
    }

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);
    glfwSetWindowUserPointer(m_window, this);
    glfwSetFramebufferSizeCallback(m_window, framebufferSizeCallback);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "[WindowManager] Failed to initialize GLAD.\n";
        shutdown();
        return false;
    }

    glfwGetFramebufferSize(m_window, &m_framebufferWidth, &m_framebufferHeight);
    glViewport(0, 0, m_framebufferWidth, m_framebufferHeight);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);

    m_lastFrameTime = glfwGetTime();
    return true;
}

void WindowManager::pollEvents()
{
    glfwPollEvents();
}

void WindowManager::swapBuffers()
{
    if (m_window) {
        glfwSwapBuffers(m_window);
    }
}

bool WindowManager::shouldClose() const
{
    return !m_window || glfwWindowShouldClose(m_window) != 0;
}

void WindowManager::setShouldClose(bool close)
{
    if (m_window) {
        glfwSetWindowShouldClose(m_window, close ? GLFW_TRUE : GLFW_FALSE);
    }
}

void WindowManager::updateTiming()
{
    const double now = glfwGetTime();
    m_deltaTime = static_cast<float>(now - m_lastFrameTime);
    m_lastFrameTime = now;
    m_deltaTime = std::min(m_deltaTime, 0.1f);
}

void WindowManager::shutdown()
{
    if (m_window) {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }
    if (m_glfwInitialized) {
        glfwTerminate();
        m_glfwInitialized = false;
    }
}

float WindowManager::getAspectRatio() const
{
    if (m_framebufferHeight <= 0) {
        return 16.0f / 9.0f;
    }
    return static_cast<float>(m_framebufferWidth) / static_cast<float>(m_framebufferHeight);
}

void WindowManager::framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
    auto* self = static_cast<WindowManager*>(glfwGetWindowUserPointer(window));
    if (self) {
        self->m_framebufferWidth = width;
        self->m_framebufferHeight = height;
    }
}

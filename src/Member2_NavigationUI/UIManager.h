#pragma once

#include "Shared/Types.h"
#include "Member1_Core/Shader.h"
#include <vector>

class Camera;
class InputManager;
class AudioManager;

class UIManager {
public:
    void initialize();
    void shutdown();

    bool update(const InputManager& input, Camera& camera);
    void updateAudio(const InputManager& input, AudioManager& audio);

    void render(int framebufferWidth, int framebufferHeight, CameraMode activeMode, bool canInteract, bool horrorActive,
        float volume = 1.0f, bool muted = false);

private:
    struct Rect {
        float x, y, width, height;
    };
    struct Vertex {
        glm::vec2 position;
        glm::vec3 color;
    };
    static Rect buttonRect(int index, int width);
    static Rect audioButtonRect(int index, int width, int height);
    void drawButtons(int width, CameraMode mode);
    void drawAudio(int width, int height, float volume, bool muted);
    void drawStatus(int width, int height, CameraMode mode, bool canInteract, bool horrorActive);
    void rectangle(Rect r, const glm::vec3& color);
    void text(float x, float y, const char* label, float size, const glm::vec3& color);
    Shader m_shader;
    unsigned int m_vao = 0;
    unsigned int m_vbo = 0;
    std::vector<Vertex> m_vertices;
    int m_hovered = -1;
    int m_audioHovered = -1;
};

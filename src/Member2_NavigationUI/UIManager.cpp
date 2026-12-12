#include "Member2_NavigationUI/UIManager.h"
#include "Member2_NavigationUI/Camera.h"
#include "Member2_NavigationUI/InputManager.h"
#include "Audio/AudioManager.h"

#include <GLFW/glfw3.h>
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <string>

namespace {

const char* alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-[]:+%";
const unsigned char glyphs[][7] = {
    {14, 17, 17, 31, 17, 17, 17},
    {30, 17, 17, 30, 17, 17, 30},
    {14, 17, 16, 16, 16, 17, 14},
    {30, 17, 17, 17, 17, 17, 30},
    {31, 16, 16, 30, 16, 16, 31},
    {31, 16, 16, 30, 16, 16, 16},
    {14, 17, 16, 23, 17, 17, 15},
    {17, 17, 17, 31, 17, 17, 17},
    {31, 4, 4, 4, 4, 4, 31},
    {7, 2, 2, 2, 18, 18, 12},
    {17, 18, 20, 24, 20, 18, 17},
    {16, 16, 16, 16, 16, 16, 31},
    {17, 27, 21, 21, 17, 17, 17},
    {17, 25, 21, 19, 17, 17, 17},
    {14, 17, 17, 17, 17, 17, 14},
    {30, 17, 17, 30, 16, 16, 16},
    {14, 17, 17, 17, 21, 18, 13},
    {30, 17, 17, 30, 20, 18, 17},
    {15, 16, 16, 14, 1, 1, 30},
    {31, 4, 4, 4, 4, 4, 4},
    {17, 17, 17, 17, 17, 17, 14},
    {17, 17, 17, 17, 17, 10, 4},
    {17, 17, 17, 21, 21, 21, 10},
    {17, 17, 10, 4, 10, 17, 17},
    {17, 17, 10, 4, 4, 4, 4},
    {31, 1, 2, 4, 8, 16, 31},
    {14, 17, 19, 21, 25, 17, 14},
    {4, 12, 4, 4, 4, 4, 14},
    {14, 17, 1, 2, 4, 8, 31},
    {30, 1, 1, 14, 1, 1, 30},
    {2, 6, 10, 18, 31, 2, 2},
    {31, 16, 16, 30, 1, 1, 30},
    {14, 16, 16, 30, 17, 17, 14},
    {31, 1, 2, 4, 8, 8, 8},
    {14, 17, 17, 14, 17, 17, 14},
    {14, 17, 17, 15, 1, 1, 14},
    {0, 0, 0, 31, 0, 0, 0},
    {14, 8, 8, 8, 8, 8, 14},
    {14, 2, 2, 2, 2, 2, 14},
    {0, 4, 4, 0, 4, 4, 0},
    {0, 4, 4, 31, 4, 4, 0},
    {25, 25, 2, 4, 8, 19, 19},
};
}

UIManager::Rect UIManager::buttonRect(int index, int width)
{
    const int columns = width < 760 ? 2 : 4;
    const float buttonWidth = std::min(190.0f, std::max(1.0f, (width - 32.0f - (columns - 1) * 8.0f) / columns));
    return {16.0f + (index % columns) * (buttonWidth + 8.0f),
            16.0f + (index / columns) * 52.0f, buttonWidth, 44.0f};
}

UIManager::Rect UIManager::audioButtonRect(int index, int width, int height)
{
    float panelWidth = std::min(324.0f, std::max(1.0f, width - 32.0f));
    float smallWidth = std::max(1.0f, (panelWidth - 32.0f) * 0.18f);
    float x = width - panelWidth - 8.0f;
    float y = std::max(16.0f, height - 116.0f) + 30.0f;
    if (index < 2) {
        return {x + index * (smallWidth + 8.0f), y, smallWidth, 28.0f};
    }
    return {x + 2 * (smallWidth + 8.0f), y, std::max(1.0f, panelWidth - 2 * smallWidth - 32.0f), 28.0f};
}

void UIManager::initialize()
{
    if (m_vao) {
        return;
    }

    if (!m_shader.loadFromStrings(R"(
        #version 330 core
        layout(location=0) in vec2 aPosition;
        layout(location=1) in vec3 aColor;
        uniform mat4 uProjection;
        out vec3 color;
        void main() {
            color = aColor;
            gl_Position = uProjection * vec4(aPosition, 0, 1);
        }
    )", R"(
        #version 330 core
        in vec3 color;
        out vec4 FragColor;
        void main() {
            FragColor = vec4(color, 1);
        }
    )")) {
        return;
    }
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, position)));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, color)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void UIManager::shutdown()
{
    if (m_vbo) {
        glDeleteBuffers(1, &m_vbo);
    }
    if (m_vao) {
        glDeleteVertexArrays(1, &m_vao);
    }
    m_vbo = 0;
    m_vao = 0;
    m_shader.cleanup();
}

bool UIManager::update(const InputManager& input, Camera& camera)
{
    m_hovered = -1;
    for (int i = 0; i < 4; ++i) {
        const Rect r = buttonRect(i, input.getFramebufferWidth());
        if (input.getMouseX() >= r.x && input.getMouseX() < r.x + r.width &&
            input.getMouseY() >= r.y && input.getMouseY() < r.y + r.height) {
            m_hovered = i;
        }
    }
    if (camera.isInFocusMode()) {
        return false;
    }
    int selected = -1;
    for (int i = 0; i < 4; ++i) {
        if (input.isKeyJustPressed(GLFW_KEY_1 + i)) {
            selected = i;
            break;
        }
    }
    if (selected < 0 && input.isMouseJustPressed()) {
        selected = m_hovered;
    }
    const CameraMode previous = camera.getMode();
    switch (selected) {
    case 0:
        camera.setViewMode(CameraMode::Top);
        break;
    case 1:
        camera.setViewMode(CameraMode::Front);
        break;
    case 2:
        camera.setViewMode(CameraMode::Side);
        break;
    case 3:
        camera.togglePerspectiveMode();
        break;
    default:
        break;
    }
    return previous != camera.getMode();
}

void UIManager::updateAudio(const InputManager& input, AudioManager& audio)
{
    m_audioHovered = -1;
    if (input.getFramebufferWidth() >= 160 && input.getFramebufferHeight() >= 200) {
        for (int i = 0; i < 3; i++) {
            Rect r = audioButtonRect(i, input.getFramebufferWidth(), input.getFramebufferHeight());
            if (input.getMouseX() >= r.x && input.getMouseX() < r.x + r.width &&
                input.getMouseY() >= r.y && input.getMouseY() < r.y + r.height) {
                m_audioHovered = i;
            }
        }
    }
    int selected = -1;
    if (input.isKeyJustPressed(GLFW_KEY_MINUS) || input.isKeyJustPressed(GLFW_KEY_KP_SUBTRACT)) selected = 0;
    if (input.isKeyJustPressed(GLFW_KEY_EQUAL) || input.isKeyJustPressed(GLFW_KEY_KP_ADD)) selected = 1;
    if (input.isKeyJustPressed(GLFW_KEY_M)) selected = 2;
    if (input.isMouseJustPressed() && m_audioHovered >= 0) selected = m_audioHovered;
    if (selected == 0) audio.setVolume(audio.getVolume() - 0.1f);
    else if (selected == 1) audio.setVolume(audio.getVolume() + 0.1f);
    else if (selected == 2) audio.toggleMute();
}

void UIManager::rectangle(Rect r, const glm::vec3& color)
{
    const glm::vec2 topLeft(r.x, r.y);
    const glm::vec2 topRight(r.x + r.width, r.y);
    const glm::vec2 bottomRight(r.x + r.width, r.y + r.height);
    const glm::vec2 bottomLeft(r.x, r.y + r.height);

    const glm::vec2 corners[] = {topLeft, topRight, bottomRight, topLeft, bottomRight, bottomLeft};
    for (const glm::vec2& corner : corners) {
        m_vertices.push_back({corner, color});
    }
}

void UIManager::text(float x, float y, const char* label, float size, const glm::vec3& color)
{
    for (const char* ch = label; *ch; ++ch, x += 6 * size) {
        const char* found = std::strchr(alphabet, *ch);
        if (!found) {
            continue;
        }
        const unsigned char* rows = glyphs[found - alphabet];
        for (int row = 0; row < 7; ++row) {
            for (int column = 0; column < 5; ++column) {

                const bool filled = (rows[row] & (1 << (4 - column))) != 0;
                if (filled) {
                    rectangle({x + column * size, y + row * size, size, size}, color);
                }
            }
        }
    }
}

void UIManager::drawButtons(int width, CameraMode mode)
{
    const bool locked = mode == CameraMode::InteractionFocus;
    const char* labels[] = {"1 TOP", "2 FRONT", "3 SIDE", "4 PERSPECTIVE"};
    const glm::vec3 white(0.92f, 0.96f, 1.0f);
    const glm::vec3 muted(0.55f, 0.64f, 0.72f);
    const glm::vec3 ink(0.05f, 0.09f, 0.14f);
    for (int i = 0; i < 4; ++i) {
        const Rect r = buttonRect(i, width);
        const bool active = (i == 0 && mode == CameraMode::Top) || (i == 1 && mode == CameraMode::Front) ||
            (i == 2 && mode == CameraMode::Side) || (i == 3 && (mode == CameraMode::FirstPerson || mode == CameraMode::ThirdPerson));
        const glm::vec3 border = active ? glm::vec3(0.25f, 0.88f, 0.74f) : glm::vec3(0.22f, 0.32f, 0.40f);
        rectangle(r, border);
        glm::vec3 background = ink;
        if (active) {
            background = border;
        } else if (!locked && m_hovered == i) {
            background = glm::vec3(0.15f, 0.25f, 0.32f);
        }
        rectangle({r.x + 2, r.y + 2, r.width - 4, r.height - 4}, background);
        const float size = std::min(2.0f, (r.width - 12.0f) / (6.0f * std::strlen(labels[i])));
        glm::vec3 labelColor = white;
        if (locked) {
            labelColor = muted;
        } else if (active) {
            labelColor = ink;
        }
        text(r.x + 8, r.y + (r.height - 7 * size) * 0.5f, labels[i], size, labelColor);
    }
}

void UIManager::drawAudio(int width, int height, float volume, bool muted)
{
    if (width < 160 || height < 200) return;
    float panelWidth = std::min(324.0f, width - 32.0f);
    float x = width - panelWidth - 16.0f;
    float y = std::max(16.0f, height - 116.0f);
    const glm::vec3 ink(0.05f, 0.09f, 0.14f);
    const glm::vec3 white(0.92f, 0.96f, 1.0f);
    rectangle({x, y, panelWidth, 70}, ink);
    int percent = static_cast<int>(volume * 100.0f + 0.5f);
    std::string status = "SOUND " + std::to_string(percent) + "%";
    if (muted) status += " MUTED";
    float size = std::min(1.5f, (panelWidth - 16.0f) / (6.0f * status.size()));
    text(x + 8, y + 8, status.c_str(), size, white);
    const char* labels[] = {"-", "+", "M MUTE"};
    if (muted) labels[2] = "M UNMUTE";
    for (int i = 0; i < 3; i++) {
        Rect r = audioButtonRect(i, width, height);
        glm::vec3 background(0.15f, 0.25f, 0.32f);
        if (i == m_audioHovered) background = glm::vec3(0.22f, 0.38f, 0.44f);
        if (i == 2 && muted) background = glm::vec3(0.45f, 0.16f, 0.16f);
        rectangle(r, background);
        float labelSize = std::min(1.5f, (r.width - 8.0f) / (6.0f * std::strlen(labels[i])));
        text(r.x + (r.width - std::strlen(labels[i]) * 6 * labelSize) * 0.5f,
            r.y + (r.height - 7 * labelSize) * 0.5f, labels[i], labelSize, white);
    }
}

void UIManager::drawStatus(int width, int height, CameraMode mode, bool canInteract, bool horrorActive)
{
    const glm::vec3 white(0.92f, 0.96f, 1.0f);
    const glm::vec3 ink(0.05f, 0.09f, 0.14f);
    const float statusY = width < 760 ? 124.0f : 72.0f;
    const char* status = "OVERVIEW - 4 TO RETURN";
    if (mode == CameraMode::InteractionFocus) {
        status = "INTERACTION - C TO CANCEL";
    } else if (mode == CameraMode::FirstPerson) {
        status = "FIRST PERSON";
    } else if (mode == CameraMode::ThirdPerson) {
        status = "THIRD PERSON";
    }
    const float statusSize = std::min(2.0f, std::max(0.5f, (width - 40.0f) / (6.0f * std::strlen(status))));
    rectangle({16, statusY, static_cast<float>(std::strlen(status)) * 6 * statusSize + 16, 26}, ink);
    text(24, statusY + 6, status, statusSize, white);
    if (canInteract) {
        rectangle({16, statusY + 34, 176, 32}, glm::vec3(0.13f, 0.38f, 0.30f));
        text(24, statusY + 43, "E INTERACT", 2, white);
    }
    if (horrorActive) {
        rectangle({16, statusY + 74, 176, 28}, glm::vec3(0.45f, 0.08f, 0.12f));
        text(24, statusY + 81, "HORROR ON", 2, white);
    }
    if (width >= 760 && height >= 350) {
        rectangle({16, static_cast<float>(height) - 36, 720, 24}, ink);
        text(24, static_cast<float>(height) - 30, "WASD MOVE   ARROWS LOOK   E INTERACT   C CANCEL   TAB SCENE   H HORROR", 1.5f, white);
    }

}

void UIManager::render(int width, int height, CameraMode mode, bool canInteract, bool horrorActive, float volume, bool muted)
{
    if (!m_vao || width <= 0 || height <= 0) {
        return;
    }
    m_vertices.clear();
    drawButtons(width, mode);
    drawStatus(width, height, mode, canInteract, horrorActive);
    drawAudio(width, height, volume, muted);

    GLint previousProgram, previousVao, previousBuffer;
    glGetIntegerv(GL_CURRENT_PROGRAM, &previousProgram);
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &previousVao);
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &previousBuffer);
    const GLboolean depthEnabled = glIsEnabled(GL_DEPTH_TEST);
    const GLboolean blendEnabled = glIsEnabled(GL_BLEND);
    const GLboolean cullEnabled = glIsEnabled(GL_CULL_FACE);
    GLboolean depthMask;
    glGetBooleanv(GL_DEPTH_WRITEMASK, &depthMask);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    glDepthMask(GL_FALSE);
    m_shader.use();
    m_shader.setMat4("uProjection", glm::ortho(0.0f, static_cast<float>(width), static_cast<float>(height), 0.0f));
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, m_vertices.size() * sizeof(Vertex), m_vertices.data(), GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(m_vertices.size()));
    glBindVertexArray(previousVao);
    glBindBuffer(GL_ARRAY_BUFFER, previousBuffer);
    glUseProgram(previousProgram);
    if (depthEnabled) {
        glEnable(GL_DEPTH_TEST);
    }
    if (blendEnabled) {
        glEnable(GL_BLEND);
    }
    if (cullEnabled) {
        glEnable(GL_CULL_FACE);
    }
    glDepthMask(depthMask);
}

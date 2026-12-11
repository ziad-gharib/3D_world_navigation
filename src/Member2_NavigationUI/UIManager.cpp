#include "Member2_NavigationUI/UIManager.h"
#include "Member2_NavigationUI/Camera.h"
#include "Member2_NavigationUI/InputManager.h"

#include <GLFW/glfw3.h>
#include <algorithm>
#include <cstddef>
#include <cstring>

namespace {
// Project-authored 5x7 glyphs, drawn as quads: no font/library installation needed.
// Each row is a five-bit mask, most significant bit on the left.
const char* alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-[]:";
const unsigned char glyphs[][7] = {
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},
 {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
 {14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{31,4,4,4,4,4,31},
 {7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},
 {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
 {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
 {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
 {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
 {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
 {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
 {14,17,17,15,1,1,14},{0,0,0,31,0,0,0},{14,8,8,8,8,8,14},
 {14,2,2,2,2,2,14},{0,4,4,0,4,4,0}
};
}

UIManager::Rect UIManager::buttonRect(int index, int width)
{
    const int columns = width < 760 ? 2 : 4;
    const float w = std::min(190.0f, std::max(1.0f, (width - 32.0f - (columns - 1) * 8.0f) / columns));
    return {16.0f + (index % columns) * (w + 8.0f),
            16.0f + (index / columns) * 52.0f, w, 44.0f};
}

void UIManager::initialize()
{
    if (m_vao) return;
    // Same position/color VAO + shader pattern as Lab4Camera.cpp, with an
    // orthographic projection to place the controls in framebuffer pixels.
    if (!m_shader.loadFromStrings(R"(
        #version 330 core
        layout(location=0) in vec2 aPosition;
        layout(location=1) in vec3 aColor;
        uniform mat4 uProjection;
        out vec3 color;
        void main() { color=aColor; gl_Position=uProjection*vec4(aPosition,0,1); }
    )", R"(
        #version 330 core
        in vec3 color;
        out vec4 FragColor;
        void main() { FragColor=vec4(color,1); }
    )")) return;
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
    if (m_vbo) glDeleteBuffers(1, &m_vbo);
    if (m_vao) glDeleteVertexArrays(1, &m_vao);
    m_vbo = m_vao = 0;
    m_shader.cleanup();
}

bool UIManager::update(const InputManager& input, Camera& camera)
{
    m_hovered = -1;
    for (int i = 0; i < 4; ++i) {
        const Rect r = buttonRect(i, input.getFramebufferWidth());
        if (input.getMouseX() >= r.x && input.getMouseX() < r.x + r.w &&
            input.getMouseY() >= r.y && input.getMouseY() < r.y + r.h) m_hovered = i;
    }
    if (camera.isInFocusMode()) return false;
    int selected = -1;
    for (int i = 0; i < 4; ++i) {
        if (input.isKeyJustPressed(GLFW_KEY_1 + i)) { selected = i; break; }
    }
    if (selected < 0 && input.isMouseJustPressed()) selected = m_hovered;
    const CameraMode previous = camera.getMode();
    switch (selected) {
    case 0: camera.setViewMode(CameraMode::Top); break;
    case 1: camera.setViewMode(CameraMode::Front); break;
    case 2: camera.setViewMode(CameraMode::Side); break;
    case 3: camera.togglePerspectiveMode(); break;
    default: break;
    }
    return previous != camera.getMode();
}

void UIManager::rectangle(Rect r, const glm::vec3& color)
{
    const glm::vec2 a(r.x,r.y), b(r.x+r.w,r.y), c(r.x+r.w,r.y+r.h), d(r.x,r.y+r.h);
    for (const glm::vec2 p : {a,b,c,a,c,d}) m_vertices.push_back({p,color});
}

void UIManager::text(float x, float y, const char* label, float size, const glm::vec3& color)
{
    for (const char* ch = label; *ch; ++ch, x += 6 * size) {
        const char* found = std::strchr(alphabet, *ch);
        if (!found) continue;
        const auto& rows = glyphs[found - alphabet];
        for (int row = 0; row < 7; ++row)
            for (int col = 0; col < 5; ++col)
                if (rows[row] & (1 << (4-col))) rectangle({x+col*size,y+row*size,size,size},color);
    }
}

void UIManager::render(int width, int height, CameraMode mode, bool canInteract, bool horrorActive)
{
    if (!m_vao || width <= 0 || height <= 0) return;
    m_vertices.clear();
    const bool locked = mode == CameraMode::InteractionFocus;
    const char* labels[] = {"1 TOP", "2 FRONT", "3 SIDE", "4 PERSPECTIVE"};
    const glm::vec3 white(0.92f,0.96f,1.0f), muted(0.55f,0.64f,0.72f), ink(0.05f,0.09f,0.14f);
    for (int i = 0; i < 4; ++i) {
        const Rect r = buttonRect(i,width);
        const bool active = (i==0 && mode==CameraMode::Top) || (i==1 && mode==CameraMode::Front) ||
            (i==2 && mode==CameraMode::Side) || (i==3 && (mode==CameraMode::FirstPerson || mode==CameraMode::ThirdPerson));
        const glm::vec3 border = active ? glm::vec3(0.25f,0.88f,0.74f) : glm::vec3(0.22f,0.32f,0.40f);
        rectangle(r,border);
        rectangle({r.x+2,r.y+2,r.w-4,r.h-4}, active ? border :
            (!locked && m_hovered==i ? glm::vec3(0.15f,0.25f,0.32f) : ink));
        const float size = std::min(2.0f, (r.w-12.0f)/(6.0f*std::strlen(labels[i])));
        text(r.x+8,r.y+(r.h-7*size)*0.5f,labels[i],size,locked ? muted : (active ? ink : white));
    }
    const float statusY = width < 760 ? 124.0f : 72.0f;
    const char* status = locked ? "INTERACTION - TAB TO CANCEL" :
        mode==CameraMode::FirstPerson ? "FIRST PERSON" : mode==CameraMode::ThirdPerson ? "THIRD PERSON" : "OVERVIEW - 4 TO RETURN";
    const float statusSize = std::min(2.0f,std::max(0.5f,(width-40.0f)/(6.0f*std::strlen(status))));
    rectangle({16,statusY,static_cast<float>(std::strlen(status))*6*statusSize+16,26},ink);
    text(24,statusY+6,status,statusSize,white);
    if (canInteract) {
        rectangle({16,statusY+34,176,32},glm::vec3(0.13f,0.38f,0.30f));
        text(24,statusY+43,"E INTERACT",2,white);
    }
    if (horrorActive) {
        rectangle({16,statusY+74,176,28},glm::vec3(0.45f,0.08f,0.12f));
        text(24,statusY+81,"HORROR ON",2,white);
    }
    if (width >= 760 && height >= 350) {
        rectangle({16,static_cast<float>(height)-36,720,24},ink);
        text(24,static_cast<float>(height)-30,"WASD MOVE   ARROWS LOOK   E INTERACT   TAB SCENE   H HORROR",1.5f,white);
    }

    // Restore every GL state touched here so the overlay cannot alter M1/M3 rendering.
    GLint program,vao,buffer;
    glGetIntegerv(GL_CURRENT_PROGRAM,&program);
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING,&vao);
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING,&buffer);
    const GLboolean depth=glIsEnabled(GL_DEPTH_TEST), blend=glIsEnabled(GL_BLEND), cull=glIsEnabled(GL_CULL_FACE);
    GLboolean depthMask; glGetBooleanv(GL_DEPTH_WRITEMASK,&depthMask);
    glDisable(GL_DEPTH_TEST); glDisable(GL_BLEND); glDisable(GL_CULL_FACE); glDepthMask(GL_FALSE);
    m_shader.use();
    m_shader.setMat4("uProjection",glm::ortho(0.0f,static_cast<float>(width),static_cast<float>(height),0.0f));
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER,m_vbo);
    glBufferData(GL_ARRAY_BUFFER,m_vertices.size()*sizeof(Vertex),m_vertices.data(),GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES,0,static_cast<GLsizei>(m_vertices.size()));
    glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER,buffer); glUseProgram(program);
    if(depth) glEnable(GL_DEPTH_TEST);
    if(blend) glEnable(GL_BLEND);
    if(cull) glEnable(GL_CULL_FACE);
    glDepthMask(depthMask);
}

#include "Member3_LightingHorror/HorrorController.h"
#include "Shared/Scene.h"

#include <cmath>

void HorrorController::toggle(Scene& scene)
{
    m_state.active = !m_state.active;
    if (!m_state.active) {
        m_state.cameraShakeOffset = glm::vec3(0.0f);
        m_state.lightDimFactor = 1.0f;
        m_state.elapsedTime = 0.0f;
        resetSceneHorrorOffsets(scene);
    }
}

void HorrorController::update(float dt, Scene& scene)
{
    if (!m_state.active) {
        return;
    }

    m_state.elapsedTime += dt;
    const float t = m_state.elapsedTime;

    // 1) Camera shake movement
    m_state.cameraShakeOffset = glm::vec3(
        0.04f * std::sin(t * 27.0f),
        0.03f * std::cos(t * 33.0f),
        0.02f * std::sin(t * 19.0f));

    // 2) Light dimming / creepy flicker
    m_state.lightDimFactor = 0.25f + 0.20f * std::abs(std::sin(t * 6.5f));

    // 3) Autonomous slow object animations without interaction
    for (size_t i = 0; i < scene.objects.size(); ++i) {
        SceneObject& obj = scene.objects[i];
        if (!obj.allowHorrorMotion) {
            continue;
        }
        const float phase = static_cast<float>(i) * 1.1f;
        obj.horrorOffset.position.y = 0.12f * std::sin(t * 1.5f + phase);
        obj.horrorOffset.rotationDeg.y = 12.0f * std::sin(t * 0.9f + phase);
    }
}

void HorrorController::resetSceneHorrorOffsets(Scene& scene)
{
    for (SceneObject& obj : scene.objects) {
        obj.horrorOffset = Transform{};
    }
}

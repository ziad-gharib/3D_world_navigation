#include "Member3_LightingHorror/HorrorController.h"
#include "Shared/Scene.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace {
constexpr float kPi = 3.14159265359f;

std::uint32_t stableIdHash(const std::string& text)
{
    std::uint32_t hash = 2166136261u;
    for (unsigned char c : text) {
        hash ^= c;
        hash *= 16777619u;
    }
    return hash;
}

float phaseFromHash(std::uint32_t hash)
{
    return (static_cast<float>(hash & 0xFFFFu) / 65535.0f) * 2.0f * kPi;
}
} // namespace

void HorrorController::toggle(Scene& scene)
{
    m_state.active = !m_state.active;
    m_state.cameraShakeOffset = glm::vec3(0.0f);
    m_state.lightDimFactor = 1.0f;
    m_state.elapsedTime = 0.0f;
    // Reset before both entering and leaving so repeated toggles always begin
    // from the exact builder-authored pose with no accumulated transforms.
    resetSceneHorrorOffsets(scene);
}

void HorrorController::update(float dt, Scene& scene)
{
    if (!m_state.active) {
        return;
    }

    m_state.elapsedTime += std::clamp(dt, 0.0f, 0.1f);
    const float t = m_state.elapsedTime;

    // Smooth multi-frequency shake: unsettling but bounded tightly enough to
    // remain comfortable and never affect the actual player transform.
    m_state.cameraShakeOffset = glm::vec3(
        0.021f * std::sin(t * 19.0f) + 0.008f * std::sin(t * 31.0f + 0.7f),
        0.014f * std::cos(t * 23.0f) + 0.006f * std::sin(t * 37.0f),
        0.012f * std::sin(t * 17.0f + 1.2f));

    // Layered non-repeating flicker plus occasional short brownouts. The final
    // value is smoothed so frame-rate differences cannot create harsh jumps.
    const float slowFlicker = 0.5f + 0.5f * std::sin(t * 5.7f);
    const float fastFlicker = 0.5f + 0.5f * std::sin(t * 17.3f + std::sin(t * 2.1f));
    const float brownoutWave = std::max(0.0f, std::sin(t * 1.31f + 2.0f));
    const float brownout = std::pow(brownoutWave, 18.0f);
    const float targetDim = std::clamp(
        0.25f + 0.10f * slowFlicker + 0.07f * fastFlicker - 0.16f * brownout,
        0.12f,
        0.46f);
    const float response = std::clamp(dt * 14.0f, 0.0f, 1.0f);
    m_state.lightDimFactor += (targetDim - m_state.lightDimFactor) * response;

    // Stable per-object phases are derived from IDs rather than vector order,
    // keeping motion deterministic if another member rearranges scene objects.
    for (SceneObject& obj : scene.objects) {
        if (!obj.allowHorrorMotion) {
            continue;
        }

        const std::uint32_t hash = stableIdHash(obj.id);
        const float phase = phaseFromHash(hash);
        const float speed = 0.55f + static_cast<float>((hash >> 16) & 0xFFu) / 255.0f * 0.45f;
        const float hoverAmplitude = 0.055f + static_cast<float>((hash >> 24) & 0x0Fu) / 15.0f * 0.055f;
        const float yawAmplitude = 5.0f + static_cast<float>((hash >> 20) & 0x0Fu) / 15.0f * 8.0f;

        obj.horrorOffset.position = glm::vec3(
            0.018f * std::sin(t * speed * 0.73f + phase),
            hoverAmplitude * std::sin(t * speed + phase),
            0.018f * std::cos(t * speed * 0.67f + phase));
        obj.horrorOffset.rotationDeg = glm::vec3(
            1.8f * std::sin(t * speed * 0.81f + phase),
            yawAmplitude * std::sin(t * speed * 0.58f + phase),
            1.5f * std::cos(t * speed * 0.76f + phase));

        const float scalePulse = 1.0f + 0.012f * std::sin(t * speed * 1.18f + phase);
        obj.horrorOffset.scale = glm::vec3(scalePulse);
    }
}

void HorrorController::resetSceneHorrorOffsets(Scene& scene)
{
    for (SceneObject& obj : scene.objects) {
        obj.horrorOffset = Transform{};
    }
}

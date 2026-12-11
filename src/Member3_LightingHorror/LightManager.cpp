#include "Member3_LightingHorror/LightManager.h"
#include "Member1_Core/Shader.h"
#include "Member2_NavigationUI/InputManager.h"
#include "Member2_NavigationUI/Player.h"
#include "Shared/Scene.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <algorithm>
#include <cmath>
#include <iostream>

namespace {
constexpr int kLightPresetCount = 4;

float safeDeltaTime(float dt)
{
    return std::clamp(dt, 0.0f, 0.1f);
}

glm::vec3 normalizedOr(const glm::vec3& value, const glm::vec3& fallback)
{
    const float length = glm::length(value);
    return length > 0.0001f ? value / length : fallback;
}
} // namespace

LightManager::SceneLightingRuntime& LightManager::runtimeFor(Scene& scene)
{
    SceneLightingRuntime& runtime = m_sceneRuntime[&scene];
    if (!runtime.initialized) {
        runtime.initialized = true;
        runtime.baseDirectional = scene.dirLight;
        runtime.basePoint = scene.pointLight;
        runtime.baseSpot = scene.spotLight;
    }
    return runtime;
}

const char* LightManager::presetName(int presetIndex)
{
    switch (presetIndex) {
    case 0: return "Scene Default";
    case 1: return "Warm Festival";
    case 2: return "Cool Neon";
    case 3: return "Dramatic Crimson";
    default: return "Unknown";
    }
}

void LightManager::update(float dt, const InputManager& input, Scene& scene, const Player& player, const HorrorState& horrorState)
{
    SceneLightingRuntime& runtime = runtimeFor(scene);
    runtime.elapsedTime += safeDeltaTime(dt);

    // Presets are stored per scene, so changing Scene 1 never destroys Scene 2's
    // authored lighting configuration (and vice versa).
    if (input.isKeyJustPressed(GLFW_KEY_L)) {
        runtime.presetIndex = (runtime.presetIndex + 1) % kLightPresetCount;
        std::cout << "[Lighting] " << scene.name << " preset: "
                  << presetName(runtime.presetIndex) << "\n";
    }

    // Begin every frame from the immutable values authored by the scene builder.
    scene.dirLight = runtime.baseDirectional;
    scene.pointLight = runtime.basePoint;
    scene.spotLight = runtime.baseSpot;

    switch (runtime.presetIndex) {
    case 1: // Warm, welcoming carnival lighting.
        scene.dirLight.color = glm::mix(runtime.baseDirectional.color, glm::vec3(1.0f, 0.78f, 0.52f), 0.45f);
        scene.dirLight.intensity *= 1.08f;
        scene.pointLight.color = glm::mix(runtime.basePoint.color, glm::vec3(1.0f, 0.42f, 0.12f), 0.62f);
        scene.pointLight.intensity *= 1.20f;
        scene.spotLight.color = glm::vec3(1.0f, 0.86f, 0.66f);
        scene.spotLight.intensity *= 1.08f;
        break;
    case 2: // Cool arcade/neon palette.
        scene.dirLight.color = glm::mix(runtime.baseDirectional.color, glm::vec3(0.42f, 0.58f, 1.0f), 0.58f);
        scene.dirLight.intensity *= 0.92f;
        scene.pointLight.color = glm::vec3(0.18f, 0.82f, 1.0f);
        scene.pointLight.intensity *= 1.32f;
        scene.spotLight.color = glm::vec3(0.72f, 0.88f, 1.0f);
        scene.spotLight.intensity *= 1.12f;
        break;
    case 3: // High-contrast dramatic palette.
        scene.dirLight.color = glm::mix(runtime.baseDirectional.color, glm::vec3(0.48f, 0.22f, 0.62f), 0.62f);
        scene.dirLight.intensity *= 0.72f;
        scene.pointLight.color = glm::vec3(1.0f, 0.10f, 0.22f);
        scene.pointLight.intensity *= 1.46f;
        scene.spotLight.color = glm::vec3(0.92f, 0.82f, 1.0f);
        scene.spotLight.intensity *= 1.20f;
        break;
    default:
        break;
    }

    const float t = runtime.elapsedTime;
    const float scenePhase = scene.name.find("Scene 2") != std::string::npos ? 1.7f : 0.0f;

    // Automatic animations are deliberately subtle: a breathing intensity,
    // small point-light orbit, and slow directional drift. These create visible
    // motion without making material colors flash or affecting game state.
    const float breathe = 1.0f + 0.09f * std::sin(t * 1.75f + scenePhase);
    scene.pointLight.intensity *= breathe;
    scene.pointLight.position += glm::vec3(
        0.32f * std::cos(t * 0.42f + scenePhase),
        0.08f * std::sin(t * 0.73f + scenePhase),
        0.32f * std::sin(t * 0.42f + scenePhase));

    // A restrained color drift makes the automatic light animation visible on
    // textured surfaces while keeping every preset's authored palette intact.
    const glm::vec3 colorDriftTarget = scene.name.find("Scene 2") != std::string::npos
        ? glm::vec3(0.52f, 0.38f, 1.0f)
        : glm::vec3(1.0f, 0.66f, 0.34f);
    const float colorDriftWeight = 0.025f +
        0.035f * (0.5f + 0.5f * std::sin(t * 0.64f + scenePhase));
    scene.pointLight.color = glm::mix(scene.pointLight.color, colorDriftTarget, colorDriftWeight);

    scene.dirLight.intensity *= 0.98f + 0.02f * std::sin(t * 0.55f + scenePhase);
    scene.dirLight.direction = normalizedOr(
        scene.dirLight.direction + glm::vec3(
            0.035f * std::sin(t * 0.31f + scenePhase),
            0.0f,
            0.035f * std::cos(t * 0.27f + scenePhase)),
        glm::vec3(-0.4f, -1.0f, -0.3f));

    // The spotlight is the player's flashlight and must always follow view
    // direction, including during Horror Mode and all camera modes.
    scene.spotLight.position = player.getEyePosition();
    scene.spotLight.direction = player.getForwardVector();
    scene.spotLight.intensity *= 0.98f + 0.02f * std::sin(t * 2.1f);

    (void)horrorState; // Horror modulation is applied once, during shader upload.
}

void LightManager::applyToShader(const Shader& shader, const Scene& scene, const HorrorState& horrorState) const
{
    const float dim = horrorState.active
        ? std::clamp(horrorState.lightDimFactor, 0.08f, 1.0f)
        : 1.0f;
    float ambientStrength = 0.08f;
    glm::vec3 ambientColor(1.0f);
    if (scene.name == "Scene 1 (Indoor Amusement Room)") {
        ambientStrength = 0.32f;
        ambientColor = glm::vec3(1.0f, 0.97f, 0.91f);
    } else if (scene.name == "Scene 1 (Family Entertainment Hall)") {
        // Broad indoor light bounce keeps the larger ivory hall readable.
        ambientStrength = 0.65f;
        ambientColor = glm::vec3(1.0f, 0.97f, 0.91f);
    }
    if (horrorState.active) {
        ambientColor = glm::mix(ambientColor, glm::vec3(0.34f, 0.08f, 0.16f), 0.58f);
    }
    shader.setVec3("uAmbientColor", ambientColor);
    shader.setFloat("uAmbientStrength", ambientStrength * dim);

    shader.setBool("uDirLight.enabled", scene.dirLight.enabled);
    shader.setVec3("uDirLight.direction", scene.dirLight.direction);
    shader.setVec3("uDirLight.color", scene.dirLight.color);
    shader.setFloat("uDirLight.intensity", scene.dirLight.intensity * dim);

    shader.setBool("uPointLight.enabled", scene.pointLight.enabled);
    shader.setVec3("uPointLight.position", scene.pointLight.position);
    shader.setVec3("uPointLight.color", scene.pointLight.color);
    shader.setFloat("uPointLight.intensity", scene.pointLight.intensity * dim);
    shader.setFloat("uPointLight.constant", scene.pointLight.constant);
    shader.setFloat("uPointLight.linear", scene.pointLight.linear);
    shader.setFloat("uPointLight.quadratic", scene.pointLight.quadratic);

    shader.setBool("uSpotLight.enabled", scene.spotLight.enabled);
    shader.setVec3("uSpotLight.position", scene.spotLight.position);
    shader.setVec3("uSpotLight.direction", scene.spotLight.direction);
    shader.setVec3("uSpotLight.color", scene.spotLight.color);
    // Keep the flashlight usable in Horror Mode while giving it an irregular,
    // unsettling flicker independent from the dimmed world lights.
    float spotFactor = 1.0f;
    if (horrorState.active) {
        const float primary = 0.5f + 0.5f * std::sin(horrorState.elapsedTime * 13.1f);
        const float secondary = 0.5f + 0.5f * std::sin(horrorState.elapsedTime * 23.7f + 1.4f);
        spotFactor = 0.58f + 0.42f * primary * secondary;
    }
    shader.setFloat("uSpotLight.intensity", scene.spotLight.intensity * spotFactor);
    shader.setFloat("uSpotLight.innerCutoffCos", std::cos(glm::radians(scene.spotLight.innerCutoffDeg)));
    shader.setFloat("uSpotLight.outerCutoffCos", std::cos(glm::radians(scene.spotLight.outerCutoffDeg)));
    shader.setFloat("uSpotLight.constant", scene.spotLight.constant);
    shader.setFloat("uSpotLight.linear", scene.spotLight.linear);
    shader.setFloat("uSpotLight.quadratic", scene.spotLight.quadratic);
}

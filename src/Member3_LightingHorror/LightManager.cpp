#include "Member3_LightingHorror/LightManager.h"
#include "Member1_Core/Shader.h"
#include "Member2_NavigationUI/InputManager.h"
#include "Member2_NavigationUI/Player.h"
#include "Shared/Scene.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <cmath>

void LightManager::update(float dt, const InputManager& input, Scene& scene, const Player& player, const HorrorState& horrorState)
{
    m_timeAccum += dt;

    // Attach spotlight to player as a flashlight
    scene.spotLight.position = player.getEyePosition();
    scene.spotLight.direction = player.getForwardVector();

    // Press L to cycle light intensity/color presets
    if (input.isKeyJustPressed(GLFW_KEY_L)) {
        m_lightPreset = (m_lightPreset + 1) % 3;
        if (m_lightPreset == 0) {
            scene.pointLight.color = {1.0f, 0.80f, 0.50f};
            scene.pointLight.intensity = 1.3f;
        } else if (m_lightPreset == 1) {
            scene.pointLight.color = {0.45f, 0.75f, 1.0f};
            scene.pointLight.intensity = 1.6f;
        } else {
            scene.pointLight.color = {1.0f, 0.35f, 0.35f};
            scene.pointLight.intensity = 1.8f;
        }
    }

    // Subtle automatic point light breathing (Member 3: expand for richer light animations)
    (void)horrorState;
}

void LightManager::applyToShader(const Shader& shader, const Scene& scene, const HorrorState& horrorState) const
{
    const float dim = horrorState.active ? horrorState.lightDimFactor : 1.0f;
    float ambientStrength = 0.08f;
    glm::vec3 ambientColor(1.0f);
    if (scene.name == "Scene 1 (Indoor Amusement Room)") {
        ambientStrength = 0.32f;
        ambientColor = glm::vec3(1.0f, 0.97f, 0.91f);
    }
    shader.setVec3("uAmbientColor", ambientColor);
    shader.setFloat("uAmbientStrength", ambientStrength * dim);

    shader.setBool("uDirLight.enabled", scene.dirLight.enabled);
    shader.setVec3("uDirLight.direction", scene.dirLight.direction);
    shader.setVec3("uDirLight.color", scene.dirLight.color);
    shader.setFloat("uDirLight.intensity", scene.dirLight.intensity * dim);

    const float pulse = 0.9f + 0.1f * std::sin(m_timeAccum * 2.0f);
    shader.setBool("uPointLight.enabled", scene.pointLight.enabled);
    shader.setVec3("uPointLight.position", scene.pointLight.position);
    shader.setVec3("uPointLight.color", scene.pointLight.color);
    shader.setFloat("uPointLight.intensity", scene.pointLight.intensity * pulse * dim);
    shader.setFloat("uPointLight.constant", scene.pointLight.constant);
    shader.setFloat("uPointLight.linear", scene.pointLight.linear);
    shader.setFloat("uPointLight.quadratic", scene.pointLight.quadratic);

    shader.setBool("uSpotLight.enabled", scene.spotLight.enabled);
    shader.setVec3("uSpotLight.position", scene.spotLight.position);
    shader.setVec3("uSpotLight.direction", scene.spotLight.direction);
    shader.setVec3("uSpotLight.color", scene.spotLight.color);
    shader.setFloat("uSpotLight.intensity", scene.spotLight.intensity);
    shader.setFloat("uSpotLight.innerCutoffCos", std::cos(glm::radians(scene.spotLight.innerCutoffDeg)));
    shader.setFloat("uSpotLight.outerCutoffCos", std::cos(glm::radians(scene.spotLight.outerCutoffDeg)));
    shader.setFloat("uSpotLight.constant", scene.spotLight.constant);
    shader.setFloat("uSpotLight.linear", scene.spotLight.linear);
    shader.setFloat("uSpotLight.quadratic", scene.spotLight.quadratic);
}

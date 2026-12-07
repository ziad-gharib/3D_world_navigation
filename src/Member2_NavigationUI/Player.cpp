#include "Member2_NavigationUI/Player.h"
#include "Member2_NavigationUI/InputManager.h"
#include "Member1_Core/Model.h"
#include "Member1_Core/Shader.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>

void Player::setModel(std::shared_ptr<Model> model)
{
    m_model = std::move(model);
}

void Player::resetToSpawn(const glm::vec3& spawnPos, float yawDeg)
{
    m_position = spawnPos;
    m_yawDeg = yawDeg;
    m_pitchDeg = 0.0f;
    m_wasClampedLastFrame = false;
}

bool Player::update(const InputManager& input, float dt, const SceneBounds& bounds, bool movementLocked)
{
    if (movementLocked) {
        return false;
    }

    // Arrow keys turn view
    if (input.isKeyDown(GLFW_KEY_LEFT))  m_yawDeg -= m_turnSpeedDeg * dt;
    if (input.isKeyDown(GLFW_KEY_RIGHT)) m_yawDeg += m_turnSpeedDeg * dt;
    if (input.isKeyDown(GLFW_KEY_UP))    m_pitchDeg += m_turnSpeedDeg * 0.65f * dt;
    if (input.isKeyDown(GLFW_KEY_DOWN))  m_pitchDeg -= m_turnSpeedDeg * 0.65f * dt;
    m_pitchDeg = std::clamp(m_pitchDeg, -65.0f, 65.0f);

    const glm::vec3 flatForward = getFlatForwardVector();
    const glm::vec3 flatRight = glm::normalize(glm::cross(flatForward, glm::vec3(0.0f, 1.0f, 0.0f)));

    glm::vec3 moveDir(0.0f);
    if (input.isKeyDown(GLFW_KEY_W)) moveDir += flatForward;
    if (input.isKeyDown(GLFW_KEY_S)) moveDir -= flatForward;
    if (input.isKeyDown(GLFW_KEY_D)) moveDir += flatRight;
    if (input.isKeyDown(GLFW_KEY_A)) moveDir -= flatRight;

    if (glm::length(moveDir) > 0.001f) {
        moveDir = glm::normalize(moveDir);
        m_position += moveDir * m_moveSpeed * dt;
    }

    const float clampedX = std::clamp(m_position.x, bounds.minX, bounds.maxX);
    const float clampedZ = std::clamp(m_position.z, bounds.minZ, bounds.maxZ);
    const bool clampedNow = (clampedX != m_position.x) || (clampedZ != m_position.z);
    m_position.x = clampedX;
    m_position.z = clampedZ;

    const bool hitBoundaryEdge = clampedNow && !m_wasClampedLastFrame;
    m_wasClampedLastFrame = clampedNow;
    return hitBoundaryEdge;
}

void Player::render(const Shader& shader, bool isFirstPerson) const
{
    if (!m_model || isFirstPerson) {
        return;
    }

    // Starter representation (Member 2 / Member 1 will swap in the full themed player model)
    glm::mat4 modelMat(1.0f);
    modelMat = glm::translate(modelMat, m_position + glm::vec3(0.0f, 0.85f, 0.0f));
    modelMat = glm::rotate(modelMat, glm::radians(-m_yawDeg - 90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    modelMat = glm::scale(modelMat, glm::vec3(0.65f, 1.7f, 0.45f));

    shader.setMat4("uModel", modelMat);
    shader.setVec3("uColorTint", glm::vec3(1.0f));
    m_model->draw(shader);
}

glm::vec3 Player::getEyePosition() const
{
    return m_position + glm::vec3(0.0f, m_eyeHeight, 0.0f);
}

glm::vec3 Player::getForwardVector() const
{
    const float yawRad = glm::radians(m_yawDeg);
    const float pitchRad = glm::radians(m_pitchDeg);
    glm::vec3 dir;
    dir.x = std::cos(yawRad) * std::cos(pitchRad);
    dir.y = std::sin(pitchRad);
    dir.z = std::sin(yawRad) * std::cos(pitchRad);
    return glm::normalize(dir);
}

glm::vec3 Player::getFlatForwardVector() const
{
    const float yawRad = glm::radians(m_yawDeg);
    return glm::normalize(glm::vec3(std::cos(yawRad), 0.0f, std::sin(yawRad)));
}

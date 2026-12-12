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
    m_hasCharacter = false;
    m_parts.fill(nullptr);
}

bool Player::loadCharacter()
{
    // One character assembled from joint-local, textured OBJ parts (Lab 4).
    const char* names[] = {"torso", "head", "upper_arm", "forearm", "thigh", "shin", "shoe"};
    std::array<std::shared_ptr<Model>, PartCount> parts;
    for (size_t i = 0; i < parts.size(); ++i) {
        parts[i] = Model::loadFromFile(std::string("assets/models/player/simple_visitor/") + names[i] + ".obj");
        if (!parts[i]) {
            return false;
        }
    }
    m_parts = std::move(parts);
    m_model = m_parts[Torso];
    m_hasCharacter = true;
    return true;
}

void Player::resetToSpawn(const glm::vec3& spawnPos, float yawDeg)
{
    m_position = spawnPos;
    m_yawDeg = yawDeg;
    m_pitchDeg = 0.0f;
    m_wasClampedLastFrame = false;
    m_walkPhase = 0.0f;
    m_walkWeight = 0.0f;
    m_walkDirection = {0.0f, 1.0f};
}

bool Player::update(const InputManager& input, float dt, const SceneBounds& bounds, bool movementLocked,
    const std::vector<CollisionBox>& obstacles)
{
    if (movementLocked) {
        updateWalk(glm::vec3(0.0f), dt);
        return false;
    }

    // Arrow keys turn view
    if (input.isKeyDown(GLFW_KEY_LEFT)) {
        m_yawDeg -= m_turnSpeedDeg * dt;
    }
    if (input.isKeyDown(GLFW_KEY_RIGHT)) {
        m_yawDeg += m_turnSpeedDeg * dt;
    }
    if (input.isKeyDown(GLFW_KEY_UP)) {
        m_pitchDeg += m_turnSpeedDeg * 0.65f * dt;
    }
    if (input.isKeyDown(GLFW_KEY_DOWN)) {
        m_pitchDeg -= m_turnSpeedDeg * 0.65f * dt;
    }
    m_pitchDeg = std::clamp(m_pitchDeg, -65.0f, 65.0f);

    const glm::vec3 flatForward = getFlatForwardVector();
    const glm::vec3 flatRight = glm::normalize(glm::cross(flatForward, glm::vec3(0.0f, 1.0f, 0.0f)));

    glm::vec3 moveDir(0.0f);
    if (input.isKeyDown(GLFW_KEY_W)) {
        moveDir += flatForward;
    }
    if (input.isKeyDown(GLFW_KEY_S)) {
        moveDir -= flatForward;
    }
    if (input.isKeyDown(GLFW_KEY_D)) {
        moveDir += flatRight;
    }
    if (input.isKeyDown(GLFW_KEY_A)) {
        moveDir -= flatRight;
    }

    const glm::vec3 previousPosition = m_position;
    glm::vec3 displacement(0.0f);
    // Normalizing stops diagonal movement from being faster than forward movement.
    if (glm::length(moveDir) > 0.001f) {
        moveDir = glm::normalize(moveDir);
        displacement = moveDir * m_moveSpeed * std::max(dt, 0.0f);
    }

    bool blockedNow = moveWithCollisions(displacement, bounds, obstacles);
    updateWalk(m_position - previousPosition, dt);
    bool hitBoundaryEdge = blockedNow && !m_wasClampedLastFrame;
    m_wasClampedLastFrame = blockedNow;
    return hitBoundaryEdge;
}

bool Player::moveWithCollisions(glm::vec3 displacement, const SceneBounds& bounds,
    const std::vector<CollisionBox>& obstacles)
{
    // The compact character's shoulders, hands and stepping feet stay inside.
    const float radius = m_hasCharacter ? 0.45f : 0.35f;
    const float insetX = std::min(radius, (bounds.maxX - bounds.minX) * 0.5f);
    const float insetZ = std::min(radius, (bounds.maxZ - bounds.minZ) * 0.5f);
    bool blocked = Collision::pushOut(m_position, radius, bounds, obstacles);
    // Small steps prevent crossing a thin fence during a long frame.
    int steps = std::max(1, static_cast<int>(std::ceil(glm::length(displacement) / 0.10f)));
    glm::vec3 step = displacement / static_cast<float>(steps);
    for (int i = 0; i < steps; i++) {
        // Check X and Z separately so a diagonal move can slide along a wall.
        glm::vec3 next = m_position;
        next.x = std::clamp(next.x + step.x, bounds.minX + insetX, bounds.maxX - insetX);
        if (next.x != m_position.x + step.x) blocked = true;
        if (!Collision::isBlocked(next, radius, obstacles)) {
            m_position.x = next.x;
        } else if (step.x != 0.0f) {
            blocked = true;
        }

        next = m_position;
        next.z = std::clamp(next.z + step.z, bounds.minZ + insetZ, bounds.maxZ - insetZ);
        if (next.z != m_position.z + step.z) blocked = true;
        if (!Collision::isBlocked(next, radius, obstacles)) {
            m_position.z = next.z;
        } else if (step.z != 0.0f) {
            blocked = true;
        }
    }
    return blocked;
}

void Player::updateWalk(const glm::vec3& displacement, float dt)
{
    if (dt <= 0.0f) {
        return;
    }
    const float distance = glm::length(displacement);
    const float walkingAmount = std::clamp(distance / (m_moveSpeed * dt), 0.0f, 1.0f);
    // Ease into walking or back to standing, independently of the frame rate.
    m_walkWeight += (walkingAmount - m_walkWeight) * (1.0f - std::exp(-14.0f * dt));
    if (distance > 0.00001f) {
        m_walkPhase = std::fmod(m_walkPhase + distance * 6.2831853f / 2.2f, 6.2831853f);
        const glm::vec3 forward = getFlatForwardVector();
        const glm::vec3 right = glm::cross(forward, glm::vec3(0, 1, 0));
        m_walkDirection = glm::vec2(glm::dot(displacement, right), glm::dot(displacement, forward)) / distance;
    }
    if (m_walkWeight < 0.001f) {
        m_walkWeight = 0.0f;
        m_walkPhase = 0.0f;
    }
}

void Player::render(const Shader& shader, bool isFirstPerson) const
{
    if (!m_model || isFirstPerson) {
        return;
    }

    shader.setVec3("uColorTint", glm::vec3(1.0f));
    if (m_hasCharacter) {
        renderCharacter(shader);
        return;
    }

    // Preserve the existing fallback for builds without the character assets.
    glm::mat4 modelMat(1.0f);
    modelMat = glm::translate(modelMat, m_position + glm::vec3(0.0f, 0.85f, 0.0f));
    modelMat = glm::rotate(modelMat, glm::radians(90.0f - m_yawDeg), glm::vec3(0.0f, 1.0f, 0.0f));
    modelMat = glm::scale(modelMat, glm::vec3(0.65f, 1.7f, 0.45f));

    shader.setMat4("uModel", modelMat);
    shader.setVec3("uColorTint", glm::vec3(1.0f));
    m_model->draw(shader);
}

void Player::drawPart(const Shader& shader, BodyPart part, const glm::mat4& transform) const
{
    shader.setMat4("uModel", transform);
    m_parts[part]->draw(shader);
}

glm::mat4 Player::legTransform(const glm::mat4& root, const glm::vec3& start, const glm::vec3& end)
{
    // Each leg mesh points down in its OBJ file. Rotate it toward the next joint.
    const glm::vec3 down(0, -1, 0);
    const glm::vec3 direction = glm::normalize(end - start);
    const glm::vec3 axis = glm::cross(down, direction);
    glm::mat4 transform = glm::translate(root, start);
    if (glm::length(axis) > 0.00001f) {
        const float angle = std::acos(std::clamp(glm::dot(down, direction), -1.0f, 1.0f));
        transform = glm::rotate(transform, angle, glm::normalize(axis));
    }
    return transform;
}

void Player::renderCharacter(const Shader& shader) const
{
    // Lab-style hierarchical transforms: root -> shoulder/hip -> elbow/knee.
    const float weight = m_walkWeight;
    const float bob = weight * (-0.04f + 0.012f * (1.0f - std::cos(2.0f * m_walkPhase)));
    glm::mat4 root = glm::translate(glm::mat4(1), m_position + glm::vec3(0, bob, 0));
    root = glm::rotate(root, glm::radians(90.0f - m_yawDeg), glm::vec3(0, 1, 0));
    drawPart(shader, Torso, root);
    drawPart(shader, Head, root);
    const glm::vec3 stepDirection(m_walkDirection.x, 0, m_walkDirection.y);
    for (int side = 0; side < 2; ++side) {
        const float sign = side == 0 ? -1.0f : 1.0f;
        const float phase = m_walkPhase + (side == 0 ? 0.0f : 3.14159265f);
        const float stride = std::cos(phase) * weight;
        const float lift = std::max(0.0f, std::sin(phase)) * 0.11f * weight;

        glm::mat4 arm = glm::translate(root, glm::vec3(sign * 0.285f, 1.29f, 0));
        arm = glm::rotate(arm, sign * 0.08f, glm::vec3(0, 0, 1));
        arm = glm::rotate(arm, stride * 0.48f * m_walkDirection.y, glm::vec3(1, 0, 0));
        arm = glm::rotate(arm, -stride * 0.30f * m_walkDirection.x, glm::vec3(0, 0, 1));
        drawPart(shader, UpperArm, arm);
        glm::mat4 forearm = glm::translate(arm, glm::vec3(0, -0.27f, 0));
        forearm = glm::rotate(forearm, -0.10f - 0.22f * weight, glm::vec3(1, 0, 0));
        drawPart(shader, Forearm, forearm);

        // Two equal 0.34-unit leg segments. Their knee is on the circle
        // halfway between hip and ankle, always bent toward the character's
        // front (including backward walking and strafing).
        const float stepDistance = 0.22f * stride;
        const glm::vec3 hip(sign * 0.115f, 0.80f, 0);
        glm::vec3 ankle = hip + stepDirection * stepDistance;
        ankle.y = 0.12f + lift - bob;
        const glm::vec3 legDirection = glm::normalize(ankle - hip);
        const glm::vec3 front(0, 0, 1);
        const glm::vec3 kneeDirection = glm::normalize(front - legDirection * glm::dot(front, legDirection));
        const float halfReach = glm::length(ankle - hip) * 0.5f;
        const float kneeOffset = std::sqrt(std::max(0.0f, 0.34f * 0.34f - halfReach * halfReach));
        const glm::vec3 knee = (hip + ankle) * 0.5f + kneeDirection * kneeOffset;
        drawPart(shader, Thigh, legTransform(root, hip, knee));
        drawPart(shader, Shin, legTransform(root, knee, ankle));
        drawPart(shader, Shoe, glm::translate(root, ankle));
    }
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

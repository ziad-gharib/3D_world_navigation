#include "Member2_NavigationUI/Camera.h"
#include "Member2_NavigationUI/Player.h"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>

void Camera::setViewMode(CameraMode mode)
{
    if (mode == CameraMode::InteractionFocus || isInFocusMode() || mode == m_mode) {
        return;
    }
    beginTransition();
    m_mode = mode;
    m_savedNonFocusMode = mode;
    if (mode == CameraMode::FirstPerson || mode == CameraMode::ThirdPerson) {
        m_preferredPerspective = mode;
    }
}

void Camera::togglePerspectiveMode()
{
    if (m_mode == CameraMode::FirstPerson) {
        m_preferredPerspective = CameraMode::ThirdPerson;
    } else if (m_mode == CameraMode::ThirdPerson) {
        m_preferredPerspective = CameraMode::FirstPerson;
    }
    setViewMode(m_preferredPerspective);
}

void Camera::enterFocusMode(const glm::vec3& camPos, const glm::vec3& camTarget)
{
    if (m_mode != CameraMode::InteractionFocus) {
        m_savedNonFocusMode = m_mode;
    }
    beginTransition();
    m_focusPos = camPos;
    m_focusTarget = camTarget;
    m_mode = CameraMode::InteractionFocus;
}

void Camera::exitFocusMode()
{
    if (m_mode == CameraMode::InteractionFocus) {
        beginTransition();
        m_mode = m_savedNonFocusMode;
    }
}

float Camera::overviewDistance(const SceneBounds& bounds) const
{
    const float spanX = bounds.maxX - bounds.minX;
    const float spanZ = bounds.maxZ - bounds.minZ;
    // Fit all eight room-envelope corners using the lab's perspective frustum.
    // Unlike a fixed camera distance, this also works for portrait windows.
    glm::vec3 outward(0.0f, 1.0f, 0.0f);
    if (m_mode == CameraMode::Front) {
        outward = glm::normalize(glm::vec3(0, 0.35f, 1));
    }
    if (m_mode == CameraMode::Side) {
        outward = glm::normalize(glm::vec3(1, 0.35f, 0));
    }
    const glm::vec3 forward = -outward;
    const glm::vec3 worldUp = m_mode == CameraMode::Top ? glm::vec3(0, 0, -1) : glm::vec3(0, 1, 0);
    // Only overview modes need this calculation (the other modes can face up).
    float distance = 1.0f;
    if (isOverview(m_mode)) {
        const glm::vec3 right = glm::normalize(glm::cross(forward, worldUp));
        const glm::vec3 up = glm::cross(right, forward);
        const float tanY = std::tan(glm::radians(27.5f)) * 0.85f;
        const float tanX = tanY * m_aspectRatio;
        for (float x : {-1.0f, 1.0f}) {
            for (float y : {-1.0f, 1.0f}) {
                for (float z : {-1.0f, 1.0f}) {
                    const glm::vec3 corner(x * (spanX * 0.5f + 2), y * 3.5f, z * (spanZ * 0.5f + 2));
                    const float depth = glm::dot(corner, forward);
                    distance = std::max(distance, std::abs(glm::dot(corner, right)) / tanX - depth);
                    distance = std::max(distance, std::abs(glm::dot(corner, up)) / tanY - depth);
                }
            }
        }
    }

    return distance;
}

glm::vec3 Camera::desiredPosition(const Player& player, const SceneBounds& bounds) const
{
    const glm::vec3 center(
        0.5f * (bounds.minX + bounds.maxX),
        3.5f,
        0.5f * (bounds.minZ + bounds.maxZ));
    const float distance = overviewDistance(bounds);

    glm::vec3 pos(0.0f);
    switch (m_mode) {
    case CameraMode::FirstPerson:
        pos = player.getEyePosition();
        break;
    case CameraMode::ThirdPerson:
        pos = player.getEyePosition() - player.getForwardVector() * 3.2f + glm::vec3(0.0f, 0.7f, 0.0f);
        // Keep the follow camera inside the navigation envelope and above ground.
        pos.x = std::clamp(pos.x, bounds.minX, bounds.maxX);
        pos.z = std::clamp(pos.z, bounds.minZ, bounds.maxZ);
        pos.y = std::clamp(pos.y, 0.35f, 6.0f);
        break;
    case CameraMode::Top:
        pos = center + glm::vec3(0.0f, distance, 0.0f);
        break;
    case CameraMode::Front:
        pos = center + glm::normalize(glm::vec3(0.0f, 0.35f, 1.0f)) * distance;
        break;
    case CameraMode::Side:
        pos = center + glm::normalize(glm::vec3(1.0f, 0.35f, 0.0f)) * distance;
        break;
    case CameraMode::InteractionFocus:
        pos = m_focusPos;
        break;
    }

    return pos;
}

glm::vec3 Camera::desiredTarget(const Player& player, const SceneBounds& bounds) const
{
    const glm::vec3 center(
        0.5f * (bounds.minX + bounds.maxX),
        3.5f,
        0.5f * (bounds.minZ + bounds.maxZ));

    switch (m_mode) {
    case CameraMode::FirstPerson:
        return player.getEyePosition() + player.getForwardVector();
    case CameraMode::ThirdPerson:
        return player.getEyePosition() + player.getForwardVector() * 1.5f;
    case CameraMode::Top:
    case CameraMode::Front:
    case CameraMode::Side:
        return center;
    case CameraMode::InteractionFocus:
        return m_focusTarget;
    }
    return center;
}

bool Camera::isOverview(CameraMode mode)
{
    return mode == CameraMode::Top || mode == CameraMode::Front || mode == CameraMode::Side;
}

void Camera::beginTransition()
{
    m_cutawayDuringTransition = m_cutawayDuringTransition || isOverview(m_mode);
    m_startPosition = m_position;
    m_startOrientation = m_orientation;
    m_transitionTime = 0.0f;
}

void Camera::resetForScene()
{
    // Tab cancels focus through Member 4 first. Never fly across two rooms.
    if (isInFocusMode()) {
        m_mode = m_savedNonFocusMode;
    }
    m_initialized = false;
    m_transitionTime = TRANSITION_SECONDS;
    m_cutawayDuringTransition = false;
}

void Camera::update(float dt, const Player& player, const SceneBounds& bounds, float aspectRatio)
{
    m_aspectRatio = std::max(aspectRatio, 0.05f);
    const glm::vec3 endPosition = desiredPosition(player, bounds);
    const glm::vec3 target = desiredTarget(player, bounds);
    const glm::vec3 up = m_mode == CameraMode::Top ? glm::vec3(0, 0, -1) : glm::vec3(0, 1, 0);
    // The lab's lookAt basis; quaternion interpolation avoids flips when blending
    // the top camera's different up direction with a normal perspective camera.
    const glm::quat endOrientation = glm::normalize(glm::quat_cast(
        glm::transpose(glm::mat3(glm::lookAt(endPosition, target, up)))));
    if (!m_initialized) {
        m_transitionTime = TRANSITION_SECONDS;
        m_initialized = true;
    }
    m_transitionTime = std::min(m_transitionTime + std::max(dt, 0.0f), TRANSITION_SECONDS);
    float progress = m_transitionTime / TRANSITION_SECONDS;
    // Smoothstep starts and ends the camera movement gently.
    progress = progress * progress * (3.0f - 2.0f * progress);
    m_position = glm::mix(m_startPosition, endPosition, progress);
    m_orientation = glm::normalize(glm::slerp(m_startOrientation, endOrientation, progress));
    if (!isTransitioning()) {
        m_cutawayDuringTransition = false;
    }
}

glm::vec3 Camera::getPosition(const Player& player, const SceneBounds& bounds, const HorrorState& horrorState) const
{
    if (m_initialized) {
        return m_position + horrorState.cameraShakeOffset;
    }
    return desiredPosition(player, bounds) + horrorState.cameraShakeOffset;
}

glm::vec3 Camera::getTarget(const Player& player, const SceneBounds& bounds) const
{
    if (m_initialized) {
        return m_position + m_orientation * glm::vec3(0, 0, -1);
    }
    return desiredTarget(player, bounds);
}

glm::mat4 Camera::getViewMatrix(const Player& player, const SceneBounds& bounds, const HorrorState& horrorState) const
{
    const glm::vec3 position = getPosition(player, bounds, horrorState);
    if (!m_initialized) {
        const glm::vec3 up = m_mode == CameraMode::Top ? glm::vec3(0, 0, -1) : glm::vec3(0, 1, 0);
        return glm::lookAt(position, desiredTarget(player, bounds), up);
    }
    return glm::lookAt(position, position + m_orientation * glm::vec3(0, 0, -1),
                       m_orientation * glm::vec3(0, 1, 0));
}

glm::mat4 Camera::getProjectionMatrix(float aspectRatio) const
{
    return glm::perspective(glm::radians(55.0f), std::max(aspectRatio, 0.05f), 0.1f, 1000.0f);
}

bool Camera::shouldRenderObject(const std::string& id) const
{
    if (!isOverview(m_mode) && !m_cutawayDuringTransition) {
        return true;
    }
    // View-only dollhouse cutaway: never modify scene objects.
    return id != "s1_ceiling" && id != "s1_ceiling_lights" &&
           id != "s1_hall_walls" && id != "s1_hall_wall_panels" &&
           id != "s1_hall_columns_beams" && id != "s1_hall_ceiling_lights" &&
           id.find("s1_back_wall") != 0 && id != "s1_front_wall" &&
           id.find("s1_side_wall_") != 0 && id.find("s1_daylight_") != 0 &&
           id.find("s1_window_") != 0 &&
           id != "s2_ceiling" && id.find("s2_hall_") != 0;
}

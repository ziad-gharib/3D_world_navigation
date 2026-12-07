#include "Member2_NavigationUI/Camera.h"
#include "Member2_NavigationUI/Player.h"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>

void Camera::setViewMode(CameraMode mode)
{
    if (mode == CameraMode::InteractionFocus) {
        return;
    }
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
    m_focusPos = camPos;
    m_focusTarget = camTarget;
    m_mode = CameraMode::InteractionFocus;
}

void Camera::exitFocusMode()
{
    if (m_mode == CameraMode::InteractionFocus) {
        m_mode = m_savedNonFocusMode;
    }
}

glm::vec3 Camera::getPosition(const Player& player, const SceneBounds& bounds, const HorrorState& horrorState) const
{
    const glm::vec3 center(
        0.5f * (bounds.minX + bounds.maxX),
        1.0f,
        0.5f * (bounds.minZ + bounds.maxZ));
    const float spanX = bounds.maxX - bounds.minX;
    const float spanZ = bounds.maxZ - bounds.minZ;
    const float maxSpan = std::max(spanX, spanZ);

    glm::vec3 pos(0.0f);
    switch (m_mode) {
    case CameraMode::FirstPerson:
        pos = player.getEyePosition();
        break;
    case CameraMode::ThirdPerson:
        pos = player.getEyePosition() - player.getForwardVector() * 3.2f + glm::vec3(0.0f, 0.7f, 0.0f);
        break;
    case CameraMode::Top:
        pos = glm::vec3(center.x, maxSpan * 1.15f, center.z + 0.01f);
        break;
    case CameraMode::Front:
        pos = glm::vec3(center.x, maxSpan * 0.45f, bounds.maxZ + maxSpan * 0.75f);
        break;
    case CameraMode::Side:
        pos = glm::vec3(bounds.maxX + maxSpan * 0.75f, maxSpan * 0.45f, center.z);
        break;
    case CameraMode::InteractionFocus:
        pos = m_focusPos;
        break;
    }

    return pos + horrorState.cameraShakeOffset;
}

glm::vec3 Camera::getTarget(const Player& player, const SceneBounds& bounds) const
{
    const glm::vec3 center(
        0.5f * (bounds.minX + bounds.maxX),
        0.8f,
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

glm::mat4 Camera::getViewMatrix(const Player& player, const SceneBounds& bounds, const HorrorState& horrorState) const
{
    const glm::vec3 pos = getPosition(player, bounds, horrorState);
    const glm::vec3 target = getTarget(player, bounds);
    const glm::vec3 up = (m_mode == CameraMode::Top)
        ? glm::vec3(0.0f, 0.0f, -1.0f)
        : glm::vec3(0.0f, 1.0f, 0.0f);
    return glm::lookAt(pos, target, up);
}

glm::mat4 Camera::getProjectionMatrix(float aspectRatio) const
{
    return glm::perspective(glm::radians(55.0f), aspectRatio, 0.1f, 150.0f);
}

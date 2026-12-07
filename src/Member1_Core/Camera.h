#pragma once

#include "Shared/Types.h"

class Player;

class Camera {
public:
    void setViewMode(CameraMode mode);
    void togglePerspectiveMode();

    void enterFocusMode(const glm::vec3& camPos, const glm::vec3& camTarget);
    void exitFocusMode();

    CameraMode getMode() const { return m_mode; }
    bool isFirstPerson() const { return m_mode == CameraMode::FirstPerson; }
    bool isInFocusMode() const { return m_mode == CameraMode::InteractionFocus; }

    glm::mat4 getViewMatrix(const Player& player, const SceneBounds& bounds, const HorrorState& horrorState) const;
    glm::mat4 getProjectionMatrix(float aspectRatio) const;

    glm::vec3 getPosition(const Player& player, const SceneBounds& bounds, const HorrorState& horrorState) const;
    glm::vec3 getTarget(const Player& player, const SceneBounds& bounds) const;

private:
    CameraMode m_mode = CameraMode::ThirdPerson;
    CameraMode m_savedNonFocusMode = CameraMode::ThirdPerson;
    CameraMode m_preferredPerspective = CameraMode::ThirdPerson;

    glm::vec3 m_focusPos{0.0f, 1.8f, 3.0f};
    glm::vec3 m_focusTarget{0.0f, 1.0f, 0.0f};
};

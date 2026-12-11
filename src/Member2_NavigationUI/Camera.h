#pragma once

#include "Shared/Types.h"
#include <glm/gtc/quaternion.hpp>

class Player;

class Camera {
public:
    void setViewMode(CameraMode mode);
    void togglePerspectiveMode();

    void enterFocusMode(const glm::vec3& camPos, const glm::vec3& camTarget);
    void exitFocusMode();
    void update(float dt, const Player& player, const SceneBounds& bounds, float aspectRatio);
    void resetForScene();
    bool shouldRenderObject(const std::string& objectId) const;
    bool isTransitioning() const { return m_transitionTime < TRANSITION_SECONDS; }

    CameraMode getMode() const { return m_mode; }
    bool isFirstPerson() const { return m_mode == CameraMode::FirstPerson; }
    bool isInFocusMode() const { return m_mode == CameraMode::InteractionFocus; }

    glm::mat4 getViewMatrix(const Player& player, const SceneBounds& bounds, const HorrorState& horrorState) const;
    glm::mat4 getProjectionMatrix(float aspectRatio) const;

    glm::vec3 getPosition(const Player& player, const SceneBounds& bounds, const HorrorState& horrorState) const;
    glm::vec3 getTarget(const Player& player, const SceneBounds& bounds) const;

private:
    float overviewDistance(const SceneBounds& bounds) const;
    glm::vec3 desiredPosition(const Player& player, const SceneBounds& bounds) const;
    glm::vec3 desiredTarget(const Player& player, const SceneBounds& bounds) const;
    void beginTransition();
    static bool isOverview(CameraMode mode);
    static constexpr float TRANSITION_SECONDS = 0.45f;
    float m_aspectRatio = 16.0f / 9.0f;
    float m_transitionTime = TRANSITION_SECONDS;
    bool m_initialized = false;
    bool m_cutawayDuringTransition = false;
    glm::vec3 m_position{0.0f};
    glm::vec3 m_startPosition{0.0f};
    glm::quat m_orientation{1.0f, 0.0f, 0.0f, 0.0f};
    glm::quat m_startOrientation{1.0f, 0.0f, 0.0f, 0.0f};
    CameraMode m_mode = CameraMode::ThirdPerson;
    CameraMode m_savedNonFocusMode = CameraMode::ThirdPerson;
    CameraMode m_preferredPerspective = CameraMode::ThirdPerson;

    glm::vec3 m_focusPos{0.0f, 1.8f, 3.0f};
    glm::vec3 m_focusTarget{0.0f, 1.0f, 0.0f};
};

#pragma once

#include "Shared/Types.h"

#include <memory>

class InputManager;
class Model;
class Shader;

class Player {
public:
    Player() = default;

    void setModel(std::shared_ptr<Model> model);
    void resetToSpawn(const glm::vec3& spawnPos, float yawDeg);

    // Returns true on the frame edge when movement hits a scene boundary.
    bool update(const InputManager& input, float dt, const SceneBounds& bounds, bool movementLocked);
    void render(const Shader& shader, bool isFirstPerson) const;

    glm::vec3 getPosition() const { return m_position; }
    glm::vec3 getEyePosition() const;
    glm::vec3 getForwardVector() const;
    glm::vec3 getFlatForwardVector() const;
    float getYawDeg() const { return m_yawDeg; }
    float getPitchDeg() const { return m_pitchDeg; }

private:
    std::shared_ptr<Model> m_model;
    glm::vec3 m_position{0.0f, 0.0f, 4.0f};
    float m_yawDeg = -90.0f;
    float m_pitchDeg = 0.0f;

    float m_moveSpeed = 5.0f;
    float m_turnSpeedDeg = 95.0f;
    float m_eyeHeight = 1.6f;
    bool m_wasClampedLastFrame = false;
};

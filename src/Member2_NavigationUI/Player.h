#pragma once

#include "Shared/Types.h"
#include "Member2_NavigationUI/Collision.h"

#include <memory>
#include <array>

class InputManager;
class Model;
class Shader;

class Player {
public:
    Player() = default;

    void setModel(std::shared_ptr<Model> model);
    bool loadCharacter();
    void resetToSpawn(const glm::vec3& spawnPos, float yawDeg);

    // Returns true when movement first hits a boundary or solid obstacle.
    bool update(const InputManager& input, float dt, const SceneBounds& bounds, bool movementLocked,
        const std::vector<CollisionBox>& obstacles = {});
    void render(const Shader& shader, bool isFirstPerson) const;

    glm::vec3 getPosition() const { return m_position; }
    glm::vec3 getEyePosition() const;
    glm::vec3 getForwardVector() const;
    glm::vec3 getFlatForwardVector() const;
    float getYawDeg() const { return m_yawDeg; }
    float getPitchDeg() const { return m_pitchDeg; }

private:
    enum BodyPart { Torso, Head, UpperArm, Forearm, Thigh, Shin, Shoe, PartCount };

    void updateWalk(const glm::vec3& displacement, float dt);
    bool moveWithCollisions(glm::vec3 displacement, const SceneBounds& bounds,
        const std::vector<CollisionBox>& obstacles);
    void renderCharacter(const Shader& shader) const;
    void drawPart(const Shader& shader, BodyPart part, const glm::mat4& transform) const;
    static glm::mat4 legTransform(const glm::mat4& root, const glm::vec3& start, const glm::vec3& end);

    std::array<std::shared_ptr<Model>, PartCount> m_parts{};
    // Phase is the position in the step cycle; weight blends between idle and walking.
    float m_walkPhase = 0.0f;
    float m_walkWeight = 0.0f;
    glm::vec2 m_walkDirection{0.0f, 1.0f};
    std::shared_ptr<Model> m_model;
    glm::vec3 m_position{0.0f, 0.0f, 4.0f};
    float m_yawDeg = -90.0f;
    float m_pitchDeg = 0.0f;

    float m_moveSpeed = 5.0f;
    float m_turnSpeedDeg = 95.0f;
    float m_eyeHeight = 1.6f;
    bool m_wasClampedLastFrame = false;
    bool m_hasCharacter = false;
};

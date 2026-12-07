#pragma once

#include "Shared/Types.h"

class InputManager;
class Player;
class Shader;
struct Scene;

class LightManager {
public:
    void update(float dt, const InputManager& input, Scene& scene, const Player& player, const HorrorState& horrorState);
    void applyToShader(const Shader& shader, const Scene& scene, const HorrorState& horrorState) const;

private:
    float m_timeAccum = 0.0f;
    int m_lightPreset = 0;
};

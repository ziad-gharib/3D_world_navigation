#pragma once

#include "Shared/Types.h"

#include <unordered_map>

class InputManager;
class Player;
class Shader;
struct Scene;

class LightManager {
public:
    void update(float dt, const InputManager& input, Scene& scene, const Player& player, const HorrorState& horrorState);
    void applyToShader(const Shader& shader, const Scene& scene, const HorrorState& horrorState) const;

private:
    struct SceneLightingRuntime {
        bool initialized = false;
        int presetIndex = 0;
        float elapsedTime = 0.0f;
        DirectionalLight baseDirectional;
        PointLight basePoint;
        SpotLight baseSpot;
    };

    SceneLightingRuntime& runtimeFor(Scene& scene);
    static const char* presetName(int presetIndex);

    // Each scene retains its own preset and immutable builder-authored baseline.
    // Scene instances live for the full application lifetime, so their addresses
    // are stable keys here.
    std::unordered_map<const Scene*, SceneLightingRuntime> m_sceneRuntime;
};

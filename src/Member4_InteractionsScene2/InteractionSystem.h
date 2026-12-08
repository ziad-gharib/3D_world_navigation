#pragma once

#include "Shared/Types.h"

#include <string>

class Camera;
class Player;
struct Scene;

class InteractionSystem {
public:
    // Returns index into scene.interactables, or -1 if none satisfy distance + viewing-angle checks.
    int findBestTarget(const Scene& scene, const Player& player) const;

    bool hasValidTarget(const Scene& scene, const Player& player) const;
    std::string getBestTargetLabel(const Scene& scene, const Player& player) const;

    bool tryInteract(Scene& scene, const Player& player, Camera& camera);
    void update(float dt, Scene& scene, Camera& camera);
    void cancelActiveInteraction(Scene& scene, Camera& camera);

    bool isInteracting() const { return m_activeInteractableIdx >= 0; }
    int getActiveInteractableIndex() const { return m_activeInteractableIdx; }
    float getActiveProgress() const { return m_lastProgress; }

private:
    static float smoothstep01(float u);
    static float evaluateThreePhaseEnvelope(float t);
    static bool isFullRevolutionRotation(const Interactable& item);
    static const char* animationTypeName(AnimationType type);

    void logRejectionDiagnostics(const Scene& scene, const Player& player) const;
    void resetObjectInteractionState(SceneObject& obj) const;

    int m_activeInteractableIdx = -1;
    float m_elapsed = 0.0f;
    float m_lastProgress = 0.0f;
};

#pragma once

#include "Shared/Types.h"

class Camera;
class Player;
struct Scene;

class InteractionSystem {
public:
    // Returns index into scene.interactables, or -1 if none satisfy distance + viewing angle.
    int findBestTarget(const Scene& scene, const Player& player) const;

    bool hasValidTarget(const Scene& scene, const Player& player) const;
    bool tryInteract(Scene& scene, const Player& player, Camera& camera);
    void update(float dt, Scene& scene, Camera& camera);
    void cancelActiveInteraction(Scene& scene, Camera& camera);

    bool isInteracting() const { return m_activeInteractableIdx >= 0; }

private:
    void resetObjectInteractionState(SceneObject& obj) const;

    int m_activeInteractableIdx = -1;
    float m_elapsed = 0.0f;
};

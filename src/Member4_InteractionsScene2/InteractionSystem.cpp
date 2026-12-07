#include "Member4_InteractionsScene2/InteractionSystem.h"
#include "Member2_NavigationUI/Camera.h"
#include "Member2_NavigationUI/Player.h"
#include "Shared/Scene.h"

#include <algorithm>
#include <cmath>
#include <limits>

int InteractionSystem::findBestTarget(const Scene& scene, const Player& player) const
{
    const glm::vec3 playerPos = player.getPosition();
    const glm::vec3 playerFlatFwd = player.getFlatForwardVector();

    int bestIdx = -1;
    float bestDist = std::numeric_limits<float>::max();

    for (size_t i = 0; i < scene.interactables.size(); ++i) {
        const Interactable& item = scene.interactables[i];
        if (item.objectIndex < 0 || item.objectIndex >= static_cast<int>(scene.objects.size())) {
            continue;
        }

        const SceneObject& obj = scene.objects[static_cast<size_t>(item.objectIndex)];
        const glm::vec3 toObj = obj.baseTransform.position - playerPos;
        const float dist = glm::length(toObj);
        if (dist > item.maxDistance || dist < 0.001f) {
            continue;
        }

        glm::vec3 flatToObj(toObj.x, 0.0f, toObj.z);
        const float flatLen = glm::length(flatToObj);
        if (flatLen > 0.001f) {
            flatToObj /= flatLen;
            const float cosAngle = glm::dot(playerFlatFwd, flatToObj);
            const float minCos = std::cos(glm::radians(item.maxAngleDeg));
            if (cosAngle < minCos) {
                continue;
            }
        }

        if (dist < bestDist) {
            bestDist = dist;
            bestIdx = static_cast<int>(i);
        }
    }

    return bestIdx;
}

bool InteractionSystem::hasValidTarget(const Scene& scene, const Player& player) const
{
    return findBestTarget(scene, player) >= 0;
}

bool InteractionSystem::tryInteract(Scene& scene, const Player& player, Camera& camera)
{
    if (isInteracting()) {
        return false;
    }

    const int targetIdx = findBestTarget(scene, player);
    if (targetIdx < 0) {
        return false;
    }

    const Interactable& item = scene.interactables[static_cast<size_t>(targetIdx)];
    m_activeInteractableIdx = targetIdx;
    m_elapsed = 0.0f;
    camera.enterFocusMode(item.focusCamPos, item.focusCamTarget);
    return true;
}

void InteractionSystem::update(float dt, Scene& scene, Camera& camera)
{
    if (!isInteracting()) {
        return;
    }

    if (m_activeInteractableIdx >= static_cast<int>(scene.interactables.size())) {
        cancelActiveInteraction(scene, camera);
        return;
    }

    const Interactable& item = scene.interactables[static_cast<size_t>(m_activeInteractableIdx)];
    if (item.objectIndex < 0 || item.objectIndex >= static_cast<int>(scene.objects.size())) {
        cancelActiveInteraction(scene, camera);
        return;
    }

    m_elapsed += dt;
    const float duration = std::max(item.duration, 0.1f);
    const float t = std::clamp(m_elapsed / duration, 0.0f, 1.0f);

    // Smooth out-and-back curve: 0 -> 1 at midpoint -> 0 at completion
    constexpr float PI = 3.14159265359f;
    const float curve = std::sin(PI * t);

    SceneObject& obj = scene.objects[static_cast<size_t>(item.objectIndex)];
    resetObjectInteractionState(obj);

    switch (item.animType) {
    case AnimationType::Translate:
        obj.interactionOffset.position = item.animTarget * curve;
        break;
    case AnimationType::Rotate:
        obj.interactionOffset.rotationDeg = item.animTarget * curve;
        break;
    case AnimationType::Scale:
        obj.interactionOffset.scale = glm::mix(glm::vec3(1.0f), item.animTarget, curve);
        break;
    case AnimationType::ColorTint:
        obj.colorTint = glm::mix(glm::vec3(1.0f), item.animTarget, curve);
        break;
    }

    if (t >= 1.0f) {
        cancelActiveInteraction(scene, camera);
    }
}

void InteractionSystem::cancelActiveInteraction(Scene& scene, Camera& camera)
{
    if (m_activeInteractableIdx >= 0 && m_activeInteractableIdx < static_cast<int>(scene.interactables.size())) {
        const int objIdx = scene.interactables[static_cast<size_t>(m_activeInteractableIdx)].objectIndex;
        if (objIdx >= 0 && objIdx < static_cast<int>(scene.objects.size())) {
            resetObjectInteractionState(scene.objects[static_cast<size_t>(objIdx)]);
        }
    }
    m_activeInteractableIdx = -1;
    m_elapsed = 0.0f;
    camera.exitFocusMode();
}

void InteractionSystem::resetObjectInteractionState(SceneObject& obj) const
{
    obj.interactionOffset = Transform{};
    obj.colorTint = glm::vec3(1.0f);
}

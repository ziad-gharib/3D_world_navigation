#include "Member4_InteractionsScene2/InteractionSystem.h"
#include "Member2_NavigationUI/Camera.h"
#include "Member2_NavigationUI/Player.h"
#include "Shared/Scene.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

namespace {
constexpr float kPi = 3.14159265359f;
constexpr float kMinDistanceEpsilon = 0.001f;
constexpr float kTieBreakDistanceWindow = 0.25f;
constexpr float kVerticalConeToleranceDeg = 15.0f;
constexpr float kMaxVerticalConeDeg = 80.0f;
} // namespace

float InteractionSystem::smoothstep01(float u)
{
    const float c = std::clamp(u, 0.0f, 1.0f);
    return c * c * (3.0f - 2.0f * c);
}

float InteractionSystem::evaluateThreePhaseEnvelope(float t)
{
    // Phase 1 (0.00 -> 0.40): Smooth ease-in from 0 to 1
    // Phase 2 (0.40 -> 0.72): Showcase hold at peak 1.0
    // Phase 3 (0.72 -> 1.00): Smooth ease-out from 1 back to 0
    constexpr float kEaseInEnd = 0.40f;
    constexpr float kHoldEnd = 0.72f;

    if (t < kEaseInEnd) {
        return smoothstep01(t / kEaseInEnd);
    }
    if (t < kHoldEnd) {
        return 1.0f;
    }
    return 1.0f - smoothstep01((t - kHoldEnd) / (1.0f - kHoldEnd));
}

bool InteractionSystem::isFullRevolutionRotation(const Interactable& item)
{
    if (item.animType != AnimationType::Rotate) {
        return false;
    }
    return std::abs(item.animTarget.x) >= 350.0f ||
           std::abs(item.animTarget.y) >= 350.0f ||
           std::abs(item.animTarget.z) >= 350.0f;
}

const char* InteractionSystem::animationTypeName(AnimationType type)
{
    switch (type) {
    case AnimationType::Translate: return "Translate";
    case AnimationType::Rotate:    return "Rotate";
    case AnimationType::Scale:     return "Scale";
    case AnimationType::ColorTint: return "ColorTint";
    }
    return "Unknown";
}

int InteractionSystem::findBestTarget(const Scene& scene, const Player& player) const
{
    const glm::vec3 eyePos = player.getEyePosition();
    const glm::vec3 playerFwd3D = player.getForwardVector();
    const glm::vec3 playerFlatFwd = player.getFlatForwardVector();

    int bestIdx = -1;
    float bestDist = std::numeric_limits<float>::max();
    float bestCosHoriz = -2.0f;

    for (size_t i = 0; i < scene.interactables.size(); ++i) {
        const Interactable& item = scene.interactables[i];
        if (item.objectIndex < 0 || item.objectIndex >= static_cast<int>(scene.objects.size())) {
            continue;
        }

        const SceneObject& obj = scene.objects[static_cast<size_t>(item.objectIndex)];
        const glm::vec3 targetCenter = obj.baseTransform.position + item.targetOffset;
        const glm::vec3 toObj = targetCenter - eyePos;
        const float dist = glm::length(toObj);

        // 1) Distance gate (measured eye-to-center)
        if (dist > item.maxDistance || dist < kMinDistanceEpsilon) {
            continue;
        }

        // 2) Hybrid viewing-angle gate:
        //    a) Horizontal XZ cone keeps interaction responsive for low/high props.
        float cosHoriz = 1.0f;
        glm::vec3 flatToObj(toObj.x, 0.0f, toObj.z);
        const float flatLen = glm::length(flatToObj);
        if (flatLen > kMinDistanceEpsilon) {
            flatToObj /= flatLen;
            cosHoriz = glm::dot(playerFlatFwd, flatToObj);
            const float minCosHoriz = std::cos(glm::radians(item.maxAngleDeg));
            if (cosHoriz < minCosHoriz) {
                continue;
            }
        }

        //    b) 3D cone sanity check rejects staring straight at the floor/ceiling.
        const glm::vec3 dir3D = toObj / dist;
        const float cos3D = glm::dot(playerFwd3D, dir3D);
        const float max3DAngleDeg = std::min(item.maxAngleDeg + kVerticalConeToleranceDeg, kMaxVerticalConeDeg);
        const float minCos3D = std::cos(glm::radians(max3DAngleDeg));
        if (cos3D < minCos3D) {
            continue;
        }

        // 3) Nearest valid target wins; crosshair alignment breaks near-ties.
        const bool clearlyCloser = dist < (bestDist - kTieBreakDistanceWindow);
        const bool nearTieBetterAim = (std::abs(dist - bestDist) <= kTieBreakDistanceWindow) && (cosHoriz > bestCosHoriz);
        if (bestIdx < 0 || clearlyCloser || nearTieBetterAim) {
            bestDist = dist;
            bestCosHoriz = cosHoriz;
            bestIdx = static_cast<int>(i);
        }
    }

    return bestIdx;
}

bool InteractionSystem::hasValidTarget(const Scene& scene, const Player& player) const
{
    return findBestTarget(scene, player) >= 0;
}

std::string InteractionSystem::getBestTargetLabel(const Scene& scene, const Player& player) const
{
    const int idx = findBestTarget(scene, player);
    if (idx < 0 || idx >= static_cast<int>(scene.interactables.size())) {
        return "";
    }
    return scene.interactables[static_cast<size_t>(idx)].promptLabel;
}

bool InteractionSystem::tryInteract(Scene& scene, const Player& player, Camera& camera)
{
    if (isInteracting()) {
        return false;
    }

    const int targetIdx = findBestTarget(scene, player);
    if (targetIdx < 0) {
        logRejectionDiagnostics(scene, player);
        return false;
    }

    const Interactable& item = scene.interactables[static_cast<size_t>(targetIdx)];
    m_activeInteractableIdx = targetIdx;
    m_elapsed = 0.0f;
    m_lastProgress = 0.0f;
    camera.enterFocusMode(item.focusCamPos, item.focusCamTarget);

    if (item.objectIndex >= 0 && item.objectIndex < static_cast<int>(scene.objects.size())) {
        const SceneObject& obj = scene.objects[static_cast<size_t>(item.objectIndex)];
        std::cout << "[Interaction] Triggered '" << obj.id << "' ("
                  << animationTypeName(item.animType) << ", "
                  << item.duration << "s)\n";
    }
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
    m_lastProgress = t;

    const float envelope = evaluateThreePhaseEnvelope(t);

    SceneObject& obj = scene.objects[static_cast<size_t>(item.objectIndex)];
    resetObjectInteractionState(obj);

    switch (item.animType) {
    case AnimationType::Translate:
        obj.interactionOffset.position = item.animTarget * envelope;
        break;
    case AnimationType::Rotate: {
        // Full 360-degree spins ease monotonically 0 -> 360 (landing cleanly back at start);
        // partial rotations (e.g., hinged doors/lids) use the 3-phase open -> hold -> close curve.
        const float rotCurve = isFullRevolutionRotation(item) ? smoothstep01(t) : envelope;
        obj.interactionOffset.rotationDeg = item.animTarget * rotCurve;
        break;
    }
    case AnimationType::Scale: {
        // Add subtle breathing shimmer during the hold plateau so the scale peak feels alive.
        const float holdShimmer = (t >= 0.40f && t < 0.72f)
            ? 0.03f * std::sin((t - 0.40f) * 6.0f * kPi)
            : 0.0f;
        const float scaleWeight = std::clamp(envelope + holdShimmer, 0.0f, 1.05f);
        obj.interactionOffset.scale = glm::mix(glm::vec3(1.0f), item.animTarget, scaleWeight);
        break;
    }
    case AnimationType::ColorTint: {
        const float glowPulse = (t >= 0.40f && t < 0.72f)
            ? 0.06f * std::sin((t - 0.40f) * 6.0f * kPi)
            : 0.0f;
        const float tintWeight = std::clamp(envelope + glowPulse, 0.0f, 1.06f);
        obj.colorTint = glm::mix(glm::vec3(1.0f), item.animTarget, tintWeight);
        break;
    }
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
    m_lastProgress = 0.0f;
    camera.exitFocusMode();
}

void InteractionSystem::logRejectionDiagnostics(const Scene& scene, const Player& player) const
{
    if (scene.interactables.empty()) {
        std::cout << "[Interaction] No interactable objects in '" << scene.name << "'.\n";
        return;
    }

    const glm::vec3 eyePos = player.getEyePosition();
    const glm::vec3 playerFwd3D = player.getForwardVector();
    const glm::vec3 playerFlatFwd = player.getFlatForwardVector();

    int nearestIdx = -1;
    float nearestDist = std::numeric_limits<float>::max();
    float nearestHorizDeg = 180.0f;
    float nearest3DDeg = 180.0f;

    for (size_t i = 0; i < scene.interactables.size(); ++i) {
        const Interactable& item = scene.interactables[i];
        if (item.objectIndex < 0 || item.objectIndex >= static_cast<int>(scene.objects.size())) {
            continue;
        }
        const SceneObject& obj = scene.objects[static_cast<size_t>(item.objectIndex)];
        const glm::vec3 toObj = (obj.baseTransform.position + item.targetOffset) - eyePos;
        const float dist = glm::length(toObj);
        if (dist < nearestDist) {
            nearestDist = dist;
            nearestIdx = static_cast<int>(i);

            if (dist > kMinDistanceEpsilon) {
                const float cos3D = std::clamp(glm::dot(playerFwd3D, toObj / dist), -1.0f, 1.0f);
                nearest3DDeg = glm::degrees(std::acos(cos3D));
            }
            glm::vec3 flatToObj(toObj.x, 0.0f, toObj.z);
            const float flatLen = glm::length(flatToObj);
            if (flatLen > kMinDistanceEpsilon) {
                const float cosH = std::clamp(glm::dot(playerFlatFwd, flatToObj / flatLen), -1.0f, 1.0f);
                nearestHorizDeg = glm::degrees(std::acos(cosH));
            } else {
                nearestHorizDeg = 0.0f;
            }
        }
    }

    if (nearestIdx < 0) {
        return;
    }

    const Interactable& nearestItem = scene.interactables[static_cast<size_t>(nearestIdx)];
    const SceneObject& nearestObj = scene.objects[static_cast<size_t>(nearestItem.objectIndex)];
    const float max3DAngleDeg = std::min(nearestItem.maxAngleDeg + kVerticalConeToleranceDeg, kMaxVerticalConeDeg);

    std::cout << std::fixed << std::setprecision(2)
              << "[Interaction] Rejected (nearest '" << nearestObj.id << "': "
              << "dist=" << nearestDist << "m / max=" << nearestItem.maxDistance << "m, "
              << "horizAngle=" << nearestHorizDeg << "deg / max=" << nearestItem.maxAngleDeg << "deg, "
              << "3dAngle=" << nearest3DDeg << "deg / max=" << max3DAngleDeg << "deg)\n";
}

void InteractionSystem::resetObjectInteractionState(SceneObject& obj) const
{
    obj.interactionOffset = Transform{};
    obj.colorTint = glm::vec3(1.0f);
}

#include "Member4_InteractionsScene2/InteractionSystem.h"
#include "Member2_NavigationUI/Camera.h"
#include "Member2_NavigationUI/Player.h"
#include "Member4_InteractionsScene2/Scene2Builder.h"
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

bool scene2ViewIsClear(const glm::vec3& position, const glm::vec3& target,
    const std::vector<CollisionBox>& originalBoxes, const std::vector<CollisionBox>& boxes,
    int ignoredObject)
{
    for (int step = 0; step < 20; step++) {
        glm::vec3 point = position + (target - position) * (step / 20.0f);
        for (unsigned int i = 0; i < boxes.size(); i++) {
            if (originalBoxes[i].objectIndex == ignoredObject) continue;
            const CollisionBox& box = boxes[i];
            if (point.x >= box.minimum.x && point.x <= box.maximum.x &&
                point.y >= box.minimum.y && point.y <= box.maximum.y &&
                point.z >= box.minimum.z && point.z <= box.maximum.z) return false;
        }
    }
    return true;
}

glm::vec3 scene2FocusPosition(const Scene& scene, const Interactable& item, const Player& player)
{
    glm::vec3 toPlayer = player.getPosition() - item.focusCamTarget;
    toPlayer.y = 0.0f;
    float playerDistance = glm::length(toPlayer);
    if (playerDistance < 0.001f) toPlayer = -player.getFlatForwardVector();
    else toPlayer = glm::normalize(toPlayer);
    glm::vec3 side(-toPlayer.z, 0.0f, toPlayer.x);
    glm::vec3 offset = item.focusCamPos - item.focusCamTarget;
    offset.y = 0.0f;
    float distance = std::max(glm::length(offset), playerDistance * 1.5f + 1.5f);
    std::vector<CollisionBox> originalBoxes = Scene2Builder::buildCollisionBoxes(scene);
    std::vector<CollisionBox> boxes = Collision::getWorldBoxes(originalBoxes, scene.objects);
    glm::vec3 bestPosition = item.focusCamPos;
    float bestScore = std::numeric_limits<float>::max();
    // Try the two spectator sides, with a higher shot available if furniture blocks one.
    for (int height = 0; height < 2; height++) {
        for (int sign = -1; sign <= 1; sign += 2) {
            glm::vec3 position = item.focusCamTarget + side * distance * static_cast<float>(sign);
            position += toPlayer * distance * 0.4f;
            position.y = item.focusCamPos.y + height;
            bool objectVisible = scene2ViewIsClear(position, item.focusCamTarget, originalBoxes, boxes, item.objectIndex);
            bool playerVisible = scene2ViewIsClear(position, player.getEyePosition(), originalBoxes, boxes, -1);
            float score = glm::distance(position, item.focusCamPos) + height * 2.0f;
            if (!objectVisible || !playerVisible) score += 100.0f;
            if (score < bestScore) {
                bestScore = score;
                bestPosition = position;
            }
        }
    }
    return bestPosition;
}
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
    glm::vec3 focusPosition = item.focusCamPos;
    if (scene.objects[item.objectIndex].id == "s1_popcorn_lid") {
        // Use the opposite showcase side if the visitor would hide the kettle.
        glm::vec3 toCamera = focusPosition - item.focusCamTarget;
        glm::vec3 toPlayer = player.getPosition() - item.focusCamTarget;
        toCamera.y = 0.0f;
        toPlayer.y = 0.0f;
        glm::vec3 direction = glm::normalize(toCamera);
        float forwardDistance = glm::dot(toPlayer, direction);
        float sideDistance = glm::length(toPlayer - direction * forwardDistance);
        if (forwardDistance > 0.0f && sideDistance < 0.9f) {
            focusPosition.x = 2.0f * item.focusCamTarget.x - focusPosition.x;
        }
    }
    else if (scene.objects[item.objectIndex].id.find("s2_") == 0) {
        // Scene 2 shows the visitor beside the object during its animation.
        focusPosition = scene2FocusPosition(scene, item, player);
    }
    camera.enterFocusMode(focusPosition, item.focusCamTarget);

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
    case AnimationType::Translate: {
        float movement = envelope;
        if (obj.id == "s1_sky_drop_seat") {
            // Six-second ride: 3.6 seconds up, 1.2 seconds waiting, 1.2 seconds down.
            if (t < 0.60f) {
                movement = smoothstep01(t / 0.60f);
            } else if (t < 0.80f) {
                movement = 1.0f;
            } else {
                movement = 1.0f - smoothstep01((t - 0.80f) / 0.20f);
            }
        }
        if (obj.id == "s1_bumper_car") {
            float pathProgress = 0.0f;
            float heading = 0.0f;
            if (t < 0.12f) {
                // Turn toward the track before starting to drive.
                heading = 90.0f * smoothstep01(t / 0.12f);
            } else if (t < 0.88f) {
                pathProgress = smoothstep01((t - 0.12f) / 0.76f);
                heading = 90.0f - 360.0f * pathProgress;
            } else {
                pathProgress = 1.0f;
                heading = -270.0f - 90.0f * smoothstep01((t - 0.88f) / 0.12f);
            }
            float angle = 2.0f * kPi * pathProgress;
            float localX = item.animTarget.x * std::sin(angle);
            float localZ = item.animTarget.z * (1.0f - std::cos(angle));
            float arenaAngle = glm::radians(obj.baseTransform.rotationDeg.y);
            // Position offsets are in world space, so turn the path with the arena.
            obj.interactionOffset.position.x = localX * std::cos(arenaAngle) + localZ * std::sin(arenaAngle);
            obj.interactionOffset.position.z = -localX * std::sin(arenaAngle) + localZ * std::cos(arenaAngle);
            obj.interactionOffset.rotationDeg.y = heading;
        } else {
            obj.interactionOffset.position = item.animTarget * movement;
        }
        break;
    }
    case AnimationType::Rotate: {
        // Full 360-degree spins ease monotonically 0 -> 360 (landing cleanly back at start);
        // partial rotations (e.g., hinged doors/lids) use the 3-phase open -> hold -> close curve.
        const float rotCurve = isFullRevolutionRotation(item) ? smoothstep01(t) : envelope;
        obj.interactionOffset.rotationDeg = item.animTarget * rotCurve;
        if (obj.id == "s1_ferris_wheel") {
            float angle = glm::radians(obj.interactionOffset.rotationDeg.z);
            for (unsigned int i = 0; i < scene.objects.size(); i++) {
                SceneObject& cabin = scene.objects[i];
                if (cabin.id.find("s1_ferris_cabin_") != 0) continue;
                glm::vec3 start = cabin.baseTransform.position - obj.baseTransform.position;
                glm::vec3 rotated = start;
                rotated.x = start.x * std::cos(angle) - start.y * std::sin(angle);
                rotated.y = start.x * std::sin(angle) + start.y * std::cos(angle);
                // Move the suspension point around the wheel without tilting the cabin.
                cabin.interactionOffset.position = rotated - start;
            }
        }
        break;
    }
    case AnimationType::Scale: {
        // Add subtle breathing shimmer during the hold plateau so the scale peak feels alive.
        const float holdShimmer = (t >= 0.40f && t < 0.72f)
            ? 0.03f * std::sin((t - 0.40f) * 6.0f * kPi)
            : 0.0f;
        const float scaleWeight = std::clamp(envelope + holdShimmer, 0.0f, 1.05f);
        obj.interactionOffset.scale = glm::mix(glm::vec3(1.0f), item.animTarget, scaleWeight);
        if (obj.id == "s1_ticket_shutter") {
            // Retract toward the top edge without the generic scale shimmer.
            obj.interactionOffset.scale = glm::mix(glm::vec3(1.0f), item.animTarget, envelope);
        }
        if (obj.id == "s1_cotton_candy_floss") {
            // Clear the old serving, grow a fresh puff, then display the finished candy.
            float shrinkAmount = 0.0f;
            if (t < 0.15f) {
                shrinkAmount = smoothstep01(t / 0.15f);
            } else if (t < 0.80f) {
                shrinkAmount = 1.0f - smoothstep01((t - 0.15f) / 0.65f);
            }
            obj.interactionOffset.scale = glm::mix(glm::vec3(1.0f), item.animTarget, shrinkAmount);
            int headIndex = scene.findObjectIndex("s1_cotton_candy_head");
            if (headIndex >= 0) {
                scene.objects[headIndex].interactionOffset.rotationDeg.y = 1440.0f * smoothstep01(t);
            }
        }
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
            SceneObject& obj = scene.objects[static_cast<size_t>(objIdx)];
            resetObjectInteractionState(obj);
            // Linked moving parts must also reset when the ride ends or Tab cancels it.
            if (obj.id == "s1_ferris_wheel") {
                for (unsigned int i = 0; i < scene.objects.size(); i++) {
                    if (scene.objects[i].id.find("s1_ferris_cabin_") == 0) {
                        resetObjectInteractionState(scene.objects[i]);
                    }
                }
            } else if (obj.id == "s1_cotton_candy_floss") {
                int headIndex = scene.findObjectIndex("s1_cotton_candy_head");
                if (headIndex >= 0) resetObjectInteractionState(scene.objects[headIndex]);
            }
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

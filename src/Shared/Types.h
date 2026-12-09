#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <memory>
#include <string>

class Model;

// ============================================================================
// Shared Contracts (Locked Day 1)
// All 4 members depend on these structs; modify only with team consensus.
// ============================================================================

struct Transform {
    glm::vec3 position{0.0f, 0.0f, 0.0f};
    glm::vec3 rotationDeg{0.0f, 0.0f, 0.0f}; // Euler XYZ in degrees
    glm::vec3 scale{1.0f, 1.0f, 1.0f};
};

struct SceneBounds {
    float minX = -8.0f;
    float maxX =  8.0f;
    float minZ = -8.0f;
    float maxZ =  8.0f;
};

enum class CameraMode {
    FirstPerson = 0,
    ThirdPerson,
    Top,
    Front,
    Side,
    InteractionFocus
};

enum class AnimationType {
    Translate = 0,
    Rotate,
    Scale,
    ColorTint
};

struct SceneObject {
    std::string id;
    std::shared_ptr<Model> model;

    // Layered transforms keep Member 1/4 placement, Member 4 interaction,
    // and Member 3 horror animations completely decoupled:
    //   - baseTransform:     Owned by Scene1Builder (M1) / Scene2Builder (M4)
    //   - interactionOffset: Owned exclusively by InteractionSystem (M4)
    //   - horrorOffset:      Owned exclusively by HorrorController (M3)
    //   - colorTint:         Owned exclusively by InteractionSystem (M4);
    //                        HorrorController modulates lights, NOT colorTint.
    Transform baseTransform;
    Transform interactionOffset;
    Transform horrorOffset;

    glm::vec3 colorTint{1.0f, 1.0f, 1.0f};
    // Set false on ground planes, walls, ceilings, and structural room shells.
    bool allowHorrorMotion = true;

    glm::mat4 getFinalModelMatrix() const
    {
        const glm::vec3 pos = baseTransform.position + interactionOffset.position + horrorOffset.position;
        const glm::vec3 rot = baseTransform.rotationDeg + interactionOffset.rotationDeg + horrorOffset.rotationDeg;
        const glm::vec3 scl = baseTransform.scale * interactionOffset.scale * horrorOffset.scale;

        glm::mat4 modelMat(1.0f);
        modelMat = glm::translate(modelMat, pos);
        modelMat = glm::rotate(modelMat, glm::radians(rot.y), glm::vec3(0.0f, 1.0f, 0.0f));
        modelMat = glm::rotate(modelMat, glm::radians(rot.x), glm::vec3(1.0f, 0.0f, 0.0f));
        modelMat = glm::rotate(modelMat, glm::radians(rot.z), glm::vec3(0.0f, 0.0f, 1.0f));
        modelMat = glm::scale(modelMat, scl);
        return modelMat;
    }
};

struct Interactable {
    int objectIndex = -1;
    // Offset from baseTransform.position to the visual center of the model
    // (useful when imported meshes have their pivot at the floor/base).
    glm::vec3 targetOffset{0.0f, 0.0f, 0.0f};
    float maxDistance = 3.5f;
    float maxAngleDeg = 40.0f;
    glm::vec3 focusCamPos{0.0f, 1.8f, 3.0f};
    glm::vec3 focusCamTarget{0.0f, 1.0f, 0.0f};
    AnimationType animType = AnimationType::Rotate;
    glm::vec3 animTarget{0.0f, 90.0f, 0.0f};
    float duration = 2.5f;
    std::string promptLabel = "Inspect";
};

struct DirectionalLight {
    bool enabled = true;
    glm::vec3 direction{-0.4f, -1.0f, -0.3f};
    glm::vec3 color{0.95f, 0.95f, 1.0f};
    float intensity = 0.65f;
};

struct PointLight {
    bool enabled = true;
    glm::vec3 position{0.0f, 3.2f, 0.0f};
    glm::vec3 color{1.0f, 0.82f, 0.55f};
    float intensity = 1.2f;
    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;
};

struct SpotLight {
    bool enabled = true;
    glm::vec3 position{0.0f, 1.6f, 0.0f};
    glm::vec3 direction{0.0f, 0.0f, -1.0f};
    glm::vec3 color{1.0f, 0.98f, 0.9f};
    float intensity = 1.4f;
    float innerCutoffDeg = 14.0f;
    float outerCutoffDeg = 22.0f;
    float constant = 1.0f;
    float linear = 0.07f;
    float quadratic = 0.017f;
};

struct HorrorState {
    bool active = false;
    glm::vec3 cameraShakeOffset{0.0f, 0.0f, 0.0f};
    float lightDimFactor = 1.0f;
    float elapsedTime = 0.0f;
};

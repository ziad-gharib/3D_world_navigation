#include "Member4_InteractionsScene2/Scene2Builder.h"
#include "Member1_Core/Model.h"

#include <iostream>
#include <string>

namespace Scene2Builder {

namespace {
void registerInteractable(Scene& scene, const std::string& objectId, Interactable config)
{
    const int idx = scene.findObjectIndex(objectId);
    if (idx < 0) {
        std::cerr << "[Scene2Builder] Warning: Cannot bind interactable; object '"
                  << objectId << "' not found.\n";
        return;
    }
    config.objectIndex = idx;
    scene.interactables.push_back(std::move(config));
}
} // namespace

Scene build()
{
    Scene scene;
    scene.name = "Scene 2 (Starter Room)";
    scene.bounds = {-8.0f, 8.0f, -8.0f, 8.0f};
    scene.playerSpawn = {0.0f, 0.0f, 5.0f};
    scene.playerYawDeg = -90.0f;

    // Ground plane (distinct palette from Scene 1; static during Horror Mode)
    {
        SceneObject ground;
        ground.id = "s2_ground";
        ground.model = Model::createGroundPlane(18.0f, 6.0f, {105, 80, 75}, {75, 55, 50});
        ground.allowHorrorMotion = false;
        scene.objects.push_back(ground);
    }

    // Starter placeholder object 1 (Scale interaction)
    {
        SceneObject obj;
        obj.id = "s2_crystal_scale";
        obj.model = Model::createPlaceholderCube({160, 110, 220}, {100, 65, 155});
        obj.baseTransform.position = {-2.8f, 0.9f, -1.0f};
        obj.baseTransform.scale = {1.0f, 1.8f, 1.0f};
        scene.objects.push_back(obj);

        Interactable inter;
        inter.targetOffset = {0.0f, 0.1f, 0.0f};
        inter.maxDistance = 3.8f;
        inter.maxAngleDeg = 45.0f;
        inter.focusCamPos = {-1.0f, 1.8f, 1.8f};
        inter.focusCamTarget = {-2.8f, 1.0f, -1.0f};
        inter.animType = AnimationType::Scale;
        inter.animTarget = {1.55f, 1.55f, 1.55f};
        inter.duration = 2.8f;
        inter.promptLabel = "Inspect Crystal";
        registerInteractable(scene, "s2_crystal_scale", inter);
    }

    // Starter placeholder object 2 (ColorTint interaction)
    {
        SceneObject obj;
        obj.id = "s2_beacon_color";
        obj.model = Model::createPlaceholderCube({215, 200, 145}, {150, 135, 95});
        obj.baseTransform.position = {2.8f, 0.7f, -0.5f};
        obj.baseTransform.scale = {1.3f, 1.4f, 1.3f};
        scene.objects.push_back(obj);

        Interactable inter;
        inter.targetOffset = {0.0f, 0.1f, 0.0f};
        inter.maxDistance = 3.8f;
        inter.maxAngleDeg = 45.0f;
        inter.focusCamPos = {1.0f, 1.6f, 2.0f};
        inter.focusCamTarget = {2.8f, 0.8f, -0.5f};
        inter.animType = AnimationType::ColorTint;
        inter.animTarget = {1.75f, 0.30f, 0.30f};
        inter.duration = 2.8f;
        inter.promptLabel = "Activate Beacon";
        registerInteractable(scene, "s2_beacon_color", inter);
    }

    // Starter placeholder object 3 (Static architectural prop — excluded from Horror motion)
    {
        SceneObject obj;
        obj.id = "s2_arch_prop";
        obj.model = Model::createPlaceholderCube({120, 170, 130}, {80, 115, 88});
        obj.baseTransform.position = {0.0f, 1.1f, -4.5f};
        obj.baseTransform.scale = {2.4f, 2.2f, 0.8f};
        obj.allowHorrorMotion = false;
        scene.objects.push_back(obj);
    }

    // TODO (Member 4): Replace placeholders with >= 8 unique imported textured models for Scene 2.

    // Starter 3 light sources (Directional, Point, Spotlight)
    scene.dirLight.direction = {0.4f, -1.0f, -0.3f};
    scene.dirLight.color = {0.85f, 0.90f, 1.0f};
    scene.dirLight.intensity = 0.50f;

    scene.pointLight.position = {0.0f, 3.2f, -1.0f};
    scene.pointLight.color = {0.55f, 0.88f, 1.0f};
    scene.pointLight.intensity = 1.35f;

    scene.spotLight.color = {1.0f, 0.95f, 0.88f};
    scene.spotLight.intensity = 1.4f;

    return scene;
}

} // namespace Scene2Builder

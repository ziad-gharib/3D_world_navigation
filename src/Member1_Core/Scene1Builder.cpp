#include "Member1_Core/Scene1Builder.h"
#include "Member1_Core/Model.h"

namespace Scene1Builder {

Scene build()
{
    Scene scene;
    scene.name = "Scene 1 (Starter Room)";
    scene.bounds = {-8.0f, 8.0f, -8.0f, 8.0f};
    scene.playerSpawn = {0.0f, 0.0f, 5.0f};
    scene.playerYawDeg = -90.0f;

    // Ground plane
    {
        SceneObject ground;
        ground.id = "s1_ground";
        ground.model = Model::createGroundPlane(18.0f, 6.0f, {85, 92, 105}, {60, 65, 75});
        ground.allowHorrorMotion = false;
        scene.objects.push_back(ground);
    }

    // Starter placeholder object 1 (Rotate interaction)
    {
        SceneObject obj;
        obj.id = "s1_pedestal_rotate";
        obj.model = Model::createPlaceholderCube({200, 150, 80}, {130, 95, 50});
        obj.baseTransform.position = {-3.0f, 0.75f, 0.0f};
        obj.baseTransform.scale = {1.2f, 1.5f, 1.2f};
        scene.objects.push_back(obj);

        Interactable inter;
        inter.objectIndex = static_cast<int>(scene.objects.size()) - 1;
        inter.maxDistance = 3.8f;
        inter.maxAngleDeg = 45.0f;
        inter.focusCamPos = {-1.2f, 1.6f, 2.4f};
        inter.focusCamTarget = {-3.0f, 0.8f, 0.0f};
        inter.animType = AnimationType::Rotate;
        inter.animTarget = {0.0f, 180.0f, 0.0f};
        inter.duration = 2.5f;
        scene.interactables.push_back(inter);
    }

    // Starter placeholder object 2 (Translate interaction)
    {
        SceneObject obj;
        obj.id = "s1_crate_lift";
        obj.model = Model::createPlaceholderCube({80, 175, 195}, {50, 115, 130});
        obj.baseTransform.position = {3.0f, 0.6f, -1.0f};
        obj.baseTransform.scale = {1.2f, 1.2f, 1.2f};
        scene.objects.push_back(obj);

        Interactable inter;
        inter.objectIndex = static_cast<int>(scene.objects.size()) - 1;
        inter.maxDistance = 3.8f;
        inter.maxAngleDeg = 45.0f;
        inter.focusCamPos = {1.2f, 1.6f, 1.4f};
        inter.focusCamTarget = {3.0f, 0.9f, -1.0f};
        inter.animType = AnimationType::Translate;
        inter.animTarget = {0.0f, 1.1f, 0.0f};
        inter.duration = 2.5f;
        scene.interactables.push_back(inter);
    }

    // Starter placeholder object 3 (Static prop)
    {
        SceneObject obj;
        obj.id = "s1_pillar_prop";
        obj.model = Model::createPlaceholderCube({160, 160, 165}, {110, 110, 118});
        obj.baseTransform.position = {0.0f, 1.25f, -4.5f};
        obj.baseTransform.scale = {1.0f, 2.5f, 1.0f};
        scene.objects.push_back(obj);
    }

    // TODO (Member 1): Add at least 8 unique imported textured models for Scene 1.

    // Starter 3 light sources (Directional, Point, Spotlight)
    scene.dirLight.direction = {-0.35f, -1.0f, -0.25f};
    scene.dirLight.color = {0.90f, 0.92f, 1.0f};
    scene.dirLight.intensity = 0.55f;

    scene.pointLight.position = {0.0f, 3.5f, -1.5f};
    scene.pointLight.color = {1.0f, 0.78f, 0.45f};
    scene.pointLight.intensity = 1.3f;

    scene.spotLight.color = {1.0f, 0.97f, 0.90f};
    scene.spotLight.intensity = 1.4f;

    return scene;
}

} // namespace Scene1Builder

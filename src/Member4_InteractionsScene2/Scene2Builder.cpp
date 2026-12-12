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

void addModelObject(
    Scene& scene,
    const std::string& id,
    const std::string& objPath,
    const glm::vec3& position,
    const glm::vec3& rotationDeg,
    float uniformScale,
    bool allowHorrorMotion)
{
    SceneObject obj;
    obj.id = id;
    obj.model = Model::loadFromFile(objPath);
    obj.baseTransform.position = position;
    obj.baseTransform.rotationDeg = rotationDeg;
    obj.baseTransform.scale = glm::vec3(uniformScale);
    obj.allowHorrorMotion = allowHorrorMotion;
    scene.objects.push_back(std::move(obj));
}
} // namespace

Scene build()
{
    Scene scene;
    scene.name = "Scene 2 - Carnival Arcade & Lounge Pavilion";
    scene.bounds = {-7.5f, 7.5f, -7.5f, 7.5f};
    scene.playerSpawn = {0.0f, 0.0f, 6.0f};
    scene.playerYawDeg = -90.0f;

    // Textured retro arcade pavilion floor (static during Horror Mode)
    {
        SceneObject ground;
        ground.id = "s2_ground";
        ground.model = Model::createGroundPlane(18.0f, 9.0f, {58, 44, 78}, {38, 28, 54});
        ground.allowHorrorMotion = false;
        scene.objects.push_back(std::move(ground));
    }

    // ========================================================================
    // 9 Unique Imported Textured Models (Zero overlap with Scene 1 or Player)
    // Scale convention: 1.0 OpenGL unit = 1 meter
    // ========================================================================

    // 1) Smash TV Arcade Cabinet — Back Centerpiece [Interactive: ColorTint]
    addModelObject(
        scene,
        "s2_arcade_cabinet",
        "assets/models/scene2/arcade_cabinet/arcade_cabinet.obj",
        {0.0f, 0.01f, -5.2f},
        {0.0f, 0.0f, 0.0f},
        1.04f,
        true);
    {
        Interactable inter;
        inter.targetOffset = {0.0f, 1.05f, 0.0f};
        inter.maxDistance = 3.8f;
        inter.maxAngleDeg = 42.0f;
        inter.focusCamPos = {0.0f, 1.45f, -2.55f};
        inter.focusCamTarget = {0.0f, 1.05f, -5.2f};
        inter.animType = AnimationType::ColorTint;
        inter.animTarget = {1.85f, 0.35f, 1.80f}; // Neon crimson/violet arcade surge
        inter.duration = 3.0f;
        inter.promptLabel = "Activate Arcade Cabinet";
        registerInteractable(scene, "s2_arcade_cabinet", inter);
    }

    // 2) Modern Claw Machine — Left Arcade Aisle [Interactive: Translate]
    addModelObject(
        scene,
        "s2_claw_machine",
        "assets/models/scene2/claw_machine/claw_machine.obj",
        {-4.5f, 0.0f, -0.8f},
        {0.0f, 90.0f, 0.0f},
        0.98f,
        true);
    {
        Interactable inter;
        // The mesh is offset from its origin. Frame its full 0.85-unit lift.
        inter.targetOffset = {0.0f, 1.05f, 1.13f};
        inter.maxDistance = 3.8f;
        inter.maxAngleDeg = 42.0f;
        inter.focusCamPos = {-1.05f, 2.15f, 0.33f};
        inter.focusCamTarget = {-4.5f, 1.55f, 0.33f};
        inter.animType = AnimationType::Translate;
        inter.animTarget = {0.0f, 0.85f, 0.0f}; // Paranormal hover/lift
        inter.duration = 3.0f;
        inter.promptLabel = "Lift Claw Machine";
        registerInteractable(scene, "s2_claw_machine", inter);
    }

    // 3) Kids Arcade Prize Table — Center Display (static so trophy rests solidly on top)
    addModelObject(
        scene,
        "s2_children_table",
        "assets/models/scene2/children_table/children_table.obj",
        {0.0f, 0.42f, -0.8f},
        {0.0f, 0.0f, 0.0f},
        0.0145f,
        false);

    // 4) Golden Pac-Man Trophy — Resting on top of Prize Table [Interactive: Rotate 360]
    addModelObject(
        scene,
        "s2_pacman_trophy",
        "assets/models/scene2/pacman_trophy/pacman_trophy.obj",
        {0.0f, 0.76f, -0.8f},
        {0.0f, 0.0f, 0.0f},
        0.114f,
        true);
    {
        Interactable inter;
        inter.targetOffset = {0.0f, 0.42f, 0.0f};
        inter.maxDistance = 3.5f;
        inter.maxAngleDeg = 45.0f;
        inter.focusCamPos = {0.0f, 1.5f, 0.45f};
        inter.focusCamTarget = {0.0f, 1.15f, -0.8f};
        inter.animType = AnimationType::Rotate;
        inter.animTarget = {0.0f, 360.0f, 0.0f}; // Smooth full-revolution golden spin
        inter.duration = 3.0f;
        inter.promptLabel = "Spin Pac-Man Trophy";
        registerInteractable(scene, "s2_pacman_trophy", inter);
    }

    // 5) King Julien Mascot Statue — Right Aisle Showcase [Interactive: Scale]
    addModelObject(
        scene,
        "s2_king_julien",
        "assets/models/scene2/king_julien/king_julien.obj",
        {4.2f, 0.72f, -0.4f},
        {0.0f, -90.0f, 0.0f},
        0.76f,
        true);
    {
        Interactable inter;
        inter.targetOffset = {0.0f, 0.0f, 0.0f}; // Mesh origin is already centered in Y
        inter.maxDistance = 3.8f;
        inter.maxAngleDeg = 42.0f;
        inter.focusCamPos = {1.65f, 1.35f, -0.4f};
        inter.focusCamTarget = {4.2f, 0.65f, -0.4f};
        inter.animType = AnimationType::Scale;
        inter.animTarget = {1.45f, 1.45f, 1.45f}; // Inflate + shimmer peak
        inter.duration = 3.0f;
        inter.promptLabel = "Inspect Mascot Statue";
        registerInteractable(scene, "s2_king_julien", inter);
    }

    // 6) Vintage Claw Machine — Back-Left Anchor (static during Horror Mode)
    addModelObject(
        scene,
        "s2_vintage_claw_machine",
        "assets/models/scene2/vintage_claw_machine/vintage_claw_machine.obj",
        {-4.8f, 0.0f, -5.2f},
        {0.0f, 205.0f, 0.0f},
        0.88f,
        false);

    // 7) Retro PSX Vending Machine — Back-Right Anchor (mirrors Vintage Claw Machine on back-left)
    addModelObject(
        scene,
        "s2_vending_machine",
        "assets/models/scene2/vending_machine/vending_machine.obj",
        {4.8f, 0.0f, -5.2f},
        {0.0f, 65.0f, 0.0f},
        14.85f,
        false);

    // 8) Arcade Gaming Chair — Left Lounge Zone (animated during Horror Mode)
    addModelObject(
        scene,
        "s2_gaming_chair",
        "assets/models/scene2/gaming_chair/gaming_chair.obj",
        {-4.5f, 0.70f, 2.8f},
        {0.0f, 300.0f, 0.0f},
        0.040f,
        true);

    // 9) Antique Leather Sofa Set — Right Lounge Anchor (static during Horror Mode)
    addModelObject(
        scene,
        "s2_leather_sofa",
        "assets/models/scene2/leather_sofa/leather_sofa.obj",
        {4.5f, 0.0f, 4.2f},
        {0.0f, -145.0f, 0.0f},
        1.00f,
        false);

    // ========================================================================
    // Distinct Arcade Pavilion Lighting (Directional + Point + Spotlight)
    // ========================================================================
    scene.dirLight.direction = {0.35f, -1.0f, -0.25f};
    scene.dirLight.color = {0.72f, 0.78f, 1.00f}; // Cool indigo pavilion fill
    scene.dirLight.intensity = 0.48f;

    scene.pointLight.position = {0.0f, 3.8f, -1.2f};
    scene.pointLight.color = {0.50f, 0.88f, 1.00f}; // Vibrant neon cyan arcade glow
    scene.pointLight.intensity = 1.55f;

    scene.spotLight.color = {1.00f, 0.96f, 0.88f}; // Crisp warm flashlight
    scene.spotLight.intensity = 1.50f;

    return scene;
}

std::vector<CollisionBox> buildCollisionBoxes(const Scene& scene)
{
    std::vector<CollisionBox> boxes;
    // Bounds measured from the imported geometry after its original rotation/scale.
    Collision::addBox(boxes, scene, "s2_arcade_cabinet", {-0.37f, -0.01f, -0.62f}, {0.39f, 1.95f, 0.33f});
    Collision::addBox(boxes, scene, "s2_claw_machine", {-0.43f, 0.00f, 0.71f}, {0.43f, 2.15f, 1.55f});
    Collision::addBox(boxes, scene, "s2_children_table", {-0.40f, -0.42f, -0.56f}, {0.40f, 0.34f, 0.56f});
    Collision::addBox(boxes, scene, "s2_pacman_trophy", {-0.52f, -0.02f, -0.28f}, {0.52f, 0.84f, 0.28f});
    Collision::addBox(boxes, scene, "s2_king_julien", {-0.59f, -0.73f, -0.55f}, {0.58f, 0.73f, 0.55f});
    Collision::addBox(boxes, scene, "s2_vintage_claw_machine", {-0.63f, -0.01f, -0.63f}, {0.75f, 2.25f, 0.91f});
    Collision::addBox(boxes, scene, "s2_vending_machine", {-0.80f, 0.00f, -0.77f}, {0.82f, 2.05f, 0.77f});
    Collision::addBox(boxes, scene, "s2_gaming_chair", {-0.34f, -0.71f, -0.40f}, {0.37f, 0.55f, 0.37f});
    Collision::addBox(boxes, scene, "s2_leather_sofa", {-1.01f, -0.01f, -2.33f}, {1.44f, 0.95f, 0.93f});
    return boxes;
}

} // namespace Scene2Builder

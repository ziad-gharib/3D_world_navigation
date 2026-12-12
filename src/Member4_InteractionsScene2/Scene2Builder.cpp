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

    // Retro 80s/90s neon arcade carpet floor (falls back to checkerboard if assets omitted)
    {
        SceneObject ground;
        ground.id = "s2_ground";
        ground.model = Model::createTexturedGroundPlane(17.2f, 5.5f, "assets/textures/scene2/arcade_carpet.png");
        if (!ground.model) {
            ground.model = Model::createGroundPlane(17.2f, 8.0f, {58, 44, 78}, {38, 28, 54});
        }
        ground.allowHorrorMotion = false;
        scene.objects.push_back(std::move(ground));
    }

    // Enclosed retro arcade hall environment (walls, ceiling, emissive neon trim,
    // overhead light bars, ARCADE ZONE marquee & posters, floor runner).
    // Additional to the 10 unique imported props below; hidden cleanly in Top/Front/Side cutaway.
    {
        const struct {
            const char* id;
            const char* file;
        } hallParts[] = {
            {"s2_hall_walls",          "walls.obj"},
            {"s2_ceiling",             "ceiling.obj"},
            {"s2_hall_neon_trim",      "neon_trim.obj"},
            {"s2_hall_ceiling_lights", "ceiling_lights.obj"},
            {"s2_floor_borders",       "floor_borders.obj"}
        };
        for (const auto& part : hallParts) {
            SceneObject hallObj;
            hallObj.id = part.id;
            hallObj.model = Model::loadFromFile(std::string("assets/models/scene2/arcade_hall/") + part.file);
            hallObj.allowHorrorMotion = false;
            if (hallObj.model) {
                scene.objects.push_back(std::move(hallObj));
            }
        }
    }

    // ========================================================================
    // 10 Unique Imported Textured Models (Zero overlap with Scene 1 or Player)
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

    // 2) Retro Air Hockey Table — Left Arcade Play Zone [Interactive: Translate]
    addModelObject(
        scene,
        "s2_air_hockey",
        "assets/models/scene2/air_hockey/air_hockey.obj",
        {-4.3f, 0.0f, -0.6f},
        {0.0f, 90.0f, 0.0f},
        0.205f,
        true);
    {
        Interactable inter;
        inter.targetOffset = {0.0f, 0.85f, 0.0f};
        inter.maxDistance = 4.0f;
        inter.maxAngleDeg = 42.0f;
        inter.focusCamPos = {-1.05f, 1.95f, -0.6f};
        inter.focusCamTarget = {-4.3f, 1.15f, -0.6f};
        inter.animType = AnimationType::Translate;
        inter.animTarget = {0.0f, 0.75f, 0.0f}; // Paranormal hover/lift
        inter.duration = 3.0f;
        inter.promptLabel = "Lift Air Hockey Table";
        registerInteractable(scene, "s2_air_hockey", inter);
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
        {4.4f, 0.72f, -0.4f},
        {0.0f, -90.0f, 0.0f},
        0.76f,
        true);
    {
        Interactable inter;
        inter.targetOffset = {0.0f, 0.0f, 0.0f}; // Mesh origin is already centered in Y
        inter.maxDistance = 3.8f;
        inter.maxAngleDeg = 42.0f;
        inter.focusCamPos = {1.85f, 1.35f, -0.4f};
        inter.focusCamTarget = {4.4f, 0.65f, -0.4f};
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

    // 7) Classic Pinball Machine — Back-Right Anchor (replaces vending machine, mirrors claw machine)
    addModelObject(
        scene,
        "s2_pinball_machine",
        "assets/models/scene2/pinball_machine/pinball_machine.obj",
        {4.6f, 0.0f, -5.2f},
        {0.0f, -20.0f, 0.0f},
        0.96f,
        false);

    // 8) 3D Game Room Neon Sign — Centered on Front-Facing Back Wall
    addModelObject(
        scene,
        "s2_game_room_neon",
        "assets/models/scene2/game_room_neon/game_room_neon.obj",
        {0.0f, 2.75f, -8.15f},
        {0.0f, 0.0f, 0.0f},
        0.00215f,
        false);

    // 9) Arcade Gaming Chair — Front-Left Lounge Corner (angled toward arcade floor & mirroring sofa)
    addModelObject(
        scene,
        "s2_gaming_chair",
        "assets/models/scene2/gaming_chair/gaming_chair.obj",
        {-4.2f, 0.70f, 4.2f},
        {0.0f, 325.0f, 0.0f},
        0.040f,
        true);

    // 10) Antique Leather Sofa Set — Front-Right Lounge Anchor (static during Horror Mode)
    addModelObject(
        scene,
        "s2_leather_sofa",
        "assets/models/scene2/leather_sofa/leather_sofa.obj",
        {4.5f, 0.0f, 4.2f},
        {0.0f, -145.0f, 0.0f},
        1.00f,
        false);

    // ========================================================================
    // Distinct Retro Arcade Hall Lighting (Directional + Point + Spotlight)
    // ========================================================================
    scene.dirLight.direction = {0.30f, -1.0f, -0.20f};
    scene.dirLight.color = {0.74f, 0.78f, 1.00f}; // Moody indigo arcade fill
    scene.dirLight.intensity = 0.52f;

    scene.pointLight.position = {0.0f, 4.4f, -1.0f};
    scene.pointLight.color = {0.72f, 0.90f, 1.00f}; // Cool cyan overhead arcade wash
    scene.pointLight.intensity = 1.35f;
    scene.pointLight.linear = 0.032f;
    scene.pointLight.quadratic = 0.007f;

    scene.spotLight.color = {1.00f, 0.95f, 0.88f}; // Crisp player flashlight beam
    scene.spotLight.intensity = 1.40f;

    return scene;
}

std::vector<CollisionBox> buildCollisionBoxes(const Scene& scene)
{
    std::vector<CollisionBox> boxes;
    // Bounds measured from the imported geometry after its original rotation/scale.
    Collision::addBox(boxes, scene, "s2_arcade_cabinet", {-0.37f, -0.01f, -0.62f}, {0.39f, 1.95f, 0.33f});
    Collision::addBox(boxes, scene, "s2_air_hockey", {-0.67f, 0.00f, -1.16f}, {0.67f, 1.64f, 1.16f});
    Collision::addBox(boxes, scene, "s2_children_table", {-0.40f, -0.42f, -0.56f}, {0.40f, 0.34f, 0.56f});
    Collision::addBox(boxes, scene, "s2_pacman_trophy", {-0.52f, -0.02f, -0.28f}, {0.52f, 0.84f, 0.28f});
    Collision::addBox(boxes, scene, "s2_king_julien", {-0.59f, -0.73f, -0.55f}, {0.58f, 0.73f, 0.55f});
    Collision::addBox(boxes, scene, "s2_vintage_claw_machine", {-0.63f, -0.01f, -0.63f}, {0.75f, 2.25f, 0.91f});
    Collision::addBox(boxes, scene, "s2_pinball_machine", {-0.52f, 0.00f, -0.72f}, {0.52f, 1.94f, 0.72f});
    Collision::addBox(boxes, scene, "s2_gaming_chair", {-0.34f, -0.71f, -0.40f}, {0.37f, 0.55f, 0.37f});
    Collision::addBox(boxes, scene, "s2_leather_sofa", {-1.01f, -0.01f, -2.33f}, {1.44f, 0.95f, 0.93f});
    return boxes;
}

} // namespace Scene2Builder

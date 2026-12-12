#include "Member1_Core/Scene1Builder.h"
#include "Member1_Core/Model.h"

namespace Scene1Builder {

Scene build()
{
    Scene scene;
    scene.name = "Scene 1 (Family Entertainment Hall)";
    scene.bounds = {-11.1f, 11.1f, -11.1f, 11.1f};
    scene.playerSpawn = {0.0f, 0.0f, 8.1f};
    scene.playerYawDeg = -90.0f;

    // Ground plane
    {
        SceneObject ground;
        ground.id = "s1_ground";
        ground.model = Model::createTexturedGroundPlane(24.0f, 6.0f, "assets/textures/scene1/family_hall/interior_tiles_diff_2k.jpg");
        ground.allowHorrorMotion = false;
        scene.objects.push_back(ground);
    }

    // Simple textured boxes form the public hall, its panels, columns and beams.
    std::string hallParts[7] = {
        "walls", "ceiling", "wall_panels", "columns_beams",
        "ceiling_lights", "floor_borders", "arcade_entry"
    };
    for (int i = 0; i < 7; i++) {
        SceneObject hallPart;
        hallPart.id = "s1_hall_" + hallParts[i];
        if (i == 1) hallPart.id = "s1_ceiling";
        hallPart.model = Model::loadFromFile("assets/models/scene1/family_hall/" + hallParts[i] + ".obj");
        hallPart.allowHorrorMotion = false;
        scene.objects.push_back(hallPart);
    }

    std::shared_ptr<Model> daylight = Model::loadFromFile("assets/models/scene1/family_hall/daylight.obj");
    for (int side = 0; side < 2; side++) {
        SceneObject view;
        view.id = "s1_daylight_" + std::to_string(side);
        view.model = daylight;
        view.baseTransform.position = {-13.0f, 4.3f, -2.0f};
        view.baseTransform.rotationDeg = {0.0f, 90.0f, 0.0f};
        if (side == 1) {
            view.baseTransform.position.x = 13.0f;
            view.baseTransform.rotationDeg.y = -90.0f;
        }
        view.baseTransform.scale = {9.0f, 8.0f, 1.0f};
        view.allowHorrorMotion = false;
        scene.objects.push_back(view);
    }

    // Downloaded windows, prepared with the supplied BaseColor texture.
    SceneObject leftWindow;
    leftWindow.id = "s1_window_left";
    leftWindow.model = Model::loadFromFile("assets/models/scene1/window/prepared/window_1.obj");
    leftWindow.baseTransform.position = {-11.73f, 2.15f, -2.0f};
    leftWindow.baseTransform.rotationDeg = {0.0f, 90.0f, 0.0f};
    leftWindow.baseTransform.scale = {3.0f, 3.0f, 3.0f};
    leftWindow.allowHorrorMotion = false;
    scene.objects.push_back(leftWindow);

    SceneObject rightWindow;
    rightWindow.id = "s1_window_right";
    rightWindow.model = Model::loadFromFile("assets/models/scene1/window/prepared/window_2.obj");
    rightWindow.baseTransform.position = {11.73f, 2.15f, -2.0f};
    rightWindow.baseTransform.rotationDeg = {0.0f, -90.0f, 0.0f};
    rightWindow.baseTransform.scale = {3.0f, 3.0f, 3.0f};
    rightWindow.allowHorrorMotion = false;
    scene.objects.push_back(rightWindow);

    // Downloaded door. Member 4 connects the scene transition later.
    SceneObject door;
    door.id = "s1_scene2_door";
    door.model = Model::loadFromFile("assets/models/scene1/door/prepared/model.obj");
    door.baseTransform.position = {1.5f, 0.0f, -11.96f};
    door.baseTransform.scale = {2.0f, 2.0f, 2.0f};
    door.allowHorrorMotion = false;
    scene.objects.push_back(door);

    // Reference layout: tall rides at the back, stalls on the left,
    // bumper cars on the right, entrance in front and tickets to its right.
    SceneObject ferrisFrame;
    ferrisFrame.id = "s1_ferris_frame";
    ferrisFrame.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/ferris_wheel/frame.obj");
    ferrisFrame.baseTransform.position = {-7.0f, 0.0f, -7.5f};
    ferrisFrame.baseTransform.scale = {0.12f, 0.12f, 0.12f};
    ferrisFrame.allowHorrorMotion = false;
    scene.objects.push_back(ferrisFrame);

    SceneObject ferrisWheel;
    ferrisWheel.id = "s1_ferris_wheel";
    ferrisWheel.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/ferris_wheel/wheel.obj");
    ferrisWheel.baseTransform = ferrisFrame.baseTransform;
    glm::vec3 wheelOffset(0.0f, 24.9124627f, -1.7261170f);
    ferrisWheel.baseTransform.position += wheelOffset * ferrisFrame.baseTransform.scale;
    ferrisWheel.allowHorrorMotion = false;
    scene.objects.push_back(ferrisWheel);

    Interactable ferrisInteraction;
    ferrisInteraction.objectIndex = static_cast<int>(scene.objects.size()) - 1;
    ferrisInteraction.targetOffset = {0.0f, -1.4f, 0.6f};
    ferrisInteraction.maxDistance = 3.2f;
    ferrisInteraction.maxAngleDeg = 40.0f;
    ferrisInteraction.focusCamPos = {-3.45f, 3.3f, -0.7f};
    ferrisInteraction.focusCamTarget = {-7.0f, 2.5f, -7.2f};
    ferrisInteraction.animType = AnimationType::Rotate;
    ferrisInteraction.animTarget = {0.0f, 0.0f, 360.0f};
    ferrisInteraction.duration = 10.0f;
    ferrisInteraction.promptLabel = "Start the Ferris Wheel";
    scene.interactables.push_back(ferrisInteraction);

    // Each cabin file is centred on its suspension point (see parts.json).
    glm::vec3 cabinOffsets[16] = {
        {0.0000000f, 5.2680383f, -1.7261171f},
        {7.6451880f, 6.8122393f, -1.7261171f},
        {13.8895551f, 11.0229425f, -1.7261170f},
        {18.1002594f, 17.2673089f, -1.7261171f},
        {19.6444611f, 24.9124993f, -1.7261171f},
        {18.1002618f, 32.5576873f, -1.7261170f},
        {13.8895563f, 38.8020526f, -1.7261171f},
        {7.6451886f, 43.0127557f, -1.7261170f},
        {0.0000000f, 44.5569598f, -1.7261170f},
        {-7.6451880f, 43.0127606f, -1.7261170f},
        {-14.0025482f, 39.0166229f, -1.7261170f},
        {-18.1002594f, 32.5576873f, -1.7261170f},
        {-19.6444611f, 24.9124993f, -1.7261170f},
        {-18.1002618f, 17.2673150f, -1.7261171f},
        {-13.8895575f, 11.0229437f, -1.7261170f},
        {-7.6451886f, 6.8122393f, -1.7261170f}
    };
    for (int i = 0; i < 16; i++) {
        std::string number = std::to_string(i + 1);
        if (i < 9) number = "0" + number;
        SceneObject cabin;
        cabin.id = "s1_ferris_cabin_" + number;
        cabin.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/ferris_wheel/cabin_" + number + ".obj");
        cabin.baseTransform = ferrisFrame.baseTransform;
        cabin.baseTransform.position += cabinOffsets[i] * ferrisFrame.baseTransform.scale;
        cabin.allowHorrorMotion = false;
        scene.objects.push_back(cabin);
    }

    SceneObject skyDrop;
    skyDrop.id = "s1_sky_drop";
    skyDrop.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/sky_drop/tower.obj");
    skyDrop.baseTransform.position = {-0.65f, 0.0f, -8.0f};
    skyDrop.baseTransform.scale = {0.16f, 0.16f, 0.16f};
    skyDrop.allowHorrorMotion = false;
    scene.objects.push_back(skyDrop);

    // The seat file has its own origin. Use the assembly offset from parts.json.
    SceneObject skyDropSeat;
    skyDropSeat.id = "s1_sky_drop_seat";
    skyDropSeat.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/sky_drop/seat.obj");
    skyDropSeat.baseTransform = skyDrop.baseTransform;
    glm::vec3 seatOffset(-1.2130646f, 2.9170779f, -1.7575094f);
    skyDropSeat.baseTransform.position += seatOffset * skyDrop.baseTransform.scale;
    skyDropSeat.allowHorrorMotion = false;
    scene.objects.push_back(skyDropSeat);

    Interactable skyDropInteraction;
    skyDropInteraction.objectIndex = static_cast<int>(scene.objects.size()) - 1;
    skyDropInteraction.maxDistance = 3.2f;
    skyDropInteraction.maxAngleDeg = 40.0f;
    skyDropInteraction.focusCamPos = {2.3f, 2.5f, -1.3f};
    skyDropInteraction.focusCamTarget = {-0.65f, 2.1f, -8.0f};
    skyDropInteraction.animType = AnimationType::Translate;
    skyDropInteraction.animTarget = {0.0f, 3.0f, 0.0f};
    skyDropInteraction.duration = 6.0f;
    skyDropInteraction.promptLabel = "Ride the Sky Drop";
    scene.interactables.push_back(skyDropInteraction);

    SceneObject flyingSwings;
    flyingSwings.id = "s1_flying_swings";
    flyingSwings.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/flying_swings/base.obj");
    flyingSwings.baseTransform.position = {7.0f, 0.0f, -7.5f};
    flyingSwings.baseTransform.scale = {0.28f, 0.28f, 0.28f};
    flyingSwings.allowHorrorMotion = false;
    scene.objects.push_back(flyingSwings);

    SceneObject swingRotor;
    swingRotor.id = "s1_flying_swings_rotor";
    swingRotor.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/flying_swings/rotor.obj");
    swingRotor.baseTransform = flyingSwings.baseTransform;
    glm::vec3 rotorOffset(-0.0000015f, 0.0000029f, -0.0000025f);
    swingRotor.baseTransform.position += rotorOffset * flyingSwings.baseTransform.scale;
    swingRotor.allowHorrorMotion = false;
    scene.objects.push_back(swingRotor);

    Interactable swingsInteraction;
    swingsInteraction.objectIndex = static_cast<int>(scene.objects.size()) - 1;
    swingsInteraction.targetOffset = {-0.4f, 1.1f, 0.6f};
    swingsInteraction.maxDistance = 3.2f;
    swingsInteraction.maxAngleDeg = 40.0f;
    swingsInteraction.focusCamPos = {0.75f, 3.0f, -3.55f};
    swingsInteraction.focusCamTarget = {7.0f, 1.8f, -7.5f};
    swingsInteraction.animType = AnimationType::Rotate;
    swingsInteraction.animTarget = {0.0f, 720.0f, 0.0f};
    swingsInteraction.duration = 8.0f;
    swingsInteraction.promptLabel = "Start the Flying Swings";
    scene.interactables.push_back(swingsInteraction);

    SceneObject bumperCars;
    bumperCars.id = "s1_bumper_cars";
    bumperCars.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/bumper_cars/arena.obj");
    bumperCars.baseTransform.position = {6.6f, 0.0f, 0.5f};
    // Turn the logo side diagonally toward the central walkway.
    bumperCars.baseTransform.rotationDeg.y = -45.0f;
    bumperCars.baseTransform.scale = {0.17f, 0.17f, 0.17f};
    bumperCars.allowHorrorMotion = false;
    scene.objects.push_back(bumperCars);

    SceneObject bumperCar;
    bumperCar.id = "s1_bumper_car";
    bumperCar.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/bumper_cars/car.obj");
    bumperCar.baseTransform = bumperCars.baseTransform;
    glm::vec3 carOffset(0.7326603f, 1.1585092f, -4.3713634f);
    glm::mat4 arenaRotation = glm::rotate(glm::mat4(1.0f), glm::radians(-45.0f), glm::vec3(0, 1, 0));
    glm::vec3 rotatedCarOffset = glm::vec3(arenaRotation * glm::vec4(carOffset, 0.0f));
    bumperCar.baseTransform.position += rotatedCarOffset * bumperCars.baseTransform.scale;
    bumperCar.allowHorrorMotion = false;
    scene.objects.push_back(bumperCar);

    Interactable bumperInteraction;
    bumperInteraction.objectIndex = static_cast<int>(scene.objects.size()) - 1;
    // Aim at the centre of the visible logo, using the arena's rotation and scale.
    glm::vec3 logoOffset(-4.2304f, 10.0618f, 11.0306f);
    glm::vec3 rotatedLogoOffset = glm::vec3(arenaRotation * glm::vec4(logoOffset, 0.0f));
    glm::vec3 bumperLogo = bumperCars.baseTransform.position + rotatedLogoOffset * bumperCars.baseTransform.scale;
    bumperInteraction.targetOffset = bumperLogo - bumperCar.baseTransform.position;
    bumperInteraction.maxDistance = 3.0f;
    bumperInteraction.maxAngleDeg = 40.0f;
    bumperInteraction.focusCamPos = {0.8f, 4.2f, 5.3f};
    bumperInteraction.focusCamTarget = {6.5f, 1.0f, 0.5f};
    bumperInteraction.animType = AnimationType::Translate;
    bumperInteraction.animTarget = {0.55f, 0.0f, 0.55f};
    bumperInteraction.duration = 8.0f;
    bumperInteraction.promptLabel = "Drive the Bumper Car";
    scene.interactables.push_back(bumperInteraction);

    SceneObject popcorn;
    popcorn.id = "s1_popcorn_cart";
    popcorn.model = Model::loadFromFile("assets/models/scene1/popcorn_cart/prepared/body.obj");
    popcorn.baseTransform.position = {-7.6f, 0.0f, 1.2f};
    popcorn.baseTransform.scale = {1.2f, 1.2f, 1.2f};
    popcorn.allowHorrorMotion = false;
    scene.objects.push_back(popcorn);

    SceneObject popcornLid;
    popcornLid.id = "s1_popcorn_lid";
    popcornLid.model = Model::loadFromFile("assets/models/scene1/popcorn_cart/prepared/lid.obj");
    popcornLid.baseTransform = popcorn.baseTransform;
    glm::vec3 lidOffset(0.0f, 1.290222f, -0.103134f);
    popcornLid.baseTransform.position += lidOffset * popcorn.baseTransform.scale;
    popcornLid.allowHorrorMotion = false;
    scene.objects.push_back(popcornLid);

    Interactable popcornInteraction;
    popcornInteraction.objectIndex = static_cast<int>(scene.objects.size()) - 1;
    popcornInteraction.maxDistance = 2.8f;
    popcornInteraction.maxAngleDeg = 40.0f;
    popcornInteraction.focusCamPos = {-4.3f, 2.5f, 4.6f};
    popcornInteraction.focusCamTarget = {-7.6f, 1.35f, 1.5f};
    popcornInteraction.animType = AnimationType::Rotate;
    popcornInteraction.animTarget = {-65.0f, 0.0f, 0.0f};
    popcornInteraction.duration = 4.5f;
    popcornInteraction.promptLabel = "Open the Popcorn Kettle";
    scene.interactables.push_back(popcornInteraction);

    SceneObject cottonCandy;
    cottonCandy.id = "s1_cotton_candy";
    cottonCandy.model = Model::loadFromFile("assets/models/scene1/cottoncandy_cart/prepared/body.obj");
    cottonCandy.baseTransform.position = {-7.6f, 0.0f, 5.5f};
    cottonCandy.baseTransform.rotationDeg = {0.0f, -90.0f, 0.0f};
    cottonCandy.baseTransform.scale = {0.38f, 0.38f, 0.38f};
    cottonCandy.allowHorrorMotion = false;
    scene.objects.push_back(cottonCandy);

    SceneObject cottonHead;
    cottonHead.id = "s1_cotton_candy_head";
    cottonHead.model = Model::loadFromFile("assets/models/scene1/cottoncandy_cart/prepared/head.obj");
    cottonHead.baseTransform = cottonCandy.baseTransform;
    // Parent yaw is -90 degrees: local (x, y, z) becomes (-z, y, x).
    glm::vec3 headOffset(-1.1769569f, 3.3738794f, -0.0089305f);
    cottonHead.baseTransform.position += headOffset * cottonCandy.baseTransform.scale;
    cottonHead.allowHorrorMotion = false;
    scene.objects.push_back(cottonHead);

    SceneObject cottonFloss;
    cottonFloss.id = "s1_cotton_candy_floss";
    cottonFloss.model = Model::loadFromFile("assets/models/scene1/cottoncandy_cart/prepared/candy.obj");
    cottonFloss.baseTransform = cottonCandy.baseTransform;
    glm::vec3 flossOffset(0.3244563f, 3.699f, 0.7024467f);
    cottonFloss.baseTransform.position += flossOffset * cottonCandy.baseTransform.scale;
    cottonFloss.allowHorrorMotion = false;
    scene.objects.push_back(cottonFloss);

    Interactable cottonInteraction;
    cottonInteraction.objectIndex = static_cast<int>(scene.objects.size()) - 1;
    cottonInteraction.targetOffset = {-0.1232934f, 0.0f, -0.2669297f};
    cottonInteraction.maxDistance = 2.6f;
    cottonInteraction.maxAngleDeg = 40.0f;
    cottonInteraction.focusCamPos = {-9.8f, 2.5f, 7.6f};
    cottonInteraction.focusCamTarget = {-7.6f, 0.85f, 5.9f};
    cottonInteraction.animType = AnimationType::Scale;
    cottonInteraction.animTarget = {0.15f, 0.15f, 0.15f};
    cottonInteraction.duration = 6.0f;
    cottonInteraction.promptLabel = "Make Cotton Candy";
    scene.interactables.push_back(cottonInteraction);

    SceneObject entrance;
    entrance.id = "s1_entrance_arch";
    entrance.model = Model::loadFromFile("assets/models/scene1/park_entrance/prepared/model.obj");
    entrance.baseTransform.position = {0.0f, 0.0f, 8.5f};
    entrance.baseTransform.scale = {0.5f, 0.5f, 0.5f};
    scene.objects.push_back(entrance);

    SceneObject ticketBooth;
    ticketBooth.id = "s1_ticket_booth";
    ticketBooth.model = Model::loadFromFile("assets/models/scene1/ticket_booth/prepared/model.obj");
    ticketBooth.baseTransform.position = {6.7f, 0.19f, 6.1f};
    // Face the shutter toward the central aisle, instead of the front fence.
    ticketBooth.baseTransform.rotationDeg.y = -90.0f;
    ticketBooth.baseTransform.scale = {0.01f, 0.01f, 0.01f};
    ticketBooth.allowHorrorMotion = false;
    scene.objects.push_back(ticketBooth);

    SceneObject shutterFrame;
    shutterFrame.id = "s1_ticket_shutter_frame";
    shutterFrame.model = Model::loadFromFile("assets/models/scene1/ticket_booth/prepared/shutter_frame.obj");
    shutterFrame.baseTransform = ticketBooth.baseTransform;
    shutterFrame.allowHorrorMotion = false;
    scene.objects.push_back(shutterFrame);

    SceneObject shutter;
    shutter.id = "s1_ticket_shutter";
    shutter.model = Model::loadFromFile("assets/models/scene1/ticket_booth/prepared/shutter.obj");
    shutter.baseTransform = ticketBooth.baseTransform;
    glm::vec3 shutterOffset(-4.0f, 223.0f, 96.5f);
    glm::mat4 boothRotation = glm::rotate(glm::mat4(1.0f), glm::radians(ticketBooth.baseTransform.rotationDeg.y), glm::vec3(0, 1, 0));
    glm::vec3 rotatedShutterOffset = glm::vec3(boothRotation * glm::vec4(shutterOffset, 0.0f));
    shutter.baseTransform.position += rotatedShutterOffset * ticketBooth.baseTransform.scale;
    shutter.allowHorrorMotion = false;
    scene.objects.push_back(shutter);

    Interactable ticketInteraction;
    ticketInteraction.objectIndex = static_cast<int>(scene.objects.size()) - 1;
    ticketInteraction.targetOffset = {0.0f, -0.4f, 0.0f};
    ticketInteraction.maxDistance = 2.6f;
    ticketInteraction.maxAngleDeg = 40.0f;
    ticketInteraction.focusCamPos = {1.5f, 2.6f, 3.1f};
    ticketInteraction.focusCamTarget = {5.9f, 1.5f, 6.1f};
    ticketInteraction.animType = AnimationType::Scale;
    ticketInteraction.animTarget = {1.0f, 0.025f, 1.0f};
    ticketInteraction.duration = 4.5f;
    ticketInteraction.promptLabel = "Open the Ticket Shutter";
    scene.interactables.push_back(ticketInteraction);

    // Modern fence is a project-authored environment asset, separate from the eight props.
    SceneObject fence;
    fence.id = "s1_modern_fence";
    fence.model = Model::loadFromFile("assets/models/scene1/family_hall/fence.obj");
    fence.allowHorrorMotion = false;
    scene.objects.push_back(fence);

    // Seven Scene 1 interactions share Member 4's distance, angle and E-key flow.

    // Starter 3 light sources (Directional, Point, Spotlight)
    scene.dirLight.direction = {-0.35f, -1.0f, -0.25f};
    scene.dirLight.color = {1.0f, 0.97f, 0.91f};
    scene.dirLight.intensity = 0.38f;

    scene.pointLight.position = {0.0f, 7.1f, -1.5f};
    scene.pointLight.color = {1.0f, 0.95f, 0.84f};
    scene.pointLight.intensity = 0.65f;
    scene.pointLight.linear = 0.02f;
    scene.pointLight.quadratic = 0.005f;

    scene.spotLight.color = {1.0f, 0.97f, 0.90f};
    scene.spotLight.intensity = 0.35f;

    return scene;
}

std::vector<CollisionBox> buildCollisionBoxes(const Scene& scene)
{
    std::vector<CollisionBox> boxes;
    // Room-unit footprints include each imported model's original scale and yaw.
    Collision::addBox(boxes, scene, "s1_ferris_frame", {-2.59f, 0, -1.32f}, {2.59f, 5.38f, 1.32f});
    Collision::addBox(boxes, scene, "s1_sky_drop", {-1.48f, 0, -1.40f}, {1.48f, 4.89f, 1.40f});
    Collision::addBox(boxes, scene, "s1_flying_swings", {-2.01f, 0, -2.01f}, {2.01f, 4.65f, 2.01f});
    Collision::addBox(boxes, scene, "s1_bumper_cars", {-2.26f, 0, -2.69f}, {2.38f, 2.70f, 2.59f});
    Collision::addBox(boxes, scene, "s1_popcorn_cart", {-0.64f, 0, -0.54f}, {0.64f, 2.54f, 0.54f});
    Collision::addBox(boxes, scene, "s1_cotton_candy", {-1.15f, 0, -0.47f}, {1.15f, 2.21f, 0.47f});
    Collision::addBox(boxes, scene, "s1_ticket_booth", {-1.21f, -0.19f, -1.31f}, {1.21f, 2.98f, 1.19f});

    // Only the entrance posts are solid. The centre and low floor plate stay open.
    Collision::addBox(boxes, scene, "s1_entrance_arch", {-2.36f, 0, -0.73f}, {-1.29f, 2.0f, 0.73f});
    Collision::addBox(boxes, scene, "s1_entrance_arch", {1.29f, 0, -0.73f}, {2.36f, 2.0f, 0.73f});

    // Four fence sections leave the same gateway as the visible fence model.
    Collision::addBox(boxes, scene, "s1_modern_fence", {-10.45f, 0, -10.38f}, {-10.25f, 1.2f, 8.60f});
    Collision::addBox(boxes, scene, "s1_modern_fence", {10.25f, 0, -10.38f}, {10.45f, 1.2f, 8.60f});
    Collision::addBox(boxes, scene, "s1_modern_fence", {-10.45f, 0, 8.40f}, {-2.55f, 1.2f, 8.60f});
    Collision::addBox(boxes, scene, "s1_modern_fence", {2.55f, 0, 8.40f}, {10.45f, 1.2f, 8.60f});

    // Column bases project slightly farther into the room than the wall limit.
    for (int side = -1; side <= 1; side += 2) {
        float x = side * 11.45f;
        for (int row = -1; row <= 1; row++) {
            float z = row * 9.0f;
            Collision::addBox(boxes, scene, "s1_hall_columns_beams",
                {x - 0.38f, 0, z - 0.38f}, {x + 0.38f, 8, z + 0.38f});
        }
        float z = side * 11.45f;
        Collision::addBox(boxes, scene, "s1_hall_columns_beams", {-3.84f, 0, z - 0.34f}, {-3.16f, 8, z + 0.34f});
        Collision::addBox(boxes, scene, "s1_hall_columns_beams", {3.16f, 0, z - 0.34f}, {3.84f, 8, z + 0.34f});
    }
    return boxes;
}

} // namespace Scene1Builder

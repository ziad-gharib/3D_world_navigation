#include "Member1_Core/Scene1Builder.h"
#include "Member1_Core/Model.h"

namespace Scene1Builder {

Scene build()
{
    Scene scene;
    scene.name = "Scene 1 (Indoor Amusement Room)";
    scene.bounds = {-8.0f, 8.0f, -8.0f, 8.0f};
    scene.playerSpawn = {0.0f, 0.0f, 5.0f};
    scene.playerYawDeg = -90.0f;

    // Ground plane
    {
        SceneObject ground;
        ground.id = "s1_ground";
        ground.model = Model::createTexturedGroundPlane(18.0f, 10.0f, "assets/textures/scene1/textures/wood_floor_diff_4k.jpg");
        ground.allowHorrorMotion = false;
        scene.objects.push_back(ground);
    }

    // Walls and ceiling

    SceneObject backWall;
    backWall.id = "s1_back_wall";
    backWall.model = Model::createPlaceholderCube({29, 70, 111}, {29, 70, 111});
    backWall.baseTransform.position = {0.0f, 3.2f, -9.0f};
    backWall.baseTransform.scale = {18.2f, 6.4f, 0.2f};
    backWall.allowHorrorMotion = false;
    // Fit the opening to the imported door frame (source size times 1.6).
    SceneObject backWallLeft = backWall;
    backWallLeft.id = "s1_back_wall_left";
    backWallLeft.baseTransform.position = {-4.2f, 3.2f, -9.0f};
    backWallLeft.baseTransform.scale = {9.8f, 6.4f, 0.2f};
    scene.objects.push_back(backWallLeft);

    SceneObject backWallRight = backWall;
    backWallRight.id = "s1_back_wall_right";
    backWallRight.baseTransform.position = {5.7f, 3.2f, -9.0f};
    backWallRight.baseTransform.scale = {6.8f, 6.4f, 0.2f};
    scene.objects.push_back(backWallRight);

    SceneObject backWallTop = backWall;
    backWallTop.id = "s1_back_wall_top";
    backWallTop.baseTransform.position = {1.5f, 4.85f, -9.0f};
    backWallTop.baseTransform.scale = {1.6f, 3.1f, 0.2f};
    scene.objects.push_back(backWallTop);

    SceneObject frontWall = backWall;
    frontWall.id = "s1_front_wall";
    frontWall.baseTransform.position = {0.0f, 3.2f, 9.0f};
    scene.objects.push_back(frontWall);

    // Side walls have real openings behind the imported glass panes.
    for (int side = 0; side < 2; side++) {
        float x = -9.0f;
        if (side == 1) x = 9.0f;
        std::string id = "s1_side_wall_" + std::to_string(side);
        SceneObject front = backWall;
        front.id = id + "_front";
        front.baseTransform.position = {x, 3.2f, 4.26f};
        front.baseTransform.scale = {0.2f, 6.4f, 9.68f};
        scene.objects.push_back(front);
        SceneObject back = front;
        back.id = id + "_back";
        back.baseTransform.position = {x, 3.2f, -6.26f};
        back.baseTransform.scale = {0.2f, 6.4f, 5.68f};
        scene.objects.push_back(back);
        SceneObject below = front;
        below.id = id + "_below";
        below.baseTransform.position = {x, 1.05f, -2.0f};
        below.baseTransform.scale = {0.2f, 2.1f, 2.84f};
        scene.objects.push_back(below);
        SceneObject above = front;
        above.id = id + "_above";
        above.baseTransform.position = {x, 5.42f, -2.0f};
        above.baseTransform.scale = {0.2f, 1.96f, 2.84f};
        scene.objects.push_back(above);
    }

    SceneObject ceiling = backWall;
    ceiling.id = "s1_ceiling";
    ceiling.model = Model::createPlaceholderCube({244, 235, 215}, {244, 235, 215});
    ceiling.baseTransform.position = {0.0f, 6.5f, 0.0f};
    ceiling.baseTransform.scale = {18.2f, 0.2f, 18.2f};
    scene.objects.push_back(ceiling);

    SceneObject ceilingLights;
    ceilingLights.id = "s1_ceiling_lights";
    ceilingLights.model = Model::loadFromFile("assets/models/scene1/room/ceiling_lights.obj");
    ceilingLights.allowHorrorMotion = false;
    scene.objects.push_back(ceilingLights);

    std::shared_ptr<Model> daylight = Model::loadFromFile("assets/models/scene1/room/daylight.obj");
    for (int side = 0; side < 2; side++) {
        SceneObject view;
        view.id = "s1_daylight_" + std::to_string(side);
        view.model = daylight;
        view.baseTransform.position = {-10.0f, 3.2f, -2.0f};
        view.baseTransform.rotationDeg = {0.0f, 90.0f, 0.0f};
        if (side == 1) {
            view.baseTransform.position.x = 10.0f;
            view.baseTransform.rotationDeg.y = -90.0f;
        }
        view.baseTransform.scale = {8.0f, 6.0f, 1.0f};
        view.allowHorrorMotion = false;
        scene.objects.push_back(view);
    }

    // Downloaded windows, prepared with the supplied BaseColor texture.
    SceneObject leftWindow;
    leftWindow.id = "s1_window_left";
    leftWindow.model = Model::loadFromFile("assets/models/scene1/window/prepared/window_1.obj");
    leftWindow.baseTransform.position = {-8.73f, 1.8f, -2.0f};
    leftWindow.baseTransform.rotationDeg = {0.0f, 90.0f, 0.0f};
    leftWindow.baseTransform.scale = {2.0f, 2.0f, 2.0f};
    leftWindow.allowHorrorMotion = false;
    scene.objects.push_back(leftWindow);

    SceneObject rightWindow;
    rightWindow.id = "s1_window_right";
    rightWindow.model = Model::loadFromFile("assets/models/scene1/window/prepared/window_2.obj");
    rightWindow.baseTransform.position = {8.73f, 1.8f, -2.0f};
    rightWindow.baseTransform.rotationDeg = {0.0f, -90.0f, 0.0f};
    rightWindow.baseTransform.scale = {2.0f, 2.0f, 2.0f};
    rightWindow.allowHorrorMotion = false;
    scene.objects.push_back(rightWindow);

    // Downloaded door. Member 4 connects the scene transition later.
    SceneObject door;
    door.id = "s1_scene2_door";
    door.model = Model::loadFromFile("assets/models/scene1/door/prepared/model.obj");
    door.baseTransform.position = {1.5f, 0.0f, -8.96f};
    door.baseTransform.scale = {1.6f, 1.6f, 1.6f};
    door.allowHorrorMotion = false;
    scene.objects.push_back(door);

    // Reference layout: tall rides at the back, stalls on the left,
    // bumper cars on the right, entrance in front and tickets to its right.
    SceneObject ferrisFrame;
    ferrisFrame.id = "s1_ferris_frame";
    ferrisFrame.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/ferris_wheel/frame.obj");
    ferrisFrame.baseTransform.position = {-5.25f, 0.0f, -5.8f};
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
    ferrisInteraction.focusCamPos = {-1.7f, 3.3f, 1.0f};
    ferrisInteraction.focusCamTarget = {-5.25f, 2.5f, -5.5f};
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
    skyDrop.baseTransform.position = {-0.65f, 0.0f, -6.3f};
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
    skyDropInteraction.focusCamPos = {2.3f, 2.5f, 0.4f};
    skyDropInteraction.focusCamTarget = {-0.65f, 2.1f, -6.3f};
    skyDropInteraction.animType = AnimationType::Translate;
    skyDropInteraction.animTarget = {0.0f, 3.0f, 0.0f};
    skyDropInteraction.duration = 6.0f;
    skyDropInteraction.promptLabel = "Ride the Sky Drop";
    scene.interactables.push_back(skyDropInteraction);

    SceneObject flyingSwings;
    flyingSwings.id = "s1_flying_swings";
    flyingSwings.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/flying_swings/base.obj");
    flyingSwings.baseTransform.position = {5.25f, 0.0f, -5.75f};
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
    swingsInteraction.focusCamPos = {-1.0f, 3.0f, -1.8f};
    swingsInteraction.focusCamTarget = {5.25f, 1.8f, -5.75f};
    swingsInteraction.animType = AnimationType::Rotate;
    swingsInteraction.animTarget = {0.0f, 720.0f, 0.0f};
    swingsInteraction.duration = 8.0f;
    swingsInteraction.promptLabel = "Start the Flying Swings";
    scene.interactables.push_back(swingsInteraction);

    SceneObject bumperCars;
    bumperCars.id = "s1_bumper_cars";
    bumperCars.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/bumper_cars/arena.obj");
    bumperCars.baseTransform.position = {5.1f, 0.0f, 0.0f};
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
    glm::vec3 bumperControl = bumperCars.baseTransform.position + glm::vec3(-1.4f, 1.2f, 0.9f);
    bumperInteraction.targetOffset = bumperControl - bumperCar.baseTransform.position;
    bumperInteraction.maxDistance = 3.0f;
    bumperInteraction.maxAngleDeg = 40.0f;
    bumperInteraction.focusCamPos = {-0.7f, 4.2f, 4.8f};
    bumperInteraction.focusCamTarget = {5.0f, 1.0f, 0.0f};
    bumperInteraction.animType = AnimationType::Translate;
    bumperInteraction.animTarget = {0.55f, 0.0f, 0.55f};
    bumperInteraction.duration = 8.0f;
    bumperInteraction.promptLabel = "Drive the Bumper Car";
    scene.interactables.push_back(bumperInteraction);

    SceneObject popcorn;
    popcorn.id = "s1_popcorn_cart";
    popcorn.model = Model::loadFromFile("assets/models/scene1/popcorn_cart/prepared/body.obj");
    popcorn.baseTransform.position = {-5.8f, 0.0f, 0.8f};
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
    popcornInteraction.focusCamPos = {-2.5f, 2.5f, 4.2f};
    popcornInteraction.focusCamTarget = {-5.8f, 1.35f, 1.1f};
    popcornInteraction.animType = AnimationType::Rotate;
    popcornInteraction.animTarget = {-65.0f, 0.0f, 0.0f};
    popcornInteraction.duration = 4.5f;
    popcornInteraction.promptLabel = "Open the Popcorn Kettle";
    scene.interactables.push_back(popcornInteraction);

    SceneObject cottonCandy;
    cottonCandy.id = "s1_cotton_candy";
    cottonCandy.model = Model::loadFromFile("assets/models/scene1/cottoncandy_cart/prepared/body.obj");
    cottonCandy.baseTransform.position = {-5.8f, 0.0f, 4.2f};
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
    cottonInteraction.focusCamPos = {-8.0f, 2.5f, 6.3f};
    cottonInteraction.focusCamTarget = {-5.8f, 0.85f, 4.6f};
    cottonInteraction.animType = AnimationType::Scale;
    cottonInteraction.animTarget = {0.15f, 0.15f, 0.15f};
    cottonInteraction.duration = 6.0f;
    cottonInteraction.promptLabel = "Make Cotton Candy";
    scene.interactables.push_back(cottonInteraction);

    SceneObject entrance;
    entrance.id = "s1_entrance_arch";
    entrance.model = Model::loadFromFile("assets/models/scene1/park_entrance/prepared/model.obj");
    entrance.baseTransform.position = {0.0f, 0.0f, 6.4f};
    entrance.baseTransform.scale = {0.5f, 0.5f, 0.5f};
    scene.objects.push_back(entrance);

    SceneObject ticketBooth;
    ticketBooth.id = "s1_ticket_booth";
    ticketBooth.model = Model::loadFromFile("assets/models/scene1/ticket_booth/prepared/model.obj");
    ticketBooth.baseTransform.position = {4.8f, 0.19f, 4.8f};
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
    ticketInteraction.focusCamPos = {-0.4f, 2.6f, 1.8f};
    ticketInteraction.focusCamTarget = {4.0f, 1.5f, 4.8f};
    ticketInteraction.animType = AnimationType::Scale;
    ticketInteraction.animTarget = {1.0f, 0.025f, 1.0f};
    ticketInteraction.duration = 4.5f;
    ticketInteraction.promptLabel = "Open the Ticket Shutter";
    scene.interactables.push_back(ticketInteraction);

    // Modern fence is a project-authored environment asset, separate from the eight props.
    SceneObject fence;
    fence.id = "s1_modern_fence";
    fence.model = Model::loadFromFile("assets/models/scene1/modern_fence/model.obj");
    fence.allowHorrorMotion = false;
    scene.objects.push_back(fence);

    // Seven Scene 1 interactions share Member 4's distance, angle and E-key flow.

    // Starter 3 light sources (Directional, Point, Spotlight)
    scene.dirLight.direction = {-0.35f, -1.0f, -0.25f};
    scene.dirLight.color = {1.0f, 0.97f, 0.91f};
    scene.dirLight.intensity = 0.65f;

    scene.pointLight.position = {0.0f, 5.6f, -1.5f};
    scene.pointLight.color = {1.0f, 0.95f, 0.84f};
    scene.pointLight.intensity = 0.95f;
    scene.pointLight.linear = 0.03f;
    scene.pointLight.quadratic = 0.012f;

    scene.spotLight.color = {1.0f, 0.97f, 0.90f};
    scene.spotLight.intensity = 0.35f;

    return scene;
}

} // namespace Scene1Builder

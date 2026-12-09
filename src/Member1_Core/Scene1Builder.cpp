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
    SceneObject ferrisWheel;
    ferrisWheel.id = "s1_ferris_wheel";
    ferrisWheel.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/ferris_wheel/model.obj");
    ferrisWheel.baseTransform.position = {-5.25f, 0.0f, -5.8f};
    ferrisWheel.baseTransform.scale = {0.12f, 0.12f, 0.12f};
    scene.objects.push_back(ferrisWheel);

    SceneObject skyDrop;
    skyDrop.id = "s1_sky_drop";
    skyDrop.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/sky_drop/model.obj");
    skyDrop.baseTransform.position = {-0.65f, 0.0f, -6.3f};
    skyDrop.baseTransform.scale = {0.16f, 0.16f, 0.16f};
    scene.objects.push_back(skyDrop);

    SceneObject flyingSwings;
    flyingSwings.id = "s1_flying_swings";
    flyingSwings.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/flying_swings/model.obj");
    flyingSwings.baseTransform.position = {5.25f, 0.0f, -5.75f};
    flyingSwings.baseTransform.scale = {0.28f, 0.28f, 0.28f};
    scene.objects.push_back(flyingSwings);

    SceneObject bumperCars;
    bumperCars.id = "s1_bumper_cars";
    bumperCars.model = Model::loadFromFile("assets/models/scene1/game_pack/prepared/bumper_cars/model.obj");
    bumperCars.baseTransform.position = {5.1f, 0.0f, 0.0f};
    bumperCars.baseTransform.scale = {0.17f, 0.17f, 0.17f};
    scene.objects.push_back(bumperCars);

    SceneObject popcorn;
    popcorn.id = "s1_popcorn_cart";
    popcorn.model = Model::loadFromFile("assets/models/scene1/popcorn_cart/prepared/model.obj");
    popcorn.baseTransform.position = {-5.8f, 0.0f, 0.8f};
    popcorn.baseTransform.scale = {1.2f, 1.2f, 1.2f};
    scene.objects.push_back(popcorn);

    SceneObject cottonCandy;
    cottonCandy.id = "s1_cotton_candy";
    cottonCandy.model = Model::loadFromFile("assets/models/scene1/cottoncandy_cart/prepared/cotton_candy_stall.obj");
    cottonCandy.baseTransform.position = {-5.8f, 0.0f, 4.2f};
    cottonCandy.baseTransform.rotationDeg = {0.0f, -90.0f, 0.0f};
    cottonCandy.baseTransform.scale = {0.38f, 0.38f, 0.38f};
    scene.objects.push_back(cottonCandy);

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
    ticketBooth.baseTransform.scale = {0.01f, 0.01f, 0.01f};
    scene.objects.push_back(ticketBooth);

    // Modern fence is a project-authored environment asset, separate from the eight props.
    SceneObject fence;
    fence.id = "s1_modern_fence";
    fence.model = Model::loadFromFile("assets/models/scene1/modern_fence/model.obj");
    fence.allowHorrorMotion = false;
    scene.objects.push_back(fence);

    // Starter cube interactions were removed with their cubes.
    // Member 4 will connect the prepared moving parts to actual ride interactions.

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

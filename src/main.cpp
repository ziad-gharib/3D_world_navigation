#include "Audio/AudioManager.h"
#include "Member1_Core/Model.h"
#include "Member1_Core/Scene1Builder.h"
#include "Member1_Core/Shader.h"
#include "Member1_Core/WindowManager.h"
#include "Member2_NavigationUI/Camera.h"
#include "Member2_NavigationUI/InputManager.h"
#include "Member2_NavigationUI/Player.h"
#include "Member2_NavigationUI/UIManager.h"
#include "Member3_LightingHorror/HorrorController.h"
#include "Member3_LightingHorror/LightManager.h"
#include "Member4_InteractionsScene2/InteractionSystem.h"
#include "Member4_InteractionsScene2/Scene2Builder.h"
#include "Shared/Scene.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <array>
#include <iostream>
#include <vector>

int main()
{
    // Created first, so the window is destroyed after the models and shaders.
    WindowManager window;
    if (!window.initialize(1280, 720, "WorldNav3D - Starter Skeleton")) {
        return -1;
    }

    Shader litShader;
    if (!litShader.loadFromFiles("shaders/lit.vert", "shaders/lit.frag")) {
        std::cerr << "[Main] Failed to load shaders/lit.vert & shaders/lit.frag. "
                  << "Run from the repository root or build output folder.\n";
        return -1;
    }

    std::array<Scene, 2> scenes = {
        Scene1Builder::build(),
        Scene2Builder::build()
    };
    std::array<std::vector<CollisionBox>, 2> sceneCollisions = {
        Scene1Builder::buildCollisionBoxes(scenes[0]),
        Scene2Builder::buildCollisionBoxes(scenes[1])
    };
    int activeSceneIdx = 0;

    InputManager input;
    Player player;
    if (!player.loadCharacter()) {
        std::cerr << "[Player] Character could not load; using fallback model.\n";
        player.setModel(Model::createPlaceholderCube({220, 90, 90}, {150, 50, 50}));
    }
    player.resetToSpawn(scenes[activeSceneIdx].playerSpawn, scenes[activeSceneIdx].playerYawDeg);

    Camera camera;
    camera.update(0.0f, player, scenes[activeSceneIdx].bounds, window.getAspectRatio());
    UIManager ui;
    ui.initialize();

    LightManager lightManager;
    HorrorController horrorController;
    InteractionSystem interactionSystem;
    AudioManager audioManager;
    audioManager.initialize();

    std::cout << "[Main] WorldNav3D initialized.\n"
              << "  Controls: WASD = Move | Arrows = Look | E = Interact | 1-4 = Views | Tab = Switch Scene | H = Horror | L = Lights | M = Mute | P = Print Cam\n";

    while (!window.shouldClose()) {
        window.updateTiming();
        const float dt = window.getDeltaTime();

        window.pollEvents();
        input.update(window.getWindow());

        if (input.isKeyJustPressed(GLFW_KEY_ESCAPE)) {
            window.setShouldClose(true);
            continue;
        }

        Scene& currentScene = scenes[static_cast<size_t>(activeSceneIdx)];

        // Switch scene at any time via Tab
        if (input.isKeyJustPressed(GLFW_KEY_TAB)) {
            interactionSystem.cancelActiveInteraction(currentScene, camera);
            audioManager.stopInteraction();
            if (horrorController.isActive()) {
                horrorController.resetSceneHorrorOffsets(currentScene);
            }
            activeSceneIdx = 1 - activeSceneIdx;
            Scene& nextScene = scenes[static_cast<size_t>(activeSceneIdx)];
            player.resetToSpawn(nextScene.playerSpawn, nextScene.playerYawDeg);
            camera.resetForScene();
            audioManager.setScene(activeSceneIdx);
            audioManager.playSceneSwitch();
            std::cout << "[Main] Switched to " << nextScene.name << "\n";
        }

        Scene& activeScene = scenes[static_cast<size_t>(activeSceneIdx)];

        // Toggle horror mode anytime via H
        if (input.isKeyJustPressed(GLFW_KEY_H)) {
            horrorController.toggle(activeScene);
            audioManager.setHorrorMode(horrorController.isActive());
            std::cout << "[Main] Horror Mode: " << (horrorController.isActive() ? "ON" : "OFF") << "\n";
        }

        // Toggle audio mute via M
        if (input.isKeyJustPressed(GLFW_KEY_M)) {
            audioManager.toggleMute();
        }

        // Camera view buttons (1 = Top, 2 = Front, 3 = Side, 4 = Toggle Perspective)
        // Guarded while an interaction focus camera is active so 1-4 cannot corrupt m_savedNonFocusMode.
        if (ui.update(input, camera)) {
            audioManager.playCameraSwitch();
        }

        // Update player movement (allowed in all non-focus views)
        horrorController.update(dt, activeScene);
        std::vector<CollisionBox> obstacles = Collision::getWorldBoxes(
            sceneCollisions[activeSceneIdx], activeScene.objects);
        const glm::vec3 prevPlayerPos = player.getPosition();
        const bool hitBoundary = player.update(input, dt, activeScene.bounds,
            interactionSystem.isInteracting(), obstacles);
        if (hitBoundary) {
            audioManager.playBoundaryHit();
        }
        const float movedDist = glm::length(player.getPosition() - prevPlayerPos);
        if (!interactionSystem.isInteracting() && movedDist > 0.001f) {
            audioManager.playFootstep();
        }

        // Object interaction (E)
        if (input.isKeyJustPressed(GLFW_KEY_E)) {
            if (interactionSystem.tryInteract(activeScene, player, camera)) {
                int index = interactionSystem.getActiveInteractableIndex();
                int objectIndex = activeScene.interactables[index].objectIndex;
                audioManager.playInteraction(activeScene.objects[objectIndex].id);
            }
        }
        bool wasInteracting = interactionSystem.isInteracting();
        interactionSystem.update(dt, activeScene, camera);
        if (wasInteracting && !interactionSystem.isInteracting()) {
            audioManager.stopInteraction();
        }
        camera.update(dt, player, activeScene.bounds, window.getAspectRatio());

        // Dev helper: print current camera pose for configuring focusCamPos / focusCamTarget
        if (input.isKeyJustPressed(GLFW_KEY_P)) {
            const glm::vec3 camPos = camera.getPosition(player, activeScene.bounds, horrorController.getState());
            const glm::vec3 camTgt = camera.getTarget(player, activeScene.bounds);
            std::cout << "[DebugCam] Pos=(" << camPos.x << ", " << camPos.y << ", " << camPos.z
                      << ") Target=(" << camTgt.x << ", " << camTgt.y << ", " << camTgt.z << ")\n";
        }

        // Update lights and audio (horror transforms were updated before collision checks).
        const HorrorState& horrorState = horrorController.getState();
        lightManager.update(dt, input, activeScene, player, horrorState);
        audioManager.update(dt);

        // Render
        if (horrorState.active) {
            glClearColor(0.05f, 0.02f, 0.03f, 1.0f);
        } else {
            glClearColor(0.11f, 0.14f, 0.18f, 1.0f);
        }
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        const glm::mat4 view = camera.getViewMatrix(player, activeScene.bounds, horrorState);
        const glm::mat4 proj = camera.getProjectionMatrix(window.getAspectRatio());
        const glm::vec3 camPos = camera.getPosition(player, activeScene.bounds, horrorState);

        litShader.use();
        litShader.setMat4("uView", view);
        litShader.setMat4("uProjection", proj);
        litShader.setVec3("uViewPos", camPos);
        lightManager.applyToShader(litShader, activeScene, horrorState);

        for (const SceneObject& obj : activeScene.objects) {
            if (!obj.model || !camera.shouldRenderObject(obj.id)) {
                continue;
            }
            litShader.setMat4("uModel", obj.getFinalModelMatrix());
            litShader.setVec3("uColorTint", obj.colorTint);
            obj.model->draw(litShader);
        }

        // Interaction focus is a spectator view, so the player stays visible.
        player.render(litShader, camera.isFirstPerson());

        // Draw glass after every opaque object, from farthest to nearest.
        std::vector<int> glassObjects;
        for (unsigned int i = 0; i < activeScene.objects.size(); i++) {
            if (activeScene.objects[i].model && camera.shouldRenderObject(activeScene.objects[i].id) &&
                activeScene.objects[i].model->hasTransparentMeshes()) {
                glassObjects.push_back(static_cast<int>(i));
            }
        }
        for (unsigned int i = 0; i < glassObjects.size(); i++) {
            for (unsigned int j = i + 1; j < glassObjects.size(); j++) {
                glm::vec3 first = activeScene.objects[glassObjects[i]].baseTransform.position;
                glm::vec3 second = activeScene.objects[glassObjects[j]].baseTransform.position;
                if (glm::distance(camPos, second) > glm::distance(camPos, first)) {
                    int temporary = glassObjects[i];
                    glassObjects[i] = glassObjects[j];
                    glassObjects[j] = temporary;
                }
            }
        }
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        for (unsigned int i = 0; i < glassObjects.size(); i++) {
            const SceneObject& object = activeScene.objects[glassObjects[i]];
            litShader.setMat4("uModel", object.getFinalModelMatrix());
            litShader.setVec3("uColorTint", object.colorTint);
            object.model->drawTransparent(litShader, object.getFinalModelMatrix(), camPos);
        }
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);

        const bool showInteractPrompt = !interactionSystem.isInteracting() &&
                                        interactionSystem.hasValidTarget(activeScene, player);
        ui.render(window.getFramebufferWidth(),
                  window.getFramebufferHeight(),
                  camera.getMode(),
                  showInteractPrompt,
                  horrorState.active);

        window.swapBuffers();
    }

    audioManager.shutdown();
    ui.shutdown();
    // Local objects are destroyed in reverse order. Keep OpenGL alive until then.
    return 0;
}

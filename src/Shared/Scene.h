#pragma once

#include "Shared/Types.h"

#include <string>
#include <vector>

struct Scene {
    std::string name;
    SceneBounds bounds;
    glm::vec3 playerSpawn{0.0f, 0.0f, 4.0f};
    float playerYawDeg = -90.0f;

    std::vector<SceneObject> objects;
    std::vector<Interactable> interactables;

    DirectionalLight dirLight;
    PointLight pointLight;
    SpotLight spotLight;

    int findObjectIndex(const std::string& id) const
    {
        for (size_t i = 0; i < objects.size(); ++i) {
            if (objects[i].id == id) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }
};

#pragma once

#include "Shared/Types.h"
#include <vector>

struct Scene;

struct CollisionBox {
    glm::vec3 minimum{0.0f};
    glm::vec3 maximum{0.0f};
    int objectIndex = -1;
};

namespace Collision {

    void addBox(std::vector<CollisionBox>& boxes, const Scene& scene,
        const std::string& objectId, glm::vec3 minimumOffset, glm::vec3 maximumOffset);

    std::vector<CollisionBox> getWorldBoxes(const std::vector<CollisionBox>& boxes,
        const std::vector<SceneObject>& objects);

    bool overlaps(glm::vec3 position, float radius, const CollisionBox& box);
    bool isBlocked(glm::vec3 position, float radius, const std::vector<CollisionBox>& boxes);
    bool pushOut(glm::vec3& position, float radius, const SceneBounds& bounds,
        const std::vector<CollisionBox>& boxes);
}

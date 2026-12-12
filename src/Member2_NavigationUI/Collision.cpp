#include "Member2_NavigationUI/Collision.h"
#include "Shared/Scene.h"

#include <cmath>
#include <limits>

void Collision::addBox(std::vector<CollisionBox>& boxes, const Scene& scene,
    const std::string& objectId, glm::vec3 minimumOffset, glm::vec3 maximumOffset)
{
    int index = scene.findObjectIndex(objectId);
    if (index < 0) return;

    CollisionBox box;
    box.objectIndex = index;
    box.minimum = scene.objects[index].baseTransform.position + minimumOffset;
    box.maximum = scene.objects[index].baseTransform.position + maximumOffset;
    boxes.push_back(box);
}

std::vector<CollisionBox> Collision::getWorldBoxes(const std::vector<CollisionBox>& boxes,
    const std::vector<SceneObject>& objects)
{
    std::vector<CollisionBox> result;
    for (unsigned int i = 0; i < boxes.size(); i++) {
        const CollisionBox& box = boxes[i];
        if (box.objectIndex < 0) {
            result.push_back(box);
            continue;
        }
        if (box.objectIndex >= static_cast<int>(objects.size())) continue;

        const SceneObject& object = objects[box.objectIndex];
        SceneObject original;
        original.baseTransform = object.baseTransform;
        // The input box already includes the original model rotation and scale.
        glm::mat4 movement = object.getFinalModelMatrix() * glm::inverse(original.getFinalModelMatrix());
        glm::vec3 low = box.minimum;
        glm::vec3 high = box.maximum;
        glm::vec3 corners[8] = {
            {low.x, low.y, low.z}, {high.x, low.y, low.z},
            {low.x, high.y, low.z}, {high.x, high.y, low.z},
            {low.x, low.y, high.z}, {high.x, low.y, high.z},
            {low.x, high.y, high.z}, {high.x, high.y, high.z}
        };
        CollisionBox worldBox;
        worldBox.minimum = glm::vec3(std::numeric_limits<float>::max());
        worldBox.maximum = glm::vec3(std::numeric_limits<float>::lowest());
        for (int corner = 0; corner < 8; corner++) {
            glm::vec3 point = glm::vec3(movement * glm::vec4(corners[corner], 1.0f));
            worldBox.minimum = glm::min(worldBox.minimum, point);
            worldBox.maximum = glm::max(worldBox.maximum, point);
        }
        result.push_back(worldBox);
    }
    return result;
}

bool Collision::overlaps(glm::vec3 position, float radius, const CollisionBox& box)
{
    // The player walks on the floor; only solids overlapping the body can block it.
    if (box.maximum.y <= position.y + 0.05f || box.minimum.y >= position.y + 1.85f) return false;
    return position.x + radius > box.minimum.x && position.x - radius < box.maximum.x &&
        position.z + radius > box.minimum.z && position.z - radius < box.maximum.z;
}

bool Collision::isBlocked(glm::vec3 position, float radius, const std::vector<CollisionBox>& boxes)
{
    for (unsigned int i = 0; i < boxes.size(); i++) {
        if (overlaps(position, radius, boxes[i])) return true;
    }
    return false;
}

bool Collision::pushOut(glm::vec3& position, float radius, const SceneBounds& bounds,
    const std::vector<CollisionBox>& boxes)
{
    bool pushed = false;
    // A moving horror prop can reach a stationary player. Push to its nearest edge.
    // Repeat a few times when adjacent boxes meet at a corner.
    for (int pass = 0; pass < 4; pass++) {
        bool overlapFound = false;
        for (unsigned int i = 0; i < boxes.size(); i++) {
            const CollisionBox& box = boxes[i];
            if (!overlaps(position, radius, box)) continue;

            glm::vec3 exits[4] = {position, position, position, position};
            exits[0].x = box.minimum.x - radius - 0.001f;
            exits[1].x = box.maximum.x + radius + 0.001f;
            exits[2].z = box.minimum.z - radius - 0.001f;
            exits[3].z = box.maximum.z + radius + 0.001f;
            int nearest = -1;
            float shortest = std::numeric_limits<float>::max();
            for (int side = 0; side < 4; side++) {
                glm::vec3 exit = exits[side];
                if (exit.x < bounds.minX + radius || exit.x > bounds.maxX - radius ||
                    exit.z < bounds.minZ + radius || exit.z > bounds.maxZ - radius) continue;
                float distance = glm::length(exit - position);
                if (distance < shortest) {
                    shortest = distance;
                    nearest = side;
                }
            }
            if (nearest >= 0) {
                position = exits[nearest];
                pushed = true;
                overlapFound = true;
            }
        }
        if (!overlapFound) break;
    }
    return pushed;
}

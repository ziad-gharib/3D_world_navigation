#pragma once

#include "Shared/Scene.h"
#include "Member2_NavigationUI/Collision.h"

namespace Scene1Builder {
    // Builds the family hall, imported windows/door, eight amusement models and low fence.
    // Interaction setup uses Member 4's shared interaction system.
    Scene build();
    std::vector<CollisionBox> buildCollisionBoxes(const Scene& scene);
}

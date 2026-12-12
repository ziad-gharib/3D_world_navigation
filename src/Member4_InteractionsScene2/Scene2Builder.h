#pragma once

#include "Shared/Scene.h"
#include "Member2_NavigationUI/Collision.h"

namespace Scene2Builder {
    // Builds the imported arcade models and their existing interactions.
    Scene build();
    std::vector<CollisionBox> buildCollisionBoxes(const Scene& scene);
}

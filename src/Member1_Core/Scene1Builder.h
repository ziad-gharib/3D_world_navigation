#pragma once

#include "Shared/Scene.h"
#include "Member2_NavigationUI/Collision.h"

namespace Scene1Builder {

    Scene build();
    std::vector<CollisionBox> buildCollisionBoxes(const Scene& scene);
}

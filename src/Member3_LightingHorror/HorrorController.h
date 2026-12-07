#pragma once

#include "Shared/Types.h"

struct Scene;

class HorrorController {
public:
    void toggle(Scene& scene);
    void update(float dt, Scene& scene);
    void resetSceneHorrorOffsets(Scene& scene);

    bool isActive() const { return m_state.active; }
    const HorrorState& getState() const { return m_state; }

private:
    HorrorState m_state;
};

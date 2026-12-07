#pragma once

// ============================================================================
// Bonus: AudioManager (Member 4)
// Passive event-driven sound hooks with cooldown guards.
// TODO (Member 4): Wire miniaudio.h (or winmm PlaySound) when adding audio files.
// ============================================================================

class AudioManager {
public:
    void initialize();
    void shutdown();
    void update(float dt);

    void playFootstep();
    void playInteraction();
    void playBoundaryHit();
    void playCameraSwitch();
    void playSceneSwitch();
    void setHorrorMode(bool active);

private:
    bool m_initialized = false;
    float m_footstepCooldown = 0.0f;
    float m_boundaryCooldown = 0.0f;
    bool m_horrorActive = false;
};

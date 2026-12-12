#pragma once

#include <memory>
#include <string>

// ============================================================================
// Bonus: AudioManager (Member 4)
// Multi-channel PCM mixer (Windows winmm waveOut) loading .wav cues from
// assets/audio/ with cooldown guards, hall/arcade/horror ambient crossfades,
// mute control, and graceful silent fallback if audio assets are absent.
// ============================================================================

class AudioManager {
public:
    AudioManager();
    ~AudioManager();
    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    void initialize();
    void shutdown();
    void update(float dt);

    void playFootstep();
    void playInteraction(const std::string& objectId);
    void stopInteraction();
    void setScene(int sceneIndex);
    void playBoundaryHit();
    void playCameraSwitch();
    void playSceneSwitch();
    void setHorrorMode(bool active);

    void setMuted(bool muted);
    void toggleMute();
    bool isMuted() const { return m_muted; }

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;

    bool m_initialized = false;
    bool m_muted = false;
    bool m_horrorActive = false;
    bool m_arcadeActive = false;
    bool m_interactionActive = false;
    float m_footstepCooldown = 0.0f;
    float m_boundaryCooldown = 0.0f;
};

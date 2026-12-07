#include "Audio/AudioManager.h"

#include <algorithm>

void AudioManager::initialize()
{
    m_initialized = true;
    // TODO (Member 4): Initialize miniaudio engine and load 5+ sound effects from assets/audio/.
}

void AudioManager::shutdown()
{
    m_initialized = false;
    // TODO (Member 4): Uninitialize miniaudio engine.
}

void AudioManager::update(float dt)
{
    m_footstepCooldown = std::max(0.0f, m_footstepCooldown - dt);
    m_boundaryCooldown = std::max(0.0f, m_boundaryCooldown - dt);
}

void AudioManager::playFootstep()
{
    if (!m_initialized || m_footstepCooldown > 0.0f) {
        return;
    }
    m_footstepCooldown = 0.45f;
    // TODO (Member 4): Play footstep SFX.
}

void AudioManager::playInteraction()
{
    if (!m_initialized) return;
    // TODO (Member 4): Play interaction SFX.
}

void AudioManager::playBoundaryHit()
{
    if (!m_initialized || m_boundaryCooldown > 0.0f) {
        return;
    }
    m_boundaryCooldown = 0.6f;
    // TODO (Member 4): Play boundary collision SFX.
}

void AudioManager::playCameraSwitch()
{
    if (!m_initialized) return;
    // TODO (Member 4): Play camera view button SFX.
}

void AudioManager::playSceneSwitch()
{
    if (!m_initialized) return;
    // TODO (Member 4): Play scene transition SFX.
}

void AudioManager::setHorrorMode(bool active)
{
    if (!m_initialized || m_horrorActive == active) {
        return;
    }
    m_horrorActive = active;
    // TODO (Member 4): Play horror toggle stinger / switch ambient loop.
}

#include "Audio/AudioManager.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmsystem.h>
#endif

namespace {

constexpr int kSampleRate = 44100;
constexpr int kChannels = 2;
constexpr int kBufferFrames = 1024;
constexpr int kNumBuffers = 4;
constexpr size_t kMaxSimultaneousVoices = 16;

enum class ClipId : size_t {
    AmbientNormal = 0,
    AmbientArcade,
    AmbientHorror,
    Footstep,
    BoundaryBump,
    CameraSwitch,
    SceneSwitch,
    HorrorStinger,
    FerrisWheel,
    SkyDrop,
    FlyingSwings,
    BumperCar,
    Popcorn,
    CottonCandy,
    TicketShutter,
    ArcadeCabinet,
    ClawMachine,
    PrizeTrophy,
    Statue,
    Count
};

struct SoundClip {
    // Interleaved 44.1 kHz stereo float samples in [-1.0, 1.0]
    std::vector<float> samples;
    bool loaded() const { return !samples.empty(); }
};

struct ActiveVoice {
    ClipId clip = ClipId::Footstep;
    size_t framePos = 0;
    float gain = 1.0f;
    bool looping = false;
};

uint16_t readU16LE(const uint8_t* p)
{
    return static_cast<uint16_t>(p[0] | (static_cast<uint16_t>(p[1]) << 8));
}

uint32_t readU32LE(const uint8_t* p)
{
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

int16_t readS16LE(const uint8_t* p)
{
    return static_cast<int16_t>(readU16LE(p));
}

bool loadWavFile(const std::string& path, SoundClip& outClip)
{
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in.is_open()) {
        return false;
    }

    const std::streamsize fileSize = in.tellg();
    if (fileSize < 44) {
        return false;
    }

    in.seekg(0, std::ios::beg);
    std::vector<uint8_t> bytes(static_cast<size_t>(fileSize));
    if (!in.read(reinterpret_cast<char*>(bytes.data()), fileSize)) {
        return false;
    }

    if (std::memcmp(bytes.data(), "RIFF", 4) != 0 ||
        std::memcmp(bytes.data() + 8, "WAVE", 4) != 0) {
        return false;
    }

    uint16_t audioFormat = 0;
    uint16_t numChannels = 0;
    uint32_t sampleRate = 0;
    uint16_t bitsPerSample = 0;
    const uint8_t* dataPtr = nullptr;
    uint32_t dataSize = 0;

    size_t offset = 12;
    while (offset + 8 <= bytes.size()) {
        const uint8_t* chunkHdr = bytes.data() + offset;
        const uint32_t chunkSize = readU32LE(chunkHdr + 4);
        const size_t chunkDataOff = offset + 8;
        if (chunkDataOff + chunkSize > bytes.size()) {
            break;
        }

        if (std::memcmp(chunkHdr, "fmt ", 4) == 0 && chunkSize >= 16) {
            audioFormat = readU16LE(bytes.data() + chunkDataOff + 0);
            numChannels = readU16LE(bytes.data() + chunkDataOff + 2);
            sampleRate = readU32LE(bytes.data() + chunkDataOff + 4);
            bitsPerSample = readU16LE(bytes.data() + chunkDataOff + 14);
        } else if (std::memcmp(chunkHdr, "data", 4) == 0) {
            dataPtr = bytes.data() + chunkDataOff;
            dataSize = chunkSize;
        }

        // RIFF chunks are word-aligned
        offset = chunkDataOff + chunkSize + (chunkSize & 1u);
    }

    if (audioFormat != 1 || dataPtr == nullptr || dataSize == 0 ||
        (numChannels != 1 && numChannels != 2) ||
        (bitsPerSample != 8 && bitsPerSample != 16) ||
        sampleRate == 0) {
        return false;
    }

    const size_t bytesPerSample = bitsPerSample / 8;
    const size_t srcFrameCount = dataSize / (bytesPerSample * numChannels);
    if (srcFrameCount == 0) {
        return false;
    }

    // Decode into stereo float buffer at source sample rate
    std::vector<float> srcStereo(srcFrameCount * 2);
    for (size_t i = 0; i < srcFrameCount; ++i) {
        const uint8_t* framePtr = dataPtr + i * bytesPerSample * numChannels;
        float left = 0.0f;
        float right = 0.0f;
        if (bitsPerSample == 16) {
            left = static_cast<float>(readS16LE(framePtr)) / 32768.0f;
            right = (numChannels == 2)
                ? static_cast<float>(readS16LE(framePtr + 2)) / 32768.0f
                : left;
        } else {
            left = (static_cast<float>(framePtr[0]) - 128.0f) / 128.0f;
            right = (numChannels == 2)
                ? (static_cast<float>(framePtr[1]) - 128.0f) / 128.0f
                : left;
        }
        srcStereo[i * 2 + 0] = left;
        srcStereo[i * 2 + 1] = right;
    }

    if (sampleRate == static_cast<uint32_t>(kSampleRate)) {
        outClip.samples = std::move(srcStereo);
        return true;
    }

    // Linear resample to 44.1 kHz stereo
    const double ratio = static_cast<double>(sampleRate) / static_cast<double>(kSampleRate);
    const size_t dstFrameCount = std::max<size_t>(1, static_cast<size_t>(std::llround(srcFrameCount / ratio)));
    outClip.samples.resize(dstFrameCount * 2);
    for (size_t i = 0; i < dstFrameCount; ++i) {
        const double srcPos = static_cast<double>(i) * ratio;
        const size_t idx0 = std::min(static_cast<size_t>(srcPos), srcFrameCount - 1);
        const size_t idx1 = std::min(idx0 + 1, srcFrameCount - 1);
        const float frac = static_cast<float>(srcPos - static_cast<double>(idx0));
        outClip.samples[i * 2 + 0] = srcStereo[idx0 * 2 + 0] * (1.0f - frac) + srcStereo[idx1 * 2 + 0] * frac;
        outClip.samples[i * 2 + 1] = srcStereo[idx0 * 2 + 1] * (1.0f - frac) + srcStereo[idx1 * 2 + 1] * frac;
    }
    return true;
}

} // namespace

struct AudioManager::Impl {
    std::array<SoundClip, static_cast<size_t>(ClipId::Count)> clips;
    std::mutex voiceMutex;
    std::vector<ActiveVoice> voices;

    std::atomic<bool> running{false};
    std::atomic<bool> muted{false};
    std::atomic<float> normalAmbientGain{0.26f};
    std::atomic<float> arcadeAmbientGain{0.0f};
    std::atomic<float> horrorAmbientGain{0.0f};
    std::thread mixerThread;

#ifdef _WIN32
    HWAVEOUT waveOut = nullptr;
    HANDLE bufferDoneEvent = nullptr;
    std::array<WAVEHDR, kNumBuffers> headers{};
    std::array<std::vector<int16_t>, kNumBuffers> pcmBuffers;
#endif

    void spawnOneShot(ClipId id, float gain)
    {
        if (!clips[static_cast<size_t>(id)].loaded()) {
            return;
        }
        std::lock_guard<std::mutex> lock(voiceMutex);
        if (voices.size() >= kMaxSimultaneousVoices) {
            // Evict oldest non-looping voice if saturated
            for (auto it = voices.begin(); it != voices.end(); ++it) {
                if (!it->looping) {
                    voices.erase(it);
                    break;
                }
            }
        }
        ActiveVoice v;
        v.clip = id;
        v.framePos = 0;
        v.gain = gain;
        v.looping = false;
        voices.push_back(v);
    }

    void mixIntoBuffer(int16_t* outInterleaved, int frameCount)
    {
        std::array<float, kBufferFrames * kChannels> accum{};
        const bool isMuted = muted.load(std::memory_order_relaxed);
        const float normGain = normalAmbientGain.load(std::memory_order_relaxed);
        const float arcadeGain = arcadeAmbientGain.load(std::memory_order_relaxed);
        const float horrGain = horrorAmbientGain.load(std::memory_order_relaxed);

        {
            std::lock_guard<std::mutex> lock(voiceMutex);
            for (size_t vIdx = 0; vIdx < voices.size();) {
                ActiveVoice& voice = voices[vIdx];
                const SoundClip& clip = clips[static_cast<size_t>(voice.clip)];
                const size_t clipFrames = clip.samples.size() / 2;
                if (clipFrames == 0) {
                    voices.erase(voices.begin() + static_cast<ptrdiff_t>(vIdx));
                    continue;
                }

                float effectiveGain = voice.gain;
                if (voice.clip == ClipId::AmbientNormal) {
                    effectiveGain = normGain;
                } else if (voice.clip == ClipId::AmbientArcade) {
                    effectiveGain = arcadeGain;
                } else if (voice.clip == ClipId::AmbientHorror) {
                    effectiveGain = horrGain;
                }

                bool finished = false;
                for (int f = 0; f < frameCount; ++f) {
                    if (voice.framePos >= clipFrames) {
                        if (voice.looping) {
                            voice.framePos = 0;
                        } else {
                            finished = true;
                            break;
                        }
                    }
                    if (!isMuted && effectiveGain > 0.0001f) {
                        accum[static_cast<size_t>(f * 2 + 0)] += clip.samples[voice.framePos * 2 + 0] * effectiveGain;
                        accum[static_cast<size_t>(f * 2 + 1)] += clip.samples[voice.framePos * 2 + 1] * effectiveGain;
                    }
                    ++voice.framePos;
                }

                if (finished) {
                    voices.erase(voices.begin() + static_cast<ptrdiff_t>(vIdx));
                } else {
                    ++vIdx;
                }
            }
        }

        for (int i = 0; i < frameCount * kChannels; ++i) {
            const float clamped = std::clamp(accum[static_cast<size_t>(i)], -1.0f, 1.0f);
            outInterleaved[i] = static_cast<int16_t>(std::lround(clamped * 32767.0f));
        }
    }

#ifdef _WIN32
    void runMixerLoop()
    {
        for (int i = 0; i < kNumBuffers; ++i) {
            mixIntoBuffer(pcmBuffers[static_cast<size_t>(i)].data(), kBufferFrames);
            waveOutWrite(waveOut, &headers[static_cast<size_t>(i)], sizeof(WAVEHDR));
        }

        while (running.load(std::memory_order_relaxed)) {
            WaitForSingleObject(bufferDoneEvent, 25);
            if (!running.load(std::memory_order_relaxed)) {
                break;
            }
            for (int i = 0; i < kNumBuffers; ++i) {
                WAVEHDR& hdr = headers[static_cast<size_t>(i)];
                if ((hdr.dwFlags & WHDR_DONE) != 0) {
                    mixIntoBuffer(pcmBuffers[static_cast<size_t>(i)].data(), kBufferFrames);
                    waveOutWrite(waveOut, &hdr, sizeof(WAVEHDR));
                }
            }
        }
    }
#endif
};

AudioManager::AudioManager() = default;

AudioManager::~AudioManager()
{
    shutdown();
}

void AudioManager::initialize()
{
    if (m_initialized) {
        return;
    }

    m_impl = std::make_unique<Impl>();
    m_impl->muted.store(m_muted, std::memory_order_relaxed);

    const std::array<std::pair<ClipId, const char*>, static_cast<size_t>(ClipId::Count)> manifest = {{
        {ClipId::AmbientNormal, "assets/audio/hall_carnival_loop.wav"},
        {ClipId::AmbientArcade, "assets/audio/arcade_music_loop.wav"},
        {ClipId::AmbientHorror, "assets/audio/horror_room_loop.wav"},
        {ClipId::Footstep,      "assets/audio/tile_step.wav"},
        {ClipId::BoundaryBump,  "assets/audio/soft_bump.wav"},
        {ClipId::CameraSwitch,  "assets/audio/ui_click.wav"},
        {ClipId::SceneSwitch,   "assets/audio/scene_chime.wav"},
        {ClipId::HorrorStinger, "assets/audio/horror_transition.wav"},
        {ClipId::FerrisWheel,   "assets/audio/ferris_motor.wav"},
        {ClipId::SkyDrop,       "assets/audio/drop_tower.wav"},
        {ClipId::FlyingSwings,  "assets/audio/swings_motor.wav"},
        {ClipId::BumperCar,     "assets/audio/bumper_car.wav"},
        {ClipId::Popcorn,       "assets/audio/popcorn_machine.wav"},
        {ClipId::CottonCandy,   "assets/audio/candy_spinner.wav"},
        {ClipId::TicketShutter,"assets/audio/ticket_shutter.wav"},
        {ClipId::ArcadeCabinet, "assets/audio/arcade_play.wav"},
        {ClipId::ClawMachine,   "assets/audio/claw_lift.wav"},
        {ClipId::PrizeTrophy,   "assets/audio/prize_spin.wav"},
        {ClipId::Statue,        "assets/audio/statue_magic.wav"}
    }};

    int loadedCount = 0;
    for (const auto& entry : manifest) {
        if (loadWavFile(entry.second, m_impl->clips[static_cast<size_t>(entry.first)])) {
            ++loadedCount;
        } else {
            std::cout << "[Audio] Optional clip not found (silent fallback): " << entry.second << "\n";
        }
    }

    if (loadedCount == 0) {
        std::cout << "[Audio] No audio clips found under assets/audio/ - running in silent mode.\n";
        m_impl.reset();
        return;
    }

    // Register looping ambient beds (volumes smoothly crossfaded in update())
    if (m_impl->clips[static_cast<size_t>(ClipId::AmbientNormal)].loaded()) {
        m_impl->voices.push_back(ActiveVoice{ClipId::AmbientNormal, 0, 0.26f, true});
    }
    if (m_impl->clips[static_cast<size_t>(ClipId::AmbientHorror)].loaded()) {
        m_impl->voices.push_back(ActiveVoice{ClipId::AmbientHorror, 0, 0.0f, true});
    }
    if (m_impl->clips[static_cast<size_t>(ClipId::AmbientArcade)].loaded()) {
        m_impl->voices.push_back(ActiveVoice{ClipId::AmbientArcade, 0, 0.0f, true});
    }

#ifdef _WIN32
    WAVEFORMATEX wf{};
    wf.wFormatTag = WAVE_FORMAT_PCM;
    wf.nChannels = kChannels;
    wf.nSamplesPerSec = kSampleRate;
    wf.wBitsPerSample = 16;
    wf.nBlockAlign = wf.nChannels * (wf.wBitsPerSample / 8);
    wf.nAvgBytesPerSec = wf.nSamplesPerSec * wf.nBlockAlign;

    m_impl->bufferDoneEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    if (!m_impl->bufferDoneEvent) {
        std::cerr << "[Audio] Failed to create audio sync event - running in silent mode.\n";
        m_impl.reset();
        return;
    }

    const MMRESULT openRes = waveOutOpen(
        &m_impl->waveOut,
        WAVE_MAPPER,
        &wf,
        reinterpret_cast<DWORD_PTR>(m_impl->bufferDoneEvent),
        0,
        CALLBACK_EVENT);
    if (openRes != MMSYSERR_NOERROR) {
        std::cerr << "[Audio] No audio output device available (code " << openRes << ") - running in silent mode.\n";
        CloseHandle(m_impl->bufferDoneEvent);
        m_impl->bufferDoneEvent = nullptr;
        m_impl.reset();
        return;
    }

    for (int i = 0; i < kNumBuffers; ++i) {
        m_impl->pcmBuffers[static_cast<size_t>(i)].assign(kBufferFrames * kChannels, 0);
        WAVEHDR& hdr = m_impl->headers[static_cast<size_t>(i)];
        std::memset(&hdr, 0, sizeof(WAVEHDR));
        hdr.lpData = reinterpret_cast<LPSTR>(m_impl->pcmBuffers[static_cast<size_t>(i)].data());
        hdr.dwBufferLength = static_cast<DWORD>(m_impl->pcmBuffers[static_cast<size_t>(i)].size() * sizeof(int16_t));
        waveOutPrepareHeader(m_impl->waveOut, &hdr, sizeof(WAVEHDR));
    }

    m_impl->running.store(true, std::memory_order_relaxed);
    m_impl->mixerThread = std::thread(&Impl::runMixerLoop, m_impl.get());
#endif

    m_initialized = true;
    std::cout << "[Audio] Multi-channel audio initialized (" << loadedCount
              << "/" << manifest.size() << " clips loaded, M = Mute).\n";
}

void AudioManager::shutdown()
{
    if (!m_impl) {
        m_initialized = false;
        return;
    }

#ifdef _WIN32
    m_impl->running.store(false, std::memory_order_relaxed);
    if (m_impl->bufferDoneEvent) {
        SetEvent(m_impl->bufferDoneEvent);
    }
    if (m_impl->mixerThread.joinable()) {
        m_impl->mixerThread.join();
    }
    if (m_impl->waveOut) {
        waveOutReset(m_impl->waveOut);
        for (int i = 0; i < kNumBuffers; ++i) {
            waveOutUnprepareHeader(m_impl->waveOut, &m_impl->headers[static_cast<size_t>(i)], sizeof(WAVEHDR));
        }
        waveOutClose(m_impl->waveOut);
        m_impl->waveOut = nullptr;
    }
    if (m_impl->bufferDoneEvent) {
        CloseHandle(m_impl->bufferDoneEvent);
        m_impl->bufferDoneEvent = nullptr;
    }
#endif

    m_impl.reset();
    m_initialized = false;
    m_interactionActive = false;
}

void AudioManager::update(float dt)
{
    m_footstepCooldown = std::max(0.0f, m_footstepCooldown - dt);
    m_boundaryCooldown = std::max(0.0f, m_boundaryCooldown - dt);

    if (!m_initialized || !m_impl) {
        return;
    }

    // Smoothly crossfade between cheerful arcade ambience and eerie horror drone
    float musicGain = 0.26f;
    if (m_interactionActive) musicGain = 0.14f;
    float targetNormal = 0.0f;
    float targetArcade = 0.0f;
    if (!m_horrorActive) {
        if (m_arcadeActive) targetArcade = musicGain;
        else targetNormal = musicGain;
    }
    const float targetHorror = m_horrorActive ? 0.42f : 0.0f;
    const float step = std::clamp(dt * 2.5f, 0.0f, 1.0f);

    const float curNormal = m_impl->normalAmbientGain.load(std::memory_order_relaxed);
    const float curArcade = m_impl->arcadeAmbientGain.load(std::memory_order_relaxed);
    const float curHorror = m_impl->horrorAmbientGain.load(std::memory_order_relaxed);
    m_impl->normalAmbientGain.store(curNormal + (targetNormal - curNormal) * step, std::memory_order_relaxed);
    m_impl->arcadeAmbientGain.store(curArcade + (targetArcade - curArcade) * step, std::memory_order_relaxed);
    m_impl->horrorAmbientGain.store(curHorror + (targetHorror - curHorror) * step, std::memory_order_relaxed);
}

void AudioManager::playFootstep()
{
    if (!m_initialized || !m_impl || m_footstepCooldown > 0.0f) {
        return;
    }
    m_footstepCooldown = 0.45f;
    m_impl->spawnOneShot(ClipId::Footstep, 0.55f);
}

void AudioManager::playInteraction(const std::string& objectId)
{
    if (!m_initialized || !m_impl) {
        return;
    }
    ClipId clip = ClipId::Count;
    if (objectId == "s1_ferris_wheel") clip = ClipId::FerrisWheel;
    else if (objectId == "s1_sky_drop_seat") clip = ClipId::SkyDrop;
    else if (objectId == "s1_flying_swings_rotor") clip = ClipId::FlyingSwings;
    else if (objectId == "s1_bumper_car") clip = ClipId::BumperCar;
    else if (objectId == "s1_popcorn_lid") clip = ClipId::Popcorn;
    else if (objectId == "s1_cotton_candy_floss") clip = ClipId::CottonCandy;
    else if (objectId == "s1_ticket_shutter") clip = ClipId::TicketShutter;
    else if (objectId == "s2_arcade_cabinet") clip = ClipId::ArcadeCabinet;
    else if (objectId == "s2_claw_machine") clip = ClipId::ClawMachine;
    else if (objectId == "s2_pacman_trophy") clip = ClipId::PrizeTrophy;
    else if (objectId == "s2_king_julien") clip = ClipId::Statue;
    if (clip == ClipId::Count) return;
    stopInteraction();
    m_interactionActive = true;
    m_impl->spawnOneShot(clip, 0.65f);
}

void AudioManager::stopInteraction()
{
    m_interactionActive = false;
    if (!m_impl) return;
    std::lock_guard<std::mutex> lock(m_impl->voiceMutex);
    for (unsigned int i = 0; i < m_impl->voices.size();) {
        if (m_impl->voices[i].clip >= ClipId::FerrisWheel) {
            m_impl->voices.erase(m_impl->voices.begin() + i);
        } else {
            i++;
        }
    }
}

void AudioManager::setScene(int sceneIndex)
{
    m_arcadeActive = sceneIndex == 1;
}

void AudioManager::playBoundaryHit()
{
    if (!m_initialized || !m_impl || m_boundaryCooldown > 0.0f) {
        return;
    }
    m_boundaryCooldown = 0.60f;
    m_impl->spawnOneShot(ClipId::BoundaryBump, 0.68f);
}

void AudioManager::playCameraSwitch()
{
    if (!m_initialized || !m_impl) {
        return;
    }
    m_impl->spawnOneShot(ClipId::CameraSwitch, 0.55f);
}

void AudioManager::playSceneSwitch()
{
    if (!m_initialized || !m_impl) {
        return;
    }
    m_impl->spawnOneShot(ClipId::SceneSwitch, 0.68f);
}

void AudioManager::setHorrorMode(bool active)
{
    if (m_horrorActive == active) {
        return;
    }
    m_horrorActive = active;
    if (m_initialized && m_impl && active) {
        m_impl->spawnOneShot(ClipId::HorrorStinger, 0.75f);
    }
}

void AudioManager::setMuted(bool muted)
{
    m_muted = muted;
    if (m_impl) {
        m_impl->muted.store(muted, std::memory_order_relaxed);
    }
}

void AudioManager::toggleMute()
{
    setMuted(!m_muted);
    std::cout << "[Audio] Mute: " << (m_muted ? "ON" : "OFF") << "\n";
}

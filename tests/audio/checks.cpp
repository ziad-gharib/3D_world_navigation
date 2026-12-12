#include <memory>
#include <string>
#define private public
#include "Audio/AudioManager.h"
#undef private
#include "Audio/AudioManager.cpp"
#include <filesystem>
#include <stdexcept>

int checks = 0;
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
    checks++;
}

int main() {
    try {
        AudioManager audio;
        audio.setMuted(true);
        audio.setVolume(0.6f);
        audio.initialize();
        require(audio.m_initialized, "audio output initialized");
        require(audio.m_impl->masterVolume.load()==0.6f, "initialization preserves chosen volume");
        audio.shutdown();
        audio.setVolume(1.0f);

        audio.m_impl = std::make_unique<AudioManager::Impl>();
        audio.m_initialized = true;
        const char* files[] = {"hall_carnival_loop", "arcade_music_loop", "horror_room_loop",
            "tile_step", "soft_bump", "ui_click", "scene_chime", "horror_transition",
            "ferris_motor", "drop_tower", "swings_motor", "popcorn_machine",
            "candy_spinner", "ticket_shutter", "arcade_play", "claw_lift", "prize_spin", "statue_magic"};
        for (int i = 0; i < static_cast<int>(ClipId::Count); i++) {
            SoundClip& clip = audio.m_impl->clips[i];
            require(loadWavFile(std::string("assets/audio/")+files[i]+".wav",clip), "replacement WAV decodes");
            float peak = 0;
            double energy = 0;
            for (unsigned int sample = 0; sample < clip.samples.size(); sample++) {
                peak = std::max(peak, std::abs(clip.samples[sample]));
                energy += clip.samples[sample] * clip.samples[sample];
            }
            require(peak>0.1f && peak<0.73f && energy>0.01, "replacement sound has signal and no clipped samples");
        }
        require(!std::filesystem::exists("assets/audio/interact.wav"), "old generic interaction audio was removed");
        audio.m_impl->voices.push_back({ClipId::AmbientNormal,0,0.26f,true});
        audio.m_impl->voices.push_back({ClipId::AmbientArcade,0,0,true});
        audio.m_impl->voices.push_back({ClipId::AmbientHorror,0,0,true});
        const char* ids[] = {"s1_ferris_wheel", "s1_sky_drop_seat", "s1_flying_swings_rotor",
            "s1_popcorn_lid", "s1_cotton_candy_floss", "s1_ticket_shutter",
            "s2_arcade_cabinet", "s2_claw_machine", "s2_pacman_trophy", "s2_king_julien"};
        float durations[] = {10,6,8,4.5f,6,4.5f,3,3,3,3};
        std::array<int16_t,kBufferFrames*kChannels> output{};
        for (int i = 0; i < 10; i++) {
            audio.playInteraction(ids[i]);
            require(audio.m_impl->voices.size()==4, "only one interaction effect plays alongside ambient beds");
            const ActiveVoice& voice = audio.m_impl->voices.back();
            require(static_cast<int>(voice.clip)==static_cast<int>(ClipId::FerrisWheel)+i, "interaction selects its own effect");
            const SoundClip& clip = audio.m_impl->clips[static_cast<int>(voice.clip)];
            require(std::abs(clip.samples.size()/88200.0-durations[i])<0.001, "effect matches animation duration");
            audio.update(1);
            require(std::abs(audio.m_impl->normalAmbientGain.load()-0.14f)<0.001f, "interaction lowers background music");
            audio.stopInteraction();
            require(audio.m_impl->voices.size()==3 && !audio.m_interactionActive, "completion/cancellation removes effect but preserves music");
        }
        audio.playInteraction("unrecognized");
        require(audio.m_impl->voices.size()==3, "unknown object does not play wrong cue");
        audio.playInteraction("s1_bumper_car");
        require(audio.m_impl->voices.size()==3, "removed car interaction has no sound");
        audio.setScene(1); audio.update(1);
        require(audio.m_impl->normalAmbientGain.load()==0 && audio.m_impl->arcadeAmbientGain.load()==0.26f,
            "scene switch selects arcade music");
        audio.setHorrorMode(true); audio.update(1);
        require(audio.m_impl->arcadeAmbientGain.load()==0 && audio.m_impl->horrorAmbientGain.load()==0.42f,
            "horror replaces scene music");
        audio.setHorrorMode(false); audio.setScene(0); audio.update(1);
        require(audio.m_impl->horrorAmbientGain.load()==0 && audio.m_impl->normalAmbientGain.load()==0.26f,
            "leaving horror restores current scene music");
        audio.setMuted(true);
        audio.m_impl->mixIntoBuffer(output.data(),kBufferFrames);
        bool silent = true;
        for (int sample = 0; sample < output.size(); sample++) if (output[sample]!=0) silent = false;
        require(silent,"mute silences all channels");
        audio.setMuted(false);
        audio.m_impl->mixIntoBuffer(output.data(),kBufferFrames);
        bool signal = false;
        for (int sample = 0; sample < output.size(); sample++) if (output[sample]!=0) signal = true;
        require(signal,"unmute resumes real mixed audio");

        audio.m_impl->voices.clear();
        audio.m_impl->clips[static_cast<int>(ClipId::Footstep)].samples.assign(kBufferFrames*kChannels,0.5f);
        audio.m_impl->voices.push_back({ClipId::Footstep,0,1.0f,true});
        audio.setVolume(1.0f);
        audio.m_impl->mixIntoBuffer(output.data(),kBufferFrames);
        int fullVolume = output[0];
        audio.setVolume(0.5f);
        audio.m_impl->mixIntoBuffer(output.data(),kBufferFrames);
        require(std::abs(output[0]*2-fullVolume)<=1,"half volume halves actual PCM output");
        audio.setMuted(true); audio.setMuted(false);
        require(audio.getVolume()==0.5f,"mute preserves chosen volume");
        audio.setVolume(-1.0f);
        audio.m_impl->mixIntoBuffer(output.data(),kBufferFrames);
        require(audio.getVolume()==0 && output[0]==0,"volume cannot go below zero and zero silences mixer");
        audio.setVolume(2.0f);
        require(audio.getVolume()==1.0f && audio.m_impl->masterVolume.load()==1.0f,"volume cannot exceed one hundred percent");
        audio.shutdown();
        require(!audio.m_initialized && !audio.m_impl,"audio shutdown releases resources");
        std::cout << "PASS: " << checks << " audio checks\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "FAIL: " << e.what() << '\n';
        return 1;
    }
}

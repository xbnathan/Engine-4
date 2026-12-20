
#pragma once

#include <Engine4/Engine.h>
#include <SDL3/SDL.h>
#include <unordered_map>

namespace engine4 
{
    class VFS;

    // manages audio playback and loaded sound resources
    class ENGINE_API AudioSystem final 
    {
    public:
        using SoundId = std::uint32_t;

        AudioSystem() = default;
        ~AudioSystem();

        AudioSystem(const AudioSystem&) = delete;
        AudioSystem& operator=(const AudioSystem&) = delete;

        bool Initialise();

        void Shutdown();

        bool LoadSound(const VFS& fileSystem, const std::string& path);

        SoundId PlaySound(const std::string& path, float volume = 1.0f, bool loop = false);

        void PauseSound(SoundId id);
        void ResumeSound(SoundId id);
        void StopSound(SoundId id);
        void StopAll();

        void SetVolume(SoundId id, float volume);
        void SetMasterVolume(float volume);

        float GetMasterVolume() const noexcept { return masterVolume_; }

        void Update();

    private:
        // stores audio format and sound data
        struct Sound {
            SDL_AudioSpec spec{};
            std::vector<Uint8> data;
        };

        // stores info about active sounds
        struct Playback {
            SDL_AudioStream* stream = nullptr;
            float volume = 1.0f;
            bool loop = false;
            const Sound* sound = nullptr;
        };

        // audio device and format
        SDL_AudioDeviceID device_ = 0;
        SDL_AudioSpec deviceSpec_{};

        // stores loaded sounds by file path
        std::unordered_map<std::string, Sound> sounds_;

        // stores active playbacks by unique IDs
        std::unordered_map<SoundId, Playback> playbacks_;

        // next available playback ID
        SoundId nextSoundId_ = 1;

        float masterVolume_ = 1.0f;

        bool audioInitialised_ = false;

        void UpdateVolume(Playback& playback);
    };

}
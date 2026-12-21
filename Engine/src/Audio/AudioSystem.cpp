#include <Engine4/Audio/AudioSystem.h>
#include <Engine4/FileSystems/VFS.h>

namespace engine4 
{
    AudioSystem::~AudioSystem()
    {
        Shutdown();
    }

    bool AudioSystem::Initialise()
    {
        // avoid initialising the audio system more than once
        if (device_ != 0)
            return true;

        // initialise SDL audio subsystem
        if (!SDL_InitSubSystem(SDL_INIT_AUDIO))
            return false;

        // open the default audio playback device
        device_ = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);

        // clean up if the audio device couldn't be opened
        if (device_ == 0)
        {
            SDL_QuitSubSystem(SDL_INIT_AUDIO);
            return false;
        }

        // retrieve the format supported by the audio device
        if (!SDL_GetAudioDeviceFormat(device_, &deviceSpec_, nullptr))
        {
            SDL_CloseAudioDevice(device_);
            device_ = 0;
            SDL_QuitSubSystem(SDL_INIT_AUDIO);
            return false;
        }

        audioInitialised_ = true;

        return true;
    }

    void AudioSystem::Shutdown()
    {
        // stop all active playbacks before releasing sound resources
        StopAll();

        sounds_.clear();

        // close audio device
        if (device_ != 0)
        {
            SDL_CloseAudioDevice(device_);
            device_ = 0;
        }

        // shut down SDL audio subsystem
        if (audioInitialised_)
        {
            SDL_QuitSubSystem(SDL_INIT_AUDIO);
            audioInitialised_ = false;
        }
    }

    bool AudioSystem::LoadSound(const VFS& fileSystem, const std::string& path)
    {
        // avoid loading sound that already exists
        if (sounds_.contains(path))
            return true;

        if (device_ == 0)
            return false;

        try
        {
            // read sound file from the VFS
            auto fileData = fileSystem.ReadFile(path);

            // reject empty files and files that are too large
            if (fileData.empty() || fileData.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
                return false;

            // create SDL input stream from file data
            SDL_IOStream* io = SDL_IOFromConstMem(fileData.data(), fileData.size());

            if (!io)
                return false;

            Sound sound;
            Uint8* audioData = nullptr;
            Uint32 audioLength = 0;

            // load WAV data and retrieve audio format
            if (!SDL_LoadWAV_IO(io, true, &sound.spec, &audioData, &audioLength))
                return false;

            // copy audio data into sound resource
            sound.data.assign(audioData, audioData + audioLength);
            SDL_free(audioData);

            // store loaded sound using its file path
            sounds_.emplace(path, std::move(sound));

            return true;
        }
        catch (...)
        {
            // return false if reading or loading fails
            return false;
        }
    }

    AudioSystem::SoundId AudioSystem::PlaySound(const std::string& path, float volume, bool loop)
    {
        // audio must be initialised before playback
        if (device_ == 0)
            return 0;

        // find requested sound
        auto sound = sounds_.find(path);

        if (sound == sounds_.end())
            return 0;

        // create a stream that converts sound to the device format
        SDL_AudioStream* stream = SDL_CreateAudioStream(&sound->second.spec, &deviceSpec_);

        if (!stream)
            return 0;

        // bind stream to audio device
        if (!SDL_BindAudioStream(device_, stream))
        {
            SDL_DestroyAudioStream(stream);
            return 0;
        }

        // queue sound data for playback
        if (!SDL_PutAudioStreamData(stream, sound->second.data.data(), static_cast<int>(sound->second.data.size())))
        {
            SDL_UnbindAudioStream(stream);
            SDL_DestroyAudioStream(stream);
            return 0;
        }

        // flush stream so queued audio can be processed
        if (!SDL_FlushAudioStream(stream))
        {
            SDL_UnbindAudioStream(stream);
            SDL_DestroyAudioStream(stream);
            return 0;
        }

        // generate unique ID for playback
        SoundId id = nextSoundId_++;

        // skip zero as it represents an invalid sound ID
        if (id == 0)
            id = nextSoundId_++;

        Playback playback;
        playback.stream = stream;
        playback.volume = std::clamp(volume, 0.0f, 1.0f);
        playback.loop = loop;
        playback.sound = &sound->second;

        // apply volume
        UpdateVolume(playback);

        // register playback so it can be managed later
        playbacks_.emplace(id, std::move(playback));

        // start audio playback
        SDL_ResumeAudioStreamDevice(stream);

        return id;
    }

    void AudioSystem::PauseSound(SoundId id)
    {
        auto playback = playbacks_.find(id);

        if (playback == playbacks_.end())
            return;

        SDL_PauseAudioStreamDevice(playback->second.stream);
    }

    void AudioSystem::ResumeSound(SoundId id)
    {
        auto playback = playbacks_.find(id);

        if (playback == playbacks_.end())
            return;

        SDL_ResumeAudioStreamDevice(playback->second.stream);
    }

    void AudioSystem::StopSound(SoundId id)
    {
        auto playback = playbacks_.find(id);

        if (playback == playbacks_.end())
            return;

        // unbind stream before destroying it
        SDL_UnbindAudioStream(playback->second.stream);
        SDL_DestroyAudioStream(playback->second.stream);

        playbacks_.erase(playback);
    }

    void AudioSystem::StopAll()
    {
        // release all active audio streams
        for (auto& [id, playback] : playbacks_)
        {
            SDL_UnbindAudioStream(playback.stream);
            SDL_DestroyAudioStream(playback.stream);
        }

        playbacks_.clear();
    }

    void AudioSystem::SetVolume(SoundId id, float volume)
    {
        auto playback = playbacks_.find(id);

        if (playback == playbacks_.end())
            return;

        playback->second.volume = std::clamp(volume, 0.0f, 1.0f);

        UpdateVolume(playback->second);
    }

    void AudioSystem::SetMasterVolume(float volume)
    {
        masterVolume_ = std::clamp(volume, 0.0f, 1.0f);

        // update all active playbacks to apply new master volume
        for (auto& [id, playback] : playbacks_)
            UpdateVolume(playback);
    }

    void AudioSystem::UpdateVolume(Playback& playback)
    {
        // combine individual and master volume
        SDL_SetAudioStreamGain(playback.stream, playback.volume * masterVolume_);
    }

    void AudioSystem::Update()
    {
        // check active playbacks for completed audio streams
        for (auto i = playbacks_.begin(); i != playbacks_.end();)
        {
            // check whether stream has finished processing audio data
            if (SDL_GetAudioStreamQueued(i->second.stream) <= 0 && SDL_GetAudioStreamAvailable(i->second.stream) <= 0)
            {
                if (i->second.loop)
                {
                    // reload sound data to restart playback
                    if (!SDL_PutAudioStreamData(i->second.stream, i->second.sound->data.data(), static_cast<int>(i->second.sound->data.size())) || !SDL_FlushAudioStream(i->second.stream))
                    {
                        // remove playback if restarting fails
                        SDL_UnbindAudioStream(i->second.stream);
                        SDL_DestroyAudioStream(i->second.stream);
                        i = playbacks_.erase(i);
                    }
                    else
                    {
                        ++i;
                    }
                }
                else
                {
                    // release stream when playback finishes
                    SDL_UnbindAudioStream(i->second.stream);
                    SDL_DestroyAudioStream(i->second.stream);
                    i = playbacks_.erase(i);
                }
            }
            else
            {
                ++i;
            }
        }
    }

}
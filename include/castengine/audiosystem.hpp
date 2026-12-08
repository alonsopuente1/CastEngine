#pragma once

#include <string>
#include <memory>

#include "castengine/audiotypes.hpp"
#include "vec3d.hpp"

namespace CastEngine 
{

    class SoundBank;
    class AudioSystem 
    {

    private:

        std::unique_ptr<SoundBank> mSoundBank = nullptr;

    public:

        AudioSystem();
        ~AudioSystem();
        
        bool Init();
        bool Shutdown();

        SoundID LoadSound(const std::string& name, const SoundDesc& desc);
        SoundID Find(const std::string& name) const;

        void Play(SoundID id);
        void PlayAt(SoundID id, const vec3d& pos);

        void SetListener(const vec3d& pos, const vec3d& forward);
        void Update();

        void PlayMusic(const std::string& path, int fadeMs = 1000);
        void StopMusic(int fadeMs = 1000);
        void SetVolumes(float master, float sfx, float music);
        void PauseAll(bool paused);


    };

}
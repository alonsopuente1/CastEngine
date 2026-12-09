#pragma once

#include <string>
#include <memory>
#include <queue>

#include "castengine/audiotypes.hpp"
#include "vec3d.hpp"

namespace CastEngine 
{

    class AudioSystem
    {
        
    private:
    
        class SoundBank;
        std::unique_ptr<SoundBank> mSoundBank;
        std::queue<SoundID> mRequests;
    
    public:
    
        AudioSystem();
        ~AudioSystem();
        
        bool Init();
        bool Shutdown();

        SoundID LoadSound(const std::string& name, const SoundDesc& desc);
        SoundID Find(const std::string& name) const;

        inline void Play(SoundID id) { mRequests.push(id); }
        void PlayAt(SoundID id, const vec3d& pos);

        void SetListener(const vec3d& pos, const vec3d& forward);
        void Update();

        void PlayMusic(const std::string& path, int fadeMs = 1000);
        void StopMusic(int fadeMs = 1000);
        void SetVolumes(float master, float sfx, float music);
        void PauseAll(bool paused);


    };

}
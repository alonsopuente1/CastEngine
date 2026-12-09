#pragma once

#include <SDL2/SDL_mixer.h>
#include <memory>
#include <cstdlib>

#include "castengine/audiotypes.hpp"

namespace CastEngine
{
    using ChunkPtr = std::unique_ptr<Mix_Chunk, decltype(&Mix_FreeChunk)>;
    using MusicPtr = std::unique_ptr<Mix_Music, decltype(&Mix_FreeMusic)>;
    
    struct SoundEntry
    {
        std::string name;
        std::vector<ChunkPtr> variants;
        SoundGroup group = SoundGroup::World;
        float volume = 0.f;
        float maxDistance = 0.f;

        inline Mix_Chunk* PickRandom() const
        { 
            if(variants.size() == 0) 
                return nullptr;

            if(variants.size() == 1)
                return variants.at(0).get();

            size_t randIndex = static_cast<size_t>(std::rand()) % variants.size();

            return variants.at(randIndex).get();
        }
    };

    class AudioSystem::SoundBank
    {

    private:
    
        std::vector<SoundEntry> mChunks;
        MusicPtr mMusic{nullptr, &Mix_FreeMusic};

    public:

        SoundBank() = default;
        ~SoundBank() = default;

        inline SoundID PushEntry(SoundEntry&& entry) { mChunks.push_back(std::move(entry)); return SoundID(static_cast<int>(mChunks.size()) - 1); }
        inline void LoadMusic(MusicPtr&& music) { mMusic = std::move(music); }

        inline const SoundEntry* GetEntry(SoundID id) const 
        { 
            if(!id.IsValid())
                return nullptr;

            return &mChunks.at(static_cast<size_t>(id.index));  
        }

    };
}
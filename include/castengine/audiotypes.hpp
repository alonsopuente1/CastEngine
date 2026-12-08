#pragma once

#include <vector>
#include <string>
#include <cstdint>

namespace CastEngine
{
    enum class SoundGroup : int
    {
        Player = 1,
        World = 2
    };

    struct SoundID 
    { 
        int32_t index = -1;

        SoundID() = default;
        explicit SoundID(int i) : index(i) {}

        inline bool IsValid() const { return index >= 0; }
    };

    struct SoundDesc
    {
        std::vector<std::string> variants;
        SoundGroup group = SoundGroup::World;
        float volume = 1.f;
        float maxDistance = 20.f;
    };
}
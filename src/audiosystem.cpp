#include "castengine/audiosystem.hpp"

#include <SDL2/SDL_mixer.h>

#include "castengine/logger.hpp"
#include "soundbank.hpp"

namespace CastEngine
{
    AudioSystem::AudioSystem() = default;
    AudioSystem::~AudioSystem() { Shutdown(); }

    bool AudioSystem::Init()
    {
        if(mSoundBank)
        {
            LogMsg(WARN, "trying to initialise AudioSystem after already initialised");
            return false;
        }

        int flags = MIX_INIT_OGG;
        if((Mix_Init(flags) & flags) != flags)
        {
            LogMsgf(ERROR, "failed to initialise AudioSystem. MIX_ERROR: %s", Mix_GetError());
            return false;
        }

        if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024) < 0)
        {
            LogMsgf(ERROR, "failed to open audio device. MIX_ERROR: %s", Mix_GetError());
            Mix_Quit();
            return false;
        }

        int numChannels = 32;
        if(Mix_AllocateChannels(numChannels) != numChannels)
        {
            LogMsgf(ERROR, "failed to allocate channels. MIX_ERROR: %s", Mix_GetError());
            Mix_CloseAudio();
            Mix_Quit();
            return false;
        }

        int reservedChannels = 8;
        if(Mix_ReserveChannels(reservedChannels) != reservedChannels)
        {
            LogMsgf(ERROR, "failed to reserve channels. MIX_ERROR: %s", Mix_GetError());
            Mix_CloseAudio();
            Mix_Quit();
            return false;
        }

        if(Mix_GroupChannels(0, 7, static_cast<int>(SoundGroup::Player)) < 0)
        {
            LogMsgf(ERROR, "failed to group channels. MIX_ERROR: %s", Mix_GetError());
            Mix_CloseAudio();
            Mix_Quit();
            return false;
        }

        if(Mix_GroupChannels(8, 31, static_cast<int>(SoundGroup::World)) < 0)
        {
            LogMsgf(ERROR, "failed to group channels. MIX_ERROR: %s", Mix_GetError());
            Mix_CloseAudio();
            Mix_Quit();
            return false;
        }

        mSoundBank = std::make_unique<SoundBank>();

        return true;
    }

    bool AudioSystem::Shutdown()
    {
        if(!mSoundBank)
            return true;

        Mix_HaltChannel(-1);
        Mix_HaltMusic();
        mSoundBank.reset();
        Mix_CloseAudio();
        Mix_Quit();
        return true;
    }

    SoundID AudioSystem::LoadSound(const std::string& name, const SoundDesc& desc)
    {
        if(!mSoundBank)
        {
            LogMsg(WARN, "attempting load sound without initialising AudioSystem");
            return SoundID(-1);
        }

        SoundEntry entry;
        SoundID invalidID(-1);

        entry.group = desc.group;
        entry.name = name;
        entry.maxDistance = desc.maxDistance;
        entry.volume = desc.volume;
        
        entry.variants.reserve(desc.variants.size());

        for(const auto& path : desc.variants)
        {
            entry.variants.push_back(ChunkPtr(Mix_LoadWAV(path.c_str()), &Mix_FreeChunk));
            if(entry.variants.back().get() == nullptr)
            {
                LogMsgf(ERROR, "failed to load variant at path '%s'. MIX_ERROR: %s", path.c_str(), Mix_GetError());
                entry.variants.erase(entry.variants.end());
            }
        }

        if(entry.variants.size() == 0)
        {
            LogMsgf(ERROR, "failed to load sound '%s'", name.c_str());
            return invalidID;
        }

        return mSoundBank->PushEntry(std::move(entry));
    }

    void AudioSystem::Update()
    {
        if(mRequests.size() == 0 || !mSoundBank)
            return;

        const SoundID& id = mRequests.front();
        const SoundEntry* entry = mSoundBank->GetEntry(id);
        if(!entry)
            return;

        int availableChannel = Mix_GroupAvailable(static_cast<int>(entry->group));
        if(availableChannel < 0)
            availableChannel = Mix_GroupOldest(static_cast<int>(entry->group));

        Mix_Chunk* chunk = entry->PickRandom();

        Mix_PlayChannel(availableChannel, chunk, 0);
        mRequests.pop();
    }
}
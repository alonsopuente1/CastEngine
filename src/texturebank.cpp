#include "castengine/texturebank.hpp"

#include "castengine/logger.hpp"

namespace CastEngine
{

    ITexture* TextureBank::operator[] (int i )
    {
        try
        {
            return mTextures.at(i).get();
        }
        catch(const std::exception& e)
        {
            LogMsgf(ERROR, "attempted to access texture outside of bounds. EXCEPTION: %s", e.what());
            return nullptr;
        }
        
    }

    ITexture* TextureBank::operator[](const std::string &str)
    {
        if(str.empty())
            return nullptr;

        for(const auto& tex : mTextures)
            if (tex->GetTextureName() == str)
                return tex.get();

        return nullptr;
    }

    void TextureBank::FreeAll()
    {
        mTextures.clear();
    }

    void TextureBank::RemoveByName(const std::string &pName)
    {
        for(size_t i = 0; i < mTextures.size(); i++)
        {
            if(mTextures[i]->GetTextureName() == pName)
            {
                mTextures.erase(mTextures.begin() + i);
                return;
            }
        }
    }

    void TextureBank::RemoveByTex(const ITexture &pTex)
    {
        for(size_t i = 0; i < mTextures.size(); i++)
        {
            if(mTextures[i].get() == &pTex)
            {
                mTextures.erase(mTextures.begin() + i);
                return;
            }
        }
    }
    
    ITexture* TextureBank::PushTexture(std::unique_ptr<ITexture> tex)
    {
        if(!tex || !tex->IsInitialised())
        {
            LogMsg(WARN, "attempting to push empty texture to texbank");
            return nullptr;
        }

        mTextures.emplace_back(std::move(tex));
        return mTextures.back().get();
    }
};
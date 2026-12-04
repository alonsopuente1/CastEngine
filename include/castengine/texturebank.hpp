#pragma once

#include "castengine/render_texture.hpp"

#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

namespace CastEngine
{
    class TextureBank
    {

    public:

        ITexture* operator[] (int i);
        ITexture* operator[](const std::string& str);
        
        void FreeAll();
        void RemoveByName(const std::string& pName);
        void RemoveByTex(const ITexture& pTex);

        /// @brief size of the internal vector of Texture's
        /// @return size of vector
        inline size_t BankSize() const { return mTextures.size(); };

        ITexture* PushTexture(std::unique_ptr<ITexture> tex);

        template<typename T,
         typename = std::enable_if_t<std::is_base_of_v<ITexture, std::decay_t<T>>>>
    ITexture* PushTexture(T&& tex)
    {
        return PushTexture(std::unique_ptr<ITexture>(
            std::make_unique<std::decay_t<T>>(std::forward<T>(tex))));
    }

    private:

        std::vector<std::unique_ptr<ITexture>> mTextures;

    };
};
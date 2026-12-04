#pragma once

#include "castengine/entity.hpp"

namespace CastEngine
{
    class ITexture;
    class SpriteEntity : public Entity
    {

    private:

        ITexture* mTex = nullptr;

    public:

        using Entity::Entity;

        void Draw(RenderingContext& render) override;

        inline void SetTexture(ITexture* tex) { mTex = tex; }
        inline ITexture* GetTexture() { return mTex; }
    };
}
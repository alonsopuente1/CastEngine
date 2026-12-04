#pragma once

#include "castengine/entity.hpp"

namespace CastEngine
{
    class ITexture;
    class SpriteEntity : public Entity
    {

    private:

        ITexture* mTex = nullptr;
        float mScale = 1.f;

    public:

        using Entity::Entity;

        void Draw(RenderingContext& render) override;

        inline void SetTexture(ITexture* tex) { mTex = tex; }
        inline ITexture* GetTexture() { return mTex; }

        inline void SetScale(float scale) { mScale = scale; }
        inline float GetScale() const { return mScale; }
    };
}
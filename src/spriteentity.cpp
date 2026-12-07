#include "castengine/spriteentity.hpp"

#include "castengine/renderingcontext.hpp"

namespace CastEngine
{
    void SpriteEntity::Draw(RenderingContext& render) 
    {
        if(mTex)
            render.RenderSprite(mTex, mPos, mScale);
    }
}
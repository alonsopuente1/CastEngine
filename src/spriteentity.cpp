#include "castengine/spriteentity.hpp"

#include "castengine/rendering_context.hpp"

namespace CastEngine
{
    void SpriteEntity::Draw(RenderingContext& render) 
    {
        if(mTex)
            render.RenderSprite(mTex, mPos, mScale);
    }
}
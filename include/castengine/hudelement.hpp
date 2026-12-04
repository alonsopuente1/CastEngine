#pragma once

#include <SDL2/SDL_ttf.h>
#include <string>

namespace CastEngine
{

    class ITexture;
    class RenderingContext;
    class HUDElement
    {

    private:

        RenderingContext& mParentRender;
        std::string mLastValue = "";
        ITexture* mTexture = nullptr;
        TTF_Font* mFont = nullptr;

    public:
        HUDElement(RenderingContext& rend) : mParentRender(rend) {}
        ~HUDElement() { Destroy(); }

        void Init(TTF_Font* font);
        void Update(const std::string& newValue);
        void Draw(SDL_Rect dst);

        void Destroy();
    };

}
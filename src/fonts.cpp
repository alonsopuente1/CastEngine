#include "castengine/fonts.hpp"

#include "castengine/logger.hpp"
#include "castengine/rendering_context.hpp"

std::string fontPaths[64] = { "res/fonts/runescape.ttf" };


namespace CastEngine
{
    std::vector<TTF_Font*> fonts;

    bool InitFonts()
    {
        if(TTF_Init() < 0)
        {
            LogMsgf(ERROR, "failed to initialise SDL_ttf. TTF_ERROR: %s\n", TTF_GetError());
            return false;
        }

        return true;
    }

    bool LoadFont(const std::string &filePath, int fontSize)
    {
        fonts.push_back(TTF_OpenFont(filePath.c_str(), fontSize));
        if(fonts[fonts.size() - 1] == NULL)
        {
            LogMsgf(ERROR, "failed to load font from path '%s'. TTF_ERROR: %s\n", filePath.c_str(), TTF_GetError());
            fonts.pop_back();
            return false;
        }
        return true;
    }

    ITexture* CreateText(RenderingContext& context, SDL_Color colour, TTF_Font *font, const std::string &text)
    {
        SDL_Surface* surface = TTF_RenderText_Solid(font, text.c_str(), colour);
        if(!surface)
        {
            LogMsgf(ERROR, "failed to create surface for text '%s'. TTF_ERROR: %s\n", text.c_str(), TTF_GetError());
            return nullptr;
        }

        SDL_Surface* rgbaSurface = SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_RGBA32, 0);
        SDL_FreeSurface(surface);
        if(!rgbaSurface)
        {
            LogMsgf(ERROR, "failed to convert text surface '%s'. SDL_ERROR: %s\n", text.c_str(), SDL_GetError());
            return nullptr;
        }

        ITexture* texture = context.CreateTextureRGBA(
            "text", rgbaSurface->w, rgbaSurface->h,
            static_cast<const uint8_t*>(rgbaSurface->pixels), rgbaSurface->pitch);
        SDL_FreeSurface(rgbaSurface);
        if(!texture)
            LogMsgf(ERROR, "failed to create texture for text '%s'. SDL_ERROR: %s\n", text.c_str(), SDL_GetError());
        return texture;
    }

    void CleanupFonts()
    {
        for(int i = 0; i < static_cast<int>(fonts.size()); i++)
            TTF_CloseFont(fonts[i]);

        TTF_Quit();
    }
};

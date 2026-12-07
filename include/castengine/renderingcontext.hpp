#pragma once

#include "castengine/texturebank.hpp"
#include "castengine/vec2d.hpp"
#include "castengine/vec3d.hpp"

#include <SDL2/SDL.h>

#include <stdint.h>
#include <string>
#include <vector>

namespace CastEngine
{
    class Camera;
    class Map;
    class Window;

    class RenderingContext
    {
    public:
        virtual ~RenderingContext() = default;

        TextureBank texBank;

        virtual ITexture* LoadTexture(const std::string& filePath) = 0;
        virtual ITexture* CreateBlankTexture(const std::string& name, int width, int height) = 0;
        virtual ITexture* CreateTextureRGBA(const std::string& name, int width, int height,
                                            const uint8_t* pixels, int pitch) = 0;

        virtual void ResetDepthBuffer() = 0;
        virtual void SetCamera(const Camera& cam) = 0;
        virtual void SetCamera(const Camera* cam) = 0;
        virtual bool RenderTexture(const ITexture& tex, SDL_Rect src, SDL_Rect dst) = 0;
        virtual bool RenderCircle(SDL_Point centre, float radius, SDL_Color colour) = 0;
        virtual bool RenderFillCircle(SDL_Point centre, float radius, SDL_Color colour) = 0;
        virtual void RenderSprite(ITexture* tex, vec3d target, float texScale = 1.f,
                                  float transformY = 0.f) = 0;
        virtual void RenderCameraView(const Map& map) = 0;
        virtual void RenderSolidCeilingFloor(SDL_Color topColour, SDL_Color bottomColour) = 0;
        virtual void RenderTexturedCeilingFloor() = 0;
        virtual void RenderTexturedFloor(const ITexture& floorTex, const vec3d& floorPos,
                                         const vec2d& floorStep) = 0;
        virtual bool RenderFilledRect(const SDL_Rect& rect, SDL_Color colour) = 0;
        virtual void ApplyLighting() = 0;
        virtual void ClearScreen(const SDL_Color& colour) = 0;
        virtual void Present() = 0;
        virtual void Destroy() = 0;
    };
}

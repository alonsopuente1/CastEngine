#pragma once

#include "castengine/rendering_context.hpp"
#include "castengine/vec2d.hpp"

#include <vector>

namespace CastEngine
{
  
    class Window;
    class Map;
    class Camera;
    class Texture;

    /// @brief a renderer for rendering player views, entities and more
    /// should be created alongside a Window object
    class SDLRenderingContext : public RenderingContext
    {

    private:
        
        Window& mWindow;

        const Camera* mCurrentCamera = nullptr;
        Texture* mCeilingFloorTex = nullptr;

        bool RecreateCeilingFloorTex();
    
    public:
        
        SDLRenderingContext(Window& window);
        ~SDLRenderingContext() override;
        
        std::vector<float> depthBuffer;
        
        void ResetDepthBuffer() override;
        inline void SetCamera(const Camera& cam) override { mCurrentCamera = &cam; }
        inline void SetCamera(const Camera* cam) override { mCurrentCamera = cam; }

        inline Window& GetWindow() { return mWindow; }

        bool operator==(const SDLRenderingContext& other);
        bool operator!=(const SDLRenderingContext& other);

        ITexture* LoadTexture(const std::string& filePath) override;
        ITexture* CreateBlankTexture(const std::string& name, int width, int height) override;
        ITexture* CreateTextureRGBA(const std::string& name, int width, int height,
                                    const uint8_t* pixels, int pitch) override;
        bool RenderTexture(const ITexture& tex, SDL_Rect src, SDL_Rect dst) override;

        /// @brief renders a circle to the screen
        bool RenderCircle(SDL_Point centre, float radius, SDL_Color pColour) override;
        /// @brief renders a filled circles to the screen
        bool RenderFillCircle(SDL_Point centre, float radius, SDL_Color pColour) override;

        /// @brief renders a sprite from the perspective of the currently set camera
        /// @warning SetCamera MUST be called before using this function, otherwise 
        /// program will seg fault.
        void RenderSprite(ITexture* tex, vec2d target, float texScale = 1.f, float transformY = 0.f) override;

        /// @brief renders the given map from the perspective of the camera
        /// @param map map to render
        /// @warning SetCamera MUST be called before using this function, otherwise 
        /// program will seg fault.
        void RenderCameraView(const Map& map) override;

        void RenderSolidCeilingFloor(SDL_Color topColour, SDL_Color bottomColour) override;

        void RenderTexturedCeilingFloor() override;
        /// @brief renders the lower half of the view using a CPU-backed floor texture
        /// @param floorPos camera position in world coordinates
        /// @param floorStep horizontal world-coordinate step per screen pixel at unit row distance
        void RenderTexturedFloor(const ITexture& floorTex, const vec2d& floorPos, const vec2d& floorStep) override;

        bool RenderFilledRect(const SDL_Rect& rect, SDL_Color colour) override;
        void ApplyLighting() override;
        void ClearScreen(const SDL_Color& colour) override;
        void Present() override;

        void Destroy() override;

    };

    using Renderer = SDLRenderingContext;

};
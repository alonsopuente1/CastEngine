#pragma once

#include "castengine/rendering_context.hpp"

#include <SDL2/SDL_video.h>

#include <array>
#include <vector>

namespace CastEngine
{
    class Camera;
    class Map;
    class Window;

    class OpenGL3RenderingContext : public RenderingContext
    {
    public:
        explicit OpenGL3RenderingContext(Window& window);
        ~OpenGL3RenderingContext() override;

        OpenGL3RenderingContext(const OpenGL3RenderingContext&) = delete;
        OpenGL3RenderingContext& operator=(const OpenGL3RenderingContext&) = delete;

        void ResetDepthBuffer() override;
        void SetCamera(const Camera& cam) override;
        void SetCamera(const Camera* cam) override;

        ITexture* LoadTexture(const std::string& filePath) override;
        ITexture* CreateBlankTexture(const std::string& name, int width, int height) override;
        ITexture* CreateTextureRGBA(const std::string& name, int width, int height,
                                    const uint8_t* pixels, int pitch) override;

        bool RenderTexture(const ITexture& tex, SDL_Rect src, SDL_Rect dst) override;
        bool RenderCircle(SDL_Point centre, float radius, SDL_Color colour) override;
        bool RenderFillCircle(SDL_Point centre, float radius, SDL_Color colour) override;
        void RenderSprite(ITexture* tex, vec2d target, float texScale = 1.f,
                          float transformY = 0.f) override;
        void RenderCameraView(const Map& map) override;
        void RenderSolidCeilingFloor(SDL_Color topColour, SDL_Color bottomColour) override;
        void RenderTexturedCeilingFloor() override;
        void RenderTexturedFloor(const ITexture& floorTex, const vec2d& floorPos,
                                 const vec2d& floorStep) override;
        bool RenderFilledRect(const SDL_Rect& rect, SDL_Color colour) override;
        void ApplyLighting() override;
        void ClearScreen(const SDL_Color& colour) override;
        void Present() override;
        void Destroy() override;

        Window& GetWindow();

    private:
        struct Vertex
        {
            float x;
            float y;
            float u;
            float v;
            float r;
            float g;
            float b;
            float a;
            float worldX = 0.f;
            float worldY = 0.f;
            float worldZ = 0.f;
        };

        Window& mWindow;
        SDL_GLContext mGLContext = nullptr;
        const Camera* mCurrentCamera = nullptr;
        unsigned int mShaderProgram = 0;
        unsigned int mVertexArray = 0;
        unsigned int mVertexBuffer = 0;
        int mViewportUniform = -1;
        int mTextureUniform = -1;
        int mUseTextureUniform = -1;
        int mViewProjectionUniform = -1;
        int mUseWorldProjectionUniform = -1;
        std::vector<float> mDepthBuffer;

        bool CreatePipeline();
        bool DrawVertices(const std::vector<Vertex>& vertices, unsigned int mode,
                          unsigned int texture = 0, bool useWorldProjection = false,
                          const std::array<float, 16>* viewProjection = nullptr);
        bool DrawRectangle(const SDL_Rect& rect, SDL_Color colour);
        bool DrawTexture(const OpenGL3RenderingContext::Vertex* vertices, unsigned int texture);
    };
}

#include "castengine/sdl/sdlrenderer.hpp"

#include "castengine/window.hpp"
#include "castengine/map.hpp"
#include "castengine/camera.hpp"
#include "castengine/entitymanager.hpp"
#include "castengine/logger.hpp"
#include "castengine/entity.hpp"
#include "castengine/sdl/sdlrenderer.hpp"
#include "castengine/sdl/sdltexture.hpp"

#include <cfloat>
#include <limits>
#include "castengine/sdl/sdlrenderer.hpp"

void CastEngine::SDLRenderingContext::ResetDepthBuffer()
{
    depthBuffer.resize(mWindow.GetWidth());
    for(float& f : depthBuffer)
    {
        f = FLT_MAX;
    }
}

CastEngine::SDLRenderingContext::SDLRenderingContext(Window &window) : mWindow(window) 
{
    if(!mWindow.IsInitialised() || !mWindow.GetRenderer())
    {
        LogMsg(ERROR, "passed uninitialised window to Renderer constructor\n");
        exit(-1);
    }
    ResetDepthBuffer();
}

CastEngine::SDLRenderingContext::~SDLRenderingContext()
{
    Destroy();
}

bool CastEngine::SDLRenderingContext::operator==(const SDLRenderingContext &other)
{
    return mWindow == other.mWindow;
}

bool CastEngine::SDLRenderingContext::operator!=(const SDLRenderingContext &other)
{
    return !(*this == other);
}

CastEngine::ITexture* CastEngine::SDLRenderingContext::LoadTexture(const std::string& filePath)
{
    Texture texture(mWindow, filePath);
    if(!texture.IsInitialised())
        return nullptr;
    return texBank.PushTexture(std::move(texture));
}

CastEngine::ITexture* CastEngine::SDLRenderingContext::CreateBlankTexture(
    const std::string& name, int width, int height)
{
    Texture texture(mWindow);
    if(!texture.CreateBlankTexture(name, width, height))
        return nullptr;
    return texBank.PushTexture(std::move(texture));
}

CastEngine::ITexture* CastEngine::SDLRenderingContext::CreateTextureRGBA(
    const std::string& name, int width, int height, const uint8_t* pixels, int pitch)
{
    if(!pixels || width <= 0 || height <= 0
        || width > std::numeric_limits<int>::max() / 4 || pitch < width * 4)
    {
        LogMsg(ERROR, "invalid pixel data passed to CreateTextureRGBA");
        return nullptr;
    }

    SDL_Texture* sdlTexture = SDL_CreateTexture(
        mWindow.GetRenderer(), SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, width, height);
    if(!sdlTexture)
    {
        LogMsgf(ERROR, "failed to create SDL texture. SDL_ERROR: %s", SDL_GetError());
        return nullptr;
    }

    if(SDL_UpdateTexture(sdlTexture, nullptr, pixels, pitch) < 0)
    {
        LogMsgf(ERROR, "failed to upload initial SDL texture pixels. SDL_ERROR: %s", SDL_GetError());
        SDL_DestroyTexture(sdlTexture);
        return nullptr;
    }

    Texture texture(mWindow, sdlTexture);
    texture.SetTextureName(name);
    return texBank.PushTexture(std::move(texture));
}

bool CastEngine::SDLRenderingContext::RenderTexture(const ITexture &tex, SDL_Rect src, SDL_Rect dst)
{
    const auto* sdlTexture = dynamic_cast<const Texture*>(&tex);
    if(!sdlTexture)
    {
        LogMsg(ERROR, "texture was created by a different rendering backend");
        return false;
    }

    if(SDL_RenderCopy(mWindow.GetRenderer(), sdlTexture->GetTexture(), &src, &dst) < 0)
    {
        LogMsgf(ERROR, "failed to render texture. SDL_ERROR: %s", SDL_GetError());
        return false;
    }    
    return true;
}

bool CastEngine::SDLRenderingContext::RenderCircle(SDL_Point centre, float radius, SDL_Color pColour)
{
    SDL_SetRenderDrawColor(mWindow.GetRenderer(), pColour.r, pColour.g, pColour.b, pColour.a);

    // form vertices for the circle
    
    const int numPoints = 20;
    const float angle = (M_PI * 2) / numPoints;

    for(int i = 0; i < numPoints; i++)
    {
        int x1 = cosf(angle * i) * radius + centre.x; 
        int y1 = sinf(angle * i) * radius + centre.y;

        int x2 = cosf(angle * (i + 1)) * radius + centre.x;
        int y2 = sinf(angle * (i + 1)) * radius + centre.y;

        if(SDL_RenderDrawLine(mWindow.GetRenderer(), x1, y1, x2, y2) < 0)
        {
            LogMsgf(ERROR, "failed to render line for cirlce. SDL_ERROR: %s", SDL_GetError());
            return false;
        }
    }

    return true;
}

bool CastEngine::SDLRenderingContext::RenderFillCircle(SDL_Point centre, float radius, SDL_Color pColour)
{
    // number of triangles to use for the circle
    // more triangles = better definition of circle
    const int numTriangles = 20;

    const int numVertices = numTriangles * 3;

    std::vector<SDL_Vertex> vertices;
    vertices.resize(static_cast<size_t>(numVertices));
    
    float triangleAngle = (M_PI * 2) / static_cast<float>(numTriangles);
    
    for(int i = 0; i < numVertices; i+= 3)
    {
        int j = i / 3;

        SDL_Vertex* centreVertex = &vertices[i];
        SDL_Vertex* currentVertex = &vertices[i + 1];
        SDL_Vertex* finalVertex = &vertices[i + 2];

        centreVertex->color = pColour;
        currentVertex->color = pColour;
        finalVertex->color = pColour;

        centreVertex->position.x = centre.x;
        centreVertex->position.y = centre.y; 

        currentVertex->position.x = cosf(triangleAngle * j) * radius + centre.x;
        currentVertex->position.y = sinf(triangleAngle * j) * radius + centre.y;

        finalVertex->position.x = cosf(triangleAngle * (j + 1)) * radius + centre.x;
        finalVertex->position.y = sinf(triangleAngle * (j + 1)) * radius + centre.y;
    }

    if(SDL_RenderGeometry(mWindow.GetRenderer(), NULL, vertices.data(), numVertices, NULL, 0) < 0)
    {
        LogMsg(ERROR, "failed to render circle, operation unsupported");
        return false;
    }

    return true;
}

void CastEngine::SDLRenderingContext::RenderSprite(ITexture* tex, vec3d target, float texScale, float transformY)
{
    if(!tex || !mCurrentCamera || texScale <= 0.f)
        return;

    auto* sdlTexture = dynamic_cast<Texture*>(tex);
    if(!sdlTexture)
    {
        LogMsg(ERROR, "sprite texture was created by a different rendering backend");
        return;
    }

    const vec3d cameraPosition = mCurrentCamera->GetPos();
    vec2d camToTarget(target.x - cameraPosition.x, target.z - cameraPosition.z);
    vec2d dir = mCurrentCamera->GetDir().Normalised();
    vec2d plane = dir.GetPerpendicular();
    
    plane.SetMagnitude(tanf(mCurrentCamera->GetFOV() / 2.0f));
    
    float invDet = 1.0f / (plane.x * dir.y - dir.x * plane.y);

    vec2d transform = {
        invDet * (dir.y * camToTarget.x - dir.x * camToTarget.y),
        invDet * (-plane.y * camToTarget.x + plane.x * camToTarget.y)
    };
    
    int moveScreen = static_cast<int>(transformY / transform.y);

    int spriteScreenX = static_cast<int>((mWindow.GetWidth() / 2.f) * (1.f + transform.x / transform.y));

    if(transform.y <= 0.0f)
        return;

    int spriteHeight = abs(static_cast<int>(mWindow.GetHeight() / transform.y)) * texScale;
    int spriteWidth = (sdlTexture->GetWidth() / sdlTexture->GetHeight()) * spriteHeight * texScale;

    int drawStartX = -spriteWidth / 2.f + spriteScreenX;
    if(drawStartX < 0) drawStartX = 0;
    int drawEndX = spriteWidth / 2.f + spriteScreenX;
    if(drawEndX >= GetWindow().GetWidth()) drawEndX = GetWindow().GetWidth();

    SDL_SetRenderDrawBlendMode(mWindow.GetRenderer(), SDL_BLENDMODE_BLEND);
    for(int i = drawStartX; i < drawEndX; i++)
    {
        int texX = static_cast<int>((i -(-spriteWidth / 2.f + spriteScreenX)) * sdlTexture->GetWidth() / spriteWidth);

        SDL_Rect src = {texX, 0, 1, static_cast<int>(sdlTexture->GetHeight())};
        SDL_Rect dst = {i, -spriteHeight / 2 + mWindow.GetHeight() / 2 + moveScreen, 1, spriteHeight};

        if(transform.y > 0 && i > 0 && i < mWindow.GetWidth() && transform.y < depthBuffer[i])
        {
            depthBuffer[i] = transform.y;
            SDL_RenderCopy(mWindow.GetRenderer(), sdlTexture->GetTexture(), &src, &dst);
        }
    }
    SDL_SetRenderDrawBlendMode(mWindow.GetRenderer(), SDL_BLENDMODE_NONE);

}

void CastEngine::SDLRenderingContext::RenderCameraView(const Map& pMap)
{
    if(!mCurrentCamera)
    {
        LogMsg(ERROR, "RenderCameraView called without a camera set. Call SetCamera() first");
        return;
    }

    vec2d dir = mCurrentCamera->GetDir();

    vec2d plane = dir.GetPerpendicular();
    plane.SetMagnitude(tanf(mCurrentCamera->GetFOV() / 2.0f));

    const CastEngine::ITexture* textures[10] = { 0 };

    const vec3d cameraPosition = mCurrentCamera->GetPos();
    vec2d ppos(cameraPosition.x, cameraPosition.z);

    int numTextures = static_cast<int>(sizeof(textures) / sizeof(textures[0]));
    for(int i = 0; i < numTextures; i++)
    {
        textures[i] = texBank[i];
    }

    for(int x = 0; x < mWindow.GetWidth(); x++)
    {
        float cameraX = (float)x / (float)mWindow.GetWidth() * 2.0f - 1.0f;
        vec2d rayDir = dir + (plane * cameraX);
        
        Map::RayCastDesc desc;
        int mapVal = pMap.WallRayCast(ppos, rayDir, desc);

        if(mapVal < 0)
            continue;

        if(x < static_cast<int>(depthBuffer.size()) && desc.perpWallDist >= depthBuffer[x])
            continue;

        depthBuffer[x] = desc.perpWallDist;

        int lineHeight = static_cast<int>(static_cast<float>(mWindow.GetHeight()) / desc.perpWallDist);

        int drawStart = -lineHeight / 2 + mWindow.GetHeight() / 2;

        int texNum = mapVal - 1;

        if(texNum < 0)
            continue;

        const ITexture* wallTexture = textures[texNum];

        float wallX;

        if(desc.side == Map::RayCastDesc::RAY_HIT_VERTICAL)
            wallX = ppos.y + desc.perpWallDist * rayDir.y;
        else
            wallX = ppos.x + desc.perpWallDist * rayDir.x;


        wallX -= floorf(wallX);

        int texX = static_cast<int>(wallX * static_cast<float>(wallTexture->GetWidth()));
        if(desc.side == Map::RayCastDesc::RAY_HIT_VERTICAL && rayDir.x > 0) texX = static_cast<int>(wallTexture->GetWidth()) - texX - 1;
        if(desc.side == Map::RayCastDesc::RAY_HIT_HORIZONTAL && rayDir.y < 0) texX = static_cast<int>(wallTexture->GetWidth()) - texX - 1;

        SDL_Rect src = {texX, 0, 1, static_cast<int>(wallTexture->GetHeight())};
        SDL_Rect dst = {x, drawStart, 1, lineHeight};

        RenderTexture(*wallTexture, src, dst);
    }
}

void CastEngine::SDLRenderingContext::RenderSolidCeilingFloor(SDL_Color topColour, SDL_Color bottomColour)
{
    SDL_Rect dest = {0, 0, mWindow.GetWidth(), mWindow.GetHeight() / 2};

    SDL_SetRenderDrawColor(mWindow.GetRenderer(), topColour.r, topColour.g, topColour.b, topColour.a);
    SDL_RenderFillRect(mWindow.GetRenderer(), &dest);

    dest.y += mWindow.GetHeight() / 2;
    SDL_SetRenderDrawColor(mWindow.GetRenderer(), bottomColour.r, bottomColour.g, bottomColour.b, bottomColour.a);
    SDL_RenderFillRect(mWindow.GetRenderer(), &dest);

}
bool CastEngine::SDLRenderingContext::RecreateCeilingFloorTex()
{
    if(mCeilingFloorTex && mCeilingFloorTex->IsInitialised())
        texBank.RemoveByTex(*mCeilingFloorTex);
    mCeilingFloorTex = nullptr;

    Texture newTex = Texture(mWindow);
    if(!newTex.CreateBlankTexture("ceilingFloorTex", mWindow.GetWidth(), mWindow.GetHeight(), SDL_TEXTUREACCESS_STREAMING))
    {
        LogMsg(ERROR, "failed to create texture for RenderTexturedCeilingFloor()");
        return false;
    }

    mCeilingFloorTex = dynamic_cast<Texture*>(texBank.PushTexture(std::move(newTex)));
    if(!mCeilingFloorTex)
    {
        LogMsg(ERROR, "failed to add texture for RenderTexturedCeilingFloor() to the texture bank");
        return false;
    }

    if(!mCeilingFloorTex->TextureCPUSnapshot())
    {
        LogMsg(ERROR, "failed to CPU snapshot for RenderTexturedCeilingFloor tex");
        return false;
    }

    return true;
}

void CastEngine::SDLRenderingContext::RenderTexturedCeilingFloor()
{
    if(!mCurrentCamera)
    {
        LogMsg(ERROR, "attempting to render textured ceiling/floor without a camera");
        return;
    }

    if(mWindow.GetWidth() <= 0 || mWindow.GetHeight() <= 0)
        return;

    if((!mCeilingFloorTex || !mCeilingFloorTex->IsInitialised()
        || mCeilingFloorTex->GetWidth() != static_cast<uint32_t>(mWindow.GetWidth())
        || mCeilingFloorTex->GetHeight() != static_cast<uint32_t>(mWindow.GetHeight()))
        && !RecreateCeilingFloorTex())
        return;

    Texture* woodTex = dynamic_cast<Texture*>(texBank["res/textures/env/wood.png"]);
    if(!woodTex || !woodTex->IsInitialised())
    {
        LogMsg(ERROR, "missing or uninitialised wood texture for RenderTexturedCeilingFloor()");
        return;
    }

    if(!woodTex->IsCPUTextureAvailable())
    {
        LogMsg(ERROR, "cpu data for texture needed for render is not available");
        return;
    }

    SDL_PixelFormatEnum format1 = woodTex->GetColour(0, 0).format,
                        format2 = mCeilingFloorTex->GetColour(0, 0).format;
    

    if(format1 != format2) 
    {
        if(!Texture::ConvertPixelFormat(woodTex->GetCPUTexture(), woodTex->GetCPUTexture().mPixelDataFormat, format2, sizeof(uint32_t) * woodTex->GetCPUTexture().mPixelDataWidth, woodTex->GetCPUTexture().mPixelDataWidth, woodTex->GetCPUTexture().mPixelDataHeight))
        {
            LogMsg(ERROR, "failed to convert pixel format of wood texture");
            return;
        }
    }
    
    const int screenTexW = static_cast<int>(mCeilingFloorTex->GetWidth());
    const int screenTexH = static_cast<int>(mCeilingFloorTex->GetHeight());
    const int woodTexW = static_cast<int>(woodTex->GetWidth());
    const int woodTexH = static_cast<int>(woodTex->GetHeight());

    if(woodTexW <= 0 || woodTexH <= 0)
    {
        return;
    }

    const vec2d camDir = mCurrentCamera->GetDir().Normalised();
    vec2d cameraPlane = camDir.GetPerpendicular();
    cameraPlane.SetMagnitude(tanf(mCurrentCamera->GetFOV() / 2.0f));
    const vec2d rayDir0 = camDir - cameraPlane;
    const vec2d rayDir1 = camDir + cameraPlane;
    const vec2d floorStepBase = (rayDir1 - rayDir0) / static_cast<float>(screenTexW);
    const vec3d cameraPosition = mCurrentCamera->GetPos();
    const vec2d cameraPos(cameraPosition.x, cameraPosition.z);

    for(int screenTexY = screenTexH / 2 + 1; screenTexY < screenTexH; screenTexY++)
    {
        const int distMiddle = screenTexY - screenTexH / 2;
        const float rowDistance = (0.5f * screenTexH) / distMiddle;
        const vec2d floorStep = floorStepBase * rowDistance;
        vec2d currentFloorPos = cameraPos + rayDir0 * rowDistance;

        for(int screenTexX = 0; screenTexX < screenTexW; screenTexX++)
        {
            const float tileX = currentFloorPos.x - std::floor(currentFloorPos.x);
            const float tileY = currentFloorPos.y - std::floor(currentFloorPos.y);
            const int tx = static_cast<int>(woodTexW * tileX);
            const int ty = static_cast<int>(woodTexH * tileY);
            currentFloorPos += floorStep;

            const Texture::Colour texColour = woodTex->GetColour(tx, ty);
            if(!mCeilingFloorTex->SetColour(texColour, screenTexX, screenTexY))
                return;
        }
    }

    if(!mCeilingFloorTex->SyncTextureToCPU())
    {
        LogMsg(ERROR, "failed to upload textured ceiling/floor pixels");
        return;
    }

    RenderTexture(*mCeilingFloorTex, {0, 0, screenTexW, screenTexH}, {0, 0, mWindow.GetWidth(), mWindow.GetHeight()});
}

void CastEngine::SDLRenderingContext::RenderTexturedFloor(const ITexture &floorTexture, const vec3d &floorPos, const vec2d &floorStep)
{
    if(!mCurrentCamera)
    {
        LogMsg(ERROR, "attempting to render textured floor without a camera");
        return;
    }

    if(mWindow.GetWidth() <= 0 || mWindow.GetHeight() <= 1)
        return;

    const auto* floorTex = dynamic_cast<const Texture*>(&floorTexture);
    if(!floorTex || !floorTex->IsInitialised() || !floorTex->IsCPUTextureAvailable())
    {
        LogMsg(ERROR, "floor texture is uninitialised or has no CPU pixel data");
        return;
    }

    const Texture::CPUTexture& floorPixels = floorTex->GetCPUTexture();
    const int floorTexW = floorPixels.mPixelDataWidth;
    const int floorTexH = floorPixels.mPixelDataHeight;
    if(floorTexW <= 0 || floorTexH <= 0
        || floorTex->GetWidth() != static_cast<uint32_t>(floorTexW)
        || floorTex->GetHeight() != static_cast<uint32_t>(floorTexH)
        || floorPixels.mPixelData.size() != static_cast<size_t>(floorTexW) * floorTexH)
    {
        LogMsg(ERROR, "floor texture CPU dimensions do not match its SDL texture");
        return;
    }

    if((!mCeilingFloorTex || !mCeilingFloorTex->IsInitialised()
        || mCeilingFloorTex->GetWidth() != static_cast<uint32_t>(mWindow.GetWidth())
        || mCeilingFloorTex->GetHeight() != static_cast<uint32_t>(mWindow.GetHeight()))
        && !RecreateCeilingFloorTex())
        return;

    const int screenTexW = static_cast<int>(mCeilingFloorTex->GetWidth());
    const int screenTexH = static_cast<int>(mCeilingFloorTex->GetHeight());
    const int floorStartY = screenTexH / 2 + 1;
    if(screenTexW <= 0 || floorStartY >= screenTexH)
        return;

    Texture::CPUTexture convertedFloorPixels = floorPixels;
    const SDL_PixelFormatEnum screenFormat = mCeilingFloorTex->GetCPUTexture().mPixelDataFormat;
    if(convertedFloorPixels.mPixelDataFormat != screenFormat
        && !Texture::ConvertPixelFormat(
            convertedFloorPixels,
            convertedFloorPixels.mPixelDataFormat,
            screenFormat,
            floorTexW * static_cast<int>(sizeof(uint32_t)),
            floorTexW,
            floorTexH))
    {
        LogMsg(ERROR, "failed to convert floor texture CPU pixel format");
        return;
    }

    const float fov = mCurrentCamera->GetFOV();
    const vec2d cameraDirection = mCurrentCamera->GetDir().Normalised();
    if(!std::isfinite(fov) || fov <= 0.0f || fov >= static_cast<float>(M_PI)
        || cameraDirection.GetMagnitude() == 0.0f
        || !std::isfinite(floorPos.x) || !std::isfinite(floorPos.y)
        || !std::isfinite(floorPos.z)
        || !std::isfinite(floorStep.x) || !std::isfinite(floorStep.y))
    {
        LogMsg(ERROR, "invalid camera or floor projection parameters");
        return;
    }

    vec2d cameraPlane = cameraDirection.GetPerpendicular();
    cameraPlane.SetMagnitude(tanf(fov / 2.0f));
    const vec2d rayDir0 = cameraDirection - cameraPlane;
    const vec2d floorPlanePosition(floorPos.x, floorPos.z);

    for(int screenY = floorStartY; screenY < screenTexH; screenY++)
    {
        const int distanceFromHorizon = screenY - screenTexH / 2;
        const float rowDistance = (0.5f * screenTexH) / distanceFromHorizon;
        const vec2d rowStep = floorStep * rowDistance;
        vec2d worldPos = floorPlanePosition + rayDir0 * rowDistance;

        for(int screenX = 0; screenX < screenTexW; screenX++)
        {
            const float u = worldPos.x - std::floor(worldPos.x);
            const float v = worldPos.y - std::floor(worldPos.y);
            const int texX = std::min(static_cast<int>(u * floorTexW), floorTexW - 1);
            const int texY = std::min(static_cast<int>(v * floorTexH), floorTexH - 1);
            const size_t texIndex = static_cast<size_t>(texY) * floorTexW + texX;

            Texture::Colour colour;
            colour.val = convertedFloorPixels.mPixelData[texIndex];
            colour.format = convertedFloorPixels.mPixelDataFormat;
            if(!mCeilingFloorTex->SetColour(colour, screenX, screenY))
            {
                LogMsg(ERROR, "failed to write a rendered floor pixel to CPU texture");
                return;
            }

            worldPos += rowStep;
        }
    }

    if(!mCeilingFloorTex->SyncTextureToCPU())
    {
        LogMsg(ERROR, "failed to upload textured floor pixels");
        return;
    }

    const int floorHeight = screenTexH - floorStartY;
    RenderTexture(*mCeilingFloorTex,
                  {0, floorStartY, screenTexW, floorHeight},
                  {0, floorStartY, mWindow.GetWidth(), floorHeight});
}

void CastEngine::SDLRenderingContext::ApplyLighting()
{
    SDL_SetRenderDrawBlendMode(mWindow.GetRenderer(), SDL_BLENDMODE_BLEND);
    for(int x = 0; x < mWindow.GetWidth(); x++)
    {
        float depth = depthBuffer[x];
        float playerView = 4.0f;

        float distRatio = depth / playerView;
        if(distRatio > 1.0f)
            distRatio = 1.0f;

        SDL_SetRenderDrawColor(mWindow.GetRenderer(), 0, 0, 0, static_cast<Uint8>(distRatio * 255));
        SDL_RenderDrawLine(mWindow.GetRenderer(), x, 0, x, mWindow.GetHeight());
    }
    SDL_SetRenderDrawBlendMode(mWindow.GetRenderer(), SDL_BLENDMODE_NONE);
}

bool CastEngine::SDLRenderingContext::RenderFilledRect(const SDL_Rect& rect, SDL_Color colour)
{
    SDL_Renderer* render = mWindow.GetRenderer();
    if(SDL_SetRenderDrawBlendMode(render, colour.a < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE) < 0
        || SDL_SetRenderDrawColor(render, colour.r, colour.g, colour.b, colour.a) < 0
        || SDL_RenderFillRect(render, &rect) < 0)
    {
        LogMsgf(ERROR, "failed to render filled rectangle. SDL_ERROR: %s", SDL_GetError());
        return false;
    }
    return true;
}

void CastEngine::SDLRenderingContext::ClearScreen(const SDL_Color &colour)
{
    SDL_Renderer* render = mWindow.GetRenderer();

    if(SDL_SetRenderDrawColor(render, colour.r, colour.g, colour.b, colour.a) < 0)
    {
        LogMsgf(ERROR, "failed to clear screen. SDL_ERROR: %s", SDL_GetError());
        return;
    }
    
    if(SDL_RenderClear(render) < 0)
        LogMsgf(ERROR, "failed to clear screen. SDL_ERROR: %s", SDL_GetError());

}

void CastEngine::SDLRenderingContext::Present()
{
    SDL_RenderPresent(mWindow.GetRenderer());
}

void CastEngine::SDLRenderingContext::Destroy()
{
    texBank.FreeAll();
    mCeilingFloorTex = nullptr;
    ResetDepthBuffer();
}

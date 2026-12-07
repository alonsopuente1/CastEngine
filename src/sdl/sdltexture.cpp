#include "castengine/sdl/sdltexture.hpp"

#include <SDL2/SDL_image.h>

#include <cstring>
#include <algorithm>
#include <limits>

#include "castengine/logger.hpp"
#include "castengine/window.hpp"
#include "castengine/sdl/sdltexture.hpp"

namespace CastEngine
{

    Texture::Texture(Window& window) : mSDLTex(NULL), mName(""), mWindow(window)
    {}

    Texture::Texture(Window &window, SDL_Texture *sdlTex) : mSDLTex(sdlTex), mName(""), mWindow(window)
    {
    }

    Texture::Texture(Window& window, const std::string& file) : mSDLTex(NULL), mName(""), mWindow(window)
    {
        LoadImage(file);
    }

    Texture::~Texture()
    {
        Destroy();
    }

    Texture::Texture(Texture &&other) noexcept
        : mSDLTexLocked(other.mSDLTexLocked), mSDLTex(other.mSDLTex), mName(std::move(other.mName)),
          mWindow(other.mWindow), mCPUData(std::move(other.mCPUData))
    {
        other.mSDLTexLocked = false;
        other.mSDLTex = nullptr;
    }

    Texture &Texture::operator=(Texture &&tex) noexcept
    {
        if(this == &tex)
            return *this;

        Destroy();

        mSDLTex = tex.mSDLTex;
        mSDLTexLocked = tex.mSDLTexLocked;
        mName = std::move(tex.mName);
        mCPUData = std::move(tex.mCPUData);

        tex.mSDLTex = nullptr;
        tex.mSDLTexLocked = false;
        tex.mCPUData = CPUTexture();

        return *this;
    }

    Texture::Texture(Window& window, const std::string& name, int width, int height) : mSDLTex(NULL), mName(""), mWindow(window)
    {
        CreateBlankTexture(name, width, height);
    }
    
    uint32_t Texture::GetWidth() const
    {
        int width;
        if(SDL_QueryTexture(mSDLTex, NULL, NULL, &width, NULL) < 0)
        {
            LogMsgf(ERROR, "failed to retrieve width of texture (%s)", mName.c_str());
            return 0;
        }
        return width;
    }
    uint32_t Texture::GetHeight() const
    {
        int height;
        if(SDL_QueryTexture(mSDLTex, NULL, NULL, NULL, &height) < 0)
        {
            LogMsgf(ERROR, "failed to retrieve height of texture (%s)", mName.c_str());
            return 0;
        }
        return height;
    }
    
    void Texture::Destroy()
    {
        if(mSDLTexLocked && mSDLTex)
            SDL_UnlockTexture(mSDLTex);
        if(mSDLTex)
            SDL_DestroyTexture(mSDLTex);
        mSDLTex = nullptr;
        mSDLTexLocked = false;
        mName = "";
        mCPUData = CPUTexture();
    }
    
    bool Texture::IsInitialised() const
    {
        return mSDLTex != NULL;
    }

    void Texture::SetTextureName(const std::string& newName)
    {
        mName = newName;
    }

    const std::string &Texture::GetTextureName() const
    {
        return mName;
    }

    SDL_Texture *Texture::GetTexture() const
    {
        if(mSDLTexLocked)
        {
            LogMsg(WARN, "cannot get surface, surface is locked");
            return nullptr;
        }
        return mSDLTex;
    }

    bool Texture::LoadImage(const std::string &filePath)
    {
        if(!mWindow.GetRenderer())
        {
            LogMsg(ERROR, "attempting to load an SDL texture without an SDL renderer");
            return false;
        }

        SDL_Surface* newSurface = IMG_Load(filePath.c_str());
        if(!newSurface)
        {
            LogMsgf(ERROR, "failed to load image file (%s). SDL_ERROR: %s", filePath.c_str(), IMG_GetError());
            return false;
        }

        SDL_Texture* newTex = SDL_CreateTextureFromSurface(mWindow.GetRenderer(), newSurface);
        if(!newTex)
        {
            LogMsgf(ERROR, "failed to create texture from surface (%s). SDL_ERROR: %s", filePath.c_str(), SDL_GetError());
            SDL_FreeSurface(newSurface);
            return false;
        }

        // only destroy after checking texture was able to be created
        if(IsInitialised())
            Destroy();

        mSDLTex = newTex;

        SetTextureName(filePath);
        return true;
    }
    
    bool Texture::CreateBlankTexture(const std::string &pName, int pWidth, int pHeight, SDL_TextureAccess access)
    {
        if(!mWindow.IsInitialised() || !mWindow.GetRenderer())
        {
            LogMsg(ERROR, "attempting to create SDL texture without an SDL renderer");
            return false;
        }

        SDL_Surface* newSurface = SDL_CreateRGBSurfaceWithFormat(0, pWidth, pHeight, 32, SDL_PIXELFORMAT_RGBA8888);
        if(!newSurface)
        {
            LogMsgf(ERROR, "failed to create blank surface. SDL_ERROR: %s", SDL_GetError());
            return false;
        }

        // create new blank texture
        SDL_Texture* newTex = SDL_CreateTexture(mWindow.GetRenderer(), SDL_PIXELFORMAT_RGBA8888, access, pWidth, pHeight);
        if(newTex == NULL)
        {
            LogMsgf(ERROR, "failed to create blank texture. SDL_ERROR: %s", SDL_GetError());
            SDL_FreeSurface(newSurface);
            return false;
        }
        
        // only destroy after checking texture was able to be created
        if(IsInitialised())
            Destroy();

        mSDLTex = newTex;
        SetTextureName(pName);

        return true;
    }

    bool Texture::LockTexture(const SDL_Rect *rect, void **pixels, int *pitch)
    {
        if(!mSDLTex || !pixels || !pitch)
            return false;
        *pixels = nullptr;
        *pitch = 0;
        if(mSDLTexLocked)
        {
            LogMsg(WARN, "cannot lock texture because it is already locked");
            return false;
        }
        if(SDL_LockTexture(mSDLTex, rect, pixels, pitch) < 0)
        {
            LogMsgf(ERROR, "failed to lock texture. SDL_ERROR: %s", SDL_GetError());
            return false;
        }
        mSDLTexLocked = true;
        return true;
    }

    void Texture::UnlockTexture()
    {
        if(!mSDLTex || !mSDLTexLocked)
            return;
        SDL_UnlockTexture(mSDLTex);
        mSDLTexLocked = false;
    }

    Texture::Colour Texture::GetColour(int x, int y) const
    {
        if(mCPUData.mPixelData.empty() || x < 0 || y < 0
            || x >= mCPUData.mPixelDataWidth || y >= mCPUData.mPixelDataHeight)
            return {};

        const size_t index = static_cast<size_t>(x)
            + static_cast<size_t>(y) * static_cast<size_t>(mCPUData.mPixelDataWidth);
        if(index >= mCPUData.mPixelData.size())
            return {};

        Texture::Colour output = {};
        output.val = mCPUData.mPixelData[index];
        output.format = mCPUData.mPixelDataFormat;

        return output;
    }

    bool Texture::SetColour(Colour colour, int x, int y)
    {
        if(mCPUData.mPixelData.empty() || x < 0 || y < 0
            || x >= mCPUData.mPixelDataWidth || y >= mCPUData.mPixelDataHeight)
            return false;

        const size_t index = static_cast<size_t>(x)
            + static_cast<size_t>(y) * static_cast<size_t>(mCPUData.mPixelDataWidth);
        if(index >= mCPUData.mPixelData.size())
            return false;

        if(mCPUData.mPixelDataFormat != colour.format)
        {
            LogMsg(ERROR, "input colour format doesnt match CPU data format");
            return false;
        }
        
        mCPUData.mPixelData[index] = colour.val;

        return true;
    }

    bool Texture::ConvertPixelFormat(CPUTexture& tex, SDL_PixelFormatEnum srcFormat, SDL_PixelFormatEnum dstFormat, int pitch, int width, int height)
    {
        if(width <= 0 || height <= 0
            || width > std::numeric_limits<int>::max() / static_cast<int>(sizeof(uint32_t))
            || static_cast<size_t>(width) > std::numeric_limits<size_t>::max() / static_cast<size_t>(height)
            || pitch != width * static_cast<int>(sizeof(uint32_t))
            || tex.mPixelDataWidth != width || tex.mPixelDataHeight != height
            || tex.mPixelDataFormat != srcFormat
            || SDL_BYTESPERPIXEL(srcFormat) != static_cast<int>(sizeof(uint32_t))
            || SDL_BYTESPERPIXEL(dstFormat) != static_cast<int>(sizeof(uint32_t)))
        {
            return false;
        }

        const size_t pixelCount = static_cast<size_t>(width) * static_cast<size_t>(height);
        if(tex.mPixelData.size() != pixelCount)
            return false;
        if(srcFormat == dstFormat)
            return true;

        std::vector<uint32_t> newPixels(pixelCount);
        if(SDL_ConvertPixels(width, height, srcFormat, tex.mPixelData.data(), pitch,
                             dstFormat, newPixels.data(), pitch) < 0)
        {
            LogMsgf(ERROR, "failed to convert CPU texture pixels. SDL_ERROR: %s", SDL_GetError());
            return false;
        }

        tex.mPixelData = std::move(newPixels);
        tex.mPixelDataFormat = dstFormat;

        return true;
    }

    Window &Texture::GetAttachedWindow() const
    {
        return mWindow;
    }

    void Texture::SetAttachedWindow(Window& pWindow)
    {
        if(IsInitialised())
            LogMsgf(WARN, "setting new attached window without destroying old texture (%s)... destroying texture...", mName.c_str());

        Destroy();

        mWindow = pWindow;
    }

    bool Texture::SyncTextureToCPU()
    {
        if(!mSDLTex || mSDLTexLocked || mCPUData.mPixelData.empty())
        {
            LogMsg(ERROR, "cannot upload CPU pixels from an uninitialised, locked, or empty texture");
            return false;
        }

        Uint32 textureFormat = 0;
        int width = 0;
        int height = 0;
        if(SDL_QueryTexture(mSDLTex, &textureFormat, nullptr, &width, &height) < 0
            || width <= 0 || height <= 0
            || width > std::numeric_limits<int>::max() / static_cast<int>(sizeof(uint32_t))
            || width != mCPUData.mPixelDataWidth || height != mCPUData.mPixelDataHeight
            || mCPUData.mPixelData.size() != static_cast<size_t>(width) * static_cast<size_t>(height)
            || SDL_BYTESPERPIXEL(static_cast<SDL_PixelFormatEnum>(textureFormat)) != static_cast<int>(sizeof(uint32_t))
            || static_cast<SDL_PixelFormatEnum>(textureFormat) != mCPUData.mPixelDataFormat)
        {
            LogMsg(ERROR, "CPU pixel data does not match the SDL texture dimensions or format");
            return false;
        }

        void* pixels = nullptr;
        int pitch = 0;
        if(!LockTexture(nullptr, &pixels, &pitch))
            return false;

        const int rowBytes = width * static_cast<int>(sizeof(uint32_t));
        if(pitch < rowBytes)
        {
            UnlockTexture();
            LogMsg(ERROR, "locked SDL texture pitch is smaller than the CPU pixel row");
            return false;
        }

        uint8_t* destination = static_cast<uint8_t*>(pixels);
        for(int y = 0; y < height; y++)
        {
            const uint8_t* sourceRow = reinterpret_cast<const uint8_t*>(
                mCPUData.mPixelData.data() + static_cast<size_t>(y) * width);
            std::memcpy(destination + static_cast<size_t>(y) * pitch, sourceRow, rowBytes);
        }

        UnlockTexture();
        return true;
    }

    bool Texture::TextureCPUSnapshot()
    {
        if (!mWindow.GetRenderer() || !mSDLTex || mSDLTexLocked)
            return false;

        SDL_Renderer* renderer = mWindow.GetRenderer();

        int width = 0;
        int height = 0;
        Uint32 textureFormat = 0;
        
        if (SDL_QueryTexture(
                mSDLTex, &textureFormat, nullptr, &width, &height) != 0
            || width <= 0 || height <= 0
            || width > std::numeric_limits<int>::max() / static_cast<int>(sizeof(uint32_t))
            || static_cast<size_t>(width) > std::numeric_limits<size_t>::max() / static_cast<size_t>(height))
        {
            return false;
        }

        // Create a temporary GPU texture that we can render into.
        SDL_Texture* readback = SDL_CreateTexture(
            renderer,
            SDL_PIXELFORMAT_RGBA8888,
            SDL_TEXTUREACCESS_TARGET,
            width,
            height
        );

        if (!readback)
            return false;

        // Preserve the current renderer target.
        SDL_Texture* previousTarget = SDL_GetRenderTarget(renderer);

        // Preserve the source texture's rendering settings.
        SDL_BlendMode previousBlend;
        Uint8 previousR, previousG, previousB, previousA;
        bool success = false;
        std::vector<uint32_t> pixelData;
        const bool gotTextureState =
            SDL_GetTextureBlendMode(mSDLTex, &previousBlend) == 0
            && SDL_GetTextureColorMod(mSDLTex, &previousR, &previousG, &previousB) == 0
            && SDL_GetTextureAlphaMod(mSDLTex, &previousA) == 0;
        bool targetChanged = false;

        if(gotTextureState && SDL_SetRenderTarget(renderer, readback) == 0)
        {
            targetChanged = true;
            if(SDL_SetTextureBlendMode(mSDLTex, SDL_BLENDMODE_NONE) == 0
                && SDL_SetTextureColorMod(mSDLTex, 255, 255, 255) == 0
                && SDL_SetTextureAlphaMod(mSDLTex, 255) == 0
                && SDL_RenderCopy(renderer, mSDLTex, nullptr, nullptr) == 0)
            {
                pixelData.resize(static_cast<size_t>(width) * static_cast<size_t>(height));
                const int pitch = width * static_cast<int>(sizeof(uint32_t));
                if(SDL_RenderReadPixels(renderer, nullptr, SDL_PIXELFORMAT_RGBA8888,
                                        pixelData.data(), pitch) == 0)
                {
                    success = true;
                }
                else
                {
                    LogMsgf(ERROR, "failed to read render target pixels. SDL_ERROR: %s", SDL_GetError());
                }
            }
            else
            {
                LogMsgf(ERROR, "failed to render texture for CPU snapshot. SDL_ERROR: %s", SDL_GetError());
            }
        }
        else
        {
            LogMsgf(ERROR, "failed to prepare texture for CPU snapshot. SDL_ERROR: %s", SDL_GetError());
        }

        if(targetChanged && SDL_SetRenderTarget(renderer, previousTarget) < 0)
        {
            LogMsgf(ERROR, "failed to restore renderer target after CPU snapshot. SDL_ERROR: %s", SDL_GetError());
            success = false;
        }
        if(gotTextureState)
        {
            const int blendRestore = SDL_SetTextureBlendMode(mSDLTex, previousBlend);
            const int colorRestore = SDL_SetTextureColorMod(mSDLTex, previousR, previousG, previousB);
            const int alphaRestore = SDL_SetTextureAlphaMod(mSDLTex, previousA);
            if(blendRestore < 0 || colorRestore < 0 || alphaRestore < 0)
            {
                LogMsgf(ERROR, "failed to restore texture state after CPU snapshot. SDL_ERROR: %s", SDL_GetError());
                success = false;
            }
        }
        SDL_DestroyTexture(readback);

        if(success)
        {
            mCPUData.mPixelData = std::move(pixelData);
            mCPUData.mPixelDataFormat = SDL_PIXELFORMAT_RGBA8888;
            mCPUData.mPixelDataWidth = width;
            mCPUData.mPixelDataHeight = height;
        }
        return success;
    }
};

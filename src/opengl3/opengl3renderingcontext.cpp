#define GL_GLEXT_PROTOTYPES
#include <SDL2/SDL_opengl.h>
#include <SDL2/SDL_image.h>

#include "castengine/opengl3/opengl3renderingcontext.hpp"

#include "castengine/camera.hpp"
#include "castengine/logger.hpp"
#include "castengine/map.hpp"
#include "castengine/window.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <limits>
#include <map>
#include <utility>
#include <vector>

namespace
{
    PFNGLCREATESHADERPROC pglCreateShader = nullptr;
    PFNGLSHADERSOURCEPROC pglShaderSource = nullptr;
    PFNGLCOMPILESHADERPROC pglCompileShader = nullptr;
    PFNGLGETSHADERIVPROC pglGetShaderiv = nullptr;
    PFNGLGETSHADERINFOLOGPROC pglGetShaderInfoLog = nullptr;
    PFNGLDELETESHADERPROC pglDeleteShader = nullptr;
    PFNGLCREATEPROGRAMPROC pglCreateProgram = nullptr;
    PFNGLATTACHSHADERPROC pglAttachShader = nullptr;
    PFNGLLINKPROGRAMPROC pglLinkProgram = nullptr;
    PFNGLGETPROGRAMIVPROC pglGetProgramiv = nullptr;
    PFNGLGETPROGRAMINFOLOGPROC pglGetProgramInfoLog = nullptr;
    PFNGLDELETEPROGRAMPROC pglDeleteProgram = nullptr;
    PFNGLGETUNIFORMLOCATIONPROC pglGetUniformLocation = nullptr;
    PFNGLGENVERTEXARRAYSPROC pglGenVertexArrays = nullptr;
    PFNGLGENBUFFERSPROC pglGenBuffers = nullptr;
    PFNGLBINDVERTEXARRAYPROC pglBindVertexArray = nullptr;
    PFNGLBINDBUFFERPROC pglBindBuffer = nullptr;
    PFNGLENABLEVERTEXATTRIBARRAYPROC pglEnableVertexAttribArray = nullptr;
    PFNGLVERTEXATTRIBPOINTERPROC pglVertexAttribPointer = nullptr;
    PFNGLBUFFERDATAPROC pglBufferData = nullptr;
    PFNGLUSEPROGRAMPROC pglUseProgram = nullptr;
    PFNGLUNIFORM2FPROC pglUniform2f = nullptr;
    PFNGLUNIFORM1IPROC pglUniform1i = nullptr;
    PFNGLUNIFORMMATRIX4FVPROC pglUniformMatrix4fv = nullptr;
    PFNGLACTIVETEXTUREPROC pglActiveTexture = nullptr;
    PFNGLDELETEBUFFERSPROC pglDeleteBuffers = nullptr;
    PFNGLDELETEVERTEXARRAYSPROC pglDeleteVertexArrays = nullptr;

#define glCreateShader pglCreateShader
#define glShaderSource pglShaderSource
#define glCompileShader pglCompileShader
#define glGetShaderiv pglGetShaderiv
#define glGetShaderInfoLog pglGetShaderInfoLog
#define glDeleteShader pglDeleteShader
#define glCreateProgram pglCreateProgram
#define glAttachShader pglAttachShader
#define glLinkProgram pglLinkProgram
#define glGetProgramiv pglGetProgramiv
#define glGetProgramInfoLog pglGetProgramInfoLog
#define glDeleteProgram pglDeleteProgram
#define glGetUniformLocation pglGetUniformLocation
#define glGenVertexArrays pglGenVertexArrays
#define glGenBuffers pglGenBuffers
#define glBindVertexArray pglBindVertexArray
#define glBindBuffer pglBindBuffer
#define glEnableVertexAttribArray pglEnableVertexAttribArray
#define glVertexAttribPointer pglVertexAttribPointer
#define glBufferData pglBufferData
#define glUseProgram pglUseProgram
#define glUniform2f pglUniform2f
#define glUniform1i pglUniform1i
#define glUniformMatrix4fv pglUniformMatrix4fv
#define glActiveTexture pglActiveTexture
#define glDeleteBuffers pglDeleteBuffers
#define glDeleteVertexArrays pglDeleteVertexArrays

    bool LoadOpenGLFunctions()
    {
#define LOAD_GL_FUNCTION(pointer, type, name) \
        pointer = reinterpret_cast<type>(SDL_GL_GetProcAddress(name)); \
        if(!pointer) \
        { \
            LogMsgf(ERROR, "failed to load OpenGL function %s", name); \
            return false; \
        }
        LOAD_GL_FUNCTION(pglCreateShader, PFNGLCREATESHADERPROC, "glCreateShader")
        LOAD_GL_FUNCTION(pglShaderSource, PFNGLSHADERSOURCEPROC, "glShaderSource")
        LOAD_GL_FUNCTION(pglCompileShader, PFNGLCOMPILESHADERPROC, "glCompileShader")
        LOAD_GL_FUNCTION(pglGetShaderiv, PFNGLGETSHADERIVPROC, "glGetShaderiv")
        LOAD_GL_FUNCTION(pglGetShaderInfoLog, PFNGLGETSHADERINFOLOGPROC, "glGetShaderInfoLog")
        LOAD_GL_FUNCTION(pglDeleteShader, PFNGLDELETESHADERPROC, "glDeleteShader")
        LOAD_GL_FUNCTION(pglCreateProgram, PFNGLCREATEPROGRAMPROC, "glCreateProgram")
        LOAD_GL_FUNCTION(pglAttachShader, PFNGLATTACHSHADERPROC, "glAttachShader")
        LOAD_GL_FUNCTION(pglLinkProgram, PFNGLLINKPROGRAMPROC, "glLinkProgram")
        LOAD_GL_FUNCTION(pglGetProgramiv, PFNGLGETPROGRAMIVPROC, "glGetProgramiv")
        LOAD_GL_FUNCTION(pglGetProgramInfoLog, PFNGLGETPROGRAMINFOLOGPROC, "glGetProgramInfoLog")
        LOAD_GL_FUNCTION(pglDeleteProgram, PFNGLDELETEPROGRAMPROC, "glDeleteProgram")
        LOAD_GL_FUNCTION(pglGetUniformLocation, PFNGLGETUNIFORMLOCATIONPROC, "glGetUniformLocation")
        LOAD_GL_FUNCTION(pglGenVertexArrays, PFNGLGENVERTEXARRAYSPROC, "glGenVertexArrays")
        LOAD_GL_FUNCTION(pglGenBuffers, PFNGLGENBUFFERSPROC, "glGenBuffers")
        LOAD_GL_FUNCTION(pglBindVertexArray, PFNGLBINDVERTEXARRAYPROC, "glBindVertexArray")
        LOAD_GL_FUNCTION(pglBindBuffer, PFNGLBINDBUFFERPROC, "glBindBuffer")
        LOAD_GL_FUNCTION(pglEnableVertexAttribArray, PFNGLENABLEVERTEXATTRIBARRAYPROC,
                         "glEnableVertexAttribArray")
        LOAD_GL_FUNCTION(pglVertexAttribPointer, PFNGLVERTEXATTRIBPOINTERPROC,
                         "glVertexAttribPointer")
        LOAD_GL_FUNCTION(pglBufferData, PFNGLBUFFERDATAPROC, "glBufferData")
        LOAD_GL_FUNCTION(pglUseProgram, PFNGLUSEPROGRAMPROC, "glUseProgram")
        LOAD_GL_FUNCTION(pglUniform2f, PFNGLUNIFORM2FPROC, "glUniform2f")
        LOAD_GL_FUNCTION(pglUniform1i, PFNGLUNIFORM1IPROC, "glUniform1i")
        LOAD_GL_FUNCTION(pglUniformMatrix4fv, PFNGLUNIFORMMATRIX4FVPROC, "glUniformMatrix4fv")
        LOAD_GL_FUNCTION(pglActiveTexture, PFNGLACTIVETEXTUREPROC, "glActiveTexture")
        LOAD_GL_FUNCTION(pglDeleteBuffers, PFNGLDELETEBUFFERSPROC, "glDeleteBuffers")
        LOAD_GL_FUNCTION(pglDeleteVertexArrays, PFNGLDELETEVERTEXARRAYSPROC, "glDeleteVertexArrays")
#undef LOAD_GL_FUNCTION
        return true;
    }

    class OpenGLTexture final : public CastEngine::ITexture
    {
    public:
        OpenGLTexture() = default;
        OpenGLTexture(const OpenGLTexture&) = delete;
        OpenGLTexture& operator=(const OpenGLTexture&) = delete;

        OpenGLTexture(OpenGLTexture&& other) noexcept
            : mTexture(other.mTexture), mWidth(other.mWidth), mHeight(other.mHeight),
              mName(std::move(other.mName))
        {
            other.mTexture = 0;
            other.mWidth = 0;
            other.mHeight = 0;
        }

        OpenGLTexture& operator=(OpenGLTexture&& other) noexcept
        {
            if(this == &other)
                return *this;
            Destroy();
            mTexture = other.mTexture;
            mWidth = other.mWidth;
            mHeight = other.mHeight;
            mName = std::move(other.mName);
            other.mTexture = 0;
            other.mWidth = 0;
            other.mHeight = 0;
            return *this;
        }

        ~OpenGLTexture() override
        {
            Destroy();
        }

        bool Upload(const std::string& name, int width, int height,
                    const uint8_t* pixels, int pitch)
        {
            if(width <= 0 || height <= 0 || !pixels
                || width > std::numeric_limits<int>::max() / 4 || pitch < width * 4
                || static_cast<size_t>(width) > std::numeric_limits<size_t>::max()
                    / static_cast<size_t>(height)
                || static_cast<size_t>(width) * static_cast<size_t>(height)
                    > std::numeric_limits<size_t>::max() / 4)
            {
                LogMsg(ERROR, "invalid pixel data passed to OpenGL texture upload");
                return false;
            }

            std::vector<uint8_t> tightPixels(static_cast<size_t>(width) * height * 4);
            const size_t rowSize = static_cast<size_t>(width) * 4;
            for(int y = 0; y < height; ++y)
            {
                std::memcpy(tightPixels.data() + static_cast<size_t>(y) * rowSize,
                            pixels + static_cast<size_t>(y) * pitch, rowSize);
            }

            if(!mTexture)
                glGenTextures(1, &mTexture);
            glBindTexture(GL_TEXTURE_2D, mTexture);
            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0,
                         GL_RGBA, GL_UNSIGNED_BYTE, tightPixels.data());
            glBindTexture(GL_TEXTURE_2D, 0);

            if(glGetError() != GL_NO_ERROR)
            {
                LogMsg(ERROR, "failed to upload OpenGL texture pixels");
                Destroy();
                return false;
            }

            mWidth = width;
            mHeight = height;
            mName = name;
            return true;
        }

        uint32_t GetWidth() const override { return static_cast<uint32_t>(mWidth); }
        uint32_t GetHeight() const override { return static_cast<uint32_t>(mHeight); }
        bool IsInitialised() const override { return mTexture != 0; }
        void SetTextureName(const std::string& name) override { mName = name; }
        const std::string& GetTextureName() const override { return mName; }

        void Destroy() override
        {
            if(mTexture)
                glDeleteTextures(1, &mTexture);
            mTexture = 0;
            mWidth = 0;
            mHeight = 0;
            mName.clear();
        }

        GLuint GetHandle() const { return mTexture; }

    private:
        GLuint mTexture = 0;
        int mWidth = 0;
        int mHeight = 0;
        std::string mName;
    };

    const char* VertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec2 aPosition;
        layout (location = 1) in vec2 aTexCoord;
        layout (location = 2) in vec4 aColour;
        layout (location = 3) in vec3 aWorldPosition;

        uniform vec2 uViewport;
        uniform mat4 uViewProjection;
        uniform int uUseWorldProjection;

        out vec2 vTexCoord;
        out vec4 vColour;

        void main()
        {
            vec2 clipPosition = vec2(
                (aPosition.x / uViewport.x) * 2.0 - 1.0,
                1.0 - (aPosition.y / uViewport.y) * 2.0);
            gl_Position = uUseWorldProjection != 0
                ? uViewProjection * vec4(aWorldPosition, 1.0)
                : vec4(clipPosition, 0.0, 1.0);
            vTexCoord = aTexCoord;
            vColour = aColour;
        }
    )";

    const char* FragmentShaderSource = R"(
        #version 330 core
        in vec2 vTexCoord;
        in vec4 vColour;

        uniform sampler2D uTexture;
        uniform int uUseTexture;

        out vec4 outColour;

        void main()
        {
            vec4 sourceColour = uUseTexture != 0
                ? texture(uTexture, vTexCoord)
                : vec4(1.0);
            outColour = sourceColour * vColour;
            if(outColour.a <= 0.001)
                discard;
        }
    )";

    GLuint CompileShader(GLenum type, const char* source)
    {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint compiled = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
        if(compiled == GL_TRUE)
            return shader;

        GLint logLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
        std::vector<GLchar> log(static_cast<size_t>(std::max(logLength, 1)));
        glGetShaderInfoLog(shader, logLength, nullptr, log.data());
        LogMsgf(ERROR, "failed to compile OpenGL shader: %s", log.data());
        glDeleteShader(shader);
        return 0;
    }

    float ColourComponent(Uint8 value)
    {
        return static_cast<float>(value) / 255.0f;
    }

    std::array<float, 16> MultiplyMatrices(const std::array<float, 16>& left,
                                          const std::array<float, 16>& right)
    {
        std::array<float, 16> result{};
        for(int column = 0; column < 4; ++column)
        {
            for(int row = 0; row < 4; ++row)
            {
                for(int inner = 0; inner < 4; ++inner)
                    result[column * 4 + row] +=
                        left[inner * 4 + row] * right[column * 4 + inner];
            }
        }
        return result;
    }

    constexpr float CameraNearPlane = 0.05f;
    constexpr float CameraFarPlane = 1000.f;
    std::array<float, 16> BuildViewProjection(const vec3d& position,
                                               const vec3d& direction, float fov,
                                               float aspectRatio)
    {
        const float horizontalMagnitude = std::sqrt(
            direction.x * direction.x + direction.z * direction.z);
        const vec3d right(direction.z / horizontalMagnitude, 0.f,
                          -direction.x / horizontalMagnitude);
        const vec3d up = direction.CrossProduct(right);
        std::array<float, 16> view{};
        view[0] = right.x;
        view[4] = right.y;
        view[1] = up.x;
        view[8] = right.z;
        view[5] = up.y;
        view[2] = -direction.x;
        view[6] = -direction.y;
        view[9] = up.z;
        view[10] = -direction.z;
        view[12] = -right.DotProduct(position);
        view[13] = -up.DotProduct(position);
        view[14] = direction.DotProduct(position);
        view[15] = 1.f;

        std::array<float, 16> projection{};
        const float focalLength = 1.f / tanf(fov / 2.f);
        projection[0] = focalLength;
        projection[5] = focalLength * aspectRatio;
        projection[10] = -(CameraFarPlane + CameraNearPlane)
                       / (CameraFarPlane - CameraNearPlane);
        projection[11] = -1.f;
        projection[14] = -(2.f * CameraFarPlane * CameraNearPlane)
                       / (CameraFarPlane - CameraNearPlane);
        return MultiplyMatrices(projection, view);
    }
}

namespace CastEngine
{
    OpenGL3RenderingContext::OpenGL3RenderingContext(Window& window) : mWindow(window)
    {
        if(!mWindow.IsInitialised())
        {
            LogMsg(ERROR, "passed uninitialised window to OpenGL3RenderingContext");
            std::exit(-1);
        }

        mGLContext = SDL_GL_CreateContext(mWindow.GetWindow());
        if(!mGLContext)
        {
            LogMsgf(ERROR, "failed to create OpenGL context. SDL_ERROR: %s", SDL_GetError());
            std::exit(-1);
        }
        if(SDL_GL_MakeCurrent(mWindow.GetWindow(), mGLContext) < 0)
        {
            LogMsgf(ERROR, "failed to activate OpenGL context. SDL_ERROR: %s", SDL_GetError());
            SDL_GL_DeleteContext(mGLContext);
            mGLContext = nullptr;
            std::exit(-1);
        }

        if(!LoadOpenGLFunctions())
        {
            SDL_GL_DeleteContext(mGLContext);
            mGLContext = nullptr;
            std::exit(-1);
        }

        // if(SDL_GL_SetSwapInterval(1) < 0)
        //     LogMsgf(WARN, "failed to enable OpenGL vsync. SDL_ERROR: %s", SDL_GetError());
        if(!CreatePipeline())
        {
            Destroy();
            std::exit(-1);
        }

        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        ResetDepthBuffer();
    }

    OpenGL3RenderingContext::~OpenGL3RenderingContext()
    {
        Destroy();
    }

    bool OpenGL3RenderingContext::CreatePipeline()
    {
        const GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, VertexShaderSource);
        if(!vertexShader)
            return false;
        const GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, FragmentShaderSource);
        if(!fragmentShader)
        {
            glDeleteShader(vertexShader);
            return false;
        }

        mShaderProgram = glCreateProgram();
        glAttachShader(mShaderProgram, vertexShader);
        glAttachShader(mShaderProgram, fragmentShader);
        glLinkProgram(mShaderProgram);
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        GLint linked = GL_FALSE;
        glGetProgramiv(mShaderProgram, GL_LINK_STATUS, &linked);
        if(linked != GL_TRUE)
        {
            GLint logLength = 0;
            glGetProgramiv(mShaderProgram, GL_INFO_LOG_LENGTH, &logLength);
            std::vector<GLchar> log(static_cast<size_t>(std::max(logLength, 1)));
            glGetProgramInfoLog(mShaderProgram, logLength, nullptr, log.data());
            LogMsgf(ERROR, "failed to link OpenGL shader program: %s", log.data());
            glDeleteProgram(mShaderProgram);
            mShaderProgram = 0;
            return false;
        }

        mViewportUniform = glGetUniformLocation(mShaderProgram, "uViewport");
        mTextureUniform = glGetUniformLocation(mShaderProgram, "uTexture");
        mUseTextureUniform = glGetUniformLocation(mShaderProgram, "uUseTexture");
        mViewProjectionUniform = glGetUniformLocation(mShaderProgram, "uViewProjection");
        mUseWorldProjectionUniform = glGetUniformLocation(mShaderProgram, "uUseWorldProjection");
        glGenVertexArrays(1, &mVertexArray);
        glGenBuffers(1, &mVertexBuffer);
        glBindVertexArray(mVertexArray);
        glBindBuffer(GL_ARRAY_BUFFER, mVertexBuffer);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                              reinterpret_cast<void*>(offsetof(Vertex, x)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                              reinterpret_cast<void*>(offsetof(Vertex, u)));
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                              reinterpret_cast<void*>(offsetof(Vertex, r)));
        glEnableVertexAttribArray(3);
        glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                              reinterpret_cast<void*>(offsetof(Vertex, worldX)));
        glBindVertexArray(0);

        if(glGetError() != GL_NO_ERROR)
        {
            LogMsg(ERROR, "failed to initialize OpenGL rendering pipeline");
            return false;
        }
        return true;
    }

    void OpenGL3RenderingContext::ResetDepthBuffer()
    {
        const int width = mWindow.GetWidth();
        mDepthBuffer.assign(static_cast<size_t>(std::max(width, 0)),
                            std::numeric_limits<float>::max());
    }

    void OpenGL3RenderingContext::SetCamera(const Camera& cam)
    {
        mCurrentCamera = &cam;
    }

    void OpenGL3RenderingContext::SetCamera(const Camera* cam)
    {
        mCurrentCamera = cam;
    }

    ITexture* OpenGL3RenderingContext::LoadTexture(const std::string& filePath)
    {
        SDL_Surface* loaded = IMG_Load(filePath.c_str());
        if(!loaded)
        {
            LogMsgf(ERROR, "failed to load image file (%s). SDL_ERROR: %s",
                    filePath.c_str(), IMG_GetError());
            return nullptr;
        }

        SDL_Surface* rgba = SDL_ConvertSurfaceFormat(loaded, SDL_PIXELFORMAT_RGBA32, 0);
        SDL_FreeSurface(loaded);
        if(!rgba)
        {
            LogMsgf(ERROR, "failed to convert image to RGBA (%s). SDL_ERROR: %s",
                    filePath.c_str(), SDL_GetError());
            return nullptr;
        }

        OpenGLTexture texture;
        const bool uploaded = texture.Upload(filePath, rgba->w, rgba->h,
            static_cast<const uint8_t*>(rgba->pixels), rgba->pitch);
        SDL_FreeSurface(rgba);
        if(!uploaded)
            return nullptr;
        return texBank.PushTexture(std::move(texture));
    }

    ITexture* OpenGL3RenderingContext::CreateBlankTexture(
        const std::string& name, int width, int height)
    {
        if(width <= 0 || height <= 0
            || width > std::numeric_limits<int>::max() / 4
            || static_cast<size_t>(width) > std::numeric_limits<size_t>::max()
                / static_cast<size_t>(height)
            || static_cast<size_t>(width) * height
                > std::numeric_limits<size_t>::max() / 4)
        {
            LogMsg(ERROR, "invalid dimensions passed to CreateBlankTexture");
            return nullptr;
        }

        std::vector<uint8_t> pixels(static_cast<size_t>(width) * height * 4, 0);
        return CreateTextureRGBA(name, width, height, pixels.data(), width * 4);
    }

    ITexture* OpenGL3RenderingContext::CreateTextureRGBA(
        const std::string& name, int width, int height, const uint8_t* pixels, int pitch)
    {
        if(!pixels || width <= 0 || height <= 0
            || width > std::numeric_limits<int>::max() / 4 || pitch < width * 4)
        {
            LogMsg(ERROR, "invalid pixel data passed to CreateTextureRGBA");
            return nullptr;
        }

        OpenGLTexture texture;
        if(!texture.Upload(name, width, height, pixels, pitch))
            return nullptr;
        return texBank.PushTexture(std::move(texture));
    }

    bool OpenGL3RenderingContext::DrawVertices(
        const std::vector<Vertex>& vertices, unsigned int mode, unsigned int texture,
        bool useWorldProjection, const std::array<float, 16>* viewProjection)
    {
        if(!mGLContext || vertices.empty() || !mShaderProgram)
            return false;
        if(useWorldProjection && !viewProjection)
            return false;

        const int width = mWindow.GetWidth();
        const int height = mWindow.GetHeight();
        if(width <= 0 || height <= 0)
            return false;

        glViewport(0, 0, width, height);
        glUseProgram(mShaderProgram);
        glUniform2f(mViewportUniform, static_cast<float>(width), static_cast<float>(height));
        glUniform1i(mTextureUniform, 0);
        glUniform1i(mUseTextureUniform, texture ? 1 : 0);
        glUniform1i(mUseWorldProjectionUniform, useWorldProjection ? 1 : 0);
        if(useWorldProjection)
            glUniformMatrix4fv(mViewProjectionUniform, 1, GL_FALSE, viewProjection->data());
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);
        if(texture)
        {
            const GLint wrapMode = useWorldProjection ? GL_REPEAT : GL_CLAMP_TO_EDGE;
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapMode);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapMode);
        }

        if(useWorldProjection)
        {
            glEnable(GL_DEPTH_TEST);
            glDepthFunc(GL_LESS);
            glDepthMask(GL_TRUE);
        }
        else
        {
            glDisable(GL_DEPTH_TEST);
            glDepthMask(GL_FALSE);
        }

        glBindVertexArray(mVertexArray);
        glBindBuffer(GL_ARRAY_BUFFER, mVertexBuffer);
        glBufferData(GL_ARRAY_BUFFER,
                     static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
                     vertices.data(), GL_STREAM_DRAW);
        glDrawArrays(static_cast<GLenum>(mode), 0, static_cast<GLsizei>(vertices.size()));
        glBindVertexArray(0);
        glDepthMask(GL_TRUE);
        glDisable(GL_DEPTH_TEST);

        const GLenum error = glGetError();
        if(error != GL_NO_ERROR)
        {
            LogMsgf(ERROR, "OpenGL draw call failed (error 0x%x)", error);
            return false;
        }
        return true;
    }

    bool OpenGL3RenderingContext::DrawTexture(const Vertex* vertices, unsigned int texture)
    {
        if(!vertices)
            return false;
        return DrawVertices(std::vector<Vertex>(vertices, vertices + 6), GL_TRIANGLES, texture);
    }

    bool OpenGL3RenderingContext::DrawRectangle(const SDL_Rect& rect, SDL_Color colour)
    {
        if(rect.w <= 0 || rect.h <= 0)
            return true;
        const float r = ColourComponent(colour.r);
        const float g = ColourComponent(colour.g);
        const float b = ColourComponent(colour.b);
        const float a = ColourComponent(colour.a);
        const float left = static_cast<float>(rect.x);
        const float top = static_cast<float>(rect.y);
        const float right = left + rect.w;
        const float bottom = top + rect.h;
        const Vertex vertices[] = {
            {left, top, 0.f, 0.f, r, g, b, a},
            {left, bottom, 0.f, 0.f, r, g, b, a},
            {right, bottom, 0.f, 0.f, r, g, b, a},
            {left, top, 0.f, 0.f, r, g, b, a},
            {right, bottom, 0.f, 0.f, r, g, b, a},
            {right, top, 0.f, 0.f, r, g, b, a}
        };
        return DrawVertices(std::vector<Vertex>(vertices, vertices + 6), GL_TRIANGLES);
    }

    bool OpenGL3RenderingContext::RenderTexture(const ITexture& tex, SDL_Rect src, SDL_Rect dst)
    {
        const auto* glTexture = dynamic_cast<const OpenGLTexture*>(&tex);
        if(!glTexture || !glTexture->IsInitialised())
        {
            LogMsg(ERROR, "texture was created by a different rendering backend");
            return false;
        }
        if(src.w <= 0 || src.h <= 0 || dst.w <= 0 || dst.h <= 0
            || src.x < 0 || src.y < 0
            || static_cast<uint64_t>(src.x) + static_cast<uint64_t>(src.w) > tex.GetWidth()
            || static_cast<uint64_t>(src.y) + static_cast<uint64_t>(src.h) > tex.GetHeight())
        {
            LogMsg(ERROR, "invalid source or destination rectangle passed to RenderTexture");
            return false;
        }

        const float u0 = static_cast<float>(src.x) / tex.GetWidth();
        const float v0 = static_cast<float>(src.y) / tex.GetHeight();
        const float u1 = static_cast<float>(src.x + src.w) / tex.GetWidth();
        const float v1 = static_cast<float>(src.y + src.h) / tex.GetHeight();
        const float left = static_cast<float>(dst.x);
        const float top = static_cast<float>(dst.y);
        const float right = left + dst.w;
        const float bottom = top + dst.h;
        const Vertex vertices[] = {
            {left, top, u0, v0, 1.f, 1.f, 1.f, 1.f},
            {left, bottom, u0, v1, 1.f, 1.f, 1.f, 1.f},
            {right, bottom, u1, v1, 1.f, 1.f, 1.f, 1.f},
            {left, top, u0, v0, 1.f, 1.f, 1.f, 1.f},
            {right, bottom, u1, v1, 1.f, 1.f, 1.f, 1.f},
            {right, top, u1, v0, 1.f, 1.f, 1.f, 1.f}
        };
        return DrawTexture(vertices, glTexture->GetHandle());
    }

    bool OpenGL3RenderingContext::RenderCircle(SDL_Point centre, float radius, SDL_Color colour)
    {
        if(!std::isfinite(radius) || radius <= 0.f)
            return false;

        constexpr int segments = 48;
        std::vector<Vertex> vertices;
        vertices.reserve(segments);
        const float r = ColourComponent(colour.r);
        const float g = ColourComponent(colour.g);
        const float b = ColourComponent(colour.b);
        const float a = ColourComponent(colour.a);
        for(int i = 0; i < segments; ++i)
        {
            const float angle = 2.f * static_cast<float>(M_PI) * i / segments;
            vertices.push_back({
                centre.x + std::cos(angle) * radius,
                centre.y + std::sin(angle) * radius,
                0.f, 0.f, r, g, b, a
            });
        }
        return DrawVertices(vertices, GL_LINE_LOOP);
    }

    bool OpenGL3RenderingContext::RenderFillCircle(
        SDL_Point centre, float radius, SDL_Color colour)
    {
        if(!std::isfinite(radius) || radius <= 0.f)
            return false;

        constexpr int segments = 48;
        std::vector<Vertex> vertices;
        vertices.reserve(segments * 3);
        const float r = ColourComponent(colour.r);
        const float g = ColourComponent(colour.g);
        const float b = ColourComponent(colour.b);
        const float a = ColourComponent(colour.a);
        for(int i = 0; i < segments; ++i)
        {
            const float angle0 = 2.f * static_cast<float>(M_PI) * i / segments;
            const float angle1 = 2.f * static_cast<float>(M_PI) * (i + 1) / segments;
            vertices.push_back({static_cast<float>(centre.x), static_cast<float>(centre.y),
                                0.f, 0.f, r, g, b, a});
            vertices.push_back({centre.x + std::cos(angle0) * radius,
                                centre.y + std::sin(angle0) * radius,
                                0.f, 0.f, r, g, b, a});
            vertices.push_back({centre.x + std::cos(angle1) * radius,
                                centre.y + std::sin(angle1) * radius,
                                0.f, 0.f, r, g, b, a});
        }
        return DrawVertices(vertices, GL_TRIANGLES);
    }

    void OpenGL3RenderingContext::RenderSprite(
        ITexture* tex, vec3d target, float texScale, float transformY)
    {
        if(!tex || !mCurrentCamera || !std::isfinite(texScale) || texScale <= 0.f
            || !std::isfinite(transformY))
            return;

        const auto* glTexture = dynamic_cast<const OpenGLTexture*>(tex);
        if(!glTexture || !glTexture->IsInitialised())
        {
            LogMsg(ERROR, "sprite texture was created by a different rendering backend");
            return;
        }

        const int screenWidth = mWindow.GetWidth();
        const int screenHeight = mWindow.GetHeight();
        const float textureWidth = static_cast<float>(tex->GetWidth());
        const float textureHeight = static_cast<float>(tex->GetHeight());
        if(screenWidth <= 0 || screenHeight <= 0 || textureWidth <= 0.f
            || textureHeight <= 0.f || !std::isfinite(target.x) || !std::isfinite(target.y)
            || !std::isfinite(target.z))
            return;

        const vec3d cameraPosition = mCurrentCamera->GetPos();
        const vec2d camToTarget(target.x - cameraPosition.x, target.z - cameraPosition.z);
        const vec3d direction = mCurrentCamera->GetDir().Normalised();
        vec2d horizontalDirection(direction.x, direction.z);
        horizontalDirection.Normalise();
        const float forwardDistance = camToTarget.DotProduct(horizontalDirection);
        if(horizontalDirection.GetMagnitude() == 0.f || !std::isfinite(forwardDistance)
            || forwardDistance <= CameraNearPlane)
            return;

        const float spriteHeight = texScale;
        const float spriteWidth = spriteHeight * textureWidth / textureHeight;
        const float halfWidth = spriteWidth * 0.5f;
        const float bottom = target.y + transformY - spriteHeight * 0.5f;
        const float top = bottom + spriteHeight;
        if(!std::isfinite(halfWidth) || !std::isfinite(bottom) || !std::isfinite(top))
            return;

        const vec2d right = horizontalDirection.GetPerpendicular().Normalised();
        const vec2d targetPlane(target.x, target.z);
        const vec2d leftPosition = targetPlane - right * halfWidth;
        const vec2d rightPosition = targetPlane + right * halfWidth;
        const std::array<float, 16> viewProjection = BuildViewProjection(
            cameraPosition, direction, mCurrentCamera->GetFOV(),
            static_cast<float>(screenWidth) / static_cast<float>(screenHeight));
        std::vector<Vertex> vertices;
        vertices.reserve(6);
        const auto appendVertex = [&](const vec2d& position, float height, float u, float v)
        {
            vertices.push_back({0.f, 0.f, u, v, 1.f, 1.f, 1.f, 1.f,
                                position.x, height, position.y});
        };
        appendVertex(leftPosition, bottom, 0.f, 1.f);
        appendVertex(rightPosition, bottom, 1.f, 1.f);
        appendVertex(rightPosition, top, 1.f, 0.f);
        appendVertex(leftPosition, bottom, 0.f, 1.f);
        appendVertex(rightPosition, top, 1.f, 0.f);
        appendVertex(leftPosition, top, 0.f, 0.f);

        DrawVertices(vertices, GL_TRIANGLES, glTexture->GetHandle(), true, &viewProjection);
    }

    void OpenGL3RenderingContext::RenderCameraView(const Map& map)
    {
        if(!mCurrentCamera)
        {
            LogMsg(ERROR, "RenderCameraView called without a camera set. Call SetCamera() first");
            return;
        }
        const int screenWidth = mWindow.GetWidth();
        const int screenHeight = mWindow.GetHeight();
        const float fov = mCurrentCamera->GetFOV();
        const vec3d direction = mCurrentCamera->GetDir().Normalised();
        vec2d horizontalDirection(direction.x, direction.z);
        horizontalDirection.Normalise();
        const vec3d position = mCurrentCamera->GetPos();
        if(screenWidth <= 0 || screenHeight <= 0
            || !std::isfinite(fov) || fov <= 0.f || fov >= static_cast<float>(M_PI)
            || direction.GetMagnitude() == 0.f || horizontalDirection.GetMagnitude() == 0.f
            || !std::isfinite(position.x) || !std::isfinite(position.y)
            || !std::isfinite(position.z))
            return;
        ResetDepthBuffer();
        glDepthMask(GL_TRUE);
        const std::array<float, 16> viewProjection =
            BuildViewProjection(position, direction, fov,
                                static_cast<float>(screenWidth) / screenHeight);
        std::map<GLuint, std::vector<Vertex>> wallBatches;
        const auto appendFace = [&](const OpenGLTexture& texture,
                                    const std::array<vec3d, 4>& points)
        {
            const std::array<std::array<float, 2>, 4> texCoords = {{
                {{0.f, 1.f}}, {{1.f, 1.f}}, {{1.f, 0.f}}, {{0.f, 0.f}}
            }};
            std::vector<Vertex>& vertices = wallBatches[texture.GetHandle()];
            const auto appendVertex = [&](size_t index)
            {
                vertices.push_back({0.f, 0.f, texCoords[index][0], texCoords[index][1],
                                    1.f, 1.f, 1.f, 1.f,
                                    points[index].x, points[index].y, points[index].z});
            };
            appendVertex(0);
            appendVertex(1);
            appendVertex(2);
            appendVertex(0);
            appendVertex(2);
            appendVertex(3);
        };

        const auto cellIsEmpty = [&](int x, int z)
        {
            return map.GetCellValue(x, z) <= 0;
        };

        for(const Map::Cube& cube : map.GetCubes())
        {
            const size_t textureIndex = static_cast<size_t>(cube.textureIndex - 1);
            if(cube.textureIndex <= 0 || textureIndex >= texBank.BankSize())
                continue;
            const auto* texture = dynamic_cast<const OpenGLTexture*>(texBank[textureIndex]);
            if(!texture || !texture->IsInitialised())
            {
                LogMsg(ERROR, "map cube texture is missing or belongs to another backend");
                continue;
            }

            const vec3d minimum = cube.position - cube.size * 0.5f;
            const vec3d maximum = cube.position + cube.size * 0.5f;
            if(cellIsEmpty(cube.cellX - 1, cube.cellZ))
                appendFace(*texture, {{{minimum.x, minimum.y, minimum.z},
                                      {minimum.x, minimum.y, maximum.z},
                                      {minimum.x, maximum.y, maximum.z},
                                      {minimum.x, maximum.y, minimum.z}}});
            if(cellIsEmpty(cube.cellX + 1, cube.cellZ))
                appendFace(*texture, {{{maximum.x, minimum.y, maximum.z},
                                      {maximum.x, minimum.y, minimum.z},
                                      {maximum.x, maximum.y, minimum.z},
                                      {maximum.x, maximum.y, maximum.z}}});
            if(cellIsEmpty(cube.cellX, cube.cellZ - 1))
                appendFace(*texture, {{{maximum.x, minimum.y, minimum.z},
                                      {minimum.x, minimum.y, minimum.z},
                                      {minimum.x, maximum.y, minimum.z},
                                      {maximum.x, maximum.y, minimum.z}}});
            if(cellIsEmpty(cube.cellX, cube.cellZ + 1))
                appendFace(*texture, {{{minimum.x, minimum.y, maximum.z},
                                      {maximum.x, minimum.y, maximum.z},
                                      {maximum.x, maximum.y, maximum.z},
                                      {minimum.x, maximum.y, maximum.z}}});
            appendFace(*texture, {{{minimum.x, maximum.y, minimum.z},
                                  {minimum.x, maximum.y, maximum.z},
                                  {maximum.x, maximum.y, maximum.z},
                                  {maximum.x, maximum.y, minimum.z}}});
            appendFace(*texture, {{{minimum.x, minimum.y, maximum.z},
                                  {minimum.x, minimum.y, minimum.z},
                                  {maximum.x, minimum.y, minimum.z},
                                  {maximum.x, minimum.y, maximum.z}}});
        }

        for(const auto& batch : wallBatches)
        {
            if(!DrawVertices(batch.second, GL_TRIANGLES, batch.first, true, &viewProjection))
                LogMsg(ERROR, "failed to render projected map walls");
        }

            vec2d cameraPlane = horizontalDirection.GetPerpendicular();
            cameraPlane.SetMagnitude(tanf(fov / 2.f));
            const vec2d rayOrigin(position.x, position.z);
            for(int x = 0; x < screenWidth; ++x)
            {
                const float cameraX = static_cast<float>(x) / screenWidth * 2.f - 1.f;
                Map::RayCastDesc hit{};
                if(map.WallRayCast(rayOrigin, horizontalDirection + cameraPlane * cameraX, hit) > 0)
                mDepthBuffer[static_cast<size_t>(x)] = hit.perpWallDist;
            }
    }

    void OpenGL3RenderingContext::RenderSolidCeilingFloor(
        SDL_Color topColour, SDL_Color bottomColour)
    {
        const int halfHeight = mWindow.GetHeight() / 2;
        DrawRectangle({0, 0, mWindow.GetWidth(), halfHeight}, topColour);
        DrawRectangle({0, halfHeight, mWindow.GetWidth(), mWindow.GetHeight() - halfHeight},
                      bottomColour);
    }

    void OpenGL3RenderingContext::RenderTexturedCeilingFloor()
    {
        if(!mCurrentCamera)
        {
            LogMsg(ERROR, "attempting to render textured ceiling/floor without a camera");
            return;
        }
        const ITexture* texture = texBank["res/textures/env/wood.png"];
        if(!texture)
        {
            LogMsg(ERROR, "missing wood texture for RenderTexturedCeilingFloor()");
            return;
        }

        const int width = mWindow.GetWidth();
        if(width <= 0)
            return;
        const vec3d direction = mCurrentCamera->GetDir().Normalised();
        vec2d horizontalDirection(direction.x, direction.z);
        horizontalDirection.Normalise();
        if(horizontalDirection.GetMagnitude() == 0.f)
            return;
        vec2d cameraPlane = horizontalDirection.GetPerpendicular();
        cameraPlane.SetMagnitude(tanf(mCurrentCamera->GetFOV() / 2.f));
        const vec2d floorStep = cameraPlane * (2.f / width);
        RenderTexturedFloor(*texture, mCurrentCamera->GetPos(), floorStep);
    }

    void OpenGL3RenderingContext::RenderTexturedFloor(
        const ITexture& floorTexture, const vec3d& floorPos, const vec2d& floorStep)
    {
        if(!mCurrentCamera)
        {
            LogMsg(ERROR, "attempting to render textured floor without a camera");
            return;
        }
        const auto* texture = dynamic_cast<const OpenGLTexture*>(&floorTexture);
        if(!texture || !texture->IsInitialised())
        {
            LogMsg(ERROR, "floor texture was created by a different rendering backend");
            return;
        }

        const int width = mWindow.GetWidth();
        const int height = mWindow.GetHeight();
        const float fov = mCurrentCamera->GetFOV();
        const vec3d direction = mCurrentCamera->GetDir().Normalised();
        vec2d horizontalDirection(direction.x, direction.z);
        horizontalDirection.Normalise();
        if(width <= 0 || height <= 0
            || !std::isfinite(fov) || fov <= 0.f || fov >= static_cast<float>(M_PI)
            || direction.GetMagnitude() == 0.f || horizontalDirection.GetMagnitude() == 0.f
            || !std::isfinite(floorPos.x) || !std::isfinite(floorPos.y)
            || !std::isfinite(floorPos.z)
            || !std::isfinite(floorStep.x) || !std::isfinite(floorStep.y))
            return;

        const vec2d floorPlanePosition(floorPos.x, floorPos.z);
        vec2d plane = horizontalDirection.GetPerpendicular();
        plane.SetMagnitude(tanf(fov / 2.f));
        const vec2d suppliedPlane = floorStep * (width * 0.5f);
        if(suppliedPlane.GetMagnitude() > 0.f)
            plane = suppliedPlane;

        const vec2d forward = horizontalDirection * CameraFarPlane;
        const vec2d right = plane.Normalised() * CameraFarPlane;
        const vec2d nearLeft = floorPlanePosition - forward - right;
        const vec2d nearRight = floorPlanePosition - forward + right;
        const vec2d farLeft = floorPlanePosition + forward - right;
        const vec2d farRight = floorPlanePosition + forward + right;
        const Vertex vertices[] = {
            {0.f, 0.f, nearLeft.x, nearLeft.y, 1.f, 1.f, 1.f, 1.f,
             nearLeft.x, 0.f, nearLeft.y},
            {0.f, 0.f, farLeft.x, farLeft.y, 1.f, 1.f, 1.f, 1.f,
             farLeft.x, 0.f, farLeft.y},
            {0.f, 0.f, farRight.x, farRight.y, 1.f, 1.f, 1.f, 1.f,
             farRight.x, 0.f, farRight.y},
            {0.f, 0.f, nearLeft.x, nearLeft.y, 1.f, 1.f, 1.f, 1.f,
             nearLeft.x, 0.f, nearLeft.y},
            {0.f, 0.f, farRight.x, farRight.y, 1.f, 1.f, 1.f, 1.f,
             farRight.x, 0.f, farRight.y},
            {0.f, 0.f, nearRight.x, nearRight.y, 1.f, 1.f, 1.f, 1.f,
             nearRight.x, 0.f, nearRight.y}
        };
        const std::array<float, 16> viewProjection =
            BuildViewProjection(mCurrentCamera->GetPos(), direction, fov,
                                static_cast<float>(width) / height);
        if(!DrawVertices(std::vector<Vertex>(vertices, vertices + 6), GL_TRIANGLES,
                         texture->GetHandle(), true, &viewProjection))
        {
            LogMsg(ERROR, "failed to render world-space textured floor");
        }
    }

    bool OpenGL3RenderingContext::RenderFilledRect(const SDL_Rect& rect, SDL_Color colour)
    {
        if(!DrawRectangle(rect, colour))
        {
            LogMsg(ERROR, "failed to render filled rectangle with OpenGL");
            return false;
        }
        return true;
    }

    void OpenGL3RenderingContext::ApplyLighting()
    {
        const int width = mWindow.GetWidth();
        const int height = mWindow.GetHeight();
        if(width <= 0 || height <= 0)
            return;
        if(mDepthBuffer.size() != static_cast<size_t>(width))
            ResetDepthBuffer();

        std::vector<Vertex> vertices;
        vertices.reserve(static_cast<size_t>(width) * 6);
        for(int x = 0; x < width; ++x)
        {
            const float ratio = std::clamp(mDepthBuffer[static_cast<size_t>(x)] / 4.f, 0.f, 1.f);
            const Uint8 alpha = static_cast<Uint8>(ratio * 255.f);
            if(alpha == 0)
                continue;
            const float a = ColourComponent(alpha);
            vertices.insert(vertices.end(), {
                {static_cast<float>(x), 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, a},
                {static_cast<float>(x), static_cast<float>(height), 0.f, 0.f, 0.f, 0.f, 0.f, a},
                {static_cast<float>(x + 1), static_cast<float>(height), 0.f, 0.f, 0.f, 0.f, 0.f, a},
                {static_cast<float>(x), 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, a},
                {static_cast<float>(x + 1), static_cast<float>(height), 0.f, 0.f, 0.f, 0.f, 0.f, a},
                {static_cast<float>(x + 1), 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, a}
            });
        }
        DrawVertices(vertices, GL_TRIANGLES);
    }

    void OpenGL3RenderingContext::ClearScreen(const SDL_Color& colour)
    {
        glViewport(0, 0, mWindow.GetWidth(), mWindow.GetHeight());
        glClearColor(ColourComponent(colour.r), ColourComponent(colour.g),
                     ColourComponent(colour.b), ColourComponent(colour.a));
        glDepthMask(GL_TRUE);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void OpenGL3RenderingContext::Present()
    {
        SDL_GL_SwapWindow(mWindow.GetWindow());
    }

    void OpenGL3RenderingContext::Destroy()
    {
        if(mGLContext)
            SDL_GL_MakeCurrent(mWindow.GetWindow(), mGLContext);
        texBank.FreeAll();
        mCurrentCamera = nullptr;
        mDepthBuffer.clear();

        if(mVertexBuffer)
            glDeleteBuffers(1, &mVertexBuffer);
        if(mVertexArray)
            glDeleteVertexArrays(1, &mVertexArray);
        if(mShaderProgram)
            glDeleteProgram(mShaderProgram);
        mVertexBuffer = 0;
        mVertexArray = 0;
        mShaderProgram = 0;

        if(mGLContext)
        {
            SDL_GL_DeleteContext(mGLContext);
            mGLContext = nullptr;
        }
    }

    Window& OpenGL3RenderingContext::GetWindow()
    {
        return mWindow;
    }
}

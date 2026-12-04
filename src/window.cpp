#include "castengine/window.hpp"

#include "castengine/logger.hpp"

namespace CastEngine
{
    Window::Window() : mSDLWindow(NULL), mSDLRenderer(NULL), mTitle("")
    {
        
    }

    Window::Window(const std::string& title, int pWidth, int pHeight) :  mSDLWindow(nullptr), mSDLRenderer(nullptr), mTitle(title)
    {
        CreateWindow(title, pWidth, pHeight);
    }

    Window::~Window()
    {
        Destroy();
    }

    void Window::Destroy()
    {
        if(mSDLRenderer)
            SDL_DestroyRenderer(mSDLRenderer);
        if(mSDLWindow)
            SDL_DestroyWindow(mSDLWindow);

        mSDLWindow = NULL;
        mSDLRenderer = NULL;
    }

    bool Window::CreateWindow(const std::string &title, int pWidth, int pHeight)
    {
        return CreateWindowInternal(title, pWidth, pHeight, 0, true);
    }

    bool Window::CreateOpenGLWindow(const std::string& title, int pWidth, int pHeight)
    {
        if(SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3) < 0
            || SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3) < 0
            || SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE) < 0
            || SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24) < 0
            || SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1) < 0)
        {
            LogMsgf(ERROR, "failed to configure OpenGL window. SDL_ERROR: %s", SDL_GetError());
            return false;
        }

        return CreateWindowInternal(title, pWidth, pHeight, SDL_WINDOW_OPENGL, false);
    }

    bool Window::CreateWindowInternal(const std::string& title, int pWidth, int pHeight,
                                      Uint32 flags, bool createRenderer)
    {
        if(IsInitialised())
            Destroy();
        mSDLWindow = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                                      pWidth, pHeight, flags);
        if(mSDLWindow == NULL)
        {
            LogMsgf(ERROR, "failed to create window. SDL_ERROR: %s", SDL_GetError());
            return false;
        }

        if(createRenderer)
        {
            mSDLRenderer = SDL_CreateRenderer(mSDLWindow, -1, SDL_RENDERER_PRESENTVSYNC);
            if(mSDLRenderer == NULL)
            {
                LogMsgf(ERROR, "failed to create renderer. SDL_ERROR: %s", SDL_GetError());
                Destroy();
                return false;
            }
        }
        mTitle = title;
        return true;
    }

    void Window::SetTitle(const std::string& newTitle)
    {
        if(!IsInitialised())
        {
            LogMsg(WARN, "attempting to set unintialised window title");
            return;
        }
        mTitle = newTitle;
        SDL_SetWindowTitle(mSDLWindow, newTitle.c_str());
    }

    const std::string& Window::GetTitle() const
    {
        if(!IsInitialised())
        {
            LogMsg(WARN, "attempting to get unintialised window title");
            return NULL;
        }
        return mTitle;
    }
    
    int Window::GetWidth() const
    {   
        if(!IsInitialised())
        {
            LogMsg(WARN, "attempting to get unintialised window width");
            return 0;
        }
        int width;
        SDL_GetWindowSize(mSDLWindow, &width, NULL);
        return width;
    }

    int Window::GetHeight() const
    {
        if(!IsInitialised())
        {
            LogMsg(WARN, "attempting to get unintialised window height");
            return 0;
        }

        int height;
        SDL_GetWindowSize(mSDLWindow, NULL, &height);
        return height;
    }

    SDL_Renderer *Window::GetRenderer() const
    {
        if(!mSDLRenderer)
        {
            LogMsg(WARN, "attempting to get uninitialised SDL_Renderer");
            return nullptr;
        }
    
        return mSDLRenderer;
    }
    SDL_Window *Window::GetWindow() const
    {
        if(!IsInitialised())
        {
            LogMsg(ERROR, "attempting to get uninitialised window SDL_Window");
            return nullptr;
        }
        
        return mSDLWindow;
    }

    bool Window::IsInitialised() const
    {
        return mSDLWindow != NULL;
    }

    bool Window::operator==(Window &other) const
    {
        return mSDLWindow == other.GetWindow();
    }
    
    bool Window::operator!=(Window &other) const
    {
        return !(*this == other);
    }
};
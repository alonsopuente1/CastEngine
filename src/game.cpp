#include "castengine/game.hpp"

#include "castengine/logger.hpp"
#include "castengine/window.hpp"
#include "castengine/scene.hpp"
#include "castengine/fonts.hpp"

#include <SDL2/SDL.h>

namespace CastEngine
{
    IScene *Game::CurrentScene() const
    {
        return mSceneStack.empty() ? nullptr : mSceneStack.back().get();
    }

    void Game::ProcessSceneCommands()
    {
        while(!mPendingSceneCommands.empty())
        {
            SceneCommand& command = mPendingSceneCommands.front();

            switch(command.type)
            {
            case SceneCommand::Type::Change:
            {
                mSceneStack.clear();

                mSceneStack.push_back(std::move(command.scene));
                mSceneStack.back()->OnEnter();
                break;
            }
            
            case SceneCommand::Type::Push:
            {
                if(!mSceneStack.empty())
                    mSceneStack.back()->OnPause();

                mSceneStack.push_back(std::move(command.scene));
                mSceneStack.back()->OnEnter();

                break;
            }
            case SceneCommand::Type::Pop:
            {
                mSceneStack.back()->OnExit();
                mSceneStack.pop_back();

                if(!mSceneStack.empty())
                    mSceneStack.back()->OnResume();

                break;
            }    
            }

            mPendingSceneCommands.pop();
        }

    }

    void Game::HandleEvents()
    {
        SDL_Event e = { 0 };

        while(SDL_PollEvent(&e))
        {
            if(e.type == SDL_QUIT)
            {
                ShutDown();
                return;
            }

            CurrentScene()->HandleEvents(e);
        }
    }

    void Game::Update(float dtMs)
    {
        std::string newTitle = mWindow.GetTitle();

        newTitle += " - " + std::to_string(static_cast<int>(1000 / dtMs)) + "fps";
        
        SDL_SetWindowTitle(mWindow.GetWindow(), newTitle.c_str());

        CurrentScene()->Update(dtMs);
    }

    void Game::Draw()
    {
        CurrentScene()->Draw();
    }

    Game::Game()
    {
        if(SDL_Init(SDL_INIT_EVERYTHING) < 0)
        {
            LogMsgf(ERROR, "failed to initialise SDL. SDL_ERROR: %s\n", SDL_GetError());
            exit(-1);
        }

        if(!mWindow.CreateOpenGLWindow("CastShooter", 1280, 720))
        {
            LogMsg(ERROR, "failed to create OpenGL window in Game constructor");
            SDL_Quit();
            exit(-1);
        }

        mRenderer = std::make_unique<OpenGL3RenderingContext>(mWindow);
        mFontsInitialized = InitFonts();
        if(!mFontsInitialized)
        {
            LogMsgf(ERROR, "failed to initialise SDL_ttf. TTF_ERROR: %s", TTF_GetError());
        }
    }

    Game::~Game()
    {
        while(!mPendingSceneCommands.empty())
            mPendingSceneCommands.pop();
        mSceneStack.clear();
        if(mFontsInitialized)
            CleanupFonts();
        mRenderer.reset();
        mWindow.Destroy();
        SDL_Quit();
    }

    void Game::PopScene()
    {
        mPendingSceneCommands.push({
            SceneCommand::Type::Pop,
            std::unique_ptr<IScene>(nullptr)
        });
    }

    Window &Game::GetWindow()
    {
        return mWindow;
    }
    
    OpenGL3RenderingContext& Game::GetRenderer()
    {
        return *mRenderer;
    }

    RenderingContext& Game::GetRenderingContext()
    {
        return *mRenderer;
    }

    void Game::Run()
    {
        // this assumes that user has added scenes before calling this function
        ProcessSceneCommands();
        
        if(!CurrentScene())
        {
            LogMsg(ERROR, "no scene has been set, have you called 'game.ChangeScene<YourScene>()'?");
            exit(-1);
        }

        running = true;

        int lastTime = static_cast<int>(SDL_GetTicks());

        while(running)
        {
            int startTime = static_cast<int>(SDL_GetTicks());
            int deltaTime = startTime - lastTime;
            lastTime = startTime;

            HandleEvents();
            Update(deltaTime);
            
            ProcessSceneCommands();
            
            Draw();
        }

    }
    void Game::ShutDown()
    {
        running = false;

        if(mFontsInitialized)
        {
            CleanupFonts();
            mFontsInitialized = false;
        }
    }

    
    
};
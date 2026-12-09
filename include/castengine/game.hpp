#pragma once

#include "castengine/opengl3/opengl3renderingcontext.hpp"
#include "castengine/window.hpp"
#include "castengine/audiosystem.hpp"

#include <vector>
#include <queue>
#include <memory>

namespace CastEngine
{
    
    class IScene;
    class Game
    {
        
    private:
        
        Window mWindow;
        AudioSystem mAudio;
        std::unique_ptr<OpenGL3RenderingContext> mRenderer;
        
        bool running = false;
        bool mFontsInitialized = false;

        void HandleEvents();
        void Update(float dtMs);
        void Draw();

        std::string mTitle;

        // scene related 

        std::vector<std::unique_ptr<IScene>> mSceneStack;
        IScene* CurrentScene() const;   
        void ProcessSceneCommands();

        struct SceneCommand
        {
            enum class Type
            {
                Change,
                Push,
                Pop
            };

            Type type;
            std::unique_ptr<IScene> scene;
        };

        std::queue<SceneCommand> mPendingSceneCommands;        

    public:
        
        Game();
        ~Game();

        inline void SetTitle(const std::string& newTitle) { mTitle = newTitle; }
        
        Window& GetWindow();
        OpenGL3RenderingContext& GetRenderer();
        RenderingContext& GetRenderingContext();
        inline AudioSystem& GetAudio() { return mAudio; }

        void Run();

        void ShutDown();
        
        struct
        {
            // stores the file path to the map to load when changing to GameScene
            std::string mapFile;
        } GameData;

        // scene related 

        template<typename T>
        void ChangeScene();

        template<typename T>
        void PushScene();

        void PopScene();
    };


    // templated function implementations


    template <typename T>
    void Game::ChangeScene()
    {
        mPendingSceneCommands.push({
            SceneCommand::Type::Change, 
            std::make_unique<T>(*this)
        });
    }
    
    template <typename T>
    void Game::PushScene()
    {
        mPendingSceneCommands.push({
            SceneCommand::Type::Push, 
            std::make_unique<T>(*this)
        });
    }

};
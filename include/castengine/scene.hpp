#pragma once

typedef union SDL_Event SDL_Event;

namespace CastEngine
{
    class Game;
    class RenderingContext;
    class Window;

    /// @brief scene class interface to implement own scenes
    class IScene {
    
    protected:

        Game& mParentGame;

        RenderingContext& mRenderer;
        Window& mWindow;
        
    public:
        
        IScene(Game& pGame); 
        virtual ~IScene() = default;
        
        virtual void OnEnter() = 0;
        virtual void HandleEvents(SDL_Event& e) = 0;
        virtual void Update(float dtMs) = 0;
        virtual void Draw() = 0;
        virtual void OnExit() = 0;

        virtual void OnPause() = 0;
        virtual void OnResume() = 0;
        
    };
};
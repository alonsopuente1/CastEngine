#pragma once

#include <string>
#include <SDL2/SDL.h>
#include <functional>

namespace CastEngine
{
    class Window;
    class RenderingContext;
    class ITexture;

    class Button
    {

    private:

        Window& mParentWindow;
        RenderingContext& mParentRenderer;

        SDL_Rect mPos{};

        SDL_Color mBackgroundColour{};

        ITexture* mText = nullptr;
        
        std::function<void()> mOnClick{};

    public:

        Button(Window& pWnd, RenderingContext& pRend);

        // copy/move assignemt and constructors
        Button(const Button& other) = delete;
        Button& operator=(const Button& other) = delete;
        
        Button(Button&& other) noexcept;
        Button& operator=(Button&& other) noexcept;

        ~Button();

        void SetText(const std::string& newText);
        void SetPosition(SDL_Rect newPos);
        void SetBackgroundColour(SDL_Color newColour);
        inline void SetOnClick(std::function<void()> onClick) { mOnClick = onClick; }

        void HandleEvent(const SDL_Event& e);

        void Draw();

        // destroys the texture of the button, nothing else since
        // only texture is dynamically allocated
        void Destroy();

    };

};
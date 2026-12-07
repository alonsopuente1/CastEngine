# Wolf3D-style game engine

## Prerequisites

Makefile must be installed to compile library.
compiled with g++ however can be changed in the makefile itself

Linux has additional prerequisites. see Linux Build Instructions

## Build instructions
There is support for linux and for windows. There will not be a macOS port. Compiler this uses is g++. Compiling with other compilers may not work because of __FUNCTION__ macro in the logger.h file in the include folder. If compiling with another compiler be wary of this. For linux you must have some packages installed yourself. More details for linux below.


### Windows
cd into the root directory of repo then run
```
make -j
```

### Linux
you must have the following packages installed
SDL2
SDL2_image
SDL2_ttf
SDL2_mixer

once you have these installed you can compile from scratch

simply run
```
make -j
```

in both the Linux and Windows build instructions, the generated library can be found in the root directory of the repo

## Usage

if you want to see an actual existing example of this engine being used for a game, check out my other repo [TheCaster](https://github.com/alonsopuente1/TheCaster)

once the library is compiled, your game must be compiled with SDL2, SDL2_mixer, SDL2_image, SDL2_ttf as well. 

### OpenGL 3 rendering context

`Game` creates an OpenGL 3.3 core window and uses `OpenGL3RenderingContext` by default.
Standalone applications can also construct the context explicitly:

```cpp
#include "castengine/opengl3/opengl3renderingcontext.hpp"
#include "castengine/window.hpp"

int main()
{
    SDL_Init(SDL_INIT_VIDEO);
    {
        CastEngine::Window window;
        if(!window.CreateOpenGLWindow("CastEngine", 1280, 720))
            return 1;

        CastEngine::OpenGL3RenderingContext renderingContext(window);
        renderingContext.ClearScreen({0, 0, 0, 255});
        renderingContext.Present();
    }
    SDL_Quit();
}
```

Create the context after `SDL_Init`, and destroy it before its `Window`. Textures must be
created through that context so they belong to the OpenGL backend. Applications linking the
static library must link OpenGL as well (for example, `-lGL` on Linux).

any scenes you define must inherit the IScene interface. example of scene class being declared

ExampleScene.hpp

```C++

#include "castengine/scene.hpp"

namespace CastEngine
{
    class Texture;
}

class Example : public CastEngine::IScene
{

public:

    using CastEngine::Scene::Scene;

    void OnEnter() override;
    void HandleEvents(SDL_Event& e) override;
    void Update(float dtMs) override;
    void Draw() override;
    void OnExit() override;

    void OnPause() override;
    void OnResume() override;

private:

    Texture* mExampleTex = nullptr;

};

```

after your scene has been declared and implemented, it can be used in the game with the Game class' method ChangeScene. before the game's Run method is called, the Game object must be instantiated and have been changed to a scene. example below

main.cpp

```C++

#include "castengine/game.hpp"

#include "ExampleScene.hpp"

int main(int argc, char** argv)
{
    CastEngine::Game game;

    // scene has been created and pushed into the game's internal
    // scene stack. 
    game.ChangeScene<ExampleScene>();

    // must be called after a valid call to change scene,
    // will return immediately if there is no scene
    game.Run();

    return 0;
}

```

if you want a scene that has entities and maps to interact with, your scene should also implement the IWorld interface. this interface is so that the entities can interact with a map without having direct access to the scene. 

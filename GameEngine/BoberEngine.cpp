#include "BoberEngine.h"
#include "Level.h"
#include "SdlApp.h"
#include "Window.h"
#include "Renderer.h"
#include "GameTime.h"
#include "Input.h"

#include <iostream>

void BoberEngine::startGame()
{
    std::cout << "BoberEngine has started...\n";

    if (!currentLevel)
    {
        std::cout << "No current level set!\n";
        return;
    }

    SdlApp sdl;
    if (!sdl.init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
    {
        std::cout << "SDL failed to initialize.\n";
        return;
    }

    Window window;
    if (!window.create("Xenon", 1280, 720))
    {
        std::cout << "Window creation failed.\n";
        return;
    }

    Renderer renderer;
    if (!renderer.create(window.get()))
    {
        std::cout << "Renderer creation failed.\n";
        return;
    }

    // give the window size to the level
    currentLevel->setViewportPixels(window.getWidth(), window.getHeight());
    
    currentLevel->setRenderer(renderer.get()); //give render access to level and actors

    isRunning = true;
    currentLevel->beginPlay();

    GameTime time;
    Input& input = Input::Get();

    SDL_Event e;
    while (isRunning)
    {
        input.beginFrame();

        // handle sdl events
        while (SDL_PollEvent(&e))
        {

            input.handleEvent(e);

            // let actors and level use events
            currentLevel->handleEvent(e);
        }

        // quit
        if (input.quitRequested())
        {
            isRunning = false;
        }

        if (input.wasKeyPressed(Input::Key::Escape))
        {
            isRunning = false;
        }

        time.tick();
        float deltaTime = time.getDeltaTimeSeconds();

        currentLevel->update(deltaTime);

        renderer.clear(0, 0, 0, 255);
        currentLevel->render();
        renderer.present();
    }
}

void BoberEngine::shutDown()
{
    std::cout << "Engine has shut down.\n";
}

void BoberEngine::setCurrentLevel(Level* level)
{
    currentLevel = level;
}

#include "Engine.h"
#include "Core/File.h"
#include "Framework/Scene.h"

using namespace nu;

int main()
{
    SetWorkingDirectory("Assets");

    // INITIALIZATION
    Engine::Instance().Initialize();

    auto& renderer = Engine::Instance().GetRenderer();

    auto colorTexture = std::make_shared<Texture>();
    colorTexture->Create(
        512,
        512,
        SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM,
        SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,
        renderer
    );

    auto depthTexture = std::make_shared<Texture>();
    depthTexture->Create(
        512,
        512,
        SDL_GPU_TEXTUREFORMAT_D32_FLOAT,
        SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,
        renderer
    );

    Scene scene;
    scene.Load("scenes/scene-skybox.json");


    // MAIN LOOP
    bool quit = false;
    while (!quit) 
    {
        // UPDATE
        SDL_Event event;
        while (SDL_PollEvent(&event)) 
        {
            Engine::Instance().GetEditor().ProcessEvent(event);

            if (event.type == SDL_EVENT_QUIT) 
            {
                quit = true;
            }
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE)
            {
                quit = true;
            }
        }

        // ENGINE
        Engine::Instance().Update();
        float dt = Engine::Instance().GetTime().GetDeltaTime();
        float time = Engine::Instance().GetTime().GetTime();

        //SCENE
        scene.Update(dt);

        //EDITOR
        Engine::Instance().GetEditor().BeginFrame();
        Engine::Instance().GetEditor().Update(scene);

        //RENDER
        renderer.BeginFrame();

        scene.Draw(renderer);

        Engine::Instance().GetRenderer().EndRenderPass();
        Engine::Instance().GetEditor().Draw(renderer);

        renderer.EndFrame();

    }

    // SHUTDOWN
    Engine::Instance().Shutdown();    

    return 0;
}


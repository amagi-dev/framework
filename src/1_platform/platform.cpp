#include "1_platform/platform.hpp"


namespace platform
{
    static SDL_Window *window = NULL;
    void Initialize(const glm::ivec2 windowSize,const char* windowTitle)
    {

        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "x11");
        //SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "wayland,x11");

        SDL_SetHint(SDL_HINT_RENDER_GPU_DEBUG, "1"); // "0" で無効
        if(SDL_Init(SDL_INIT_VIDEO) == false)
        {
            std::cerr << "SDL3 init faild: " << SDL_GetError() << std::endl;
            SDL_Quit();
        }

        SDL_WindowFlags flags = 0;
        //SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE;
        window = SDL_CreateWindow(windowTitle,windowSize.x,windowSize.y,flags);

        if (window == NULL)
        {
            SDL_Log("Window creation failed: %s", SDL_GetError());
            SDL_Quit();
        }

        SDL_SetWindowBordered(window,true);




    // if (SDL_WindowSupportsGPUPresentMode(device, window, SDL_GPU_PRESENTMODE_IMMEDIATE)){ }  // check vsync support
    }


    bool ShouldClose()
    {
        // deltaTime = currentTime - prevTime;
        // prevTime = currentTime;

        SDL_Event event;

        while(SDL_PollEvent(&event))
        {
            // ImGui_ImplSDL3_ProcessEvent(&event);
            if(event.key.scancode == SDL_SCANCODE_ESCAPE)
            {
                return true;
            }
        }

        // currentTime = SDL_GetTicks() * 0.001f;

        return false;
    }


    SDL_Window* GetWindow()
    {
        return window;
    }

};
